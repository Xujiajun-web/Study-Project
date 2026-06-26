import argparse
import json
import math
import shutil
import sys
from pathlib import Path
from typing import Iterable, List, Tuple

import numpy as np


IMAGE_SUFFIXES = {".jpg", ".jpeg", ".png", ".bmp", ".tif", ".tiff", ".webp"}


def log(message: str) -> None:
    print(message, flush=True)


def emit_progress(value: int, message: str) -> None:
    value = max(0, min(100, int(value)))
    print(f"QT_PROGRESS|{value}|{message}", flush=True)


def emit_result(prefix: str, value: str) -> None:
    print(f"{prefix}|{value}", flush=True)


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Quantize YOLO models and run inference.")
    subparsers = parser.add_subparsers(dest="command", required=True)

    quantize = subparsers.add_parser("quantize", help="Export and quantize a YOLO model to ONNX.")
    quantize.add_argument("--model", required=True, help="Source YOLO model (.pt or .onnx).")
    quantize.add_argument("--output_dir", required=True, help="Directory for quantized artifacts.")
    quantize.add_argument(
        "--method",
        choices=["fp16", "dynamic_int8", "static_int8"],
        default="fp16",
        help="Quantization/deployment format. fp16 is usually more accurate than int8 for YOLO.",
    )
    quantize.add_argument("--imgsz", type=int, default=640)
    quantize.add_argument("--calib_dir", default="", help="Calibration image directory for static INT8.")
    quantize.add_argument("--per_channel", action="store_true")
    quantize.add_argument("--reduce_range", action="store_true")
    quantize.add_argument("--opset", type=int, default=13)
    quantize.add_argument("--calib_count", type=int, default=32)
    quantize.add_argument(
        "--calib_method",
        choices=["minmax", "entropy", "percentile"],
        default="percentile",
        help="Calibration method for static INT8 PTQ.",
    )

    infer = subparsers.add_parser("infer", help="Run inference with an ONNX model.")
    infer.add_argument("--model", required=True, help="Quantized ONNX model path.")
    infer.add_argument("--image", required=True, help="Input image path or image folder path.")
    infer.add_argument("--output_dir", required=True, help="Directory for inference outputs.")
    infer.add_argument("--imgsz", type=int, default=640)
    infer.add_argument("--conf", type=float, default=0.25)
    infer.add_argument("--iou", type=float, default=0.45)
    infer.add_argument("--device", default="cpu")

    return parser.parse_args()


def list_images(root: Path) -> List[Path]:
    if not root.exists():
        return []
    if root.is_file() and root.suffix.lower() in IMAGE_SUFFIXES:
        return [root]
    return sorted(path for path in root.rglob("*") if path.suffix.lower() in IMAGE_SUFFIXES)


def select_calibration_images(image_paths: List[Path], max_count: int) -> List[Path]:
    if max_count <= 0 or len(image_paths) <= max_count:
        return list(image_paths)

    # Uniformly sample across the whole folder order to reduce scene bias from taking only the first N images.
    sampled: List[Path] = []
    last_index = -1
    total = len(image_paths)
    for i in range(max_count):
        index = min(total - 1, math.floor(i * total / max_count))
        if index == last_index:
            index = min(total - 1, index + 1)
        sampled.append(image_paths[index])
        last_index = index
    return sampled


def letterbox_image(image: np.ndarray, new_shape: Tuple[int, int], color=(114, 114, 114)) -> np.ndarray:
    target_h, target_w = new_shape
    shape = image.shape[:2]
    if shape[0] <= 0 or shape[1] <= 0:
        raise RuntimeError("Invalid image shape for letterbox preprocessing.")

    ratio = min(target_h / shape[0], target_w / shape[1])
    new_unpad = (int(round(shape[1] * ratio)), int(round(shape[0] * ratio)))
    dw = (target_w - new_unpad[0]) / 2
    dh = (target_h - new_unpad[1]) / 2

    import cv2

    if shape[::-1] != new_unpad:
        image = cv2.resize(image, new_unpad, interpolation=cv2.INTER_LINEAR)

    top = int(round(dh - 0.1))
    bottom = int(round(dh + 0.1))
    left = int(round(dw - 0.1))
    right = int(round(dw + 0.1))
    return cv2.copyMakeBorder(image, top, bottom, left, right, cv2.BORDER_CONSTANT, value=color)


def read_image_rgb(image_path: Path, size: int) -> np.ndarray:
    try:
        import cv2

        image = cv2.imread(str(image_path))
        if image is None:
            raise RuntimeError(f"Failed to read image: {image_path}")
        image = cv2.cvtColor(image, cv2.COLOR_BGR2RGB)
        image = letterbox_image(image, (size, size))
    except ImportError:
        from PIL import Image

        image = Image.open(image_path).convert("RGB")
        image = np.asarray(image)
        image = letterbox_image(image, (size, size))

    array = image.astype(np.float32) / 255.0
    array = np.transpose(array, (2, 0, 1))
    return np.expand_dims(array, axis=0)


class ImageCalibrationReader:
    def __init__(self, model_path: Path, image_paths: Iterable[Path], input_size: int):
        import onnxruntime as ort

        self._image_paths = list(image_paths)
        self._index = 0
        session = ort.InferenceSession(str(model_path), providers=["CPUExecutionProvider"])
        model_input = session.get_inputs()[0]
        self._input_name = model_input.name
        input_shape = model_input.shape

        input_height = input_size
        input_width = input_size
        if len(input_shape) >= 4:
            if isinstance(input_shape[2], int) and input_shape[2] > 0:
                input_height = input_shape[2]
            if isinstance(input_shape[3], int) and input_shape[3] > 0:
                input_width = input_shape[3]
        self._input_hw = (input_height, input_width)

    def get_next(self):
        if self._index >= len(self._image_paths):
            return None
        image_path = self._image_paths[self._index]
        self._index += 1
        input_height, input_width = self._input_hw
        if input_height != input_width:
            raise RuntimeError("This demo currently expects square YOLO inputs for calibration.")
        return {self._input_name: read_image_rgb(image_path, input_height)}


def export_to_onnx(model_path: Path, output_dir: Path, imgsz: int, opset: int) -> Path:
    if model_path.suffix.lower() == ".onnx":
        exported_path = output_dir / f"{model_path.stem}_fp32.onnx"
        shutil.copy2(model_path, exported_path)
        return exported_path

    from ultralytics import YOLO

    model = YOLO(str(model_path), task="detect")
    exported = model.export(format="onnx", imgsz=imgsz, opset=opset, simplify=False, dynamic=False)
    exported_path = Path(exported)
    if not exported_path.exists():
        raise FileNotFoundError(f"Exported ONNX model not found: {exported_path}")

    final_path = output_dir / f"{model_path.stem}_fp32.onnx"
    if exported_path.resolve() != final_path.resolve():
        shutil.copy2(exported_path, final_path)
    return final_path


def convert_onnx_to_fp16(fp32_onnx: Path, fp16_onnx: Path) -> Path:
    try:
        import onnx
        from onnxconverter_common import float16
    except ImportError as exc:
        raise RuntimeError(
            "FP16 export requires onnx and onnxconverter-common. Please install onnxconverter-common first."
        ) from exc

    model = onnx.load(str(fp32_onnx))
    fp16_model = float16.convert_float_to_float16(model, keep_io_types=True)
    onnx.save(fp16_model, str(fp16_onnx))
    return fp16_onnx


def quantize_model(args: argparse.Namespace) -> int:
    try:
        from onnxruntime.quantization import CalibrationMethod, QuantFormat, QuantType, quantize_dynamic, quantize_static
    except ImportError as exc:
        if args.method in {"dynamic_int8", "static_int8"}:
            raise RuntimeError(
                "onnxruntime is required for INT8 quantization. Please install onnxruntime and onnxruntime-tools first."
            ) from exc

    source_model = Path(args.model).expanduser().resolve()
    if not source_model.exists():
        raise FileNotFoundError(f"Source model not found: {source_model}")

    output_dir = Path(args.output_dir).expanduser().resolve()
    output_dir.mkdir(parents=True, exist_ok=True)

    emit_progress(5, "Loading source model")
    log(f"Source model: {source_model}")
    log(f"Quantization method: {args.method}")

    calibration_method_map = {
        "minmax": CalibrationMethod.MinMax,
        "entropy": CalibrationMethod.Entropy,
        "percentile": CalibrationMethod.Percentile,
    }

    export_opset = args.opset
    if args.method == "static_int8" and export_opset < 13:
        export_opset = 13
        log("Adjusted ONNX opset to 13 for static INT8 quantization compatibility.")

    emit_progress(20, f"Exporting model to ONNX (opset {export_opset})")
    fp32_onnx = export_to_onnx(source_model, output_dir, args.imgsz, export_opset)
    log(f"FP32 ONNX model: {fp32_onnx}")

    quantized_model = output_dir / f"{source_model.stem}_{args.method}.onnx"

    if args.method == "fp16":
        emit_progress(65, "Converting ONNX model to FP16")
        convert_onnx_to_fp16(fp32_onnx, quantized_model)
        log("FP16 export completed. This mode usually preserves YOLO accuracy better than INT8 PTQ.")
    elif args.method == "dynamic_int8":
        log(
            "Warning: dynamic INT8 is usually not suitable for convolution-heavy YOLO models. "
            "It may generate ConvInteger operators that ONNX Runtime CPU cannot execute. "
            "If inference fails, please re-quantize with static_int8 and provide calibration images."
        )
        emit_progress(65, "Running dynamic INT8 quantization")
        quantize_dynamic(
            model_input=str(fp32_onnx),
            model_output=str(quantized_model),
            weight_type=QuantType.QInt8,
            per_channel=args.per_channel,
            reduce_range=args.reduce_range,
        )
    else:
        calibration_root = Path(args.calib_dir).expanduser().resolve()
        all_image_paths = list_images(calibration_root)
        image_paths = select_calibration_images(all_image_paths, args.calib_count)
        if not image_paths:
            raise RuntimeError("Static INT8 quantization requires calibration images.")

        log(f"Found {len(all_image_paths)} calibration images in: {calibration_root}")
        log(f"Using {len(image_paths)} calibration images for static INT8 quantization")
        log(f"Calibration method: {args.calib_method}")
        log("Calibration preprocessing: YOLO-style letterbox resize with 114 padding")
        emit_progress(55, f"Preparing {len(image_paths)} calibration images")
        reader = ImageCalibrationReader(fp32_onnx, image_paths, args.imgsz)

        emit_progress(75, "Running static INT8 quantization")
        quantize_static(
            model_input=str(fp32_onnx),
            model_output=str(quantized_model),
            calibration_data_reader=reader,
            quant_format=QuantFormat.QDQ,
            activation_type=QuantType.QUInt8,
            weight_type=QuantType.QInt8,
            per_channel=args.per_channel,
            reduce_range=args.reduce_range,
            calibrate_method=calibration_method_map[args.calib_method],
            extra_options={
                "ActivationSymmetric": False,
                "WeightSymmetric": True,
            },
        )

    summary = {
        "source_model": str(source_model),
        "fp32_onnx": str(fp32_onnx),
        "quantized_model": str(quantized_model),
        "method": args.method,
        "imgsz": args.imgsz,
        "opset": export_opset,
        "calibration_images_found": len(all_image_paths) if args.method == "static_int8" else 0,
        "calibration_images_used": len(image_paths) if args.method == "static_int8" else 0,
        "calibration_method": args.calib_method if args.method == "static_int8" else "",
        "calibration_preprocess": "letterbox" if args.method == "static_int8" else "",
        "quant_format": "QDQ" if args.method == "static_int8" else ("float16" if args.method == "fp16" else "QOperator"),
        "per_channel": args.per_channel,
        "reduce_range": args.reduce_range,
    }
    summary_path = output_dir / "quantization_summary.json"
    summary_path.write_text(json.dumps(summary, indent=2, ensure_ascii=False), encoding="utf-8")

    emit_result("QT_RESULT_MODEL", str(quantized_model))
    emit_result("QT_RESULT_SUMMARY", str(summary_path))
    emit_progress(100, "Quantization completed")
    log("Quantization completed successfully.")
    return 0


def save_result_image(result_image: np.ndarray, save_path: Path) -> None:
    try:
        import cv2

        cv2.imwrite(str(save_path), result_image)
    except ImportError:
        from PIL import Image

        Image.fromarray(result_image).save(save_path)


def summarize_result(result, image_path: Path, model_path: Path, output_dir: Path) -> dict:
    plotted = result.plot()
    result_image_path = output_dir / f"{image_path.stem}_result.jpg"
    save_result_image(plotted, result_image_path)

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

    summary_path = output_dir / f"{image_path.stem}_result.json"
    summary_path.write_text(json.dumps(summary, indent=2, ensure_ascii=False), encoding="utf-8")
    return summary


def run_inference(args: argparse.Namespace) -> int:
    from ultralytics import YOLO

    model_path = Path(args.model).expanduser().resolve()
    image_root = Path(args.image).expanduser().resolve()
    output_dir = Path(args.output_dir).expanduser().resolve()
    output_dir.mkdir(parents=True, exist_ok=True)

    if not model_path.exists():
        raise FileNotFoundError(f"Inference model not found: {model_path}")
    if not image_root.exists():
        raise FileNotFoundError(f"Inference image or folder not found: {image_root}")

    image_paths = list_images(image_root)
    if not image_paths:
        raise RuntimeError(f"No supported image files found: {image_root}")

    log(f"Loading model: {model_path}")
    model = YOLO(str(model_path), task="detect")

    log(f"Running inference on {len(image_paths)} image(s): {image_root}")
    try:
        results = model.predict(
            source=[str(path) for path in image_paths],
            imgsz=args.imgsz,
            conf=args.conf,
            iou=args.iou,
            device=args.device,
            save=False,
            verbose=False,
        )
    except Exception as exc:
        error_text = str(exc)
        if "ConvInteger" in error_text:
            raise RuntimeError(
                "The current quantized model uses ConvInteger operators, which are not supported "
                "by this ONNX Runtime CPU inference path for YOLO. Please re-quantize with "
                "static_int8 and set the calibration directory to a folder containing sample images "
                "(for example VOC2028/JPEGImages), then run inference again."
            ) from exc
        if "Unrecognized attribute: axis for operator DequantizeLinear" in error_text:
            raise RuntimeError(
                "The current static INT8 model was generated from an incompatible ONNX opset. "
                "Please re-run quantization with the updated script so the model is exported with "
                "ONNX opset 13 or above, then use the newly generated *_static_int8.onnx for inference."
            ) from exc
        raise

    if not results:
        raise RuntimeError("The model did not return any inference results.")

    summaries = []
    for image_path, result in zip(image_paths, results):
        summary = summarize_result(result, image_path, model_path, output_dir)
        summaries.append(summary)
        emit_result("QT_RESULT_IMAGE", summary["result_image"])
        log(f"Inference completed for {image_path.name}: {summary['count']} detections")

    batch_summary = {
        "model": str(model_path),
        "image": str(image_root),
        "result_image": summaries[0]["result_image"] if summaries else "",
        "count": sum(item["count"] for item in summaries),
        "detections": [
            {**detection, "image": item["image"], "result_image": item["result_image"]}
            for item in summaries
            for detection in item["detections"]
        ],
        "images": summaries,
    }

    summary_name = f"{image_root.stem}_batch_result.json" if image_root.is_dir() else f"{image_root.stem}_result.json"
    summary_path = output_dir / summary_name
    summary_path.write_text(json.dumps(batch_summary, indent=2, ensure_ascii=False), encoding="utf-8")

    emit_result("QT_RESULT_JSON", json.dumps(batch_summary, ensure_ascii=False))
    log(f"Inference completed. Summary saved to: {summary_path}")
    return 0


def main() -> int:
    args = parse_args()
    if args.command == "quantize":
        return quantize_model(args)
    if args.command == "infer":
        return run_inference(args)
    raise RuntimeError(f"Unsupported command: {args.command}")


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        log(f"Execution failed: {exc}")
        raise
