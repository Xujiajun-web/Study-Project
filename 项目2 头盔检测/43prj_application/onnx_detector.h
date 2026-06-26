#ifndef ONNX_DETECTOR_H
#define ONNX_DETECTOR_H

#include <QImage>
#include <QJsonObject>
#include <QString>
#include <QVector>

struct OnnxDetection
{
    int classId = 0;
    QString className;
    float confidence = 0.0f;
    QRectF box;
};

class OnnxDetector
{
public:
    explicit OnnxDetector(const QString &modelPath);

    QJsonObject run(const QString &imagePath,
                    const QString &outputDir,
                    int imageSize,
                    float confidenceThreshold,
                    float iouThreshold,
                    const QStringList &classNames = {}) const;

private:
    QString m_modelPath;
};

#endif // ONNX_DETECTOR_H
