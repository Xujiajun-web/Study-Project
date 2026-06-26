import argparse
import json
import random
import sys
import time
import xml.etree.ElementTree as ET
from dataclasses import dataclass
from pathlib import Path
from typing import Dict, List, Sequence, Tuple

import torch
from PIL import Image
from torch.utils.data import DataLoader, Dataset
from torchvision.models import ResNet50_Weights
from torchvision.models.detection import FasterRCNN_ResNet50_FPN_V2_Weights, fasterrcnn_resnet50_fpn_v2
from torchvision.models.detection.faster_rcnn import FastRCNNPredictor
from torchvision.transforms.functional import pil_to_tensor


IMAGE_SUFFIXES = (".jpg", ".jpeg", ".png", ".bmp")


@dataclass
class VocObject:
    name: str
    xmin: float
    ymin: float
    xmax: float
    ymax: float
    difficult: int = 0


def log(message: str) -> None:
    print(message, flush=True)


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Train an object detection model on a VOC-style dataset.")
    parser.add_argument("--data_dir", required=True, help="VOC dataset root directory.")
    parser.add_argument("--epochs", type=int, default=100)
    parser.add_argument("--batch_size", type=int, default=4)
    parser.add_argument("--img_size", type=int, default=640, help="Model min/max image size.")
    parser.add_argument("--learning_rate", type=float, default=0.005)
    parser.add_argument("--momentum", type=float, default=0.9)
    parser.add_argument("--weight_decay", type=float, default=0.0005)
    parser.add_argument("--device", default="cuda:0", help="cpu / cuda / cuda:0")
    parser.add_argument("--output_dir", default="training_output")
    parser.add_argument("--num_workers", type=int, default=0)
    parser.add_argument("--train_split", default="train", help="Split name in ImageSets/Main, e.g. train or trainval.")
    parser.add_argument("--val_split", default="val", help="Split name in ImageSets/Main, e.g. val or test.")
    parser.add_argument("--val_ratio", type=float, default=0.2, help="Used when VOC split files are missing.")
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--save_every", type=int, default=1)
    parser.add_argument("--no_pretrained", action="store_true", help="Disable pretrained weights.")
    return parser.parse_args()


def set_seed(seed: int) -> None:
    random.seed(seed)
    torch.manual_seed(seed)
    if torch.cuda.is_available():
        torch.cuda.manual_seed_all(seed)


def validate_voc_layout(root: Path) -> Tuple[Path, Path, Path]:
    annotations_dir = root / "Annotations"
    images_dir = root / "JPEGImages"
    image_sets_dir = root / "ImageSets" / "Main"

    missing = [str(path) for path in (annotations_dir, images_dir) if not path.exists()]
    if missing:
        raise FileNotFoundError(
            "VOC dataset structure is incomplete. Missing: " + ", ".join(missing)
        )

    return annotations_dir, images_dir, image_sets_dir


def read_split_file(image_sets_dir: Path, split_name: str) -> List[str]:
    candidates = [
        image_sets_dir / f"{split_name}.txt",
        image_sets_dir / f"{split_name.lower()}.txt",
        image_sets_dir / f"{split_name.upper()}.txt",
    ]

    for candidate in candidates:
        if candidate.exists():
            ids = [line.strip().split()[0] for line in candidate.read_text(encoding="utf-8").splitlines() if line.strip()]
            if ids:
                return ids

    return []


def discover_all_ids(annotations_dir: Path) -> List[str]:
    return sorted(path.stem for path in annotations_dir.glob("*.xml"))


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

    all_ids = discover_all_ids(annotations_dir)
    if len(all_ids) < 2:
        raise RuntimeError("At least two annotation files are required for training.")

    rng = random.Random(seed)
    rng.shuffle(all_ids)

    val_count = max(1, int(len(all_ids) * val_ratio))
    val_count = min(val_count, len(all_ids) - 1)
    val_ids = sorted(all_ids[:val_count])
    train_ids = sorted(all_ids[val_count:])

    return train_ids, val_ids


def parse_annotation(xml_path: Path) -> Tuple[int, int, List[VocObject]]:
    root = ET.parse(xml_path).getroot()

    size_node = root.find("size")
    width = int(size_node.findtext("width", default="0")) if size_node is not None else 0
    height = int(size_node.findtext("height", default="0")) if size_node is not None else 0

    objects: List[VocObject] = []
    for object_node in root.findall("object"):
        name = object_node.findtext("name", default="object").strip()
        difficult = int(object_node.findtext("difficult", default="0"))
        bndbox = object_node.find("bndbox")
        if bndbox is None:
            continue

        xmin = float(bndbox.findtext("xmin", default="0"))
        ymin = float(bndbox.findtext("ymin", default="0"))
        xmax = float(bndbox.findtext("xmax", default="0"))
        ymax = float(bndbox.findtext("ymax", default="0"))

        if xmax <= xmin or ymax <= ymin:
            continue

        objects.append(VocObject(name=name, xmin=xmin, ymin=ymin, xmax=xmax, ymax=ymax, difficult=difficult))

    return width, height, objects


def build_class_mapping(annotations_dir: Path, image_ids: Sequence[str]) -> Dict[str, int]:
    class_names = set()
    for image_id in image_ids:
        _, _, objects = parse_annotation(annotations_dir / f"{image_id}.xml")
        for obj in objects:
            class_names.add(obj.name)

    if not class_names:
        raise RuntimeError("No labeled objects were found in the provided VOC annotations.")

    return {name: index for index, name in enumerate(sorted(class_names), start=1)}


def find_image_path(images_dir: Path, image_id: str) -> Path:
    for suffix in IMAGE_SUFFIXES:
        candidate = images_dir / f"{image_id}{suffix}"
        if candidate.exists():
            return candidate

    raise FileNotFoundError(f"Image file for id '{image_id}' was not found in {images_dir}.")


class VocDetectionDataset(Dataset):
    def __init__(self, root_dir: Path, image_ids: Sequence[str], class_to_idx: Dict[str, int]):
        self.root_dir = root_dir
        self.annotations_dir = root_dir / "Annotations"
        self.images_dir = root_dir / "JPEGImages"
        self.class_to_idx = class_to_idx
        self.samples: List[str] = []

        skipped = 0
        for image_id in image_ids:
            xml_path = self.annotations_dir / f"{image_id}.xml"
            _, _, objects = parse_annotation(xml_path)
            valid_objects = [obj for obj in objects if obj.name in class_to_idx]

            try:
                find_image_path(self.images_dir, image_id)
            except FileNotFoundError:
                skipped += 1
                continue

            if not valid_objects:
                skipped += 1
                continue

            self.samples.append(image_id)

        if not self.samples:
            raise RuntimeError("No valid samples were found for the current dataset split.")

        log(f"Loaded {len(self.samples)} samples from {root_dir}. Skipped {skipped} empty/invalid samples.")

    def __len__(self) -> int:
        return len(self.samples)

    def __getitem__(self, index: int):
        image_id = self.samples[index]
        image_path = find_image_path(self.images_dir, image_id)
        xml_path = self.annotations_dir / f"{image_id}.xml"

        image = Image.open(image_path).convert("RGB")
        width, height, objects = parse_annotation(xml_path)

        boxes = []
        labels = []
        iscrowd = []

        if width <= 0 or height <= 0:
            width, height = image.size

        for obj in objects:
            if obj.name not in self.class_to_idx:
                continue

            xmin = max(0.0, min(obj.xmin, width - 1))
            ymin = max(0.0, min(obj.ymin, height - 1))
            xmax = max(0.0, min(obj.xmax, width))
            ymax = max(0.0, min(obj.ymax, height))

            if xmax <= xmin or ymax <= ymin:
                continue

            boxes.append([xmin, ymin, xmax, ymax])
            labels.append(self.class_to_idx[obj.name])
            iscrowd.append(obj.difficult)

        if not boxes:
            raise RuntimeError(f"Sample '{image_id}' does not contain valid bounding boxes.")

        boxes_tensor = torch.tensor(boxes, dtype=torch.float32)
        labels_tensor = torch.tensor(labels, dtype=torch.int64)
        iscrowd_tensor = torch.tensor(iscrowd, dtype=torch.int64)
        area_tensor = (boxes_tensor[:, 2] - boxes_tensor[:, 0]) * (boxes_tensor[:, 3] - boxes_tensor[:, 1])

        target = {
            "boxes": boxes_tensor,
            "labels": labels_tensor,
            "image_id": torch.tensor([index], dtype=torch.int64),
            "area": area_tensor,
            "iscrowd": iscrowd_tensor,
        }

        image_tensor = pil_to_tensor(image).float() / 255.0
        return image_tensor, target


def collate_fn(batch):
    return tuple(zip(*batch))


def build_model(num_classes: int, img_size: int, use_pretrained: bool):
    weights = FasterRCNN_ResNet50_FPN_V2_Weights.DEFAULT if use_pretrained else None
    backbone_weights = ResNet50_Weights.IMAGENET1K_V2 if use_pretrained else None

    try:
        model = fasterrcnn_resnet50_fpn_v2(
            weights=weights,
            weights_backbone=backbone_weights,
            min_size=img_size,
            max_size=img_size,
        )
    except Exception as exc:
        log(f"Pretrained weights unavailable ({exc}). Falling back to random initialization.")
        model = fasterrcnn_resnet50_fpn_v2(
            weights=None,
            weights_backbone=None,
            min_size=img_size,
            max_size=img_size,
        )

    in_features = model.roi_heads.box_predictor.cls_score.in_features
    model.roi_heads.box_predictor = FastRCNNPredictor(in_features, num_classes)
    return model


def move_batch_to_device(images, targets, device: torch.device):
    images = [image.to(device) for image in images]
    targets = [{key: value.to(device) for key, value in target.items()} for target in targets]
    return images, targets


def train_one_epoch(model, data_loader, optimizer, scaler, device: torch.device, epoch: int) -> float:
    model.train()
    total_loss = 0.0
    total_batches = len(data_loader)
    start_time = time.time()

    for batch_index, (images, targets) in enumerate(data_loader, start=1):
        images, targets = move_batch_to_device(images, targets, device)
        optimizer.zero_grad(set_to_none=True)

        with torch.amp.autocast(device_type=device.type, enabled=(device.type == "cuda")):
            loss_dict = model(images, targets)
            losses = sum(loss for loss in loss_dict.values())

        scaler.scale(losses).backward()
        scaler.step(optimizer)
        scaler.update()

        batch_loss = float(losses.item())
        total_loss += batch_loss

        details = ", ".join(f"{name}={value.item():.4f}" for name, value in loss_dict.items())
        log(
            f"Epoch [{epoch}] Batch [{batch_index}/{total_batches}] "
            f"loss={batch_loss:.4f} ({details})"
        )

    elapsed = time.time() - start_time
    average_loss = total_loss / max(total_batches, 1)
    log(f"Epoch [{epoch}] training complete: avg_loss={average_loss:.4f}, time={elapsed:.1f}s")
    return average_loss


@torch.no_grad()
def evaluate_loss(model, data_loader, device: torch.device, epoch: int) -> float:
    previous_mode = model.training
    model.train()

    total_loss = 0.0
    total_batches = len(data_loader)

    for batch_index, (images, targets) in enumerate(data_loader, start=1):
        images, targets = move_batch_to_device(images, targets, device)
        loss_dict = model(images, targets)
        losses = sum(loss for loss in loss_dict.values())
        batch_loss = float(losses.item())
        total_loss += batch_loss
        log(f"Epoch [{epoch}] Validation batch [{batch_index}/{total_batches}] loss={batch_loss:.4f}")

    if not previous_mode:
        model.eval()

    average_loss = total_loss / max(total_batches, 1)
    log(f"Epoch [{epoch}] validation complete: avg_loss={average_loss:.4f}")
    return average_loss


def save_checkpoint(
    checkpoint_path: Path,
    model,
    optimizer,
    epoch: int,
    train_loss: float,
    val_loss: float,
    class_to_idx: Dict[str, int],
    args: argparse.Namespace,
) -> None:
    checkpoint = {
        "epoch": epoch,
        "model_state_dict": model.state_dict(),
        "optimizer_state_dict": optimizer.state_dict(),
        "train_loss": train_loss,
        "val_loss": val_loss,
        "class_to_idx": class_to_idx,
        "args": vars(args),
    }
    torch.save(checkpoint, checkpoint_path)


def ensure_output_dir(output_dir: Path) -> Tuple[Path, Path]:
    checkpoints_dir = output_dir / "checkpoints"
    output_dir.mkdir(parents=True, exist_ok=True)
    checkpoints_dir.mkdir(parents=True, exist_ok=True)
    return output_dir, checkpoints_dir


def main() -> int:
    args = parse_args()
    set_seed(args.seed)

    dataset_root = Path(args.data_dir).expanduser().resolve()
    output_dir = Path(args.output_dir).expanduser().resolve()
    output_dir, checkpoints_dir = ensure_output_dir(output_dir)

    annotations_dir, images_dir, image_sets_dir = validate_voc_layout(dataset_root)
    log(f"Dataset root: {dataset_root}")
    log(f"Annotations dir: {annotations_dir}")
    log(f"Images dir: {images_dir}")

    train_ids, val_ids = load_split_ids(
        annotations_dir=annotations_dir,
        image_sets_dir=image_sets_dir,
        train_split=args.train_split,
        val_split=args.val_split,
        val_ratio=args.val_ratio,
        seed=args.seed,
    )

    log(f"Train samples listed: {len(train_ids)}")
    log(f"Validation samples listed: {len(val_ids)}")

    class_to_idx = build_class_mapping(annotations_dir, train_ids + val_ids)
    idx_to_class = {index: name for name, index in class_to_idx.items()}
    log(f"Detected classes ({len(class_to_idx)}): {', '.join(idx_to_class.values())}")

    with (output_dir / "classes.json").open("w", encoding="utf-8") as fp:
        json.dump({"class_to_idx": class_to_idx, "idx_to_class": idx_to_class}, fp, indent=2, ensure_ascii=False)

    train_dataset = VocDetectionDataset(dataset_root, train_ids, class_to_idx)
    val_dataset = VocDetectionDataset(dataset_root, val_ids, class_to_idx)

    train_loader = DataLoader(
        train_dataset,
        batch_size=args.batch_size,
        shuffle=True,
        num_workers=args.num_workers,
        collate_fn=collate_fn,
        pin_memory=torch.cuda.is_available(),
    )
    val_loader = DataLoader(
        val_dataset,
        batch_size=max(1, min(args.batch_size, 2)),
        shuffle=False,
        num_workers=args.num_workers,
        collate_fn=collate_fn,
        pin_memory=torch.cuda.is_available(),
    )

    requested_device = args.device.strip().lower()
    if requested_device.startswith("cuda") and not torch.cuda.is_available():
        log("CUDA requested but not available. Falling back to CPU.")
        requested_device = "cpu"

    device = torch.device(requested_device)
    log(f"Using device: {device}")

    model = build_model(
        num_classes=len(class_to_idx) + 1,
        img_size=args.img_size,
        use_pretrained=not args.no_pretrained,
    )
    model.to(device)

    optimizer = torch.optim.SGD(
        [parameter for parameter in model.parameters() if parameter.requires_grad],
        lr=args.learning_rate,
        momentum=args.momentum,
        weight_decay=args.weight_decay,
    )
    scheduler = torch.optim.lr_scheduler.StepLR(
        optimizer,
        step_size=max(1, args.epochs // 3),
        gamma=0.1,
    )
    scaler = torch.amp.GradScaler("cuda", enabled=(device.type == "cuda"))

    best_val_loss = float("inf")
    best_epoch = -1
    training_started_at = time.time()

    for epoch in range(1, args.epochs + 1):
        log("=" * 80)
        log(f"Epoch {epoch}/{args.epochs}")

        train_loss = train_one_epoch(model, train_loader, optimizer, scaler, device, epoch)
        val_loss = evaluate_loss(model, val_loader, device, epoch)
        scheduler.step()

        save_checkpoint(
            checkpoints_dir / "last_model.pth",
            model,
            optimizer,
            epoch,
            train_loss,
            val_loss,
            class_to_idx,
            args,
        )

        if epoch % args.save_every == 0:
            save_checkpoint(
                checkpoints_dir / f"epoch_{epoch:03d}.pth",
                model,
                optimizer,
                epoch,
                train_loss,
                val_loss,
                class_to_idx,
                args,
            )

        if val_loss < best_val_loss:
            best_val_loss = val_loss
            best_epoch = epoch
            save_checkpoint(
                checkpoints_dir / "best_model.pth",
                model,
                optimizer,
                epoch,
                train_loss,
                val_loss,
                class_to_idx,
                args,
            )
            log(f"New best model saved at epoch {epoch} with val_loss={val_loss:.4f}")

        current_lr = optimizer.param_groups[0]["lr"]
        log(
            f"Epoch {epoch}/{args.epochs} summary: "
            f"train_loss={train_loss:.4f}, val_loss={val_loss:.4f}, lr={current_lr:.6f}"
        )

    elapsed = time.time() - training_started_at
    final_report = {
        "dataset_root": str(dataset_root),
        "output_dir": str(output_dir),
        "epochs": args.epochs,
        "batch_size": args.batch_size,
        "image_size": args.img_size,
        "learning_rate": args.learning_rate,
        "device": str(device),
        "classes": idx_to_class,
        "best_val_loss": best_val_loss,
        "best_epoch": best_epoch,
        "elapsed_seconds": elapsed,
    }

    with (output_dir / "training_summary.json").open("w", encoding="utf-8") as fp:
        json.dump(final_report, fp, indent=2, ensure_ascii=False)

    log("=" * 80)
    log("Training completed.")
    log(f"Best epoch: {best_epoch}")
    log(f"Best validation loss: {best_val_loss:.4f}")
    log(f"Total time: {elapsed:.1f}s")
    log(f"Artifacts saved to: {output_dir}")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        log(f"Training failed: {exc}")
        raise
