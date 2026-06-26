#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <functional>
#include <QPoint>
#include <QProcess>
#include <QImage>
#include <QStringList>
#include <QVector>
#include <QSqlDatabase>
#include <QJsonObject>
#include <QHash>

QT_BEGIN_NAMESPACE
namespace Ui { class Dialog; }
QT_END_NAMESPACE

class QListWidgetItem;
class AnnotationCanvas;
class QLabel;
class QTableWidget;
class QLineEdit;
class QSplitter;

class Dialog : public QDialog
{
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);
    ~Dialog();

private slots:
    void on_openFolderBtn_clicked();
    void on_saveBtn_clicked();
    void on_prevBtn_clicked();
    void on_nextBtn_clicked();
    void on_deleteBtn_clicked();
    void on_labelEdit_textChanged(const QString &text);
    void refreshAnnotationList();
    void onCanvasSelectionChanged(int index);
    void on_annotationListWidget_itemClicked(QListWidgetItem *item);
    void updateMousePosition(const QPoint &pos, bool valid);
    void on_browsePythonBtn_clicked();
    void on_browseScriptBtn_clicked();
    void on_browseDatasetBtn_clicked();
    void on_startTrainingBtn_clicked();
    void on_stopTrainingBtn_clicked();
    void readTrainingStdout();
    void readTrainingStderr();
    void handleTrainingStarted();
    void handleTrainingFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void handleTrainingError(QProcess::ProcessError error);
    void on_browseQuantScriptBtn_clicked();
    void on_browseModelBtn_clicked();
    void on_browseCalibrationBtn_clicked();
    void on_browseQuantOutputDirBtn_clicked();
    void on_startQuantizationBtn_clicked();
    void on_stopQuantizationBtn_clicked();
    void readQuantizationStdout();
    void readQuantizationStderr();
    void handleQuantizationStarted();
    void handleQuantizationFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void handleQuantizationError(QProcess::ProcessError error);
    void on_browseQuantizedModelBtn_clicked();
    void on_browseInferScriptBtn_clicked();
    void on_browseInferImageBtn_clicked();
    void on_browseInferOutputDirBtn_clicked();
    void on_startInferenceBtn_clicked();
    void on_cppInferenceBtn_clicked();
    void on_stopInferenceBtn_clicked();
    void on_refreshDatasetBtn_clicked();
    void on_openLabelsFolderBtn_clicked();
    void on_deleteCurrentLabelFileBtn_clicked();
    void on_refreshTrainingMetricsBtn_clicked();
    void on_refreshStatisticsBtn_clicked();
    void on_datasetImageTable_cellClicked(int row, int column);
    void on_resultsTable_cellClicked(int row, int column);
    void runCppInference();
    void refreshDatasetManagerView();
    void openLabelsFolder();
    void deleteCurrentImageAnnotationFile();
    void readInferenceStdout();
    void readInferenceStderr();
    void handleInferenceStarted();
    void handleInferenceFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void handleInferenceError(QProcess::ProcessError error);

    void on_datasetSplitter_splitterMoved(int pos, int index);

private:
    void resizeEvent(QResizeEvent *event) override;
    void connectSignals();

    void loadImagesFromFolder(const QString &folderPath);
    void loadImageAt(int index);
    void updateImageInfo();
    void updateStatusText(const QString &text);
    void appendTrainingLog(const QString &text);
    void appendQuantizationLog(const QString &text);
    void appendInferenceLog(const QString &text);
    void flushProcessBuffer(QString &buffer,
                            const std::function<void (const QString &)> &lineHandler,
                            const QString &prefix = QString());
    void updateTrainingStatus(const QString &text);
    void updateTrainingButtonState();
    QStringList buildTrainingArguments() const;
    void setupStatisticsTab();
    void refreshStatisticsView();
    void refreshTrainingMetricsView();
    void setupDatasetManagerTab();
    void setupTrainingSplitControls();
    bool initializeDatabase();
    bool saveTrainingResultToDatabase(const QString &statusText, int exitCode);
    bool saveInferenceResultToDatabase(const QJsonObject &summary, const QString &resultImagePath);
    QString trainingSummaryPath() const;
    QString databasePath() const;
    void applyVisualPolish();
    void updateStatusLabelAppearance(QLabel *label, const QString &text);
    QString formatInferenceSummary(const QJsonObject &summary) const;
    void initializeTrainingDefaults();
    void initializeQuantizationDefaults();
    void initializeInferenceDefaults();
    QString resolvedPythonExecutable() const;
    QString resolvedTrainingScriptPath() const;
    QString resolvedQuantizationScriptPath() const;
    QString resolvedTrainingModelPath() const;
    QString resolvedQuantizedModelPath() const;
    QString resolvedCalibrationDir() const;
    void updateQuantizationStatus(const QString &text);
    void updateQuantizationButtonState();
    QStringList buildQuantizationArguments() const;
    void handleQuantizationOutputLine(const QString &line);
    void updateInferenceStatus(const QString &text);
    void updateInferenceButtonState();
    QStringList buildInferenceArguments() const;
    void handleInferenceOutputLine(const QString &line);
    void updateInferenceResultImage(const QString &imagePath);
    void updateTrainingResultsImage(const QString &imagePath);
    void updateDatasetPreview();
    void updateResultsPreview();
    void forceStopProcess(QProcess *process);
    QHash<QString, QString> latestTrainingMetrics() const;

    QString annotationDirPath() const;
    QString annotationFilePathForImage(const QString &imagePath) const;

    QVector<struct Annotation> loadAnnotationsForImage(const QString &imagePath);
    bool saveAnnotationsForImage(const QString &imagePath, const QVector<struct Annotation> &annotations);

private:
    Ui::Dialog *ui = nullptr;
    AnnotationCanvas *m_canvas = nullptr;
    QProcess *m_trainingProcess = nullptr;
    QProcess *m_quantizationProcess = nullptr;
    QProcess *m_inferenceProcess = nullptr;
    QSplitter *m_datasetSplitter = nullptr;
    QSplitter *m_trainingMetricsSplitter = nullptr;
    QSplitter *m_resultsSplitter = nullptr;

    QString m_currentFolder;
    QStringList m_imageFiles;
    int m_currentIndex = -1;
    QString m_trainingStdoutBuffer;
    QString m_trainingStderrBuffer;
    QString m_quantizationStdoutBuffer;
    QString m_quantizationStderrBuffer;
    QString m_inferenceStdoutBuffer;
    QString m_inferenceStderrBuffer;
    QString m_lastInferenceResultImagePath;
    QString m_lastTrainingResultsImagePath;
    QJsonObject m_lastInferenceSummary;
    QLabel *m_trainingMetricsLabel = nullptr;
    QLabel *m_trainingResultsImageLabel = nullptr;
    QTableWidget *m_trainingMetricsTable = nullptr;
    QLabel *m_datasetOverviewLabel = nullptr;
    QLabel *m_datasetPreviewLabel = nullptr;
    QTableWidget *m_datasetImageTable = nullptr;
    QTableWidget *m_datasetClassTable = nullptr;
    QLineEdit *m_trainSplitEdit = nullptr;
    QLineEdit *m_valSplitEdit = nullptr;
    QLineEdit *m_valRatioEdit = nullptr;
    QLabel *m_statsOverviewLabel = nullptr;
    QLabel *m_classStatsLabel = nullptr;
    QLabel *m_resultsPreviewLabel = nullptr;
    QTableWidget *m_resultsTable = nullptr;
    QSqlDatabase m_database;
    bool m_stopRequested = false;
    bool m_quantizationStopRequested = false;
    bool m_inferenceStopRequested = false;
};

#endif // DIALOG_H
