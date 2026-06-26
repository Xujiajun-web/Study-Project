# 项目2 头盔检测

这是一个面向安全帽/头盔目标检测的桌面应用项目。项目由 Qt/C++ 桌面端和 Python YOLO 脚本组成，支持数据标注、模型训练、模型量化、图片推理、C++ ONNX Runtime 推理以及训练/推理结果记录。

## 项目结构

```text
项目2 头盔检测/
├─ 43prj_application/
│  ├─ main.cpp                 # Qt 应用入口
│  ├─ dialog.cpp/.h/.ui         # 主界面与业务逻辑
│  ├─ seg.cpp/.h                # 图片标注画布与辅助逻辑
│  ├─ onnx_detector.cpp/.h      # C++ ONNX Runtime 推理
│  ├─ train_model_yolo.py       # VOC 数据集转 YOLO 并训练
│  ├─ quantize_infer_yolo.py    # 模型导出、量化与推理
│  ├─ infer_original_yolo.py    # 原始 YOLO 模型推理脚本
│  ├─ CMakeLists.txt            # Qt/CMake 构建配置
│  ├─ training_results.db       # 训练/推理结果 SQLite 数据库
│  └─ yolo11n.pt                # 预训练/初始权重文件
└─ 数据集/
   └─ VOC2028/
      ├─ Annotations/           # VOC XML 标注
      ├─ ImageSets/Main/        # train/val 数据划分
      ├─ JPEGImages/            # 原始图片
      └─ labels/                # YOLO txt 标签
```

## 主要功能

- 打开图片文件夹并进行目标框标注
- 保存 YOLO 格式标签和 `classes.txt`
- 使用 VOC 格式数据集训练 YOLO 检测模型
- 自动生成 YOLO 训练数据目录和 `dataset.yaml`
- 保存训练权重、训练曲线、训练摘要 JSON
- 支持 FP16、dynamic INT8、static INT8 模型量化
- 支持 Python YOLO 推理和 C++ ONNX Runtime 推理
- 将训练记录、类别信息、推理结果写入 SQLite 数据库

## 环境要求

C++/Qt：

- Qt 6.5+
- CMake 3.19+
- 支持 C++17 的编译器，例如 MSVC
- ONNX Runtime Windows x64

Python：

- Python 3.9+ 或 3.10+
- ultralytics
- numpy
- opencv-python 或 Pillow
- onnxruntime
- onnx
- onnxconverter-common

安装 Python 依赖示例：

```bash
pip install ultralytics numpy opencv-python pillow onnxruntime onnx onnxconverter-common
```

如果使用 GPU 训练，请根据本机 CUDA 版本安装对应的 PyTorch。

## 构建 Qt 应用

进入应用目录：

```bash
cd "43prj_application"
```

配置 CMake 时需要指定 ONNX Runtime 路径。当前 `CMakeLists.txt` 中默认值为：

```cmake
set(ONNXRUNTIME_DIR "E:/learning/gcjsjc/4.4/onnxruntime-win-x64-1.26.0" CACHE PATH "ONNX Runtime root directory")
```

如果你的 ONNX Runtime 安装位置不同，请在 Qt Creator 的 CMake 配置里修改 `ONNXRUNTIME_DIR`，或命令行指定：

```bash
cmake -S . -B build -DONNXRUNTIME_DIR="D:/tools/onnxruntime-win-x64-1.26.0"
cmake --build build --config Release
```

运行时需要确保 `onnxruntime.dll` 能被程序找到。可以将它复制到可执行文件同目录，或加入系统 `PATH`。

## 数据集格式

训练脚本默认读取 VOC 风格数据集：

```text
VOC2028/
├─ Annotations/       # 每张图片一个 .xml 标注文件
├─ JPEGImages/        # 图片文件
└─ ImageSets/Main/    # 可选，train.txt 与 val.txt
```

如果不存在 `ImageSets/Main/train.txt` 和 `val.txt`，脚本会按 `--val_ratio` 自动划分训练集与验证集。

默认只训练 `hat` 类别：

```bash
--include_classes hat
```

如需训练全部类别：

```bash
--include_classes "*"
```

如需训练多个类别：

```bash
--include_classes "hat,person"
```

## 训练模型

在 `43prj_application` 目录下执行：

```bash
python train_model_yolo.py ^
  --data_dir "../数据集/VOC2028" ^
  --epochs 100 ^
  --batch_size 16 ^
  --img_size 640 ^
  --device cpu ^
  --model yolo11n.pt ^
  --output_dir training_output
```

常用参数：

```text
--data_dir         VOC 数据集根目录
--epochs           训练轮数
--batch_size       批大小
--img_size         输入图片尺寸
--device           cpu、cuda 或 cuda:0
--model            初始权重，例如 yolo11n.pt、yolov8n.pt
--output_dir       训练输出目录
--include_classes  参与训练的类别，默认 hat
```

训练完成后主要输出：

```text
training_output/
├─ classes.json
├─ training_summary.json
├─ checkpoints/
│  ├─ best.pt
│  └─ last.pt
└─ yolo_run/
   ├─ weights/best.pt
   ├─ weights/last.pt
   └─ results.png
```

## 模型量化

将 `.pt` 模型导出并量化为 ONNX：

```bash
python quantize_infer_yolo.py quantize ^
  --model "training_output/yolo_run/weights/best.pt" ^
  --output_dir quantized_output ^
  --method fp16 ^
  --imgsz 640
```

可选量化方式：

```text
fp16          精度损失较小，推荐优先尝试
dynamic_int8  动态 INT8，部分 YOLO 卷积算子可能不适配 CPU 推理
static_int8   静态 INT8，需要校准图片目录
```

static INT8 示例：

```bash
python quantize_infer_yolo.py quantize ^
  --model "training_output/yolo_run/weights/best.pt" ^
  --output_dir quantized_output ^
  --method static_int8 ^
  --calib_dir "../数据集/VOC2028/JPEGImages" ^
  --calib_count 32 ^
  --calib_method percentile ^
  --imgsz 640
```

## 图片推理

使用量化后的 ONNX 模型推理单张图片或文件夹：

```bash
python quantize_infer_yolo.py infer ^
  --model "quantized_output/best_fp16.onnx" ^
  --image "../数据集/VOC2028/JPEGImages/000000.jpg" ^
  --output_dir inference_output ^
  --imgsz 640 ^
  --conf 0.25 ^
  --iou 0.45 ^
  --device cpu
```

输出包括带检测框的图片和 JSON 摘要：

```text
inference_output/
├─ *_result.jpg
└─ *_result.json
```

## 桌面端使用流程

1. 打开 Qt 应用。
2. 在 `Annotate` 页选择图片文件夹，绘制并保存目标框。
3. 在 `Train` 页选择 VOC 数据集目录，设置训练轮数、图片尺寸、设备等参数后开始训练。
4. 在 `Deploy` 页选择训练得到的权重，执行模型量化。
5. 选择待检测图片或图片文件夹，运行推理并查看检测结果。
6. 需要 C++ 原生推理时，使用 ONNX 模型并确保 ONNX Runtime 路径配置正确。

## 上传 GitHub 建议

建议不要提交以下文件或目录：

```text
43prj_application/build/
43prj_application/.vs/
43prj_application/.qtcreator/
43prj_application/__pycache__/
43prj_application/runs/
43prj_application/training_output/
43prj_application/quantized_output/
43prj_application/inference_output/
```

以下文件体积可能较大，可根据课程或仓库要求决定是否提交：

```text
43prj_application/yolo11n.pt
43prj_application/training_results.db
数据集/VOC2028/JPEGImages/
数据集/VOC2028/Annotations/
数据集/VOC2028/labels/
```

如果 GitHub 仓库需要保留模型权重或完整数据集，建议使用 Git LFS 或在 README 中提供数据集/权重下载地址。

