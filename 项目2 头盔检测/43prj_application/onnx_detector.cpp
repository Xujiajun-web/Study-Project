#include "onnx_detector.h"

#include <onnxruntime_cxx_api.h>

#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QPainter>

#include <algorithm>
#include <cmath>
#include <numeric>

namespace
{
struct LetterboxInfo
{
    float scale = 1.0f;
    float padX = 0.0f;
    float padY = 0.0f;
};

std::wstring toWidePath(const QString &path)
{
    return path.toStdWString();
}

float intersectionOverUnion(const QRectF &a, const QRectF &b)
{
    const QRectF inter = a.intersected(b);
    const double interArea = inter.width() * inter.height();
    if (interArea <= 0.0)
        return 0.0f;

    const double unionArea = a.width() * a.height() + b.width() * b.height() - interArea;
    return unionArea <= 0.0 ? 0.0f : static_cast<float>(interArea / unionArea);
}

QImage letterboxImage(const QImage &source, int size, LetterboxInfo *info)
{
    const QImage rgb = source.convertToFormat(QImage::Format_RGB888);
    const float scale = std::min(size / static_cast<float>(rgb.width()),
                                 size / static_cast<float>(rgb.height()));
    const int resizedW = std::max(1, static_cast<int>(std::round(rgb.width() * scale)));
    const int resizedH = std::max(1, static_cast<int>(std::round(rgb.height() * scale)));
    const int padX = (size - resizedW) / 2;
    const int padY = (size - resizedH) / 2;

    QImage canvas(size, size, QImage::Format_RGB888);
    canvas.fill(QColor(114, 114, 114));

    QPainter painter(&canvas);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.drawImage(QRect(padX, padY, resizedW, resizedH), rgb);
    painter.end();

    if (info)
    {
        info->scale = scale;
        info->padX = static_cast<float>(padX);
        info->padY = static_cast<float>(padY);
    }

    return canvas;
}

std::vector<float> imageToTensor(const QImage &image)
{
    const int width = image.width();
    const int height = image.height();
    std::vector<float> tensor(3 * width * height);

    for (int y = 0; y < height; ++y)
    {
        const uchar *line = image.constScanLine(y);
        for (int x = 0; x < width; ++x)
        {
            const int pixelIndex = y * width + x;
            tensor[pixelIndex] = line[x * 3] / 255.0f;
            tensor[width * height + pixelIndex] = line[x * 3 + 1] / 255.0f;
            tensor[2 * width * height + pixelIndex] = line[x * 3 + 2] / 255.0f;
        }
    }

    return tensor;
}

QVector<OnnxDetection> nonMaxSuppression(QVector<OnnxDetection> detections, float iouThreshold)
{
    std::sort(detections.begin(), detections.end(), [](const OnnxDetection &a, const OnnxDetection &b) {
        return a.confidence > b.confidence;
    });

    QVector<OnnxDetection> kept;
    QVector<bool> removed(detections.size(), false);
    for (int i = 0; i < detections.size(); ++i)
    {
        if (removed[i])
            continue;

        kept.push_back(detections[i]);
        for (int j = i + 1; j < detections.size(); ++j)
        {
            if (removed[j] || detections[i].classId != detections[j].classId)
                continue;
            if (intersectionOverUnion(detections[i].box, detections[j].box) > iouThreshold)
                removed[j] = true;
        }
    }

    return kept;
}

void drawDetections(QImage *image, const QVector<OnnxDetection> &detections)
{
    QPainter painter(image);
    painter.setRenderHint(QPainter::Antialiasing, true);
    QFont font = painter.font();
    font.setBold(true);
    font.setPointSize(qMax(10, image->width() / 80));
    painter.setFont(font);

    for (const OnnxDetection &det : detections)
    {
        QPen pen(QColor(37, 99, 235), qMax(2, image->width() / 320));
        painter.setPen(pen);
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(det.box);

        const QString text = QString("%1 %2").arg(det.className).arg(det.confidence, 0, 'f', 2);
        const QFontMetrics fm(painter.font());
        QRect textRect = fm.boundingRect(text).adjusted(-6, -4, 6, 4);
        textRect.moveTopLeft(QPoint(qRound(det.box.left()), qMax(0, qRound(det.box.top()) - textRect.height())));
        painter.fillRect(textRect, QColor(37, 99, 235, 220));
        painter.setPen(Qt::white);
        painter.drawText(textRect, Qt::AlignCenter, text);
    }
}
}

OnnxDetector::OnnxDetector(const QString &modelPath)
    : m_modelPath(modelPath)
{
}

QJsonObject OnnxDetector::run(const QString &imagePath,
                              const QString &outputDir,
                              int imageSize,
                              float confidenceThreshold,
                              float iouThreshold,
                              const QStringList &classNames) const
{
    QImage original(imagePath);
    if (original.isNull())
        throw std::runtime_error("Failed to load image.");

    LetterboxInfo letterbox;
    const QImage inputImage = letterboxImage(original, imageSize, &letterbox);
    std::vector<float> inputTensorValues = imageToTensor(inputImage);

    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "helmet_cpp_infer");
    Ort::SessionOptions sessionOptions;
    sessionOptions.SetIntraOpNumThreads(1);
    sessionOptions.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_EXTENDED);

    Ort::Session session(env, toWidePath(m_modelPath).c_str(), sessionOptions);
    Ort::AllocatorWithDefaultOptions allocator;

    auto inputName = session.GetInputNameAllocated(0, allocator);
    auto outputName = session.GetOutputNameAllocated(0, allocator);
    const char *inputNames[] = {inputName.get()};
    const char *outputNames[] = {outputName.get()};

    std::array<int64_t, 4> inputShape = {1, 3, imageSize, imageSize};
    Ort::MemoryInfo memoryInfo = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    Ort::Value inputTensor = Ort::Value::CreateTensor<float>(
        memoryInfo,
        inputTensorValues.data(),
        inputTensorValues.size(),
        inputShape.data(),
        inputShape.size()
    );

    auto outputTensors = session.Run(
        Ort::RunOptions{nullptr},
        inputNames,
        &inputTensor,
        1,
        outputNames,
        1
    );

    const float *output = outputTensors.front().GetTensorData<float>();
    const auto outputShape = outputTensors.front().GetTensorTypeAndShapeInfo().GetShape();
    if (outputShape.size() != 3 || outputShape[0] != 1)
        throw std::runtime_error("Unsupported ONNX output shape.");

    const int attributes = static_cast<int>(outputShape[1]);
    const int anchors = static_cast<int>(outputShape[2]);
    if (attributes < 5)
        throw std::runtime_error("Unsupported YOLO output attributes.");

    const int classCount = attributes - 4;
    QVector<OnnxDetection> detections;
    const QRectF imageBounds(0, 0, original.width(), original.height());

    for (int i = 0; i < anchors; ++i)
    {
        int bestClass = 0;
        float bestScore = output[(4) * anchors + i];
        for (int c = 1; c < classCount; ++c)
        {
            const float score = output[(4 + c) * anchors + i];
            if (score > bestScore)
            {
                bestScore = score;
                bestClass = c;
            }
        }

        if (bestScore < confidenceThreshold)
            continue;

        const float cx = output[0 * anchors + i];
        const float cy = output[1 * anchors + i];
        const float w = output[2 * anchors + i];
        const float h = output[3 * anchors + i];

        const float x1 = (cx - w / 2.0f - letterbox.padX) / letterbox.scale;
        const float y1 = (cy - h / 2.0f - letterbox.padY) / letterbox.scale;
        const float x2 = (cx + w / 2.0f - letterbox.padX) / letterbox.scale;
        const float y2 = (cy + h / 2.0f - letterbox.padY) / letterbox.scale;
        QRectF box(QPointF(x1, y1), QPointF(x2, y2));
        box = box.normalized().intersected(imageBounds);
        if (box.width() <= 1.0 || box.height() <= 1.0)
            continue;

        OnnxDetection det;
        det.classId = bestClass;
        det.className = (bestClass >= 0 && bestClass < classNames.size())
                            ? classNames.at(bestClass)
                            : QString("class_%1").arg(bestClass);
        det.confidence = bestScore;
        det.box = box;
        detections.push_back(det);
    }

    detections = nonMaxSuppression(detections, iouThreshold);

    QDir().mkpath(outputDir);
    const QFileInfo imageInfo(imagePath);
    const QString resultImagePath = QDir(outputDir).absoluteFilePath(imageInfo.completeBaseName() + "_cpp_result.jpg");
    QImage resultImage = original.convertToFormat(QImage::Format_RGB888);
    drawDetections(&resultImage, detections);
    resultImage.save(resultImagePath, "JPG", 92);

    QJsonArray detectionArray;
    for (const OnnxDetection &det : detections)
    {
        QJsonArray boxArray;
        boxArray << qRound(det.box.left() * 100.0) / 100.0
                 << qRound(det.box.top() * 100.0) / 100.0
                 << qRound(det.box.right() * 100.0) / 100.0
                 << qRound(det.box.bottom() * 100.0) / 100.0;

        QJsonObject item;
        item.insert("class_id", det.classId);
        item.insert("class_name", det.className);
        item.insert("confidence", qRound(det.confidence * 10000.0f) / 10000.0);
        item.insert("box_xyxy", boxArray);
        item.insert("image", QFileInfo(imagePath).absoluteFilePath());
        item.insert("result_image", resultImagePath);
        detectionArray.push_back(item);
    }

    QJsonObject summary;
    summary.insert("backend", "cpp_onnxruntime");
    summary.insert("model", QFileInfo(m_modelPath).absoluteFilePath());
    summary.insert("image", QFileInfo(imagePath).absoluteFilePath());
    summary.insert("result_image", resultImagePath);
    summary.insert("count", detections.size());
    summary.insert("detections", detectionArray);

    const QString resultJsonPath = QDir(outputDir).absoluteFilePath(imageInfo.completeBaseName() + "_cpp_result.json");
    QFile jsonFile(resultJsonPath);
    if (jsonFile.open(QIODevice::WriteOnly))
        jsonFile.write(QJsonDocument(summary).toJson(QJsonDocument::Indented));

    return summary;
}
