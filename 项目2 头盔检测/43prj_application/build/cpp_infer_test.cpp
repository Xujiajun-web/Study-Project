#include "onnx_detector.h"
#include <QApplication>
#include <QJsonDocument>
#include <iostream>
int main(int argc, char** argv) {
    QApplication app(argc, argv);
    if (argc < 4) return 2;
    try {
        OnnxDetector d(argv[1]);
        QJsonObject s = d.run(argv[2], argv[3], 640, 0.25f, 0.45f, {"hat"});
        std::cout << QJsonDocument(s).toJson(QJsonDocument::Compact).toStdString() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
