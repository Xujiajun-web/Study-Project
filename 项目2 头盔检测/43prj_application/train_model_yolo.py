import argparse
import json
import os
import random
import shutil
import sys
import time
import xml.etree.ElementTree as ET
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, List, Sequence, Tuple

os.environ.setdefault("KMP_DUPLICATE_LIB_OK", "TRUE")
os.environ.setdefault("OMP_NUM_THREADS", "1")

IMAGE_SUFFIXES = (".jpg", ".jpeg", ".png", ".bmp")


@dataclass
class VocObject:
    name: str
    xmin: float
    ymin: float
    xmax: float
    ymax: float


def log(message: str) -> None:
    print(message, flush=True)


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Train a YOLO detector on a VOC-style dataset.")
    parser.add_argument("--data_dir", required=True, help="VOC dataset root directory.")
    parser.add_argument("--epochs", type=int, default=100)
    parser.add_argument("--batch_size", type=int, default=16)
    parser.add_argument("--img_size", type=int, default=640)
    parser.add_argument("--learning_rate", type=float, default=0.01)
    parser.add_argument("--momentum", type=float, default=0.937)
    parser.add_argument("--weight_decay", type=float, default=0.0005)
    parser.add_argument("--device", default="cpu", help="cpu / cuda / cuda:0")
    parser.add_argument("--output_dir", default="training_output")
    parser.add_argument("--num_workers", type=int, default=0)
    parser.add_argument("--train_split", default="train")
    parser.add_argument("--val_split", default="val")
    parser.add_argument("--val_ratio", type=float, default=0.2)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--save_every", type=int, default=1)
    parser.add_argument("--no_pretrained", action="store_true")
    parser.add_argument("--model", default="yolov8n.pt", help="YOLO checkpoint or model yaml.")
    parser.add_argument(
        "--include_classes",
        default="hat",
        help="Comma-separated class names to keep for training. Default keeps only 'hat'. Use '*' to keep all classes.",
    )
    return parser.parse_args()


def validate_voc_layout(root: Path) -> Tuple[Path, Path, Path]:
    annotations_dir = root / "Annotations"
    images_dir = root / "JPEGImages"
    image_sets_dir = root / "ImageSets" / "Main"
    missing = [str(path) for path in (annotations_dir, images_dir) if not path.exists()]
    if missing:
        raise FileNotFoundError("VOC dataset structure is incomplete. Missing: " + ", ".join(missing))
    return annotations_dir, images_dir, image_sets_dir


def read_split_file(image_sets_dir: Path, split_name: str) -> List[str]:
    for candidate in (
        image_sets_dir / f"{split_name}.txt",
        image_sets_dir / f"{split_name.lower()}.txt",
        image_sets_dir / f"{split_name.upper()}.txt",
    ):
        if candidate.exists():
            ids = [line.strip().split()[0] for line in candidate.read_text(encoding="utf-8").splitlines() if line.strip()]
            if ids:
                return ids
    return []


def load_split_ids(
    annotations_dir: Path,
    image_sets_dir: Path,
    train_split: str,
    val_split: str,
    val_ratio: float,
    seed: int,
) -> Tuple[List[str], List[str]]:
    train_ids = read_split_file(image_sets_dir, train_split)
    val_ids = read_split_file(image_sets_dir, val_split)
    if train_ids and val_ids:
        return train_ids, val_ids

    all_ids = sorted(path.stem for path in annotations_dir.glob("*.xml"))
    if len(all_ids) < 2:
        raise RuntimeError("At least two annotation files are required for training.")

    rng = random.Random(seed)
    rng.shuffle(all_ids)
    val_count = max(1, int(len(all_ids) * val_ratio))
    val_count = min(val_count, len(all_ids) - 1)
    return sorted(all_ids[val_count:]), sorted(all_ids[:val_count])


def parse_annotation(xml_path: Path) -> Tuple[int, int, List[VocObject]]:
    root = ET.parse(xml_path).getroot()
    size_node = root.find("size")
    width = int(size_node.findtext("width", default="0")) if size_node is not None else 0
    height = int(size_node.findtext("height", default="0")) if size_node is not None else 0

    objects: List[VocObject] = []
    for object_node in root.findall("object"):
        bndbox = object_node.find("bndbox")
        if bndbox is None:
            continue

        name = object_node.findtext("name", default="object").strip()
        xmin = float(bndbox.findtext("xmin", default="0"))
        ymin = float(bndbox.findtext("ymin", default="0"))
        xmax = float(bndbox.findtext("xmax", default="0"))
        ymax = float(bndbox.findtext("ymax", default="0"))
        if xmax <= xmin or ymax <= ymin:
            continue
        objects.append(VocObject(name=name, xmin=xmin, ymin=ymin, xmax=xmax, ymax=ymax))

    return width, height, objects


def parse_included_classes(raw_value: str) -> List[str]:
    value = raw_value.strip()
    if not value or value == "*":
        return []
    return [item.strip() for item in value.split(",") if item.strip()]


def build_class_names(
    annotations_dir: Path,
    image_ids: Sequence[str],
    included_classes: Sequence[str],
) -> List[str]:
    allowed = set(included_classes)
    class_names = set()
    for image_id in image_ids:
        _, _, objects = parse_annotation(annotations_dir / f"{image_id}.xml")
        for obj in objects:
            if allowed and obj.name not in allowed:
                continue
            class_names.add(obj.name)
    if not class_names:
        if allowed:
            raise RuntimeError(
                "No labeled objects were found for the selected classes: " + ", ".join(sorted(allowed))
            )
        raise RuntimeError("No labeled objects were found in the provided VOC annotations.")
    return sorted(class_names)


def find_image_path(images_dir: Path, image_id: str) -> Path:
    for suffix in IMAGE_SUFFIXES:
        candidate = images_dir / f"{image_id}{suffix}"
        if candidate.exists():
            return candidate
    raise FileNotFoundError(f"Image file for id '{image_id}' was not found in {images_dir}.")


def normalize_box(width: int, height: int, obj: VocObject) -> Tuple[float, float, float, float]:
    xmin = max(0.0, min(obj.xmin, width - 1))
    ymin = max(0.0, min(obj.ymin, height - 1))
    xmax = max(0.0, min(obj.xmax, width))
    ymax = max(0.0, min(obj.ymax, height))
    if xmax <= xmin or ymax <= ymin:
        raise ValueError("Invalid bounding box.")

    return (
        ((xmin + xmax) / 2.0) / width,
        ((ymin + ymax) / 2.0) / height,
        (xmax - xmin) / width,
        (ymax - ymin) / height,
    )


def ensure_clean_dir(path: Path) -> None:
    if path.exists():
        shutil.rmtree(path)
    path.mkdir(parents=True, exist_ok=True)


def prepare_split(
    split_name: str,
    image_ids: Sequence[str],
    annotations_dir: Path,
    images_dir: Path,
    class_to_idx: Dict[str, int],
    prepared_root: Path,
) -> None:
    images_out = prepared_root / "images" / split_name
    labels_out = prepared_root / "labels" / split_name
    images_out.mkdir(parents=True, exist_ok=True)
    labels_out.mkdir(parents=True, exist_ok=True)

    valid_count = 0
    skipped_count = 0
    for image_id in image_ids:
        width, height, objects = parse_annotation(annotations_dir / f"{image_id}.xml")
        image_path = find_image_path(images_dir, image_id)
        if width <= 0 or height <= 0:
            raise RuntimeError(f"Image size missing in annotation for {image_id}.xml")

        lines: List[str] = []
        for obj in objects:
            if obj.name not in class_to_idx:
                continue
            try:
                xc, yc, bw, bh = normalize_box(width, height, obj)
            except ValueError:
                continue
            lines.append(f"{class_to_idx[obj.name]} {xc:.6f} {yc:.6f} {bw:.6f} {bh:.6f}")

        if not lines:
            skipped_count += 1
            continue

        shutil.copy2(image_path, images_out / image_path.name)
        (labels_out / f"{image_id}.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
        valid_count += 1

    log(f"Prepared {split_name} split: {valid_count} samples, skipped {skipped_count} empty samples.")
    if valid_count == 0:
        raise RuntimeError(f"No valid samples were prepared for split '{split_name}'.")


def create_dataset_yaml(prepared_root: Path, class_names: Sequence[str]) -> Path:
    dataset_yaml = prepared_root / "dataset.yaml"
    names_literal = ", ".join(json.dumps(name, ensure_ascii=False) for name in class_names)
    dataset_yaml.write_text(
        "\n".join(
            [
                f"path: {prepared_root.as_posix()}",
                "train: images/train",
                "val: images/val",
                f"names: [{names_literal}]",
            ]
        )
        + "\n",
        encoding="utf-8",
    )
    return dataset_yaml


def resolve_device(device: str) -> str:
    requested = device.strip().lower()
    if requested in {"cuda", "cuda:0"}:
        return "0"
    return requested or "cpu"


def resolve_model_source(args: argparse.Namespace) -> str:
    if args.no_pretrained and Path(args.model).suffix.lower() == ".pt":
        return "yolov8n.yaml"
    return args.model


def write_training_summary(
    output_dir: Path,
    args: argparse.Namespace,
    class_names: Sequence[str],
    dataset_yaml: Path,
    result: object,
    elapsed_seconds: float,
) -> None:
    save_dir = Path(getattr(result, "save_dir", output_dir))
    summary = {
        "framework": "ultralytics_yolo",
        "dataset_root": str(Path(args.data_dir).expanduser().resolve()),
        "prepared_dataset_yaml": str(dataset_yaml),
        "output_dir": str(output_dir),
        "save_dir": str(save_dir),
        "model": resolve_model_source(args),
        "epochs": args.epochs,
        "batch_size": args.batch_size,
        "image_size": args.img_size,
        "learning_rate": args.learning_rate,
        "device": resolve_device(args.device),
        "classes": {index: name for index, name in enumerate(class_names)},
        "best_weights": str(save_dir / "weights" / "best.pt"),
        "last_weights": str(save_dir / "weights" / "last.pt"),
        "elapsed_seconds": elapsed_seconds,
    }
    (output_dir / "training_summary.json").write_text(
        json.dumps(summary, indent=2, ensure_ascii=False),
        encoding="utf-8",
    )


def register_epoch_checkpoint_callback(model, output_dir: Path) -> Path:
    checkpoints_dir = output_dir / "checkpoints"
    checkpoints_dir.mkdir(parents=True, exist_ok=True)

    def save_epoch_checkpoint(trainer) -> None:
        epoch_number = int(getattr(trainer, "epoch", -1)) + 1
        if epoch_number <= 0:
            return

        weights_dir = Path(trainer.save_dir) / "weights"
        last_weight = weights_dir / "last.pt"
        if not last_weight.exists():
            return

        epoch_weight = checkpoints_dir / f"epoch_{epoch_number:03d}.pt"
        shutil.copy2(last_weight, epoch_weight)

        best_weight = weights_dir / "best.pt"
        if best_weight.exists():
            shutil.copy2(best_weight, checkpoints_dir / "best.pt")

        shutil.copy2(last_weight, checkpoints_dir / "last.pt")
        log(f"Saved checkpoint: {epoch_weight}")

    model.add_callback("on_fit_epoch_end", save_epoch_checkpoint)
    return checkpoints_dir


def main() -> int:
    args = parse_args()
    try:
        from ultralytics import YOLO
    except ImportError as exc:
        raise RuntimeError(
            "Ultralytics is not installed. Please install it first, for example: pip install ultralytics"
        ) from exc

    dataset_root = Path(args.data_dir).expanduser().resolve()
    output_dir = Path(args.output_dir).expanduser().resolve()
    output_dir.mkdir(parents=True, exist_ok=True)

    annotations_dir, images_dir, image_sets_dir = validate_voc_layout(dataset_root)
    train_ids, val_ids = load_split_ids(
        annotations_dir,
        image_sets_dir,
        args.train_split,
        args.val_split,
        args.val_ratio,
        args.seed,
    )

    included_classes = parse_included_classes(args.include_classes)
    if included_classes:
        log("Training only selected classes: " + ", ".join(included_classes))
    else:
        log("Training all classes found in the dataset.")

    class_names = build_class_names(annotations_dir, train_ids + val_ids, included_classes)
    class_to_idx = {name: index for index, name in enumerate(class_names)}
    log(f"Dataset root: {dataset_root}")
    log(f"Detected classes ({len(class_names)}): {', '.join(class_names)}")
    log(f"Train samples listed: {len(train_ids)}")
    log(f"Validation samples listed: {len(val_ids)}")

    (output_dir / "classes.json").write_text(
        json.dumps(
            {
                "class_to_idx": class_to_idx,
                "idx_to_class": {index: name for index, name in enumerate(class_names)},
            },
            indent=2,
            ensure_ascii=False,
        ),
        encoding="utf-8",
    )

    prepared_root = output_dir / "yolo_dataset"
    ensure_clean_dir(prepared_root)
    prepare_split("train", train_ids, annotations_dir, images_dir, class_to_idx, prepared_root)
    prepare_split("val", val_ids, annotations_dir, images_dir, class_to_idx, prepared_root)
    dataset_yaml = create_dataset_yaml(prepared_root, class_names)

    model_source = resolve_model_source(args)
    log(f"Prepared YOLO dataset: {dataset_yaml}")
    log(f"Using YOLO model source: {model_source}")
    log(f"Using device: {resolve_device(args.device)}")

    os.environ.setdefault("YOLO_VERBOSE", "True")
    training_started_at = time.time()

    model = YOLO(model_source)
    checkpoints_dir = register_epoch_checkpoint_callback(model, output_dir)
    result = model.train(
        data=str(dataset_yaml),
        epochs=args.epochs,
        batch=args.batch_size,
        imgsz=args.img_size,
        device=resolve_device(args.device),
        project=str(output_dir),
        name="yolo_run",
        exist_ok=True,
        workers=args.num_workers,
        seed=args.seed,
        pretrained=not args.no_pretrained,
        lr0=args.learning_rate,
        momentum=args.momentum,
        weight_decay=args.weight_decay,
        save_period=args.save_every,
        verbose=True,
    )

    weights_dir = Path(getattr(result, "save_dir", output_dir)) / "weights"
    for filename in ("best.pt", "last.pt"):
        source = weights_dir / filename
        if source.exists():
            shutil.copy2(source, checkpoints_dir / filename)

    elapsed = time.time() - training_started_at
    write_training_summary(output_dir, args, class_names, dataset_yaml, result, elapsed)
    log("=" * 80)
    log("Training completed.")
    log(f"Artifacts saved to: {Path(getattr(result, 'save_dir', output_dir))}")
    log(f"Total time: {elapsed:.1f}s")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        log(f"Training failed: {exc}")
        raise
