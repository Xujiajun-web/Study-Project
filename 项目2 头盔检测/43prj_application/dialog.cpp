#include "dialog.h"
#include "ui_dialog.h"
#include "seg.h"
#include "onnx_detector.h"

#include <QAbstractItemView>
#include <QCoreApplication>
#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QLabel>
#include <QHeaderView>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPainter>
#include <QPlainTextEdit>
#include <QProcessEnvironment>
#include <QPushButton>
#include <QRegularExpression>
#include <QResizeEvent>
#include <QSplitter>
#include <QTextCursor>
#include <QTextStream>
#include <QTimer>
#include <QPixmap>
#include <QSqlError>
#include <QSqlQuery>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidget>

namespace
{
QString imageFileFilter()
{
    return QStringLiteral("Image Files (*.jpg *.jpeg *.png *.bmp *.tif *.tiff *.webp);;All Files (*.*)");
}

QStringList imageNameFilters()
{
    return {"*.jpg", "*.JPG",
            "*.jpeg", "*.JPEG",
            "*.png", "*.PNG",
            "*.bmp", "*.BMP",
            "*.tif", "*.TIF",
            "*.tiff", "*.TIFF",
            "*.webp", "*.WEBP"};
}

QString firstExistingPath(const QStringList &candidates)
{
    for (const QString &candidate : candidates)
    {
        QFileInfo info(candidate);
        if (info.exists())
            return info.absoluteFilePath();
    }

    return QString();
}

QString timestampNow()
{
    return QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
}

void appendPlainText(QPlainTextEdit *edit, const QString &text)
{
    if (!edit || text.isEmpty())
        return;

    edit->appendPlainText(text);
    QTextCursor cursor = edit->textCursor();
    cursor.movePosition(QTextCursor::End);
    edit->setTextCursor(cursor);
}

void configurePythonProcess(QProcess *process, const QString &workingDirectory)
{
    if (!process)
        return;

    process->setWorkingDirectory(workingDirectory);

    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert("PYTHONUNBUFFERED", "1");
    env.insert("PYTHONUTF8", "1");
    env.insert("PYTHONIOENCODING", "utf-8");
    process->setProcessEnvironment(env);
}

QStringList readClassNames(const QString &classFilePath)
{
    QStringList names;
    QFile file(classFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return names;

    QTextStream in(&file);
    while (!in.atEnd())
    {
        const QString name = in.readLine().trimmed();
        if (!name.isEmpty() && !names.contains(name))
            names << name;
    }

    return names;
}

bool writeClassNames(const QString &classFilePath, const QStringList &names)
{
    QFile file(classFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    for (const QString &name : names)
        out << name << '\n';

    return true;
}

QString csvCell(const QStringList &row, const QHash<QString, int> &columns, const QString &name)
{
    const int index = columns.value(name, -1);
    if (index < 0 || index >= row.size())
        return QString();
    return row.at(index).trimmed();
}
}

Dialog::Dialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::Dialog)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() | Qt::WindowMinMaxButtonsHint | Qt::WindowMaximizeButtonHint);
    setSizeGripEnabled(true);
    setMinimumSize(960, 640);
    ui->horizontalLayout_content->setStretch(0, 2);
    ui->horizontalLayout_content->setStretch(1, 1);

    m_canvas = new AnnotationCanvas(this);
    ui->verticalLayout_canvasHolder->addWidget(m_canvas);

    auto *zoomInBtn = new QPushButton("Zoom +", this);
    auto *zoomOutBtn = new QPushButton("Zoom -", this);
    auto *rotateLeftBtn = new QPushButton("Rotate Left", this);
    auto *rotateRightBtn = new QPushButton("Rotate Right", this);
    auto *resetViewBtn = new QPushButton("Reset View", this);
    ui->horizontalLayout_topButtons->insertWidget(5, zoomInBtn);
    ui->horizontalLayout_topButtons->insertWidget(6, zoomOutBtn);
    ui->horizontalLayout_topButtons->insertWidget(7, rotateLeftBtn);
    ui->horizontalLayout_topButtons->insertWidget(8, rotateRightBtn);
    ui->horizontalLayout_topButtons->insertWidget(9, resetViewBtn);
    connect(zoomInBtn, &QPushButton::clicked, m_canvas, &AnnotationCanvas::zoomIn);
    connect(zoomOutBtn, &QPushButton::clicked, m_canvas, &AnnotationCanvas::zoomOut);
    connect(rotateLeftBtn, &QPushButton::clicked, m_canvas, &AnnotationCanvas::rotateLeft);
    connect(rotateRightBtn, &QPushButton::clicked, m_canvas, &AnnotationCanvas::rotateRight);
    connect(resetViewBtn, &QPushButton::clicked, m_canvas, &AnnotationCanvas::resetView);

    m_trainingProcess = new QProcess(this);
    m_trainingProcess->setProcessChannelMode(QProcess::SeparateChannels);

    m_quantizationProcess = new QProcess(this);
    m_quantizationProcess->setProcessChannelMode(QProcess::SeparateChannels);

    m_inferenceProcess = new QProcess(this);
    m_inferenceProcess->setProcessChannelMode(QProcess::SeparateChannels);

    connectSignals();

    ui->prevBtn->setEnabled(false);
    ui->nextBtn->setEnabled(false);
    ui->saveBtn->setEnabled(false);
    ui->deleteBtn->setEnabled(false);
    ui->annotationListWidget->setMinimumWidth(280);
    ui->inferenceImageLabel->setMinimumSize(420, 280);
    ui->inferenceImageLabel->setAlignment(Qt::AlignCenter);

    applyVisualPolish();
    setupTrainingSplitControls();
    initializeTrainingDefaults();
    initializeQuantizationDefaults();
    initializeInferenceDefaults();
    setupDatasetManagerTab();
    setupStatisticsTab();
    initializeDatabase();
    refreshDatasetManagerView();
    refreshStatisticsView();
    updateTrainingButtonState();
    updateQuantizationButtonState();
    updateInferenceButtonState();
}

Dialog::~Dialog()
{
    if (m_currentIndex >= 0 && m_currentIndex < m_imageFiles.size())
        on_saveBtn_clicked();

    for (QProcess *process : {m_trainingProcess, m_quantizationProcess, m_inferenceProcess})
    {
        if (process && process->state() != QProcess::NotRunning)
        {
            forceStopProcess(process);
            process->waitForFinished(3000);
        }
    }

    delete ui;
}

void Dialog::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);
    if (!m_lastInferenceResultImagePath.isEmpty())
        updateInferenceResultImage(m_lastInferenceResultImagePath);
    if (!m_lastTrainingResultsImagePath.isEmpty())
        updateTrainingResultsImage(m_lastTrainingResultsImagePath);
    updateDatasetPreview();
    updateResultsPreview();
}

void Dialog::connectSignals()
{
    connect(m_canvas, &AnnotationCanvas::annotationListChanged, this, &Dialog::refreshAnnotationList);
    connect(m_canvas, &AnnotationCanvas::selectionChanged, this, &Dialog::onCanvasSelectionChanged);
    connect(m_canvas, &AnnotationCanvas::mouseImagePositionChanged, this, &Dialog::updateMousePosition);

    connect(m_trainingProcess, &QProcess::started, this, &Dialog::handleTrainingStarted);
    connect(m_trainingProcess, &QProcess::readyReadStandardOutput, this, &Dialog::readTrainingStdout);
    connect(m_trainingProcess, &QProcess::readyReadStandardError, this, &Dialog::readTrainingStderr);
    connect(m_trainingProcess,
            qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
            this,
            &Dialog::handleTrainingFinished);
    connect(m_trainingProcess, &QProcess::errorOccurred, this, &Dialog::handleTrainingError);

    connect(m_quantizationProcess, &QProcess::started, this, &Dialog::handleQuantizationStarted);
    connect(m_quantizationProcess, &QProcess::readyReadStandardOutput, this, &Dialog::readQuantizationStdout);
    connect(m_quantizationProcess, &QProcess::readyReadStandardError, this, &Dialog::readQuantizationStderr);
    connect(m_quantizationProcess,
            qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
            this,
            &Dialog::handleQuantizationFinished);
    connect(m_quantizationProcess, &QProcess::errorOccurred, this, &Dialog::handleQuantizationError);

    connect(m_inferenceProcess, &QProcess::started, this, &Dialog::handleInferenceStarted);
    connect(m_inferenceProcess, &QProcess::readyReadStandardOutput, this, &Dialog::readInferenceStdout);
    connect(m_inferenceProcess, &QProcess::readyReadStandardError, this, &Dialog::readInferenceStderr);
    connect(m_inferenceProcess,
            qOverload<int, QProcess::ExitStatus>(&QProcess::finished),
            this,
            &Dialog::handleInferenceFinished);
    connect(m_inferenceProcess, &QProcess::errorOccurred, this, &Dialog::handleInferenceError);
}

void Dialog::applyVisualPolish()
{
    setWindowTitle("头盔检测");

    ui->mainTabWidget->setTabText(ui->mainTabWidget->indexOf(ui->annotationTab), "Annotate");
    ui->mainTabWidget->setTabText(ui->mainTabWidget->indexOf(ui->trainingTab), "Train");
    ui->mainTabWidget->setTabText(ui->mainTabWidget->indexOf(ui->deployTab), "Deploy");

    ui->openFolderBtn->setText("Open Folder");
    ui->prevBtn->setText("Previous");
    ui->nextBtn->setText("Next");
    ui->saveBtn->setText("Save Labels");
    ui->deleteBtn->setText("Delete Box");
    ui->browseDatasetBtn->setText("Browse");
    ui->startTrainingBtn->setText("Start Training");
    ui->stopTrainingBtn->setText("Stop");
    ui->browseQuantOutputDirBtn->setText("Browse");
    ui->startQuantizationBtn->setText("Start Quantization");
    ui->stopQuantizationBtn->setText("Stop");
    ui->browseInferImageBtn->setText("Browse");
    ui->browseInferOutputDirBtn->setText("Browse");
    ui->startInferenceBtn->setText("Start Inference");
    ui->stopInferenceBtn->setText("Stop");
    ui->startTrainingBtn->setProperty("role", "primary");
    ui->startQuantizationBtn->setProperty("role", "primary");
    ui->startInferenceBtn->setProperty("role", "primary");
    ui->cppInferenceBtn->setProperty("role", "primary");
    ui->stopTrainingBtn->setProperty("role", "danger");
    ui->stopQuantizationBtn->setProperty("role", "danger");
    ui->stopInferenceBtn->setProperty("role", "danger");
    ui->deleteCurrentLabelFileBtn->setProperty("role", "danger");

    ui->trainingLogEdit->setMaximumBlockCount(3000);
    ui->quantLogEdit->setMaximumBlockCount(3000);
    ui->inferenceLogEdit->setMaximumBlockCount(3000);

    ui->folderLabel->setText("Dataset folder: not selected");
    ui->labelInputTitle->setText("Current Label");
    ui->annotationListTitle->setText("Bounding Boxes");
    ui->statusLabel->setText("Status: Ready for annotation");
    ui->datasetPathTitle->setText("VOC Dataset Folder");
    ui->trainingLogTitle->setText("Training Log");
    ui->quantGroupBox->setTitle("Model Quantization");
    ui->inferGroupBox->setTitle("Quantized Model Inference");
    ui->inferenceImageTitle->setText("Result Image");
    ui->inferenceResultTitle->setText("Detection Summary");
    ui->quantCalibCountLabel->setText("Static INT8 uses the calibration count and method; FP16 ignores those options.");
    ui->browseInferImageBtn->setToolTip("Select one image. Paste a folder path into the input box for batch inference.");

    const QString style = QStringLiteral(R"(
        QDialog {
            background: #f5f7fb;
            color: #172033;
            font-family: "Microsoft YaHei", "Segoe UI", Arial;
            font-size: 10pt;
        }
        QTabWidget::pane {
            border: 1px solid #d8deea;
            background: #ffffff;
            border-radius: 8px;
            top: -1px;
        }
        QTabBar::tab {
            background: #e9eef7;
            color: #4a556d;
            border: 1px solid #d8deea;
            border-bottom: 0;
            padding: 9px 18px;
            margin-right: 4px;
            min-width: 110px;
            border-top-left-radius: 7px;
            border-top-right-radius: 7px;
        }
        QTabBar::tab:selected {
            background: #ffffff;
            color: #0f172a;
            font-weight: 600;
        }
        QTabBar::tab:hover:!selected {
            background: #f1f5fb;
        }
        QGroupBox {
            background: #ffffff;
            border: 1px solid #d8deea;
            border-radius: 8px;
            margin-top: 18px;
            padding: 18px 12px 12px 12px;
            color: #172033;
            font-weight: 600;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 6px;
            color: #31415f;
        }
        QPushButton {
            background: #ffffff;
            color: #24324b;
            border: 1px solid #c7d0df;
            border-radius: 6px;
            padding: 7px 14px;
            min-height: 24px;
            font-weight: 500;
        }
        QPushButton:hover {
            background: #f3f7fc;
            border-color: #aebbd0;
        }
        QPushButton:pressed {
            background: #e4ebf5;
        }
        QPushButton[role="primary"] {
            background: #2563eb;
            color: #ffffff;
            border-color: #1d4ed8;
        }
        QPushButton[role="primary"]:hover {
            background: #1d4ed8;
        }
        QPushButton[role="primary"]:pressed {
            background: #1e40af;
        }
        QPushButton[role="danger"] {
            background: #fff5f5;
            color: #b42318;
            border-color: #f1b8b4;
        }
        QPushButton[role="danger"]:hover {
            background: #ffe8e6;
            border-color: #ea8f89;
        }
        QPushButton:disabled {
            background: #eef2f7;
            color: #98a2b3;
            border-color: #d8deea;
        }
        QLineEdit, QPlainTextEdit, QListWidget, QSpinBox, QDoubleSpinBox, QComboBox, QTableWidget {
            background: #ffffff;
            border: 1px solid #cbd5e1;
            border-radius: 6px;
            padding: 6px 8px;
            color: #172033;
            selection-background-color: #bfdbfe;
            selection-color: #0f172a;
        }
        QLineEdit:focus, QPlainTextEdit:focus, QListWidget:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus {
            border: 1px solid #2563eb;
            background: #ffffff;
        }
        QPlainTextEdit, QListWidget {
            padding: 8px;
        }
        QLabel {
            color: #24324b;
        }
        QLabel#labelInputTitle, QLabel#annotationListTitle, QLabel#trainingLogTitle,
        QLabel#inferenceImageTitle, QLabel#inferenceResultTitle {
            color: #334155;
            font-weight: 600;
        }
        QLabel#folderLabel, QLabel#imageInfoLabel, QLabel#mousePosLabel, QLabel#statusLabel,
        QLabel#trainingStatusLabel, QLabel#quantStatusLabel, QLabel#inferenceStatusLabel {
            background: #f8fafc;
            border: 1px solid #d8deea;
            border-radius: 6px;
            padding: 8px 10px;
        }
        QLabel#inferenceImageLabel {
            background: #f8fafc;
            border: 1px solid #d8deea;
            border-radius: 8px;
            color: #64748b;
            padding: 10px;
        }
        QProgressBar {
            border: 1px solid #cbd5e1;
            border-radius: 6px;
            background: #eef2f7;
            text-align: center;
            color: #172033;
            min-height: 20px;
        }
        QProgressBar::chunk {
            background: #2563eb;
            border-radius: 5px;
        }
        QHeaderView::section {
            background: #eef2f7;
            border: 0;
            border-bottom: 1px solid #d8deea;
            padding: 7px;
            color: #334155;
            font-weight: 600;
        }
        QTableWidget {
            gridline-color: #e2e8f0;
        }
        QScrollBar:vertical {
            background: #f1f5f9;
            width: 12px;
            margin: 0;
        }
        QScrollBar::handle:vertical {
            background: #cbd5e1;
            border-radius: 6px;
            min-height: 24px;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0;
        }
        QCheckBox {
            spacing: 8px;
            color: #24324b;
        }
    )");
    setStyleSheet(style);

    updateStatusLabelAppearance(ui->statusLabel, ui->statusLabel->text());
}

void Dialog::updateStatusLabelAppearance(QLabel *label, const QString &text)
{
    if (!label)
        return;

    QString background = "#f8fafc";
    QString border = "#d8deea";
    QString color = "#24324b";
    const QString normalized = text.toLower();

    if (normalized.contains("success") || normalized.contains("finished"))
    {
        background = "#ecfdf3";
        border = "#abefc6";
        color = "#067647";
    }
    else if (normalized.contains("running") || normalized.contains("starting"))
    {
        background = "#eff6ff";
        border = "#bfdbfe";
        color = "#1d4ed8";
    }
    else if (normalized.contains("stopping") || normalized.contains("stopped"))
    {
        background = "#fff7ed";
        border = "#fed7aa";
        color = "#c2410c";
    }
    else if (normalized.contains("error") || normalized.contains("failed") || normalized.contains("terminated"))
    {
        background = "#fef3f2";
        border = "#fecdca";
        color = "#b42318";
    }

    label->setStyleSheet(QString(
        "background:%1; border:1px solid %2; border-radius:6px; padding:8px 10px; color:%3;"
    ).arg(background, border, color));
}

QString Dialog::formatInferenceSummary(const QJsonObject &summary) const
{
    QStringList lines;
    lines << "Detection Summary";
    lines << QString("Model: %1").arg(summary.value("model").toString());
    lines << QString("Image: %1").arg(summary.value("image").toString());
    lines << QString("Detected Objects: %1").arg(summary.value("count").toInt());
    lines << "";

    const QJsonArray detections = summary.value("detections").toArray();
    if (detections.isEmpty())
    {
        lines << "No objects matched the current confidence threshold.";
        return lines.join('\n');
    }

    lines << "Details:";
    for (int i = 0; i < detections.size(); ++i)
    {
        const QJsonObject item = detections.at(i).toObject();
        const QJsonArray boxArray = item.value("box_xyxy").toArray();
        QStringList boxValues;
        for (const QJsonValue &value : boxArray)
            boxValues << QString::number(value.toDouble(), 'f', 1);

        lines << QString("%1. %2  conf=%3  box=[%4]")
                     .arg(i + 1)
                     .arg(item.value("class_name").toString())
                     .arg(item.value("confidence").toDouble(), 0, 'f', 3)
                     .arg(boxValues.join(", "));
    }

    return lines.join('\n');
}

QString Dialog::resolvedPythonExecutable() const
{
    return "C:/Users/X/.conda/envs/xx/python.exe";
}

QString Dialog::resolvedTrainingScriptPath() const
{
    const QString currentPath = QDir::currentPath();
    const QString appPath = QCoreApplication::applicationDirPath();
    return firstExistingPath({
        QDir(currentPath).absoluteFilePath("train_model_yolo.py"),
        QDir(currentPath).absoluteFilePath("scripts/train_model_yolo.py"),
        QDir(currentPath).absoluteFilePath("train_model.py"),
        QDir(currentPath).absoluteFilePath("scripts/train_model.py"),
        QDir(appPath).absoluteFilePath("train_model_yolo.py"),
        QDir(appPath).absoluteFilePath("../train_model_yolo.py"),
        QDir(appPath).absoluteFilePath("../../train_model_yolo.py"),
        QDir(appPath).absoluteFilePath("../scripts/train_model_yolo.py"),
        QDir(appPath).absoluteFilePath("../../scripts/train_model_yolo.py"),
        QDir(appPath).absoluteFilePath("train_model.py"),
        QDir(appPath).absoluteFilePath("../train_model.py"),
        QDir(appPath).absoluteFilePath("../../train_model.py"),
        QDir(appPath).absoluteFilePath("../scripts/train_model.py"),
        QDir(appPath).absoluteFilePath("../../scripts/train_model.py")
    });
}

QString Dialog::resolvedQuantizationScriptPath() const
{
    if (ui)
    {
        const QString configuredPath = ui->quantScriptPathEdit->text().trimmed();
        if (!configuredPath.isEmpty() && QFileInfo::exists(configuredPath))
            return QFileInfo(configuredPath).absoluteFilePath();
    }

    const QString currentPath = QDir::currentPath();
    const QString appPath = QCoreApplication::applicationDirPath();
    return firstExistingPath({
        QDir(currentPath).absoluteFilePath("quantize_infer_yolo.py"),
        QDir(currentPath).absoluteFilePath("scripts/quantize_infer_yolo.py"),
        QDir(appPath).absoluteFilePath("quantize_infer_yolo.py"),
        QDir(appPath).absoluteFilePath("../quantize_infer_yolo.py"),
        QDir(appPath).absoluteFilePath("../../quantize_infer_yolo.py"),
        QDir(appPath).absoluteFilePath("../scripts/quantize_infer_yolo.py"),
        QDir(appPath).absoluteFilePath("../../scripts/quantize_infer_yolo.py")
    });
}

QString Dialog::resolvedTrainingModelPath() const
{
    if (ui)
    {
        const QString configuredPath = ui->trainedModelPathEdit->text().trimmed();
        if (!configuredPath.isEmpty() && QFileInfo::exists(configuredPath))
            return QFileInfo(configuredPath).absoluteFilePath();
    }

    const QString currentPath = QDir::currentPath();
    const QString appPath = QCoreApplication::applicationDirPath();
    return firstExistingPath({
        QDir(currentPath).absoluteFilePath("training_output/yolo_run/weights/best.pt"),
        QDir(appPath).absoluteFilePath("training_output/yolo_run/weights/best.pt"),
        QDir(appPath).absoluteFilePath("../training_output/yolo_run/weights/best.pt"),
        QDir(appPath).absoluteFilePath("../../training_output/yolo_run/weights/best.pt"),
        QDir(currentPath).absoluteFilePath("yolo11n.pt"),
        QDir(currentPath).absoluteFilePath("yolov8n.pt"),
        QDir(appPath).absoluteFilePath("yolo11n.pt"),
        QDir(appPath).absoluteFilePath("yolov8n.pt")
    });
}

QString Dialog::resolvedQuantizedModelPath() const
{
    if (ui)
    {
        const QString configuredPath = ui->quantizedModelPathEdit->text().trimmed();
        if (!configuredPath.isEmpty() && QFileInfo::exists(configuredPath))
            return QFileInfo(configuredPath).absoluteFilePath();
    }

    const QString currentPath = QDir::currentPath();
    const QString appPath = QCoreApplication::applicationDirPath();
    return firstExistingPath({
        QDir(currentPath).absoluteFilePath("quantization_output/best_fp16.onnx"),
        QDir(currentPath).absoluteFilePath("quantization_output/best_static_int8.onnx"),
        QDir(currentPath).absoluteFilePath("quantization_output/best_dynamic_int8.onnx"),
        QDir(appPath).absoluteFilePath("quantization_output/best_fp16.onnx"),
        QDir(appPath).absoluteFilePath("../quantization_output/best_fp16.onnx"),
        QDir(appPath).absoluteFilePath("../../quantization_output/best_fp16.onnx"),
        QDir(appPath).absoluteFilePath("quantization_output/best_static_int8.onnx"),
        QDir(appPath).absoluteFilePath("../quantization_output/best_static_int8.onnx"),
        QDir(appPath).absoluteFilePath("../../quantization_output/best_static_int8.onnx"),
        QDir(appPath).absoluteFilePath("quantization_output/best_dynamic_int8.onnx"),
        QDir(appPath).absoluteFilePath("../quantization_output/best_dynamic_int8.onnx"),
        QDir(appPath).absoluteFilePath("../../quantization_output/best_dynamic_int8.onnx")
    });
}

QString Dialog::resolvedCalibrationDir() const
{
    if (ui)
    {
        const QString configuredDir = ui->calibrationDirEdit->text().trimmed();
        if (!configuredDir.isEmpty() && QFileInfo(configuredDir).isDir())
            return QFileInfo(configuredDir).absoluteFilePath();
    }

    return "E:/learning/gcjsjc/4.4/VOC2028/JPEGImages";
}

void Dialog::initializeTrainingDefaults()
{
    ui->stopTrainingBtn->setEnabled(false);
    ui->pythonPathTitle->hide();
    ui->pythonPathEdit->hide();
    ui->browsePythonBtn->hide();
    ui->scriptPathTitle->hide();
    ui->scriptPathEdit->hide();
    ui->browseScriptBtn->hide();
    ui->deviceLabel->hide();
    ui->deviceComboBox->hide();

    ui->pythonPathEdit->setText(resolvedPythonExecutable());
    ui->deviceComboBox->setCurrentText("cuda");
    ui->outputDirEdit->setText(QDir(QDir::currentPath()).absoluteFilePath("training_output"));
    updateTrainingStatus("Training status: idle");

    const QString scriptPath = resolvedTrainingScriptPath();
    if (!scriptPath.isEmpty())
        ui->scriptPathEdit->setText(QDir::toNativeSeparators(scriptPath));
}

void Dialog::setupTrainingSplitControls()
{
    m_trainSplitEdit = ui->trainSplitEdit;
    m_valSplitEdit = ui->valSplitEdit;
    m_valRatioEdit = ui->valRatioEdit;
}

void Dialog::initializeQuantizationDefaults()
{
    ui->stopQuantizationBtn->setEnabled(false);
    ui->quantProgressBar->setRange(0, 100);
    ui->quantProgressBar->setValue(0);
    ui->quantMethodComboBox->setCurrentText("fp16");
    ui->quantImageSizeSpinBox->setValue(640);
    ui->quantCalibCountSpinBox->setValue(128);
    ui->quantCalibMethodComboBox->setCurrentText("percentile");
    ui->quantPerChannelCheckBox->setChecked(true);
    ui->quantOutputDirEdit->setText(QDir(QDir::currentPath()).absoluteFilePath("quantization_output"));
    updateQuantizationStatus("Quantization status: idle");

    ui->quantScriptLabel->hide();
    ui->quantScriptPathEdit->hide();
    ui->browseQuantScriptBtn->hide();
    ui->trainedModelLabel->hide();
    ui->trainedModelPathEdit->hide();
    ui->browseModelBtn->hide();
    ui->calibrationDirLabel->hide();
    ui->calibrationDirEdit->hide();
    ui->browseCalibrationBtn->hide();
    ui->quantizedModelLabel->hide();
    ui->quantizedModelPathEdit->hide();
    ui->browseQuantizedModelBtn->hide();
    ui->inferScriptLabel->hide();
    ui->inferScriptPathEdit->hide();
    ui->browseInferScriptBtn->hide();

    const QString scriptPath = resolvedQuantizationScriptPath();
    if (!scriptPath.isEmpty())
    {
        const QString nativePath = QDir::toNativeSeparators(scriptPath);
        ui->quantScriptPathEdit->setText(nativePath);
        ui->inferScriptPathEdit->setText(nativePath);
    }

    const QString defaultModel = resolvedTrainingModelPath();
    if (!defaultModel.isEmpty())
        ui->trainedModelPathEdit->setText(QDir::toNativeSeparators(defaultModel));

    const QString quantizedModel = resolvedQuantizedModelPath();
    if (!quantizedModel.isEmpty())
        ui->quantizedModelPathEdit->setText(QDir::toNativeSeparators(quantizedModel));

    ui->calibrationDirEdit->setText(QDir::toNativeSeparators(resolvedCalibrationDir()));
}

void Dialog::initializeInferenceDefaults()
{
    ui->stopInferenceBtn->setEnabled(false);
    ui->inferOutputDirEdit->setText(QDir(QDir::currentPath()).absoluteFilePath("inference_output"));
    ui->inferImageSizeSpinBox->setValue(640);
    ui->inferConfSpinBox->setValue(0.25);
    ui->inferIouSpinBox->setValue(0.45);
    ui->inferDeviceComboBox->setCurrentText("cpu");
    updateInferenceStatus("Inference status: idle");
    ui->inferenceResultEdit->setPlainText("Inference result summary will be shown here.");
}

void Dialog::on_openFolderBtn_clicked()
{
    const QString folder = QFileDialog::getExistingDirectory(this, "Select Image Folder");
    if (folder.isEmpty())
        return;

    loadImagesFromFolder(folder);
}

void Dialog::loadImagesFromFolder(const QString &folderPath)
{
    QDir dir(folderPath);
    const QStringList filters = imageNameFilters();

    const QFileInfoList fileInfos = dir.entryInfoList(filters, QDir::Files, QDir::Name);

    m_imageFiles.clear();
    for (const QFileInfo &info : fileInfos)
        m_imageFiles << info.absoluteFilePath();

    if (m_imageFiles.isEmpty())
    {
        QMessageBox::warning(this, "Warning", "No image files found in this folder.");
        m_currentFolder.clear();
        m_currentIndex = -1;
        m_canvas->clearImage();
        ui->annotationListWidget->clear();
        ui->folderLabel->setText("Folder: (none)");
        updateImageInfo();
        updateStatusText("No images found.");
        return;
    }

    m_currentFolder = folderPath;
    ui->folderLabel->setText("Folder: " + folderPath);
    ui->datasetPathEdit->setText(folderPath);

    ui->prevBtn->setEnabled(true);
    ui->nextBtn->setEnabled(true);
    ui->saveBtn->setEnabled(true);
    ui->deleteBtn->setEnabled(true);

    loadImageAt(0);
    updateStatusText("Loaded image folder successfully.");
    refreshDatasetManagerView();
}

void Dialog::loadImageAt(int index)
{
    if (index < 0 || index >= m_imageFiles.size())
        return;

    if (m_currentIndex >= 0 && m_currentIndex < m_imageFiles.size())
        on_saveBtn_clicked();

    m_currentIndex = index;

    QImage image(m_imageFiles[m_currentIndex]);
    if (image.isNull())
    {
        QMessageBox::warning(this, "Warning", "Failed to load image.");
        return;
    }

    m_canvas->setImage(image);
    m_canvas->setCurrentLabel(ui->labelEdit->text());

    const QVector<Annotation> anns = loadAnnotationsForImage(m_imageFiles[m_currentIndex]);
    m_canvas->setAnnotations(anns);

    updateImageInfo();
    refreshAnnotationList();
    updateDatasetPreview();
}

void Dialog::updateImageInfo()
{
    if (m_currentIndex < 0 || m_currentIndex >= m_imageFiles.size())
    {
        ui->imageInfoLabel->setText("Image: 0 / 0");
        return;
    }

    const QFileInfo info(m_imageFiles[m_currentIndex]);
    const QString text = QString("Image: %1 / %2\nFile: %3")
                             .arg(m_currentIndex + 1)
                             .arg(m_imageFiles.size())
                             .arg(info.fileName());

    ui->imageInfoLabel->setText(text);
}

void Dialog::on_prevBtn_clicked()
{
    if (m_imageFiles.isEmpty())
        return;

    int newIndex = m_currentIndex - 1;
    if (newIndex < 0)
        newIndex = 0;

    loadImageAt(newIndex);
}

void Dialog::on_nextBtn_clicked()
{
    if (m_imageFiles.isEmpty())
        return;

    int newIndex = m_currentIndex + 1;
    if (newIndex >= m_imageFiles.size())
        newIndex = m_imageFiles.size() - 1;

    loadImageAt(newIndex);
}

void Dialog::on_saveBtn_clicked()
{
    if (m_currentIndex < 0 || m_currentIndex >= m_imageFiles.size())
        return;

    const bool ok = saveAnnotationsForImage(
        m_imageFiles[m_currentIndex],
        m_canvas->annotations()
    );

    if (ok)
    {
        updateStatusText("Current annotations saved.");
        refreshDatasetManagerView();
        updateDatasetPreview();
    }
    else
        updateStatusText("Failed to save annotations.");
}

void Dialog::on_deleteBtn_clicked()
{
    m_canvas->deleteSelectedAnnotation();
    refreshDatasetManagerView();
    updateDatasetPreview();
}

void Dialog::refreshAnnotationList()
{
    ui->annotationListWidget->clear();

    const QVector<Annotation> anns = m_canvas->annotations();
    for (int i = 0; i < anns.size(); ++i)
    {
        const Annotation &ann = anns[i];
        const QString text = QString("[%1] %2  (x=%3, y=%4, w=%5, h=%6)")
                                 .arg(i)
                                 .arg(ann.label)
                                 .arg(ann.rect.x())
                                 .arg(ann.rect.y())
                                 .arg(ann.rect.width())
                                 .arg(ann.rect.height());

        ui->annotationListWidget->addItem(text);
    }

    const int selected = m_canvas->selectedIndex();
    if (selected >= 0 && selected < ui->annotationListWidget->count())
        ui->annotationListWidget->setCurrentRow(selected);
}

void Dialog::onCanvasSelectionChanged(int index)
{
    if (index >= 0 && index < ui->annotationListWidget->count())
    {
        ui->annotationListWidget->setCurrentRow(index);
        const QVector<Annotation> anns = m_canvas->annotations();
        if (index < anns.size())
        {
            ui->labelEdit->blockSignals(true);
            ui->labelEdit->setText(anns[index].label);
            ui->labelEdit->blockSignals(false);
            m_canvas->setCurrentLabel(anns[index].label);
        }
    }
    else
    {
        ui->annotationListWidget->clearSelection();
    }
}

void Dialog::on_labelEdit_textChanged(const QString &text)
{
    m_canvas->setCurrentLabel(text);
    m_canvas->updateSelectedAnnotationLabel(text);
}

void Dialog::on_annotationListWidget_itemClicked(QListWidgetItem *item)
{
    if (!item)
        return;

    const int row = ui->annotationListWidget->row(item);
    m_canvas->setSelectedIndex(row);
}

void Dialog::updateMousePosition(const QPoint &pos, bool valid)
{
    if (valid)
        ui->mousePosLabel->setText(QString("Mouse: (%1, %2)").arg(pos.x()).arg(pos.y()));
    else
        ui->mousePosLabel->setText("Mouse: (-, -)");
}

void Dialog::updateStatusText(const QString &text)
{
    ui->statusLabel->setText("Status: " + text);
    updateStatusLabelAppearance(ui->statusLabel, ui->statusLabel->text());
}

void Dialog::on_browsePythonBtn_clicked()
{
    const QString filePath = QFileDialog::getOpenFileName(this, "Select Python Executable");
    if (!filePath.isEmpty())
        ui->pythonPathEdit->setText(QDir::toNativeSeparators(filePath));
}

void Dialog::on_browseScriptBtn_clicked()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Training Script",
        QString(),
        "Python Files (*.py);;All Files (*.*)"
    );

    if (!filePath.isEmpty())
        ui->scriptPathEdit->setText(QDir::toNativeSeparators(filePath));
}

void Dialog::on_browseDatasetBtn_clicked()
{
    const QString folder = QFileDialog::getExistingDirectory(this, "Select Dataset Folder");
    if (!folder.isEmpty())
        ui->datasetPathEdit->setText(QDir::toNativeSeparators(folder));
}

void Dialog::on_startTrainingBtn_clicked()
{
    if (m_trainingProcess->state() != QProcess::NotRunning)
    {
        QMessageBox::information(this, "Info", "Training is already running.");
        return;
    }

    const QString pythonProgram = resolvedPythonExecutable();
    const QString scriptPath = resolvedTrainingScriptPath();
    const QString datasetPath = ui->datasetPathEdit->text().trimmed();

    if (pythonProgram.isEmpty())
    {
        QMessageBox::warning(this, "Warning", "Please specify the Python executable.");
        return;
    }

    if (scriptPath.isEmpty())
    {
        QMessageBox::warning(this, "Warning", "Please select a training script.");
        return;
    }

    if (!QFileInfo::exists(scriptPath))
    {
        QMessageBox::warning(this, "Warning", "The training script does not exist.");
        return;
    }

    if (datasetPath.isEmpty())
    {
        QMessageBox::warning(this, "Warning", "Please select a dataset folder.");
        return;
    }

    if (!QFileInfo(datasetPath).isDir())
    {
        QMessageBox::warning(this, "Warning", "The dataset path is not a valid folder.");
        return;
    }

    m_trainingStdoutBuffer.clear();
    m_trainingStderrBuffer.clear();
    ui->trainingLogEdit->clear();

    appendTrainingLog(QString("[%1] Preparing training...").arg(timestampNow()));
    appendTrainingLog("Program: " + pythonProgram);
    appendTrainingLog("Script: " + scriptPath);
    appendTrainingLog("Dataset: " + datasetPath);

    const QStringList arguments = buildTrainingArguments();
    appendTrainingLog("Arguments: " + arguments.join(' '));

    configurePythonProcess(m_trainingProcess, QFileInfo(scriptPath).absolutePath());
    m_stopRequested = false;
    m_trainingProcess->start(pythonProgram, arguments);

    updateTrainingStatus("Training status: starting");
    updateTrainingButtonState();
}

void Dialog::on_stopTrainingBtn_clicked()
{
    if (m_trainingProcess->state() == QProcess::NotRunning || m_stopRequested)
        return;

    m_stopRequested = true;
    updateTrainingStatus("Training status: stopping immediately");
    updateTrainingButtonState();
    forceStopProcess(m_trainingProcess);
}

void Dialog::readTrainingStdout()
{
    m_trainingStdoutBuffer += QString::fromUtf8(m_trainingProcess->readAllStandardOutput());
    flushProcessBuffer(m_trainingStdoutBuffer, [this](const QString &line) {
        appendTrainingLog(line);
    });
}

void Dialog::readTrainingStderr()
{
    m_trainingStderrBuffer += QString::fromUtf8(m_trainingProcess->readAllStandardError());
    flushProcessBuffer(m_trainingStderrBuffer, [this](const QString &line) {
        appendTrainingLog(line);
    }, "[stderr] ");
}

void Dialog::handleTrainingStarted()
{
    appendTrainingLog(QString("[%1] Training started.").arg(timestampNow()));
    updateTrainingStatus("Training status: running");
    updateTrainingButtonState();
}

void Dialog::handleTrainingFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    if (!m_trainingStdoutBuffer.trimmed().isEmpty())
        appendTrainingLog(m_trainingStdoutBuffer.trimmed());
    if (!m_trainingStderrBuffer.trimmed().isEmpty())
        appendTrainingLog("[stderr] " + m_trainingStderrBuffer.trimmed());

    m_trainingStdoutBuffer.clear();
    m_trainingStderrBuffer.clear();

    QString resultText;
    if (m_stopRequested)
    {
        appendTrainingLog(QString("[%1] Stop requested by user.").arg(timestampNow()));
        resultText = "Training status: stopped by user";
    }
    else if (exitStatus == QProcess::NormalExit && exitCode == 0)
        resultText = QString("Training status: finished successfully (exit code %1)").arg(exitCode);
    else if (exitStatus == QProcess::NormalExit)
        resultText = QString("Training status: finished with exit code %1").arg(exitCode);
    else
        resultText = "Training status: terminated unexpectedly";

    appendTrainingLog(QString("[%1] %2").arg(timestampNow()).arg(resultText));
    if (!m_stopRequested && exitStatus == QProcess::NormalExit && exitCode == 0)
    {
        saveTrainingResultToDatabase(resultText, exitCode);
        refreshTrainingMetricsView();
    }
    updateTrainingStatus(resultText);
    m_stopRequested = false;
    updateTrainingButtonState();
}

void Dialog::handleTrainingError(QProcess::ProcessError error)
{
    QString errorText;
    switch (error)
    {
    case QProcess::FailedToStart:
        errorText = "Failed to start process. Please check the Python path.";
        break;
    case QProcess::Crashed:
        errorText = "Training process crashed.";
        break;
    case QProcess::Timedout:
        errorText = "Training process timed out.";
        break;
    case QProcess::WriteError:
        errorText = "Failed to write to training process.";
        break;
    case QProcess::ReadError:
        errorText = "Failed to read from training process.";
        break;
    case QProcess::UnknownError:
    default:
        errorText = "Unknown process error.";
        break;
    }

    appendTrainingLog("[process-error] " + errorText);
    updateTrainingStatus("Training status: error");
    m_stopRequested = false;
    updateTrainingButtonState();
}

void Dialog::on_browseQuantScriptBtn_clicked()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Quantization Script",
        QString(),
        "Python Files (*.py);;All Files (*.*)"
    );

    if (!filePath.isEmpty())
        ui->quantScriptPathEdit->setText(QDir::toNativeSeparators(filePath));
}

void Dialog::on_browseModelBtn_clicked()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Trained Model",
        QString(),
        "Model Files (*.pt *.onnx);;All Files (*.*)"
    );

    if (!filePath.isEmpty())
        ui->trainedModelPathEdit->setText(QDir::toNativeSeparators(filePath));
}

void Dialog::on_browseCalibrationBtn_clicked()
{
    const QString folder = QFileDialog::getExistingDirectory(this, "Select Calibration Image Folder");
    if (!folder.isEmpty())
        ui->calibrationDirEdit->setText(QDir::toNativeSeparators(folder));
}

void Dialog::on_browseQuantOutputDirBtn_clicked()
{
    const QString folder = QFileDialog::getExistingDirectory(this, "Select Quantization Output Folder");
    if (!folder.isEmpty())
        ui->quantOutputDirEdit->setText(QDir::toNativeSeparators(folder));
}

void Dialog::on_startQuantizationBtn_clicked()
{
    if (m_quantizationProcess->state() != QProcess::NotRunning)
    {
        QMessageBox::information(this, "Info", "Quantization is already running.");
        return;
    }

    const QString pythonProgram = resolvedPythonExecutable();
    const QString scriptPath = resolvedQuantizationScriptPath();
    const QString modelPath = resolvedTrainingModelPath();
    const QString outputDir = ui->quantOutputDirEdit->text().trimmed();

    if (pythonProgram.isEmpty())
    {
        QMessageBox::warning(this, "Warning", "Please specify the Python executable.");
        return;
    }

    if (scriptPath.isEmpty() || !QFileInfo::exists(scriptPath))
    {
        QMessageBox::warning(this, "Warning", "Please select a valid quantization script.");
        return;
    }

    if (modelPath.isEmpty() || !QFileInfo::exists(modelPath))
    {
        QMessageBox::warning(this, "Warning", "Please select a valid trained model.");
        return;
    }

    if (outputDir.isEmpty())
    {
        QMessageBox::warning(this, "Warning", "Please specify a quantization output folder.");
        return;
    }

    if (ui->quantMethodComboBox->currentText() == "static_int8")
    {
        const QString calibDir = resolvedCalibrationDir();
        if (calibDir.isEmpty() || !QFileInfo(calibDir).isDir())
        {
            QMessageBox::warning(this, "Warning", "Static INT8 quantization requires a valid calibration folder.");
            return;
        }
    }

    m_quantizationStdoutBuffer.clear();
    m_quantizationStderrBuffer.clear();
    ui->quantLogEdit->clear();
    ui->quantProgressBar->setValue(0);

    appendQuantizationLog(QString("[%1] Preparing quantization...").arg(timestampNow()));
    appendQuantizationLog("Program: " + pythonProgram);
    appendQuantizationLog("Script: " + scriptPath);
    appendQuantizationLog("Model: " + modelPath);

    const QStringList arguments = buildQuantizationArguments();
    appendQuantizationLog("Arguments: " + arguments.join(' '));
    if (ui->quantMethodComboBox->currentText() == "static_int8")
    {
        appendQuantizationLog(
            QString("Calibration dir: %1").arg(resolvedCalibrationDir())
        );
        appendQuantizationLog(
            QString("Calibration image count: %1").arg(ui->quantCalibCountSpinBox->value())
        );
        appendQuantizationLog(
            QString("Calibration method: %1").arg(ui->quantCalibMethodComboBox->currentText())
        );
    }

    configurePythonProcess(m_quantizationProcess, QFileInfo(scriptPath).absolutePath());
    m_quantizationStopRequested = false;
    m_quantizationProcess->start(pythonProgram, arguments);

    updateQuantizationStatus("Quantization status: starting");
    updateQuantizationButtonState();
}

void Dialog::on_stopQuantizationBtn_clicked()
{
    if (m_quantizationProcess->state() == QProcess::NotRunning || m_quantizationStopRequested)
        return;

    m_quantizationStopRequested = true;
    updateQuantizationStatus("Quantization status: stopping immediately");
    updateQuantizationButtonState();
    forceStopProcess(m_quantizationProcess);
}

void Dialog::readQuantizationStdout()
{
    m_quantizationStdoutBuffer += QString::fromUtf8(m_quantizationProcess->readAllStandardOutput());
    flushProcessBuffer(m_quantizationStdoutBuffer, [this](const QString &line) {
        handleQuantizationOutputLine(line);
    });
}

void Dialog::readQuantizationStderr()
{
    m_quantizationStderrBuffer += QString::fromUtf8(m_quantizationProcess->readAllStandardError());
    flushProcessBuffer(m_quantizationStderrBuffer, [this](const QString &line) {
        appendQuantizationLog(line);
    }, "[stderr] ");
}

void Dialog::handleQuantizationStarted()
{
    appendQuantizationLog(QString("[%1] Quantization started.").arg(timestampNow()));
    updateQuantizationStatus("Quantization status: running");
    updateQuantizationButtonState();
}

void Dialog::handleQuantizationFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    if (!m_quantizationStdoutBuffer.trimmed().isEmpty())
        handleQuantizationOutputLine(m_quantizationStdoutBuffer.trimmed());
    if (!m_quantizationStderrBuffer.trimmed().isEmpty())
        appendQuantizationLog("[stderr] " + m_quantizationStderrBuffer.trimmed());

    m_quantizationStdoutBuffer.clear();
    m_quantizationStderrBuffer.clear();

    QString resultText;
    if (m_quantizationStopRequested)
    {
        appendQuantizationLog(QString("[%1] Stop requested by user.").arg(timestampNow()));
        resultText = "Quantization status: stopped by user";
    }
    else if (exitStatus == QProcess::NormalExit && exitCode == 0)
    {
        ui->quantProgressBar->setValue(100);
        resultText = QString("Quantization status: finished successfully (exit code %1)").arg(exitCode);
    }
    else if (exitStatus == QProcess::NormalExit)
        resultText = QString("Quantization status: finished with exit code %1").arg(exitCode);
    else
        resultText = "Quantization status: terminated unexpectedly";

    appendQuantizationLog(QString("[%1] %2").arg(timestampNow()).arg(resultText));
    updateQuantizationStatus(resultText);
    m_quantizationStopRequested = false;
    updateQuantizationButtonState();
}

void Dialog::handleQuantizationError(QProcess::ProcessError error)
{
    QString errorText;
    switch (error)
    {
    case QProcess::FailedToStart:
        errorText = "Failed to start quantization process. Please check the Python path.";
        break;
    case QProcess::Crashed:
        errorText = "Quantization process crashed.";
        break;
    case QProcess::Timedout:
        errorText = "Quantization process timed out.";
        break;
    case QProcess::WriteError:
        errorText = "Failed to write to quantization process.";
        break;
    case QProcess::ReadError:
        errorText = "Failed to read from quantization process.";
        break;
    case QProcess::UnknownError:
    default:
        errorText = "Unknown process error.";
        break;
    }

    appendQuantizationLog("[process-error] " + errorText);
    updateQuantizationStatus("Quantization status: error");
    m_quantizationStopRequested = false;
    updateQuantizationButtonState();
}

void Dialog::on_browseQuantizedModelBtn_clicked()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Quantized Model",
        QString(),
        "ONNX Models (*.onnx);;Model Files (*.pt *.onnx);;All Files (*.*)"
    );

    if (!filePath.isEmpty())
        ui->quantizedModelPathEdit->setText(QDir::toNativeSeparators(filePath));
}

void Dialog::on_browseInferScriptBtn_clicked()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Inference Script",
        QString(),
        "Python Files (*.py);;All Files (*.*)"
    );

    if (!filePath.isEmpty())
        ui->inferScriptPathEdit->setText(QDir::toNativeSeparators(filePath));
}

void Dialog::on_browseInferImageBtn_clicked()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Inference Image",
        QString(),
        imageFileFilter()
    );

    if (!filePath.isEmpty())
        ui->inferImagePathEdit->setText(QDir::toNativeSeparators(filePath));
}

void Dialog::on_browseInferOutputDirBtn_clicked()
{
    const QString folder = QFileDialog::getExistingDirectory(this, "Select Inference Output Folder");
    if (!folder.isEmpty())
        ui->inferOutputDirEdit->setText(QDir::toNativeSeparators(folder));
}

void Dialog::on_startInferenceBtn_clicked()
{
    if (m_inferenceProcess->state() != QProcess::NotRunning)
    {
        QMessageBox::information(this, "Info", "Inference is already running.");
        return;
    }

    const QString pythonProgram = resolvedPythonExecutable();
    const QString scriptPath = resolvedQuantizationScriptPath();
    const QString modelPath = resolvedQuantizedModelPath();
    const QString imagePath = ui->inferImagePathEdit->text().trimmed();
    const QString outputDir = ui->inferOutputDirEdit->text().trimmed();

    if (pythonProgram.isEmpty())
    {
        QMessageBox::warning(this, "Warning", "Please specify the Python executable.");
        return;
    }

    if (scriptPath.isEmpty() || !QFileInfo::exists(scriptPath))
    {
        QMessageBox::warning(this, "Warning", "Please select a valid inference script.");
        return;
    }

    if (modelPath.isEmpty() || !QFileInfo::exists(modelPath))
    {
        QMessageBox::warning(this, "Warning", "Please select a valid quantized ONNX model.");
        return;
    }

    if (modelPath.contains("dynamic_int8", Qt::CaseInsensitive))
    {
        QMessageBox::warning(
            this,
            "Warning",
            "The selected model is a dynamic INT8 ONNX model. For YOLO on the current ONNX Runtime CPU path, "
            "please use a static INT8 model instead. Re-run quantization with method static_int8, then select "
            "the generated *_static_int8.onnx file for inference."
        );
        return;
    }

    if (imagePath.isEmpty() || !QFileInfo::exists(imagePath))
    {
        QMessageBox::warning(this, "Warning", "Please select a valid image for inference.");
        return;
    }

    if (outputDir.isEmpty())
    {
        QMessageBox::warning(this, "Warning", "Please specify an inference output folder.");
        return;
    }

    m_inferenceStdoutBuffer.clear();
    m_inferenceStderrBuffer.clear();
    m_lastInferenceResultImagePath.clear();
    m_lastInferenceSummary = QJsonObject();
    ui->inferenceLogEdit->clear();
    ui->inferenceResultEdit->clear();
    ui->inferenceImageLabel->setText("Running inference...");
    ui->inferenceImageLabel->setPixmap(QPixmap());

    appendInferenceLog(QString("[%1] Preparing inference...").arg(timestampNow()));
    appendInferenceLog("Program: " + pythonProgram);
    appendInferenceLog("Script: " + scriptPath);
    appendInferenceLog("Model: " + modelPath);
    appendInferenceLog("Image: " + imagePath);

    const QStringList arguments = buildInferenceArguments();
    appendInferenceLog("Arguments: " + arguments.join(' '));

    configurePythonProcess(m_inferenceProcess, QFileInfo(scriptPath).absolutePath());
    m_inferenceStopRequested = false;
    m_inferenceProcess->start(pythonProgram, arguments);

    updateInferenceStatus("Inference status: starting");
    updateInferenceButtonState();
}

void Dialog::on_cppInferenceBtn_clicked()
{
    runCppInference();
}

void Dialog::runCppInference()
{
    const QString modelPath = resolvedQuantizedModelPath();
    const QString imagePath = ui->inferImagePathEdit->text().trimmed();
    const QString outputDir = ui->inferOutputDirEdit->text().trimmed();

    if (modelPath.isEmpty() || !QFileInfo::exists(modelPath))
    {
        QMessageBox::warning(this, "Warning", "Please select a valid ONNX model first.");
        return;
    }

    if (imagePath.isEmpty() || !QFileInfo::exists(imagePath) || !QFileInfo(imagePath).isFile())
    {
        QMessageBox::warning(this, "Warning", "C++ inference currently expects a single valid image file.");
        return;
    }

    if (outputDir.isEmpty())
    {
        QMessageBox::warning(this, "Warning", "Please specify an inference output folder.");
        return;
    }

    try
    {
        appendInferenceLog(QString("[%1] Preparing C++ ONNX Runtime inference...").arg(timestampNow()));
        appendInferenceLog("Backend: C++ ONNX Runtime");
        appendInferenceLog("Model: " + modelPath);
        appendInferenceLog("Image: " + imagePath);

        QStringList classNames;
        const QString classesPath = QDir(ui->outputDirEdit->text().trimmed().isEmpty()
                                             ? QDir(QDir::currentPath()).absoluteFilePath("training_output")
                                             : ui->outputDirEdit->text().trimmed()).absoluteFilePath("classes.json");
        QFile classesFile(classesPath);
        if (classesFile.open(QIODevice::ReadOnly))
        {
            const QJsonDocument doc = QJsonDocument::fromJson(classesFile.readAll());
            const QJsonObject idxToClass = doc.object().value("idx_to_class").toObject();
            for (int i = 0; idxToClass.contains(QString::number(i)); ++i)
                classNames << idxToClass.value(QString::number(i)).toString(QString("class_%1").arg(i));
        }
        if (classNames.isEmpty())
            classNames << "hat";

        OnnxDetector detector(modelPath);
        const QJsonObject summary = detector.run(
            imagePath,
            outputDir,
            ui->inferImageSizeSpinBox->value(),
            static_cast<float>(ui->inferConfSpinBox->value()),
            static_cast<float>(ui->inferIouSpinBox->value()),
            classNames
        );

        const QString resultImagePath = summary.value("result_image").toString();
        m_lastInferenceSummary = summary;
        updateInferenceResultImage(resultImagePath);
        ui->inferenceResultEdit->setPlainText(formatInferenceSummary(summary));
        saveInferenceResultToDatabase(summary, resultImagePath);
        updateInferenceStatus("Inference status: C++ ONNX Runtime finished successfully");
        appendInferenceLog(QString("[%1] C++ inference completed. Detection count: %2")
                               .arg(timestampNow())
                               .arg(summary.value("count").toInt()));
    }
    catch (const std::exception &ex)
    {
        appendInferenceLog("[cpp-inference-error] " + QString::fromLocal8Bit(ex.what()));
        updateInferenceStatus("Inference status: C++ ONNX Runtime error");
        QMessageBox::warning(this, "C++ inference failed", QString::fromLocal8Bit(ex.what()));
    }
}

void Dialog::on_stopInferenceBtn_clicked()
{
    if (m_inferenceProcess->state() == QProcess::NotRunning || m_inferenceStopRequested)
        return;

    m_inferenceStopRequested = true;
    updateInferenceStatus("Inference status: stopping immediately");
    updateInferenceButtonState();
    forceStopProcess(m_inferenceProcess);
}

void Dialog::on_refreshDatasetBtn_clicked()
{
    refreshDatasetManagerView();
}

void Dialog::on_openLabelsFolderBtn_clicked()
{
    openLabelsFolder();
}

void Dialog::on_deleteCurrentLabelFileBtn_clicked()
{
    deleteCurrentImageAnnotationFile();
}

void Dialog::on_refreshTrainingMetricsBtn_clicked()
{
    refreshTrainingMetricsView();
}

void Dialog::on_refreshStatisticsBtn_clicked()
{
    refreshStatisticsView();
    updateResultsPreview();
}

void Dialog::on_datasetImageTable_cellClicked(int row, int column)
{
    Q_UNUSED(column);

    if (!m_datasetImageTable)
        return;

    QTableWidgetItem *item = m_datasetImageTable->item(row, 0);
    if (!item)
        return;

    const int imageIndex = item->data(Qt::UserRole).toInt();
    if (imageIndex < 0 || imageIndex >= m_imageFiles.size())
        return;

    loadImageAt(imageIndex);
    refreshDatasetManagerView();
    ui->mainTabWidget->setCurrentWidget(ui->datasetManagerTab);
}

void Dialog::on_resultsTable_cellClicked(int row, int column)
{
    Q_UNUSED(row);
    Q_UNUSED(column);
    updateResultsPreview();
}

void Dialog::readInferenceStdout()
{
    m_inferenceStdoutBuffer += QString::fromUtf8(m_inferenceProcess->readAllStandardOutput());
    flushProcessBuffer(m_inferenceStdoutBuffer, [this](const QString &line) {
        handleInferenceOutputLine(line);
    });
}

void Dialog::readInferenceStderr()
{
    m_inferenceStderrBuffer += QString::fromUtf8(m_inferenceProcess->readAllStandardError());
    flushProcessBuffer(m_inferenceStderrBuffer, [this](const QString &line) {
        appendInferenceLog(line);
    }, "[stderr] ");
}

void Dialog::handleInferenceStarted()
{
    appendInferenceLog(QString("[%1] Inference started.").arg(timestampNow()));
    updateInferenceStatus("Inference status: running");
    updateInferenceButtonState();
}

void Dialog::handleInferenceFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    if (!m_inferenceStdoutBuffer.trimmed().isEmpty())
        handleInferenceOutputLine(m_inferenceStdoutBuffer.trimmed());
    if (!m_inferenceStderrBuffer.trimmed().isEmpty())
        appendInferenceLog("[stderr] " + m_inferenceStderrBuffer.trimmed());

    m_inferenceStdoutBuffer.clear();
    m_inferenceStderrBuffer.clear();

    QString resultText;
    if (m_inferenceStopRequested)
    {
        appendInferenceLog(QString("[%1] Stop requested by user.").arg(timestampNow()));
        resultText = "Inference status: stopped by user";
    }
    else if (exitStatus == QProcess::NormalExit && exitCode == 0)
    {
        resultText = QString("Inference status: finished successfully (exit code %1)").arg(exitCode);
        saveInferenceResultToDatabase(m_lastInferenceSummary, m_lastInferenceResultImagePath);
    }
    else if (exitStatus == QProcess::NormalExit)
        resultText = QString("Inference status: finished with exit code %1").arg(exitCode);
    else
        resultText = "Inference status: terminated unexpectedly";

    appendInferenceLog(QString("[%1] %2").arg(timestampNow()).arg(resultText));
    updateInferenceStatus(resultText);
    m_inferenceStopRequested = false;
    updateInferenceButtonState();
}

void Dialog::handleInferenceError(QProcess::ProcessError error)
{
    QString errorText;
    switch (error)
    {
    case QProcess::FailedToStart:
        errorText = "Failed to start inference process. Please check the Python path.";
        break;
    case QProcess::Crashed:
        errorText = "Inference process crashed.";
        break;
    case QProcess::Timedout:
        errorText = "Inference process timed out.";
        break;
    case QProcess::WriteError:
        errorText = "Failed to write to inference process.";
        break;
    case QProcess::ReadError:
        errorText = "Failed to read from inference process.";
        break;
    case QProcess::UnknownError:
    default:
        errorText = "Unknown process error.";
        break;
    }

    appendInferenceLog("[process-error] " + errorText);
    updateInferenceStatus("Inference status: error");
    m_inferenceStopRequested = false;
    updateInferenceButtonState();
}

void Dialog::appendTrainingLog(const QString &text)
{
    appendPlainText(ui->trainingLogEdit, text);
}

void Dialog::appendQuantizationLog(const QString &text)
{
    appendPlainText(ui->quantLogEdit, text);
}

void Dialog::appendInferenceLog(const QString &text)
{
    appendPlainText(ui->inferenceLogEdit, text);
}

void Dialog::flushProcessBuffer(QString &buffer,
                                const std::function<void (const QString &)> &lineHandler,
                                const QString &prefix)
{
    while (true)
    {
        int newlineIndex = buffer.indexOf('\n');
        int carriageIndex = buffer.indexOf('\r');
        int splitIndex = -1;

        if (newlineIndex >= 0 && carriageIndex >= 0)
            splitIndex = qMin(newlineIndex, carriageIndex);
        else if (newlineIndex >= 0)
            splitIndex = newlineIndex;
        else if (carriageIndex >= 0)
            splitIndex = carriageIndex;
        else
            break;

        const QString line = buffer.left(splitIndex).trimmed();
        if (!line.isEmpty())
            lineHandler(prefix + line);

        int removeLength = 1;
        if (splitIndex + 1 < buffer.size())
        {
            const QChar current = buffer.at(splitIndex);
            const QChar next = buffer.at(splitIndex + 1);
            if ((current == '\r' && next == '\n') || (current == '\n' && next == '\r'))
                removeLength = 2;
        }

        buffer.remove(0, splitIndex + removeLength);
    }
}

void Dialog::updateTrainingStatus(const QString &text)
{
    ui->trainingStatusLabel->setText(text);
    updateStatusLabelAppearance(ui->trainingStatusLabel, text);
}

void Dialog::updateTrainingButtonState()
{
    const bool running = m_trainingProcess->state() != QProcess::NotRunning;
    ui->startTrainingBtn->setEnabled(!running);
    ui->stopTrainingBtn->setEnabled(running && !m_stopRequested);
}

QStringList Dialog::buildTrainingArguments() const
{
    QStringList arguments;
    arguments << resolvedTrainingScriptPath()
              << "--data_dir" << ui->datasetPathEdit->text().trimmed()
              << "--epochs" << QString::number(ui->epochsSpinBox->value())
              << "--batch_size" << QString::number(ui->batchSizeSpinBox->value())
              << "--img_size" << QString::number(ui->imageSizeSpinBox->value())
              << "--learning_rate" << QString::number(ui->learningRateSpinBox->value(), 'f', 6)
              << "--device" << "cuda";

    if (m_trainSplitEdit && !m_trainSplitEdit->text().trimmed().isEmpty())
        arguments << "--train_split" << m_trainSplitEdit->text().trimmed();
    if (m_valSplitEdit && !m_valSplitEdit->text().trimmed().isEmpty())
        arguments << "--val_split" << m_valSplitEdit->text().trimmed();
    if (m_valRatioEdit && !m_valRatioEdit->text().trimmed().isEmpty())
        arguments << "--val_ratio" << m_valRatioEdit->text().trimmed();

    const QString outputDir = ui->outputDirEdit->text().trimmed();
    if (!outputDir.isEmpty())
        arguments << "--output_dir" << outputDir;

    const QString extraArgs = ui->extraArgsEdit->text().trimmed();
    if (!extraArgs.isEmpty())
        arguments << QProcess::splitCommand(extraArgs);

    return arguments;
}

void Dialog::setupStatisticsTab()
{
    setupDatasetManagerTab();

    m_trainingMetricsLabel = ui->trainingMetricsLabel;
    m_trainingMetricsTable = ui->trainingMetricsTable;
    m_trainingMetricsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_trainingMetricsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_trainingMetricsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_trainingMetricsTable->setAlternatingRowColors(true);

    m_trainingResultsImageLabel = ui->trainingResultsImageLabel;
    m_trainingResultsImageLabel->setAlignment(Qt::AlignCenter);
    m_trainingResultsImageLabel->setMinimumHeight(320);
    m_trainingResultsImageLabel->setStyleSheet("background: #f8fafc; border: 1px solid #d8deea; border-radius: 8px; color: #64748b; padding: 10px;");
    m_trainingResultsImageLabel->setScaledContents(false);

    m_trainingMetricsSplitter = ui->trainingMetricsSplitter;
    m_trainingMetricsSplitter->setChildrenCollapsible(false);
    m_trainingMetricsSplitter->setStretchFactor(0, 1);
    m_trainingMetricsSplitter->setStretchFactor(1, 2);
    m_trainingMetricsSplitter->setSizes({260, 420});
    connect(m_trainingMetricsSplitter, &QSplitter::splitterMoved, this, [this]() {
        QTimer::singleShot(0, this, [this]() {
            if (!m_lastTrainingResultsImagePath.isEmpty())
                updateTrainingResultsImage(m_lastTrainingResultsImagePath);
        });
    });

    m_statsOverviewLabel = ui->statsOverviewLabel;
    m_classStatsLabel = ui->classStatsLabel;
    m_resultsTable = ui->resultsTable;
    m_resultsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_resultsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_resultsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_resultsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_resultsTable->setAlternatingRowColors(true);
    connect(m_resultsTable, &QTableWidget::currentCellChanged, this, [this](int currentRow, int, int, int) {
        if (currentRow >= 0)
            updateResultsPreview();
    });

    m_resultsPreviewLabel = ui->resultsPreviewLabel;
    m_resultsPreviewLabel->setAlignment(Qt::AlignCenter);
    m_resultsPreviewLabel->setMinimumHeight(260);
    m_resultsPreviewLabel->setStyleSheet("background: #f8fafc; border: 1px solid #d8deea; border-radius: 8px; color: #64748b; padding: 10px;");
    m_resultsPreviewLabel->setScaledContents(false);

    m_resultsSplitter = ui->resultsSplitter;
    m_resultsSplitter->setChildrenCollapsible(false);
    m_resultsSplitter->setStretchFactor(0, 1);
    m_resultsSplitter->setStretchFactor(1, 2);
    m_resultsSplitter->setSizes({280, 420});
    connect(m_resultsSplitter, &QSplitter::splitterMoved, this, [this]() {
        QTimer::singleShot(0, this, [this]() {
            updateResultsPreview();
        });
    });
}

void Dialog::setupDatasetManagerTab()
{
    if (m_datasetOverviewLabel)
        return;

    m_datasetOverviewLabel = ui->datasetOverviewLabel;
    m_datasetImageTable = ui->datasetImageTable;
    m_datasetImageTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_datasetImageTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_datasetImageTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_datasetImageTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    m_datasetImageTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_datasetImageTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_datasetImageTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_datasetImageTable->setAlternatingRowColors(true);

    m_datasetClassTable = ui->datasetClassTable;
    m_datasetClassTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_datasetClassTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_datasetClassTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_datasetClassTable->setAlternatingRowColors(true);

    m_datasetPreviewLabel = ui->datasetPreviewLabel;
    m_datasetPreviewLabel->setAlignment(Qt::AlignCenter);
    m_datasetPreviewLabel->setMinimumHeight(320);
    m_datasetPreviewLabel->setStyleSheet("background: #f8fafc; border: 1px solid #d8deea; border-radius: 8px; color: #64748b; padding: 10px;");
    m_datasetPreviewLabel->setScaledContents(false);

    m_datasetSplitter = ui->datasetSplitter;
    m_datasetSplitter->setChildrenCollapsible(false);
    m_datasetSplitter->setStretchFactor(0, 1);
    m_datasetSplitter->setStretchFactor(1, 2);
    m_datasetSplitter->setSizes({320, 420});
    connect(m_datasetSplitter, &QSplitter::splitterMoved, this, [this]() {
        QTimer::singleShot(0, this, [this]() {
            updateDatasetPreview();
        });
    });
}

void Dialog::refreshStatisticsView()
{
    if (!m_resultsTable)
        return;

    if (!initializeDatabase())
    {
        m_statsOverviewLabel->setText("Database is not connected.");
        return;
    }

    int runCount = 0;
    int objectCount = 0;
    double avgConfidence = 0.0;

    QSqlQuery overviewQuery(m_database);
    if (overviewQuery.exec("SELECT COUNT(*), COALESCE(SUM(count), 0) FROM inference_runs") &&
        overviewQuery.next())
    {
        runCount = overviewQuery.value(0).toInt();
        objectCount = overviewQuery.value(1).toInt();
    }

    QSqlQuery confidenceQuery(m_database);
    if (confidenceQuery.exec("SELECT COALESCE(AVG(confidence), 0) FROM detections") &&
        confidenceQuery.next())
    {
        avgConfidence = confidenceQuery.value(0).toDouble();
    }

    m_statsOverviewLabel->setText(
        QString("Inference runs: %1    Detected objects: %2    Average confidence: %3")
            .arg(runCount)
            .arg(objectCount)
            .arg(avgConfidence, 0, 'f', 3)
    );

    QStringList classLines;
    QSqlQuery classQuery(m_database);
    if (classQuery.exec("SELECT class_name, COUNT(*), COALESCE(AVG(confidence), 0) "
                        "FROM detections GROUP BY class_name ORDER BY COUNT(*) DESC"))
    {
        while (classQuery.next())
        {
            classLines << QString("%1: %2 objects, avg conf %3")
                              .arg(classQuery.value(0).toString())
                              .arg(classQuery.value(1).toInt())
                              .arg(classQuery.value(2).toDouble(), 0, 'f', 3);
        }
    }
    m_classStatsLabel->setText(classLines.isEmpty()
                                   ? "Class statistics: no detections yet."
                                   : "Class statistics: " + classLines.join("    "));

    const QString previousDetectionId = m_resultsTable->currentItem()
                                            ? m_resultsTable->currentItem()->data(Qt::UserRole + 2).toString()
                                            : QString();
    m_resultsTable->setRowCount(0);
    QSqlQuery tableQuery(m_database);
    tableQuery.prepare(QStringLiteral(R"(
        SELECT r.created_at,
               COALESCE(d.image_path, r.image_path),
               d.class_name,
               d.confidence,
               d.x1,
               d.y1,
               d.x2,
               d.y2,
               COALESCE(d.result_image_path, r.result_image_path),
               d.id
        FROM detections d
        JOIN inference_runs r ON r.id = d.run_id
        ORDER BY d.id DESC
        LIMIT 200
    )"));

    if (!tableQuery.exec())
        return;

    int row = 0;
    int rowToSelect = -1;
    while (tableQuery.next())
    {
        m_resultsTable->insertRow(row);
        const QString imagePath = tableQuery.value(1).toString();
        const QString resultImagePath = tableQuery.value(8).toString();
        const QString detectionId = tableQuery.value(9).toString();
        for (int column = 0; column < 8; ++column)
        {
            auto *item = new QTableWidgetItem(tableQuery.value(column).toString());
            if (column >= 3)
                item->setText(QString::number(tableQuery.value(column).toDouble(), 'f', column == 3 ? 3 : 1));
            item->setData(Qt::UserRole, imagePath);
            item->setData(Qt::UserRole + 1, resultImagePath);
            item->setData(Qt::UserRole + 2, detectionId);
            m_resultsTable->setItem(row, column, item);
        }

        if (!previousDetectionId.isEmpty() && detectionId == previousDetectionId)
            rowToSelect = row;
        ++row;
    }

    if (m_resultsTable->rowCount() > 0)
    {
        const int selectedRow = rowToSelect >= 0 ? rowToSelect : 0;
        m_resultsTable->selectRow(selectedRow);
        m_resultsTable->setCurrentCell(selectedRow, 0);
        updateResultsPreview();
    }
    else if (m_resultsPreviewLabel)
    {
        m_resultsPreviewLabel->setPixmap(QPixmap());
        m_resultsPreviewLabel->setText("No detection records yet.");
    }
}

void Dialog::refreshTrainingMetricsView()
{
    if (!m_trainingMetricsLabel || !m_trainingMetricsTable || !m_trainingResultsImageLabel)
        return;

    const QString outputDir = ui->outputDirEdit->text().trimmed().isEmpty()
                                  ? QDir(QDir::currentPath()).absoluteFilePath("training_output")
                                  : ui->outputDirEdit->text().trimmed();
    const QString runDir = QDir(outputDir).absoluteFilePath("yolo_run");
    const QString csvPath = QDir(runDir).absoluteFilePath("results.csv");
    const QString imagePath = QDir(runDir).absoluteFilePath("results.png");

    m_trainingMetricsTable->setRowCount(0);

    const QHash<QString, QString> metricsByColumn = latestTrainingMetrics();
    if (metricsByColumn.isEmpty())
    {
        m_trainingMetricsLabel->setText("Training metrics file not found: " + csvPath);
    }
    else
    {
        const QVector<QPair<QString, QString>> metrics = {
            {"Best weights", resolvedTrainingModelPath()},
            {"Last weights", QDir(runDir).absoluteFilePath("weights/last.pt")},
            {"Results CSV", csvPath},
            {"Results chart", imagePath},
            {"Epoch", metricsByColumn.value("epoch")},
            {"Train box loss", metricsByColumn.value("train/box_loss")},
            {"Train cls loss", metricsByColumn.value("train/cls_loss")},
            {"Validation box loss", metricsByColumn.value("val/box_loss")},
            {"Precision", metricsByColumn.value("metrics/precision(B)")},
            {"Recall", metricsByColumn.value("metrics/recall(B)")},
            {"mAP50", metricsByColumn.value("metrics/mAP50(B)")},
            {"mAP50-95", metricsByColumn.value("metrics/mAP50-95(B)")},
        };

        for (const auto &metric : metrics)
        {
            if (metric.second.isEmpty())
                continue;
            const int row = m_trainingMetricsTable->rowCount();
            m_trainingMetricsTable->insertRow(row);
            m_trainingMetricsTable->setItem(row, 0, new QTableWidgetItem(metric.first));
            m_trainingMetricsTable->setItem(row, 1, new QTableWidgetItem(metric.second));
        }

        m_trainingMetricsLabel->setText(
            QString("Latest training metrics loaded from: %1").arg(csvPath)
        );
    }

    if (QFileInfo::exists(imagePath))
        updateTrainingResultsImage(imagePath);
    else
    {
        m_lastTrainingResultsImagePath.clear();
        m_trainingResultsImageLabel->setPixmap(QPixmap());
        m_trainingResultsImageLabel->setText("Training curve image not found: " + imagePath);
    }

    if (initializeDatabase())
    {
        QSqlQuery query(m_database);
        query.prepare(QStringLiteral(R"(
            SELECT best_weights, last_weights, precision_value, recall_value, map50, map50_95,
                   train_box_loss, train_cls_loss, val_box_loss, results_csv, results_image
            FROM training_runs
            ORDER BY id DESC
            LIMIT 1
        )"));
        if (query.exec() && query.next())
        {
            const QVector<QPair<QString, QString>> dbMetrics = {
                {"DB latest best model", query.value(0).toString()},
                {"DB latest last model", query.value(1).toString()},
                {"DB precision", QString::number(query.value(2).toDouble(), 'f', 4)},
                {"DB recall", QString::number(query.value(3).toDouble(), 'f', 4)},
                {"DB mAP50", QString::number(query.value(4).toDouble(), 'f', 4)},
                {"DB mAP50-95", QString::number(query.value(5).toDouble(), 'f', 4)},
                {"DB train box loss", QString::number(query.value(6).toDouble(), 'f', 4)},
                {"DB train cls loss", QString::number(query.value(7).toDouble(), 'f', 4)},
                {"DB val box loss", QString::number(query.value(8).toDouble(), 'f', 4)},
                {"DB results CSV", query.value(9).toString()},
                {"DB results chart", query.value(10).toString()},
            };
            for (const auto &metric : dbMetrics)
            {
                if (metric.second.isEmpty())
                    continue;
                const int row = m_trainingMetricsTable->rowCount();
                m_trainingMetricsTable->insertRow(row);
                m_trainingMetricsTable->setItem(row, 0, new QTableWidgetItem(metric.first));
                m_trainingMetricsTable->setItem(row, 1, new QTableWidgetItem(metric.second));
            }
        }
    }
}

void Dialog::refreshDatasetManagerView()
{
    if (!m_datasetOverviewLabel || !m_datasetImageTable || !m_datasetClassTable)
        return;

    m_datasetImageTable->setRowCount(0);
    m_datasetClassTable->setRowCount(0);
    if (m_imageFiles.isEmpty())
    {
        m_datasetOverviewLabel->setText("No dataset loaded. Use Open Folder on the Annotate tab first.");
        updateDatasetPreview();
        return;
    }

    const QString labelsDir = annotationDirPath();
    const QStringList classNames = readClassNames(QDir(labelsDir).absoluteFilePath("classes.txt"));
    QHash<QString, int> classCounts;
    int labeledImages = 0;
    int totalBoxes = 0;

    for (int imageIndex = 0; imageIndex < m_imageFiles.size(); ++imageIndex)
    {
        const QString imagePath = m_imageFiles.at(imageIndex);
        QFile labelFile(annotationFilePathForImage(imagePath));
        QStringList imageLabels;
        int imageBoxCount = 0;

        if (!labelFile.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            const int row = m_datasetImageTable->rowCount();
            m_datasetImageTable->insertRow(row);
            auto *imageItem = new QTableWidgetItem(QFileInfo(imagePath).fileName());
            imageItem->setData(Qt::UserRole, imageIndex);
            imageItem->setToolTip(imagePath);
            m_datasetImageTable->setItem(row, 0, imageItem);
            m_datasetImageTable->setItem(row, 1, new QTableWidgetItem("Unlabeled"));
            m_datasetImageTable->setItem(row, 2, new QTableWidgetItem("0"));
            m_datasetImageTable->setItem(row, 3, new QTableWidgetItem("-"));
            continue;
        }

        QTextStream in(&labelFile);
        while (!in.atEnd())
        {
            const QString line = in.readLine().trimmed();
            if (line.isEmpty())
                continue;

            const QStringList parts = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
            if (parts.size() < 5)
                continue;

            bool okClass = false;
            const int classId = parts.at(0).toInt(&okClass);
            if (!okClass)
                continue;

            const QString className = (classId >= 0 && classId < classNames.size())
                                          ? classNames.at(classId)
                                          : QString("class_%1").arg(classId);
            classCounts[className] += 1;
            totalBoxes += 1;
            imageBoxCount += 1;
            if (!imageLabels.contains(className))
                imageLabels << className;
        }

        if (imageBoxCount > 0)
            labeledImages += 1;

        imageLabels.sort(Qt::CaseInsensitive);
        const int row = m_datasetImageTable->rowCount();
        m_datasetImageTable->insertRow(row);
        auto *imageItem = new QTableWidgetItem(QFileInfo(imagePath).fileName());
        imageItem->setData(Qt::UserRole, imageIndex);
        imageItem->setToolTip(imagePath);
        m_datasetImageTable->setItem(row, 0, imageItem);
        m_datasetImageTable->setItem(row, 1, new QTableWidgetItem(imageBoxCount > 0 ? "Labeled" : "Empty label file"));
        m_datasetImageTable->setItem(row, 2, new QTableWidgetItem(QString::number(imageBoxCount)));
        m_datasetImageTable->setItem(row, 3, new QTableWidgetItem(imageLabels.isEmpty() ? "-" : imageLabels.join(", ")));
    }

    QStringList classKeys = classCounts.keys();
    classKeys.sort(Qt::CaseInsensitive);
    for (const QString &className : classKeys)
    {
        const int row = m_datasetClassTable->rowCount();
        m_datasetClassTable->insertRow(row);
        m_datasetClassTable->setItem(row, 0, new QTableWidgetItem(className));
        m_datasetClassTable->setItem(row, 1, new QTableWidgetItem(QString::number(classCounts.value(className))));
    }

    m_datasetOverviewLabel->setText(
        QString("Images: %1    Labeled images: %2    Unlabeled images: %3    Boxes: %4    Classes: %5    Labels folder: %6")
            .arg(m_imageFiles.size())
            .arg(labeledImages)
            .arg(m_imageFiles.size() - labeledImages)
            .arg(totalBoxes)
            .arg(classCounts.size())
            .arg(labelsDir)
    );

    if (m_currentIndex >= 0 && m_currentIndex < m_imageFiles.size())
    {
        for (int row = 0; row < m_datasetImageTable->rowCount(); ++row)
        {
            QTableWidgetItem *item = m_datasetImageTable->item(row, 0);
            if (item && item->data(Qt::UserRole).toInt() == m_currentIndex)
            {
                m_datasetImageTable->selectRow(row);
                break;
            }
        }
    }

    updateDatasetPreview();
}

void Dialog::openLabelsFolder()
{
    const QString labelsDir = annotationDirPath();
    if (labelsDir.isEmpty())
        return;

    QDir().mkpath(labelsDir);
    QDesktopServices::openUrl(QUrl::fromLocalFile(labelsDir));
}

void Dialog::deleteCurrentImageAnnotationFile()
{
    if (m_currentIndex < 0 || m_currentIndex >= m_imageFiles.size())
    {
        QMessageBox::information(this, "Info", "No current image is selected.");
        return;
    }

    const QString labelFilePath = annotationFilePathForImage(m_imageFiles.at(m_currentIndex));
    if (!QFileInfo::exists(labelFilePath))
    {
        QMessageBox::information(this, "Info", "The current image has no label file.");
        return;
    }

    const int choice = QMessageBox::question(
        this,
        "Delete label file",
        "Delete the label file for the current image?\n" + labelFilePath
    );
    if (choice != QMessageBox::Yes)
        return;

    if (!QFile::remove(labelFilePath))
    {
        QMessageBox::warning(this, "Warning", "Failed to delete label file.");
        return;
    }

    m_canvas->clearAnnotations();
    refreshAnnotationList();
    refreshDatasetManagerView();
    updateDatasetPreview();
    updateStatusText("Current image label file deleted.");
}

void Dialog::updateDatasetPreview()
{
    if (!m_datasetPreviewLabel)
        return;

    if (m_currentIndex < 0 || m_currentIndex >= m_imageFiles.size())
    {
        m_datasetPreviewLabel->setPixmap(QPixmap());
        m_datasetPreviewLabel->setText("Open a dataset and select an image to preview labels.");
        return;
    }

    const QString imagePath = m_imageFiles.at(m_currentIndex);
    QImage image(imagePath);
    if (image.isNull())
    {
        m_datasetPreviewLabel->setPixmap(QPixmap());
        m_datasetPreviewLabel->setText("Failed to load current image.");
        return;
    }

    QImage preview = image.convertToFormat(QImage::Format_ARGB32);
    QPainter painter(&preview);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QVector<Annotation> anns = loadAnnotationsForImage(imagePath);
    QFont font = painter.font();
    font.setBold(true);
    font.setPointSize(qMax(10, image.width() / 80));
    painter.setFont(font);

    for (const Annotation &ann : anns)
    {
        const QRect rect = ann.rect.normalized().intersected(QRect(0, 0, image.width(), image.height()));
        if (rect.width() <= 0 || rect.height() <= 0)
            continue;

        QPen pen(QColor(37, 99, 235), qMax(2, image.width() / 320));
        painter.setPen(pen);
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(rect);

        const QString label = ann.label.trimmed().isEmpty() ? "object" : ann.label.trimmed();
        const QFontMetrics fm(painter.font());
        QRect textRect = fm.boundingRect(label).adjusted(-6, -4, 6, 4);
        textRect.moveTopLeft(QPoint(rect.left(), qMax(0, rect.top() - textRect.height())));
        painter.fillRect(textRect, QColor(37, 99, 235, 220));
        painter.setPen(Qt::white);
        painter.drawText(textRect, Qt::AlignCenter, label);
    }

    painter.end();

    const QSize targetSize = m_datasetPreviewLabel->contentsRect().size();
    QPixmap pixmap = QPixmap::fromImage(preview);
    if (targetSize.width() > 0 && targetSize.height() > 0)
        pixmap = pixmap.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    m_datasetPreviewLabel->setText(QString());
    m_datasetPreviewLabel->setPixmap(pixmap);
}

void Dialog::updateResultsPreview()
{
    if (!m_resultsPreviewLabel)
        return;

    if (!m_resultsTable || m_resultsTable->rowCount() == 0)
    {
        m_resultsPreviewLabel->setPixmap(QPixmap());
        m_resultsPreviewLabel->setText("No detection records yet.");
        return;
    }

    int row = m_resultsTable->currentRow();
    if (row < 0 || row >= m_resultsTable->rowCount())
        row = 0;

    QTableWidgetItem *rowItem = m_resultsTable->item(row, 0);
    if (!rowItem)
    {
        m_resultsPreviewLabel->setPixmap(QPixmap());
        m_resultsPreviewLabel->setText("Select a result row to preview image and detections.");
        return;
    }

    const QString imagePath = rowItem->data(Qt::UserRole).toString();
    const QString resultImagePath = rowItem->data(Qt::UserRole + 1).toString();
    const QString previewPath = firstExistingPath({resultImagePath, imagePath});

    if (previewPath.isEmpty())
    {
        m_resultsPreviewLabel->setPixmap(QPixmap());
        m_resultsPreviewLabel->setText("Preview image file was not found.");
        return;
    }

    QImage preview(previewPath);
    if (preview.isNull())
    {
        m_resultsPreviewLabel->setPixmap(QPixmap());
        m_resultsPreviewLabel->setText("Failed to load selected result image.");
        return;
    }

    const bool resultImageExists = QFileInfo(resultImagePath).exists();
    if (!resultImageExists && !imagePath.isEmpty())
    {
        QPainter painter(&preview);
        painter.setRenderHint(QPainter::Antialiasing, true);

        const QString className = m_resultsTable->item(row, 2)
                                      ? m_resultsTable->item(row, 2)->text().trimmed()
                                      : QStringLiteral("object");
        const QString confidence = m_resultsTable->item(row, 3)
                                       ? m_resultsTable->item(row, 3)->text().trimmed()
                                       : QString();
        const double x1 = m_resultsTable->item(row, 4) ? m_resultsTable->item(row, 4)->text().toDouble() : 0.0;
        const double y1 = m_resultsTable->item(row, 5) ? m_resultsTable->item(row, 5)->text().toDouble() : 0.0;
        const double x2 = m_resultsTable->item(row, 6) ? m_resultsTable->item(row, 6)->text().toDouble() : 0.0;
        const double y2 = m_resultsTable->item(row, 7) ? m_resultsTable->item(row, 7)->text().toDouble() : 0.0;
        const QRect rect = QRect(QPoint(qRound(x1), qRound(y1)),
                                 QPoint(qRound(x2), qRound(y2))).normalized()
                              .intersected(QRect(0, 0, preview.width(), preview.height()));

        if (rect.width() > 0 && rect.height() > 0)
        {
            QFont font = painter.font();
            font.setBold(true);
            font.setPointSize(qMax(10, preview.width() / 80));
            painter.setFont(font);

            const int penWidth = qMax(2, preview.width() / 320);
            painter.setPen(QPen(QColor(37, 99, 235), penWidth));
            painter.setBrush(Qt::NoBrush);
            painter.drawRect(rect);

            const QString label = confidence.isEmpty()
                                      ? className
                                      : QString("%1 %2").arg(className, confidence);
            const QFontMetrics fm(painter.font());
            QRect textRect = fm.boundingRect(label).adjusted(-6, -4, 6, 4);
            textRect.moveTopLeft(QPoint(rect.left(), qMax(0, rect.top() - textRect.height())));
            painter.fillRect(textRect, QColor(37, 99, 235, 220));
            painter.setPen(Qt::white);
            painter.drawText(textRect, Qt::AlignCenter, label);
        }
    }

    QPixmap pixmap = QPixmap::fromImage(preview);
    const QSize targetSize = m_resultsPreviewLabel->contentsRect().size();
    if (targetSize.width() > 0 && targetSize.height() > 0)
        pixmap = pixmap.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    m_resultsPreviewLabel->setText(QString());
    m_resultsPreviewLabel->setPixmap(pixmap);
}

QHash<QString, QString> Dialog::latestTrainingMetrics() const
{
    const QString outputDir = ui->outputDirEdit->text().trimmed().isEmpty()
                                  ? QDir(QDir::currentPath()).absoluteFilePath("training_output")
                                  : ui->outputDirEdit->text().trimmed();
    const QString csvPath = QDir(QDir(outputDir).absoluteFilePath("yolo_run")).absoluteFilePath("results.csv");

    QFile csvFile(csvPath);
    if (!csvFile.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};

    QTextStream in(&csvFile);
    const QString headerLine = in.readLine();
    QString lastLine;
    while (!in.atEnd())
    {
        const QString line = in.readLine().trimmed();
        if (!line.isEmpty())
            lastLine = line;
    }

    if (headerLine.trimmed().isEmpty() || lastLine.trimmed().isEmpty())
        return {};

    const QStringList headers = headerLine.split(',', Qt::KeepEmptyParts);
    const QStringList values = lastLine.split(',', Qt::KeepEmptyParts);
    QHash<QString, QString> result;
    for (int i = 0; i < headers.size() && i < values.size(); ++i)
        result.insert(headers.at(i).trimmed(), values.at(i).trimmed());

    return result;
}

QString Dialog::databasePath() const
{
    const QString scriptPath = resolvedTrainingScriptPath();
    if (!scriptPath.isEmpty())
        return QFileInfo(scriptPath).absoluteDir().absoluteFilePath("training_results.db");

    return QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("training_results.db");
}

QString Dialog::trainingSummaryPath() const
{
    const QString outputDir = ui->outputDirEdit->text().trimmed();
    if (!outputDir.isEmpty())
        return QDir(outputDir).absoluteFilePath("training_summary.json");

    return QDir(QDir::currentPath()).absoluteFilePath("training_output/training_summary.json");
}

bool Dialog::initializeDatabase()
{
    if (m_database.isValid() && m_database.isOpen())
        return true;

    const QString connectionName = "training_results_connection";
    if (QSqlDatabase::contains(connectionName))
        m_database = QSqlDatabase::database(connectionName);
    else
        m_database = QSqlDatabase::addDatabase("QSQLITE", connectionName);

    const QString dbPath = databasePath();
    QDir().mkpath(QFileInfo(dbPath).absolutePath());
    m_database.setDatabaseName(dbPath);

    if (!m_database.open())
    {
        appendTrainingLog("Database connection failed: " + m_database.lastError().text());
        return false;
    }

    QSqlQuery query(m_database);
    const QString createRunsSql = QStringLiteral(R"(
        CREATE TABLE IF NOT EXISTS training_runs (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            created_at TEXT NOT NULL,
            status TEXT NOT NULL,
            exit_code INTEGER,
            framework TEXT,
            dataset_root TEXT,
            prepared_dataset_yaml TEXT,
            output_dir TEXT,
            save_dir TEXT,
            model TEXT,
            epochs INTEGER,
            batch_size INTEGER,
            image_size INTEGER,
            learning_rate REAL,
            device TEXT,
            best_weights TEXT,
            last_weights TEXT,
            results_csv TEXT,
            results_image TEXT,
            train_split TEXT,
            val_split TEXT,
            val_ratio REAL,
            precision_value REAL,
            recall_value REAL,
            map50 REAL,
            map50_95 REAL,
            train_box_loss REAL,
            train_cls_loss REAL,
            val_box_loss REAL,
            elapsed_seconds REAL,
            summary_json TEXT
        )
    )");

    if (!query.exec(createRunsSql))
    {
        appendTrainingLog("Failed to create training_runs table: " + query.lastError().text());
        return false;
    }

    const QString createClassesSql = QStringLiteral(R"(
        CREATE TABLE IF NOT EXISTS training_classes (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            run_id INTEGER NOT NULL,
            class_id TEXT NOT NULL,
            class_name TEXT NOT NULL,
            FOREIGN KEY(run_id) REFERENCES training_runs(id)
        )
    )");

    if (!query.exec(createClassesSql))
    {
        appendTrainingLog("Failed to create training_classes table: " + query.lastError().text());
        return false;
    }

    const QString createInferenceRunsSql = QStringLiteral(R"(
        CREATE TABLE IF NOT EXISTS inference_runs (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            created_at TEXT NOT NULL,
            model_path TEXT,
            image_path TEXT,
            result_image_path TEXT,
            output_dir TEXT,
            device TEXT,
            confidence_threshold REAL,
            iou_threshold REAL,
            count INTEGER,
            summary_json TEXT
        )
    )");

    if (!query.exec(createInferenceRunsSql))
    {
        appendTrainingLog("Failed to create inference_runs table: " + query.lastError().text());
        return false;
    }

    const QString createDetectionsSql = QStringLiteral(R"(
        CREATE TABLE IF NOT EXISTS detections (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            run_id INTEGER NOT NULL,
            image_path TEXT,
            result_image_path TEXT,
            class_name TEXT NOT NULL,
            confidence REAL,
            x1 REAL,
            y1 REAL,
            x2 REAL,
            y2 REAL,
            FOREIGN KEY(run_id) REFERENCES inference_runs(id)
        )
    )");

    if (!query.exec(createDetectionsSql))
    {
        appendTrainingLog("Failed to create detections table: " + query.lastError().text());
        return false;
    }

    query.exec("ALTER TABLE detections ADD COLUMN image_path TEXT");
    query.exec("ALTER TABLE detections ADD COLUMN result_image_path TEXT");
    query.exec("ALTER TABLE training_runs ADD COLUMN results_csv TEXT");
    query.exec("ALTER TABLE training_runs ADD COLUMN results_image TEXT");
    query.exec("ALTER TABLE training_runs ADD COLUMN train_split TEXT");
    query.exec("ALTER TABLE training_runs ADD COLUMN val_split TEXT");
    query.exec("ALTER TABLE training_runs ADD COLUMN val_ratio REAL");
    query.exec("ALTER TABLE training_runs ADD COLUMN precision_value REAL");
    query.exec("ALTER TABLE training_runs ADD COLUMN recall_value REAL");
    query.exec("ALTER TABLE training_runs ADD COLUMN map50 REAL");
    query.exec("ALTER TABLE training_runs ADD COLUMN map50_95 REAL");
    query.exec("ALTER TABLE training_runs ADD COLUMN train_box_loss REAL");
    query.exec("ALTER TABLE training_runs ADD COLUMN train_cls_loss REAL");
    query.exec("ALTER TABLE training_runs ADD COLUMN val_box_loss REAL");

    appendTrainingLog("Database connected: " + dbPath);
    return true;
}

bool Dialog::saveTrainingResultToDatabase(const QString &statusText, int exitCode)
{
    if (!initializeDatabase())
        return false;

    const QString summaryPath = trainingSummaryPath();
    QFile summaryFile(summaryPath);
    if (!summaryFile.open(QIODevice::ReadOnly))
    {
        appendTrainingLog("Training summary not found, database save skipped: " + summaryPath);
        return false;
    }

    const QByteArray summaryData = summaryFile.readAll();
    summaryFile.close();

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(summaryData, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject())
    {
        appendTrainingLog("Training summary is invalid JSON, database save skipped: " + parseError.errorString());
        return false;
    }

    const QJsonObject summary = doc.object();
    const QHash<QString, QString> metrics = latestTrainingMetrics();
    const QString outputDir = summary.value("output_dir").toString(ui->outputDirEdit->text().trimmed());
    const QString runDir = summary.value("save_dir").toString(QDir(outputDir).absoluteFilePath("yolo_run"));
    const QString resultsCsv = QDir(runDir).absoluteFilePath("results.csv");
    const QString resultsImage = QDir(runDir).absoluteFilePath("results.png");

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(R"(
        INSERT INTO training_runs (
            created_at, status, exit_code, framework, dataset_root, prepared_dataset_yaml,
            output_dir, save_dir, model, epochs, batch_size, image_size, learning_rate,
            device, best_weights, last_weights, results_csv, results_image, train_split, val_split,
            val_ratio, precision_value, recall_value, map50, map50_95, train_box_loss,
            train_cls_loss, val_box_loss, elapsed_seconds, summary_json
        ) VALUES (
            :created_at, :status, :exit_code, :framework, :dataset_root, :prepared_dataset_yaml,
            :output_dir, :save_dir, :model, :epochs, :batch_size, :image_size, :learning_rate,
            :device, :best_weights, :last_weights, :results_csv, :results_image, :train_split, :val_split,
            :val_ratio, :precision_value, :recall_value, :map50, :map50_95, :train_box_loss,
            :train_cls_loss, :val_box_loss, :elapsed_seconds, :summary_json
        )
    )"));

    query.bindValue(":created_at", QDateTime::currentDateTime().toString(Qt::ISODate));
    query.bindValue(":status", statusText);
    query.bindValue(":exit_code", exitCode);
    query.bindValue(":framework", summary.value("framework").toString());
    query.bindValue(":dataset_root", summary.value("dataset_root").toString());
    query.bindValue(":prepared_dataset_yaml", summary.value("prepared_dataset_yaml").toString());
    query.bindValue(":output_dir", outputDir);
    query.bindValue(":save_dir", runDir);
    query.bindValue(":model", summary.value("model").toString());
    query.bindValue(":epochs", summary.value("epochs").toInt());
    query.bindValue(":batch_size", summary.value("batch_size").toInt());
    query.bindValue(":image_size", summary.value("image_size").toInt());
    query.bindValue(":learning_rate", summary.value("learning_rate").toDouble());
    query.bindValue(":device", summary.value("device").toString());
    query.bindValue(":best_weights", summary.value("best_weights").toString());
    query.bindValue(":last_weights", summary.value("last_weights").toString());
    query.bindValue(":results_csv", resultsCsv);
    query.bindValue(":results_image", resultsImage);
    query.bindValue(":train_split", m_trainSplitEdit ? m_trainSplitEdit->text().trimmed() : QString());
    query.bindValue(":val_split", m_valSplitEdit ? m_valSplitEdit->text().trimmed() : QString());
    query.bindValue(":val_ratio", m_valRatioEdit ? m_valRatioEdit->text().trimmed().toDouble() : 0.0);
    query.bindValue(":precision_value", metrics.value("metrics/precision(B)").toDouble());
    query.bindValue(":recall_value", metrics.value("metrics/recall(B)").toDouble());
    query.bindValue(":map50", metrics.value("metrics/mAP50(B)").toDouble());
    query.bindValue(":map50_95", metrics.value("metrics/mAP50-95(B)").toDouble());
    query.bindValue(":train_box_loss", metrics.value("train/box_loss").toDouble());
    query.bindValue(":train_cls_loss", metrics.value("train/cls_loss").toDouble());
    query.bindValue(":val_box_loss", metrics.value("val/box_loss").toDouble());
    query.bindValue(":elapsed_seconds", summary.value("elapsed_seconds").toDouble());
    query.bindValue(":summary_json", QString::fromUtf8(summaryData));

    if (!query.exec())
    {
        appendTrainingLog("Failed to save training run to database: " + query.lastError().text());
        return false;
    }

    const qint64 runId = query.lastInsertId().toLongLong();
    const QJsonObject classes = summary.value("classes").toObject();
    for (auto it = classes.constBegin(); it != classes.constEnd(); ++it)
    {
        QSqlQuery classQuery(m_database);
        classQuery.prepare(QStringLiteral(
            "INSERT INTO training_classes (run_id, class_id, class_name) VALUES (:run_id, :class_id, :class_name)"
        ));
        classQuery.bindValue(":run_id", runId);
        classQuery.bindValue(":class_id", it.key());
        classQuery.bindValue(":class_name", it.value().toString());
        if (!classQuery.exec())
            appendTrainingLog("Failed to save class entry: " + classQuery.lastError().text());
    }

    appendTrainingLog(QString("Training result saved to database. run_id=%1").arg(runId));
    return true;
}

bool Dialog::saveInferenceResultToDatabase(const QJsonObject &summary, const QString &resultImagePath)
{
    if (summary.isEmpty())
        return false;

    if (!initializeDatabase())
        return false;

    const QJsonDocument doc(summary);
    const QString summaryJson = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    QSqlQuery query(m_database);
    query.prepare(QStringLiteral(R"(
        INSERT INTO inference_runs (
            created_at, model_path, image_path, result_image_path, output_dir,
            device, confidence_threshold, iou_threshold, count, summary_json
        ) VALUES (
            :created_at, :model_path, :image_path, :result_image_path, :output_dir,
            :device, :confidence_threshold, :iou_threshold, :count, :summary_json
        )
    )"));

    query.bindValue(":created_at", QDateTime::currentDateTime().toString(Qt::ISODate));
    query.bindValue(":model_path", summary.value("model").toString(ui->quantizedModelPathEdit->text().trimmed()));
    query.bindValue(":image_path", summary.value("image").toString(ui->inferImagePathEdit->text().trimmed()));
    query.bindValue(":result_image_path", resultImagePath);
    query.bindValue(":output_dir", ui->inferOutputDirEdit->text().trimmed());
    query.bindValue(":device", ui->inferDeviceComboBox->currentText());
    query.bindValue(":confidence_threshold", ui->inferConfSpinBox->value());
    query.bindValue(":iou_threshold", ui->inferIouSpinBox->value());
    query.bindValue(":count", summary.value("count").toInt());
    query.bindValue(":summary_json", summaryJson);

    if (!query.exec())
    {
        appendInferenceLog("Failed to save inference run to database: " + query.lastError().text());
        return false;
    }

    const qint64 runId = query.lastInsertId().toLongLong();
    const QJsonArray detections = summary.value("detections").toArray();
    for (const QJsonValue &value : detections)
    {
        if (!value.isObject())
            continue;

        const QJsonObject detection = value.toObject();
        const QJsonArray box = detection.value("box_xyxy").toArray();
        const QString detectionImage = detection.value("image").toString(summary.value("image").toString());
        const QString detectionResultImage = detection.value("result_image").toString(resultImagePath);

        QSqlQuery detectionQuery(m_database);
        detectionQuery.prepare(QStringLiteral(R"(
            INSERT INTO detections (run_id, image_path, result_image_path, class_name, confidence, x1, y1, x2, y2)
            VALUES (:run_id, :image_path, :result_image_path, :class_name, :confidence, :x1, :y1, :x2, :y2)
        )"));
        detectionQuery.bindValue(":run_id", runId);
        detectionQuery.bindValue(":image_path", detectionImage);
        detectionQuery.bindValue(":result_image_path", detectionResultImage);
        detectionQuery.bindValue(":class_name", detection.value("class_name").toString("object"));
        detectionQuery.bindValue(":confidence", detection.value("confidence").toDouble());
        detectionQuery.bindValue(":x1", box.size() > 0 ? box.at(0).toDouble() : 0.0);
        detectionQuery.bindValue(":y1", box.size() > 1 ? box.at(1).toDouble() : 0.0);
        detectionQuery.bindValue(":x2", box.size() > 2 ? box.at(2).toDouble() : 0.0);
        detectionQuery.bindValue(":y2", box.size() > 3 ? box.at(3).toDouble() : 0.0);

        if (!detectionQuery.exec())
            appendInferenceLog("Failed to save detection row: " + detectionQuery.lastError().text());
    }

    appendInferenceLog(QString("Inference result saved to database. run_id=%1").arg(runId));
    refreshStatisticsView();
    return true;
}

void Dialog::updateQuantizationStatus(const QString &text)
{
    ui->quantStatusLabel->setText(text);
    updateStatusLabelAppearance(ui->quantStatusLabel, text);
}

void Dialog::updateQuantizationButtonState()
{
    const bool running = m_quantizationProcess->state() != QProcess::NotRunning;
    ui->startQuantizationBtn->setEnabled(!running);
    ui->stopQuantizationBtn->setEnabled(running && !m_quantizationStopRequested);
}

QStringList Dialog::buildQuantizationArguments() const
{
    QStringList arguments;
    const QString method = ui->quantMethodComboBox->currentText();
    arguments << resolvedQuantizationScriptPath()
              << "quantize"
              << "--model" << resolvedTrainingModelPath()
              << "--output_dir" << ui->quantOutputDirEdit->text().trimmed()
              << "--method" << method
              << "--imgsz" << QString::number(ui->quantImageSizeSpinBox->value());

    const QString calibDir = resolvedCalibrationDir();
    if (method == "static_int8" && !calibDir.isEmpty())
    {
        arguments << "--calib_dir" << calibDir
                  << "--calib_count" << QString::number(ui->quantCalibCountSpinBox->value())
                  << "--calib_method" << ui->quantCalibMethodComboBox->currentText();
    }

    if (ui->quantPerChannelCheckBox->isChecked())
        arguments << "--per_channel";
    if (ui->quantReduceRangeCheckBox->isChecked())
        arguments << "--reduce_range";

    return arguments;
}

void Dialog::handleQuantizationOutputLine(const QString &line)
{
    if (line.startsWith("QT_PROGRESS|"))
    {
        const QStringList parts = line.split('|');
        if (parts.size() >= 3)
        {
            ui->quantProgressBar->setValue(parts[1].toInt());
            updateQuantizationStatus("Quantization status: " + parts.mid(2).join("|"));
        }
        return;
    }

    if (line.startsWith("QT_RESULT_MODEL|"))
    {
        const QString modelPath = line.mid(QString("QT_RESULT_MODEL|").size()).trimmed();
        if (!modelPath.isEmpty())
        {
            ui->quantizedModelPathEdit->setText(QDir::toNativeSeparators(modelPath));
            appendQuantizationLog("Quantized model saved to: " + modelPath);
        }
        return;
    }

    if (line.startsWith("QT_RESULT_SUMMARY|"))
    {
        const QString summaryPath = line.mid(QString("QT_RESULT_SUMMARY|").size()).trimmed();
        appendQuantizationLog("Summary file: " + summaryPath);
        return;
    }

    appendQuantizationLog(line);
}

void Dialog::updateInferenceStatus(const QString &text)
{
    ui->inferenceStatusLabel->setText(text);
    updateStatusLabelAppearance(ui->inferenceStatusLabel, text);
}

void Dialog::updateInferenceButtonState()
{
    const bool running = m_inferenceProcess->state() != QProcess::NotRunning;
    ui->startInferenceBtn->setEnabled(!running);
    ui->stopInferenceBtn->setEnabled(running && !m_inferenceStopRequested);
}

QStringList Dialog::buildInferenceArguments() const
{
    QStringList arguments;
    arguments << resolvedQuantizationScriptPath()
              << "infer"
              << "--model" << resolvedQuantizedModelPath()
              << "--image" << ui->inferImagePathEdit->text().trimmed()
              << "--output_dir" << ui->inferOutputDirEdit->text().trimmed()
              << "--imgsz" << QString::number(ui->inferImageSizeSpinBox->value())
              << "--conf" << QString::number(ui->inferConfSpinBox->value(), 'f', 2)
              << "--iou" << QString::number(ui->inferIouSpinBox->value(), 'f', 2)
              << "--device" << ui->inferDeviceComboBox->currentText();

    return arguments;
}

void Dialog::handleInferenceOutputLine(const QString &line)
{
    if (line.startsWith("QT_RESULT_IMAGE|"))
    {
        const QString imagePath = line.mid(QString("QT_RESULT_IMAGE|").size()).trimmed();
        updateInferenceResultImage(imagePath);
        appendInferenceLog("Result image: " + imagePath);
        return;
    }

    if (line.startsWith("QT_RESULT_JSON|"))
    {
        const QByteArray jsonData = line.mid(QString("QT_RESULT_JSON|").size()).toUtf8();
        const QJsonDocument doc = QJsonDocument::fromJson(jsonData);
        if (doc.isObject())
        {
            m_lastInferenceSummary = doc.object();
            ui->inferenceResultEdit->setPlainText(formatInferenceSummary(doc.object()));
        }
        return;
    }

    appendInferenceLog(line);
}

void Dialog::updateInferenceResultImage(const QString &imagePath)
{
    m_lastInferenceResultImagePath = imagePath;
    QPixmap pixmap(imagePath);
    if (pixmap.isNull())
    {
        ui->inferenceImageLabel->setText("Failed to load inference result image.");
        return;
    }

    ui->inferenceImageLabel->setPixmap(pixmap.scaled(ui->inferenceImageLabel->size(),
                                                     Qt::KeepAspectRatio,
                                                     Qt::SmoothTransformation));
}

void Dialog::updateTrainingResultsImage(const QString &imagePath)
{
    m_lastTrainingResultsImagePath = imagePath;
    if (!m_trainingResultsImageLabel)
        return;

    QPixmap pixmap(imagePath);
    if (pixmap.isNull())
    {
        m_trainingResultsImageLabel->setText("Failed to load training curve image.");
        return;
    }

    m_trainingResultsImageLabel->setPixmap(pixmap.scaled(m_trainingResultsImageLabel->size(),
                                                         Qt::KeepAspectRatio,
                                                         Qt::SmoothTransformation));
}

void Dialog::forceStopProcess(QProcess *process)
{
    if (!process || process->state() == QProcess::NotRunning)
        return;

#ifdef Q_OS_WIN
    const qint64 pid = process->processId();
    if (pid > 0)
        QProcess::execute("taskkill", {"/PID", QString::number(pid), "/T", "/F"});
#endif

    if (process->state() != QProcess::NotRunning)
        process->kill();
}

QString Dialog::annotationDirPath() const
{
    QString imageFolder = m_currentFolder;
    if (imageFolder.isEmpty() && m_currentIndex >= 0 && m_currentIndex < m_imageFiles.size())
        imageFolder = QFileInfo(m_imageFiles[m_currentIndex]).absolutePath();

    QDir imageDir(imageFolder);
    QString annDir;
    const QString dirName = imageDir.dirName().toLower();
    if (dirName == "jpegimages" || dirName == "images")
    {
        imageDir.cdUp();
        annDir = imageDir.absoluteFilePath("labels");
    }
    else
    {
        annDir = imageDir.absoluteFilePath("labels");
    }

    QDir().mkpath(annDir);
    return annDir;
}

QString Dialog::annotationFilePathForImage(const QString &imagePath) const
{
    const QFileInfo info(imagePath);
    const QString annDir = annotationDirPath();
    return QDir(annDir).absoluteFilePath(info.completeBaseName() + ".txt");
}

QVector<Annotation> Dialog::loadAnnotationsForImage(const QString &imagePath)
{
    QVector<Annotation> result;
    const QString filePath = annotationFilePathForImage(imagePath);
    const QString classFilePath = QDir(annotationDirPath()).absoluteFilePath("classes.txt");
    const QStringList classNames = readClassNames(classFilePath);

    QFile file(filePath);
    if (file.exists() && file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        const QImage image(imagePath);
        if (!image.isNull())
        {
            QTextStream in(&file);
            while (!in.atEnd())
            {
                const QString line = in.readLine().trimmed();
                if (line.isEmpty())
                    continue;

                const QStringList parts = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
                if (parts.size() < 5)
                    continue;

                bool okClass = false;
                bool okX = false;
                bool okY = false;
                bool okW = false;
                bool okH = false;
                const int classId = parts[0].toInt(&okClass);
                const double cx = parts[1].toDouble(&okX);
                const double cy = parts[2].toDouble(&okY);
                const double w = parts[3].toDouble(&okW);
                const double h = parts[4].toDouble(&okH);
                if (!okClass || !okX || !okY || !okW || !okH)
                    continue;

                const double pixelW = w * image.width();
                const double pixelH = h * image.height();
                const double left = cx * image.width() - pixelW / 2.0;
                const double top = cy * image.height() - pixelH / 2.0;

                Annotation ann;
                ann.label = (classId >= 0 && classId < classNames.size())
                                ? classNames[classId]
                                : QString("class_%1").arg(classId);
                ann.rect = QRect(qRound(left), qRound(top), qRound(pixelW), qRound(pixelH))
                               .intersected(QRect(0, 0, image.width(), image.height()));
                if (ann.rect.width() >= 1 && ann.rect.height() >= 1)
                    result.push_back(ann);
            }
        }

        if (!result.isEmpty())
            return result;
    }

    const QFileInfo info(imagePath);
    const QStringList legacyJsonPaths = {
        QDir(annotationDirPath()).absoluteFilePath(info.completeBaseName() + ".json"),
        QDir("E:/learning/gcjsjc/4.4/VOC2028/SEG").absoluteFilePath(info.completeBaseName() + ".json")
    };

    for (const QString &legacyPath : legacyJsonPaths)
    {
        QFile jsonFile(legacyPath);
        if (!jsonFile.exists() || !jsonFile.open(QIODevice::ReadOnly))
            continue;

        const QByteArray data = jsonFile.readAll();
        jsonFile.close();

        QJsonParseError err;
        const QJsonDocument doc = QJsonDocument::fromJson(data, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject())
            continue;

        const QJsonArray arr = doc.object().value("annotations").toArray();
        for (const QJsonValue &val : arr)
        {
            if (!val.isObject())
                continue;

            const QJsonObject obj = val.toObject();
            Annotation ann;
            ann.label = obj.value("label").toString("object");
            ann.rect = QRect(obj.value("x").toInt(),
                             obj.value("y").toInt(),
                             obj.value("w").toInt(),
                             obj.value("h").toInt());
            result.push_back(ann);
        }

        if (!result.isEmpty())
            return result;
    }

    return result;
}

bool Dialog::saveAnnotationsForImage(const QString &imagePath, const QVector<Annotation> &annotations)
{
    const QString filePath = annotationFilePathForImage(imagePath);
    const QString classFilePath = QDir(annotationDirPath()).absoluteFilePath("classes.txt");
    QStringList classNames = readClassNames(classFilePath);

    for (const Annotation &ann : annotations)
    {
        const QString label = ann.label.trimmed().isEmpty() ? "object" : ann.label.trimmed();
        if (!classNames.contains(label))
            classNames << label;
    }

    if (!writeClassNames(classFilePath, classNames))
        return false;

    const QImage image(imagePath);
    if (image.isNull())
        return false;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    for (const Annotation &ann : annotations)
    {
        QRect rect = ann.rect.normalized().intersected(QRect(0, 0, image.width(), image.height()));
        if (rect.width() <= 0 || rect.height() <= 0)
            continue;

        const QString label = ann.label.trimmed().isEmpty() ? "object" : ann.label.trimmed();
        const int classId = classNames.indexOf(label);
        const double xCenter = (rect.left() + rect.width() / 2.0) / image.width();
        const double yCenter = (rect.top() + rect.height() / 2.0) / image.height();
        const double width = static_cast<double>(rect.width()) / image.width();
        const double height = static_cast<double>(rect.height()) / image.height();

        out << classId << ' '
            << QString::number(xCenter, 'f', 6) << ' '
            << QString::number(yCenter, 'f', 6) << ' '
            << QString::number(width, 'f', 6) << ' '
            << QString::number(height, 'f', 6) << '\n';
    }

    return true;
}

void Dialog::on_datasetSplitter_splitterMoved(int pos, int index)
{

}
