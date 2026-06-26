import argparse
import json
from pathlib import Path


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Run inference with an original YOLO .pt model.")
    parser.add_argument("--model", required=True, help="Path to the original YOLO .pt model.")
    parser.add_argument("--image", required=True, help="Path to the input image.")
    parser.add_argument("--output_dir", default="inference_original_output", help="Directory to save outputs.")
    parser.add_argument("--imgsz", type=int, default=640, help="Inference image size.")
    parser.add_argument("--conf", type=float, default=0.25, help="Confidence threshold.")
    parser.add_argument("--iou", type=float, default=0.45, help="IoU threshold.")
    parser.add_argument("--device", default="cpu", help="cpu / cuda / cuda:0")
    return parser.parse_args()


def main() -> int:
    from ultralytics import YOLO
    try:
        import cv2
    except ImportError as exc:
        raise RuntimeError("opencv-python is required to save the plotted result image.") from exc

    args = parse_args()
    model_path = Path(args.model).expanduser().resolve()
    image_path = Path(args.image).expanduser().resolve()
    output_dir = Path(args.output_dir).expanduser().resolve()
    output_dir.mkdir(parents=True, exist_ok=True)

    if not model_path.exists():
        raise FileNotFoundError(f"Model not found: {model_path}")
    if not image_path.exists():
        raise FileNotFoundError(f"Image not found: {image_path}")

    print(f"Loading model: {model_path}", flush=True)
    model = YOLO(str(model_path), task="detect")

    print(f"Running inference on: {image_path}", flush=True)
    results = model.predict(
        source=str(image_path),
        imgsz=args.imgsz,
        conf=args.conf,
        iou=args.iou,
        device=args.device,
        save=False,
        verbose=False,
    )

    if not results:
        raise RuntimeError("The model did not return any inference results.")

    result = results[0]
    plotted = result.plot()
    result_image_path = output_dir / f"{image_path.stem}_original_result.jpg"
    cv2.imwrite(str(result_image_path), plotted)

    detections = []
    if result.boxes is not None:
        for box in result.boxes:
            cls_id = int(box.cls.item())
            confidence = float(box.conf.item())
            xyxy = [round(float(value), 2) for value in box.xyxy[0].tolist()]
            detections.append({
                "class_id": cls_id,
                "class_name": result.names.get(cls_id, str(cls_id)),
                "confidence": round(confidence, 4),
                "box_xyxy": xyxy,
            })

    summary = {
        "model": str(model_path),
        "image": str(image_path),
        "result_image": str(result_image_path),
        "count": len(detections),
        "detections": detections,
    }

    summary_path = output_dir / f"{image_path.stem}_original_result.json"
    summary_path.write_text(json.dumps(summary, indent=2, ensure_ascii=False), encoding="utf-8")

    print("=" * 80, flush=True)
    print(f"Detection count: {len(detections)}", flush=True)
    for index, detection in enumerate(detections, start=1):
        print(
            f"{index}. class={detection['class_name']} conf={detection['confidence']} box={detection['box_xyxy']}",
            flush=True,
        )
    print(f"Result image saved to: {result_image_path}", flush=True)
    print(f"Result json saved to: {summary_path}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
