/********************************************************************************
** Form generated from reading UI file 'dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DIALOG_H
#define UI_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Dialog
{
public:
    QVBoxLayout *verticalLayout_main;
    QTabWidget *mainTabWidget;
    QWidget *annotationTab;
    QVBoxLayout *verticalLayout_annotationPage;
    QHBoxLayout *horizontalLayout_topButtons;
    QPushButton *openFolderBtn;
    QPushButton *prevBtn;
    QPushButton *nextBtn;
    QPushButton *saveBtn;
    QPushButton *deleteBtn;
    QSpacerItem *horizontalSpacer_top;
    QHBoxLayout *horizontalLayout_content;
    QVBoxLayout *verticalLayout_canvasHolder;
    QVBoxLayout *verticalLayout_rightPanel;
    QLabel *folderLabel;
    QLabel *labelInputTitle;
    QLineEdit *labelEdit;
    QLabel *annotationListTitle;
    QListWidget *annotationListWidget;
    QLabel *imageInfoLabel;
    QLabel *mousePosLabel;
    QLabel *statusLabel;
    QSpacerItem *verticalSpacer_bottom;
    QWidget *trainingTab;
    QHBoxLayout *horizontalLayout_trainingPage;
    QVBoxLayout *verticalLayout_trainingControls;
    QLabel *pythonPathTitle;
    QHBoxLayout *horizontalLayout_pythonPath;
    QLineEdit *pythonPathEdit;
    QPushButton *browsePythonBtn;
    QLabel *scriptPathTitle;
    QHBoxLayout *horizontalLayout_scriptPath;
    QLineEdit *scriptPathEdit;
    QPushButton *browseScriptBtn;
    QLabel *datasetPathTitle;
    QHBoxLayout *horizontalLayout_datasetPath;
    QLineEdit *datasetPathEdit;
    QPushButton *browseDatasetBtn;
    QFormLayout *formLayout_trainingParams;
    QLabel *epochsLabel;
    QSpinBox *epochsSpinBox;
    QLabel *batchSizeLabel;
    QSpinBox *batchSizeSpinBox;
    QLabel *imageSizeLabel;
    QSpinBox *imageSizeSpinBox;
    QLabel *learningRateLabel;
    QDoubleSpinBox *learningRateSpinBox;
    QLabel *trainSplitLabel;
    QLineEdit *trainSplitEdit;
    QLabel *valSplitLabel;
    QLineEdit *valSplitEdit;
    QLabel *valRatioLabel;
    QLineEdit *valRatioEdit;
    QLabel *deviceLabel;
    QComboBox *deviceComboBox;
    QLabel *outputDirLabel;
    QLineEdit *outputDirEdit;
    QLabel *extraArgsLabel;
    QLineEdit *extraArgsEdit;
    QHBoxLayout *horizontalLayout_trainingButtons;
    QPushButton *startTrainingBtn;
    QPushButton *stopTrainingBtn;
    QLabel *trainingStatusLabel;
    QSpacerItem *verticalSpacer_trainingBottom;
    QVBoxLayout *verticalLayout_trainingLog;
    QLabel *trainingLogTitle;
    QPlainTextEdit *trainingLogEdit;
    QWidget *deployTab;
    QVBoxLayout *verticalLayout_deployPage;
    QGroupBox *quantGroupBox;
    QGridLayout *gridLayout_quant;
    QLabel *quantScriptLabel;
    QLineEdit *quantScriptPathEdit;
    QPushButton *browseQuantScriptBtn;
    QLabel *trainedModelLabel;
    QLineEdit *trainedModelPathEdit;
    QPushButton *browseModelBtn;
    QLabel *calibrationDirLabel;
    QLineEdit *calibrationDirEdit;
    QPushButton *browseCalibrationBtn;
    QLabel *quantOutputDirLabel;
    QLineEdit *quantOutputDirEdit;
    QPushButton *browseQuantOutputDirBtn;
    QLabel *quantMethodLabel;
    QComboBox *quantMethodComboBox;
    QSpinBox *quantImageSizeSpinBox;
    QCheckBox *quantPerChannelCheckBox;
    QCheckBox *quantReduceRangeCheckBox;
    QSpinBox *quantCalibCountSpinBox;
    QLabel *quantCalibMethodLabel;
    QComboBox *quantCalibMethodComboBox;
    QHBoxLayout *horizontalLayout_quantButtons;
    QPushButton *startQuantizationBtn;
    QPushButton *stopQuantizationBtn;
    QLabel *quantCalibCountLabel;
    QProgressBar *quantProgressBar;
    QLabel *quantStatusLabel;
    QPlainTextEdit *quantLogEdit;
    QGroupBox *inferGroupBox;
    QHBoxLayout *horizontalLayout_inferMain;
    QGridLayout *gridLayout_inferControls;
    QLabel *quantizedModelLabel;
    QLineEdit *quantizedModelPathEdit;
    QPushButton *browseQuantizedModelBtn;
    QLabel *inferScriptLabel;
    QLineEdit *inferScriptPathEdit;
    QPushButton *browseInferScriptBtn;
    QLabel *inferImageLabel;
    QLineEdit *inferImagePathEdit;
    QPushButton *browseInferImageBtn;
    QLabel *inferOutputDirLabel;
    QLineEdit *inferOutputDirEdit;
    QPushButton *browseInferOutputDirBtn;
    QLabel *inferConfLabel;
    QDoubleSpinBox *inferConfSpinBox;
    QSpinBox *inferImageSizeSpinBox;
    QLabel *inferIouLabel;
    QDoubleSpinBox *inferIouSpinBox;
    QComboBox *inferDeviceComboBox;
    QHBoxLayout *horizontalLayout_inferButtons;
    QPushButton *startInferenceBtn;
    QPushButton *cppInferenceBtn;
    QPushButton *stopInferenceBtn;
    QLabel *inferenceStatusLabel;
    QPlainTextEdit *inferenceLogEdit;
    QVBoxLayout *verticalLayout_inferResult;
    QLabel *inferenceImageTitle;
    QLabel *inferenceImageLabel;
    QLabel *inferenceResultTitle;
    QPlainTextEdit *inferenceResultEdit;
    QWidget *datasetManagerTab;
    QVBoxLayout *verticalLayout_datasetManager;
    QLabel *datasetOverviewLabel;
    QHBoxLayout *horizontalLayout_datasetButtons;
    QPushButton *refreshDatasetBtn;
    QPushButton *openLabelsFolderBtn;
    QPushButton *deleteCurrentLabelFileBtn;
    QSpacerItem *horizontalSpacer_datasetButtons;
    QSplitter *datasetSplitter;
    QWidget *datasetTablesPanel;
    QVBoxLayout *verticalLayout_datasetTablesPanel;
    QLabel *datasetImageTableTitle;
    QTableWidget *datasetImageTable;
    QLabel *datasetClassTableTitle;
    QTableWidget *datasetClassTable;
    QWidget *datasetPreviewPanel;
    QVBoxLayout *verticalLayout_datasetPreviewPanel;
    QLabel *datasetPreviewLabel;
    QWidget *trainingMetricsTab;
    QVBoxLayout *verticalLayout_trainingMetrics;
    QLabel *trainingMetricsLabel;
    QPushButton *refreshTrainingMetricsBtn;
    QSplitter *trainingMetricsSplitter;
    QWidget *trainingMetricsTablePanel;
    QVBoxLayout *verticalLayout_trainingMetricsTablePanel;
    QTableWidget *trainingMetricsTable;
    QWidget *trainingResultsImagePanel;
    QVBoxLayout *verticalLayout_trainingResultsImagePanel;
    QLabel *trainingResultsImageLabel;
    QWidget *resultsTab;
    QVBoxLayout *verticalLayout_results;
    QLabel *statsOverviewLabel;
    QLabel *classStatsLabel;
    QPushButton *refreshStatisticsBtn;
    QSplitter *resultsSplitter;
    QWidget *resultsTablePanel;
    QVBoxLayout *verticalLayout_resultsTablePanel;
    QLabel *resultsTableTitle;
    QTableWidget *resultsTable;
    QWidget *resultsPreviewPanel;
    QVBoxLayout *verticalLayout_resultsPreviewPanel;
    QLabel *resultsPreviewTitle;
    QLabel *resultsPreviewLabel;

    void setupUi(QDialog *Dialog)
    {
        if (Dialog->objectName().isEmpty())
            Dialog->setObjectName("Dialog");
        Dialog->resize(1380, 900);
        verticalLayout_main = new QVBoxLayout(Dialog);
        verticalLayout_main->setObjectName("verticalLayout_main");
        mainTabWidget = new QTabWidget(Dialog);
        mainTabWidget->setObjectName("mainTabWidget");
        annotationTab = new QWidget();
        annotationTab->setObjectName("annotationTab");
        verticalLayout_annotationPage = new QVBoxLayout(annotationTab);
        verticalLayout_annotationPage->setSpacing(8);
        verticalLayout_annotationPage->setObjectName("verticalLayout_annotationPage");
        horizontalLayout_topButtons = new QHBoxLayout();
        horizontalLayout_topButtons->setObjectName("horizontalLayout_topButtons");
        openFolderBtn = new QPushButton(annotationTab);
        openFolderBtn->setObjectName("openFolderBtn");

        horizontalLayout_topButtons->addWidget(openFolderBtn);

        prevBtn = new QPushButton(annotationTab);
        prevBtn->setObjectName("prevBtn");

        horizontalLayout_topButtons->addWidget(prevBtn);

        nextBtn = new QPushButton(annotationTab);
        nextBtn->setObjectName("nextBtn");

        horizontalLayout_topButtons->addWidget(nextBtn);

        saveBtn = new QPushButton(annotationTab);
        saveBtn->setObjectName("saveBtn");

        horizontalLayout_topButtons->addWidget(saveBtn);

        deleteBtn = new QPushButton(annotationTab);
        deleteBtn->setObjectName("deleteBtn");

        horizontalLayout_topButtons->addWidget(deleteBtn);

        horizontalSpacer_top = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_topButtons->addItem(horizontalSpacer_top);


        verticalLayout_annotationPage->addLayout(horizontalLayout_topButtons);

        horizontalLayout_content = new QHBoxLayout();
        horizontalLayout_content->setSpacing(8);
        horizontalLayout_content->setObjectName("horizontalLayout_content");
        verticalLayout_canvasHolder = new QVBoxLayout();
        verticalLayout_canvasHolder->setObjectName("verticalLayout_canvasHolder");

        horizontalLayout_content->addLayout(verticalLayout_canvasHolder);

        verticalLayout_rightPanel = new QVBoxLayout();
        verticalLayout_rightPanel->setSpacing(8);
        verticalLayout_rightPanel->setObjectName("verticalLayout_rightPanel");
        folderLabel = new QLabel(annotationTab);
        folderLabel->setObjectName("folderLabel");
        folderLabel->setWordWrap(true);

        verticalLayout_rightPanel->addWidget(folderLabel);

        labelInputTitle = new QLabel(annotationTab);
        labelInputTitle->setObjectName("labelInputTitle");

        verticalLayout_rightPanel->addWidget(labelInputTitle);

        labelEdit = new QLineEdit(annotationTab);
        labelEdit->setObjectName("labelEdit");

        verticalLayout_rightPanel->addWidget(labelEdit);

        annotationListTitle = new QLabel(annotationTab);
        annotationListTitle->setObjectName("annotationListTitle");

        verticalLayout_rightPanel->addWidget(annotationListTitle);

        annotationListWidget = new QListWidget(annotationTab);
        annotationListWidget->setObjectName("annotationListWidget");

        verticalLayout_rightPanel->addWidget(annotationListWidget);

        imageInfoLabel = new QLabel(annotationTab);
        imageInfoLabel->setObjectName("imageInfoLabel");
        imageInfoLabel->setWordWrap(true);

        verticalLayout_rightPanel->addWidget(imageInfoLabel);

        mousePosLabel = new QLabel(annotationTab);
        mousePosLabel->setObjectName("mousePosLabel");

        verticalLayout_rightPanel->addWidget(mousePosLabel);

        statusLabel = new QLabel(annotationTab);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setWordWrap(true);

        verticalLayout_rightPanel->addWidget(statusLabel);

        verticalSpacer_bottom = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_rightPanel->addItem(verticalSpacer_bottom);


        horizontalLayout_content->addLayout(verticalLayout_rightPanel);


        verticalLayout_annotationPage->addLayout(horizontalLayout_content);

        mainTabWidget->addTab(annotationTab, QString());
        trainingTab = new QWidget();
        trainingTab->setObjectName("trainingTab");
        horizontalLayout_trainingPage = new QHBoxLayout(trainingTab);
        horizontalLayout_trainingPage->setSpacing(10);
        horizontalLayout_trainingPage->setObjectName("horizontalLayout_trainingPage");
        verticalLayout_trainingControls = new QVBoxLayout();
        verticalLayout_trainingControls->setSpacing(10);
        verticalLayout_trainingControls->setObjectName("verticalLayout_trainingControls");
        pythonPathTitle = new QLabel(trainingTab);
        pythonPathTitle->setObjectName("pythonPathTitle");

        verticalLayout_trainingControls->addWidget(pythonPathTitle);

        horizontalLayout_pythonPath = new QHBoxLayout();
        horizontalLayout_pythonPath->setObjectName("horizontalLayout_pythonPath");
        pythonPathEdit = new QLineEdit(trainingTab);
        pythonPathEdit->setObjectName("pythonPathEdit");

        horizontalLayout_pythonPath->addWidget(pythonPathEdit);

        browsePythonBtn = new QPushButton(trainingTab);
        browsePythonBtn->setObjectName("browsePythonBtn");

        horizontalLayout_pythonPath->addWidget(browsePythonBtn);


        verticalLayout_trainingControls->addLayout(horizontalLayout_pythonPath);

        scriptPathTitle = new QLabel(trainingTab);
        scriptPathTitle->setObjectName("scriptPathTitle");

        verticalLayout_trainingControls->addWidget(scriptPathTitle);

        horizontalLayout_scriptPath = new QHBoxLayout();
        horizontalLayout_scriptPath->setObjectName("horizontalLayout_scriptPath");
        scriptPathEdit = new QLineEdit(trainingTab);
        scriptPathEdit->setObjectName("scriptPathEdit");

        horizontalLayout_scriptPath->addWidget(scriptPathEdit);

        browseScriptBtn = new QPushButton(trainingTab);
        browseScriptBtn->setObjectName("browseScriptBtn");

        horizontalLayout_scriptPath->addWidget(browseScriptBtn);


        verticalLayout_trainingControls->addLayout(horizontalLayout_scriptPath);

        datasetPathTitle = new QLabel(trainingTab);
        datasetPathTitle->setObjectName("datasetPathTitle");

        verticalLayout_trainingControls->addWidget(datasetPathTitle);

        horizontalLayout_datasetPath = new QHBoxLayout();
        horizontalLayout_datasetPath->setObjectName("horizontalLayout_datasetPath");
        datasetPathEdit = new QLineEdit(trainingTab);
        datasetPathEdit->setObjectName("datasetPathEdit");

        horizontalLayout_datasetPath->addWidget(datasetPathEdit);

        browseDatasetBtn = new QPushButton(trainingTab);
        browseDatasetBtn->setObjectName("browseDatasetBtn");

        horizontalLayout_datasetPath->addWidget(browseDatasetBtn);


        verticalLayout_trainingControls->addLayout(horizontalLayout_datasetPath);

        formLayout_trainingParams = new QFormLayout();
        formLayout_trainingParams->setObjectName("formLayout_trainingParams");
        formLayout_trainingParams->setLabelAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);
        epochsLabel = new QLabel(trainingTab);
        epochsLabel->setObjectName("epochsLabel");

        formLayout_trainingParams->setWidget(0, QFormLayout::ItemRole::LabelRole, epochsLabel);

        epochsSpinBox = new QSpinBox(trainingTab);
        epochsSpinBox->setObjectName("epochsSpinBox");
        epochsSpinBox->setMinimum(1);
        epochsSpinBox->setMaximum(100000);
        epochsSpinBox->setValue(100);

        formLayout_trainingParams->setWidget(0, QFormLayout::ItemRole::FieldRole, epochsSpinBox);

        batchSizeLabel = new QLabel(trainingTab);
        batchSizeLabel->setObjectName("batchSizeLabel");

        formLayout_trainingParams->setWidget(1, QFormLayout::ItemRole::LabelRole, batchSizeLabel);

        batchSizeSpinBox = new QSpinBox(trainingTab);
        batchSizeSpinBox->setObjectName("batchSizeSpinBox");
        batchSizeSpinBox->setMinimum(1);
        batchSizeSpinBox->setMaximum(4096);
        batchSizeSpinBox->setValue(16);

        formLayout_trainingParams->setWidget(1, QFormLayout::ItemRole::FieldRole, batchSizeSpinBox);

        imageSizeLabel = new QLabel(trainingTab);
        imageSizeLabel->setObjectName("imageSizeLabel");

        formLayout_trainingParams->setWidget(2, QFormLayout::ItemRole::LabelRole, imageSizeLabel);

        imageSizeSpinBox = new QSpinBox(trainingTab);
        imageSizeSpinBox->setObjectName("imageSizeSpinBox");
        imageSizeSpinBox->setMinimum(32);
        imageSizeSpinBox->setMaximum(4096);
        imageSizeSpinBox->setSingleStep(32);
        imageSizeSpinBox->setValue(640);

        formLayout_trainingParams->setWidget(2, QFormLayout::ItemRole::FieldRole, imageSizeSpinBox);

        learningRateLabel = new QLabel(trainingTab);
        learningRateLabel->setObjectName("learningRateLabel");

        formLayout_trainingParams->setWidget(3, QFormLayout::ItemRole::LabelRole, learningRateLabel);

        learningRateSpinBox = new QDoubleSpinBox(trainingTab);
        learningRateSpinBox->setObjectName("learningRateSpinBox");
        learningRateSpinBox->setDecimals(6);
        learningRateSpinBox->setMinimum(0.000001000000000);
        learningRateSpinBox->setMaximum(1.000000000000000);
        learningRateSpinBox->setSingleStep(0.000500000000000);
        learningRateSpinBox->setValue(0.005000000000000);

        formLayout_trainingParams->setWidget(3, QFormLayout::ItemRole::FieldRole, learningRateSpinBox);

        trainSplitLabel = new QLabel(trainingTab);
        trainSplitLabel->setObjectName("trainSplitLabel");

        formLayout_trainingParams->setWidget(4, QFormLayout::ItemRole::LabelRole, trainSplitLabel);

        trainSplitEdit = new QLineEdit(trainingTab);
        trainSplitEdit->setObjectName("trainSplitEdit");

        formLayout_trainingParams->setWidget(4, QFormLayout::ItemRole::FieldRole, trainSplitEdit);

        valSplitLabel = new QLabel(trainingTab);
        valSplitLabel->setObjectName("valSplitLabel");

        formLayout_trainingParams->setWidget(5, QFormLayout::ItemRole::LabelRole, valSplitLabel);

        valSplitEdit = new QLineEdit(trainingTab);
        valSplitEdit->setObjectName("valSplitEdit");

        formLayout_trainingParams->setWidget(5, QFormLayout::ItemRole::FieldRole, valSplitEdit);

        valRatioLabel = new QLabel(trainingTab);
        valRatioLabel->setObjectName("valRatioLabel");

        formLayout_trainingParams->setWidget(6, QFormLayout::ItemRole::LabelRole, valRatioLabel);

        valRatioEdit = new QLineEdit(trainingTab);
        valRatioEdit->setObjectName("valRatioEdit");

        formLayout_trainingParams->setWidget(6, QFormLayout::ItemRole::FieldRole, valRatioEdit);

        deviceLabel = new QLabel(trainingTab);
        deviceLabel->setObjectName("deviceLabel");

        formLayout_trainingParams->setWidget(7, QFormLayout::ItemRole::LabelRole, deviceLabel);

        deviceComboBox = new QComboBox(trainingTab);
        deviceComboBox->addItem(QString());
        deviceComboBox->addItem(QString());
        deviceComboBox->addItem(QString());
        deviceComboBox->setObjectName("deviceComboBox");

        formLayout_trainingParams->setWidget(7, QFormLayout::ItemRole::FieldRole, deviceComboBox);

        outputDirLabel = new QLabel(trainingTab);
        outputDirLabel->setObjectName("outputDirLabel");

        formLayout_trainingParams->setWidget(8, QFormLayout::ItemRole::LabelRole, outputDirLabel);

        outputDirEdit = new QLineEdit(trainingTab);
        outputDirEdit->setObjectName("outputDirEdit");

        formLayout_trainingParams->setWidget(8, QFormLayout::ItemRole::FieldRole, outputDirEdit);

        extraArgsLabel = new QLabel(trainingTab);
        extraArgsLabel->setObjectName("extraArgsLabel");

        formLayout_trainingParams->setWidget(9, QFormLayout::ItemRole::LabelRole, extraArgsLabel);

        extraArgsEdit = new QLineEdit(trainingTab);
        extraArgsEdit->setObjectName("extraArgsEdit");

        formLayout_trainingParams->setWidget(9, QFormLayout::ItemRole::FieldRole, extraArgsEdit);


        verticalLayout_trainingControls->addLayout(formLayout_trainingParams);

        horizontalLayout_trainingButtons = new QHBoxLayout();
        horizontalLayout_trainingButtons->setObjectName("horizontalLayout_trainingButtons");
        startTrainingBtn = new QPushButton(trainingTab);
        startTrainingBtn->setObjectName("startTrainingBtn");

        horizontalLayout_trainingButtons->addWidget(startTrainingBtn);

        stopTrainingBtn = new QPushButton(trainingTab);
        stopTrainingBtn->setObjectName("stopTrainingBtn");

        horizontalLayout_trainingButtons->addWidget(stopTrainingBtn);


        verticalLayout_trainingControls->addLayout(horizontalLayout_trainingButtons);

        trainingStatusLabel = new QLabel(trainingTab);
        trainingStatusLabel->setObjectName("trainingStatusLabel");
        trainingStatusLabel->setWordWrap(true);

        verticalLayout_trainingControls->addWidget(trainingStatusLabel);

        verticalSpacer_trainingBottom = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_trainingControls->addItem(verticalSpacer_trainingBottom);


        horizontalLayout_trainingPage->addLayout(verticalLayout_trainingControls);

        verticalLayout_trainingLog = new QVBoxLayout();
        verticalLayout_trainingLog->setObjectName("verticalLayout_trainingLog");
        trainingLogTitle = new QLabel(trainingTab);
        trainingLogTitle->setObjectName("trainingLogTitle");

        verticalLayout_trainingLog->addWidget(trainingLogTitle);

        trainingLogEdit = new QPlainTextEdit(trainingTab);
        trainingLogEdit->setObjectName("trainingLogEdit");
        trainingLogEdit->setReadOnly(true);

        verticalLayout_trainingLog->addWidget(trainingLogEdit);


        horizontalLayout_trainingPage->addLayout(verticalLayout_trainingLog);

        mainTabWidget->addTab(trainingTab, QString());
        deployTab = new QWidget();
        deployTab->setObjectName("deployTab");
        verticalLayout_deployPage = new QVBoxLayout(deployTab);
        verticalLayout_deployPage->setSpacing(10);
        verticalLayout_deployPage->setObjectName("verticalLayout_deployPage");
        quantGroupBox = new QGroupBox(deployTab);
        quantGroupBox->setObjectName("quantGroupBox");
        gridLayout_quant = new QGridLayout(quantGroupBox);
        gridLayout_quant->setObjectName("gridLayout_quant");
        quantScriptLabel = new QLabel(quantGroupBox);
        quantScriptLabel->setObjectName("quantScriptLabel");

        gridLayout_quant->addWidget(quantScriptLabel, 0, 0, 1, 1);

        quantScriptPathEdit = new QLineEdit(quantGroupBox);
        quantScriptPathEdit->setObjectName("quantScriptPathEdit");

        gridLayout_quant->addWidget(quantScriptPathEdit, 0, 1, 1, 1);

        browseQuantScriptBtn = new QPushButton(quantGroupBox);
        browseQuantScriptBtn->setObjectName("browseQuantScriptBtn");

        gridLayout_quant->addWidget(browseQuantScriptBtn, 0, 2, 1, 1);

        trainedModelLabel = new QLabel(quantGroupBox);
        trainedModelLabel->setObjectName("trainedModelLabel");

        gridLayout_quant->addWidget(trainedModelLabel, 1, 0, 1, 1);

        trainedModelPathEdit = new QLineEdit(quantGroupBox);
        trainedModelPathEdit->setObjectName("trainedModelPathEdit");

        gridLayout_quant->addWidget(trainedModelPathEdit, 1, 1, 1, 1);

        browseModelBtn = new QPushButton(quantGroupBox);
        browseModelBtn->setObjectName("browseModelBtn");

        gridLayout_quant->addWidget(browseModelBtn, 1, 2, 1, 1);

        calibrationDirLabel = new QLabel(quantGroupBox);
        calibrationDirLabel->setObjectName("calibrationDirLabel");

        gridLayout_quant->addWidget(calibrationDirLabel, 2, 0, 1, 1);

        calibrationDirEdit = new QLineEdit(quantGroupBox);
        calibrationDirEdit->setObjectName("calibrationDirEdit");

        gridLayout_quant->addWidget(calibrationDirEdit, 2, 1, 1, 1);

        browseCalibrationBtn = new QPushButton(quantGroupBox);
        browseCalibrationBtn->setObjectName("browseCalibrationBtn");

        gridLayout_quant->addWidget(browseCalibrationBtn, 2, 2, 1, 1);

        quantOutputDirLabel = new QLabel(quantGroupBox);
        quantOutputDirLabel->setObjectName("quantOutputDirLabel");

        gridLayout_quant->addWidget(quantOutputDirLabel, 3, 0, 1, 1);

        quantOutputDirEdit = new QLineEdit(quantGroupBox);
        quantOutputDirEdit->setObjectName("quantOutputDirEdit");

        gridLayout_quant->addWidget(quantOutputDirEdit, 3, 1, 1, 1);

        browseQuantOutputDirBtn = new QPushButton(quantGroupBox);
        browseQuantOutputDirBtn->setObjectName("browseQuantOutputDirBtn");

        gridLayout_quant->addWidget(browseQuantOutputDirBtn, 3, 2, 1, 1);

        quantMethodLabel = new QLabel(quantGroupBox);
        quantMethodLabel->setObjectName("quantMethodLabel");

        gridLayout_quant->addWidget(quantMethodLabel, 4, 0, 1, 1);

        quantMethodComboBox = new QComboBox(quantGroupBox);
        quantMethodComboBox->addItem(QString());
        quantMethodComboBox->addItem(QString());
        quantMethodComboBox->addItem(QString());
        quantMethodComboBox->setObjectName("quantMethodComboBox");

        gridLayout_quant->addWidget(quantMethodComboBox, 4, 1, 1, 1);

        quantImageSizeSpinBox = new QSpinBox(quantGroupBox);
        quantImageSizeSpinBox->setObjectName("quantImageSizeSpinBox");
        quantImageSizeSpinBox->setMinimum(32);
        quantImageSizeSpinBox->setMaximum(4096);
        quantImageSizeSpinBox->setSingleStep(32);
        quantImageSizeSpinBox->setValue(640);

        gridLayout_quant->addWidget(quantImageSizeSpinBox, 4, 2, 1, 1);

        quantPerChannelCheckBox = new QCheckBox(quantGroupBox);
        quantPerChannelCheckBox->setObjectName("quantPerChannelCheckBox");
        quantPerChannelCheckBox->setChecked(true);

        gridLayout_quant->addWidget(quantPerChannelCheckBox, 5, 0, 1, 1);

        quantReduceRangeCheckBox = new QCheckBox(quantGroupBox);
        quantReduceRangeCheckBox->setObjectName("quantReduceRangeCheckBox");

        gridLayout_quant->addWidget(quantReduceRangeCheckBox, 5, 1, 1, 1);

        quantCalibCountSpinBox = new QSpinBox(quantGroupBox);
        quantCalibCountSpinBox->setObjectName("quantCalibCountSpinBox");
        quantCalibCountSpinBox->setMinimum(1);
        quantCalibCountSpinBox->setMaximum(10000);
        quantCalibCountSpinBox->setValue(128);

        gridLayout_quant->addWidget(quantCalibCountSpinBox, 5, 2, 1, 1);

        quantCalibMethodLabel = new QLabel(quantGroupBox);
        quantCalibMethodLabel->setObjectName("quantCalibMethodLabel");

        gridLayout_quant->addWidget(quantCalibMethodLabel, 6, 0, 1, 1);

        quantCalibMethodComboBox = new QComboBox(quantGroupBox);
        quantCalibMethodComboBox->addItem(QString());
        quantCalibMethodComboBox->addItem(QString());
        quantCalibMethodComboBox->addItem(QString());
        quantCalibMethodComboBox->setObjectName("quantCalibMethodComboBox");

        gridLayout_quant->addWidget(quantCalibMethodComboBox, 6, 1, 1, 1);

        horizontalLayout_quantButtons = new QHBoxLayout();
        horizontalLayout_quantButtons->setObjectName("horizontalLayout_quantButtons");
        startQuantizationBtn = new QPushButton(quantGroupBox);
        startQuantizationBtn->setObjectName("startQuantizationBtn");

        horizontalLayout_quantButtons->addWidget(startQuantizationBtn);

        stopQuantizationBtn = new QPushButton(quantGroupBox);
        stopQuantizationBtn->setObjectName("stopQuantizationBtn");

        horizontalLayout_quantButtons->addWidget(stopQuantizationBtn);


        gridLayout_quant->addLayout(horizontalLayout_quantButtons, 6, 2, 1, 1);

        quantCalibCountLabel = new QLabel(quantGroupBox);
        quantCalibCountLabel->setObjectName("quantCalibCountLabel");
        quantCalibCountLabel->setWordWrap(true);

        gridLayout_quant->addWidget(quantCalibCountLabel, 7, 0, 1, 3);

        quantProgressBar = new QProgressBar(quantGroupBox);
        quantProgressBar->setObjectName("quantProgressBar");
        quantProgressBar->setValue(0);

        gridLayout_quant->addWidget(quantProgressBar, 8, 0, 1, 3);

        quantStatusLabel = new QLabel(quantGroupBox);
        quantStatusLabel->setObjectName("quantStatusLabel");
        quantStatusLabel->setWordWrap(true);

        gridLayout_quant->addWidget(quantStatusLabel, 9, 0, 1, 3);

        quantLogEdit = new QPlainTextEdit(quantGroupBox);
        quantLogEdit->setObjectName("quantLogEdit");
        quantLogEdit->setReadOnly(true);

        gridLayout_quant->addWidget(quantLogEdit, 10, 0, 1, 3);


        verticalLayout_deployPage->addWidget(quantGroupBox);

        inferGroupBox = new QGroupBox(deployTab);
        inferGroupBox->setObjectName("inferGroupBox");
        horizontalLayout_inferMain = new QHBoxLayout(inferGroupBox);
        horizontalLayout_inferMain->setObjectName("horizontalLayout_inferMain");
        gridLayout_inferControls = new QGridLayout();
        gridLayout_inferControls->setObjectName("gridLayout_inferControls");
        quantizedModelLabel = new QLabel(inferGroupBox);
        quantizedModelLabel->setObjectName("quantizedModelLabel");

        gridLayout_inferControls->addWidget(quantizedModelLabel, 0, 0, 1, 1);

        quantizedModelPathEdit = new QLineEdit(inferGroupBox);
        quantizedModelPathEdit->setObjectName("quantizedModelPathEdit");

        gridLayout_inferControls->addWidget(quantizedModelPathEdit, 0, 1, 1, 1);

        browseQuantizedModelBtn = new QPushButton(inferGroupBox);
        browseQuantizedModelBtn->setObjectName("browseQuantizedModelBtn");

        gridLayout_inferControls->addWidget(browseQuantizedModelBtn, 0, 2, 1, 1);

        inferScriptLabel = new QLabel(inferGroupBox);
        inferScriptLabel->setObjectName("inferScriptLabel");

        gridLayout_inferControls->addWidget(inferScriptLabel, 1, 0, 1, 1);

        inferScriptPathEdit = new QLineEdit(inferGroupBox);
        inferScriptPathEdit->setObjectName("inferScriptPathEdit");

        gridLayout_inferControls->addWidget(inferScriptPathEdit, 1, 1, 1, 1);

        browseInferScriptBtn = new QPushButton(inferGroupBox);
        browseInferScriptBtn->setObjectName("browseInferScriptBtn");

        gridLayout_inferControls->addWidget(browseInferScriptBtn, 1, 2, 1, 1);

        inferImageLabel = new QLabel(inferGroupBox);
        inferImageLabel->setObjectName("inferImageLabel");

        gridLayout_inferControls->addWidget(inferImageLabel, 2, 0, 1, 1);

        inferImagePathEdit = new QLineEdit(inferGroupBox);
        inferImagePathEdit->setObjectName("inferImagePathEdit");

        gridLayout_inferControls->addWidget(inferImagePathEdit, 2, 1, 1, 1);

        browseInferImageBtn = new QPushButton(inferGroupBox);
        browseInferImageBtn->setObjectName("browseInferImageBtn");

        gridLayout_inferControls->addWidget(browseInferImageBtn, 2, 2, 1, 1);

        inferOutputDirLabel = new QLabel(inferGroupBox);
        inferOutputDirLabel->setObjectName("inferOutputDirLabel");

        gridLayout_inferControls->addWidget(inferOutputDirLabel, 3, 0, 1, 1);

        inferOutputDirEdit = new QLineEdit(inferGroupBox);
        inferOutputDirEdit->setObjectName("inferOutputDirEdit");

        gridLayout_inferControls->addWidget(inferOutputDirEdit, 3, 1, 1, 1);

        browseInferOutputDirBtn = new QPushButton(inferGroupBox);
        browseInferOutputDirBtn->setObjectName("browseInferOutputDirBtn");

        gridLayout_inferControls->addWidget(browseInferOutputDirBtn, 3, 2, 1, 1);

        inferConfLabel = new QLabel(inferGroupBox);
        inferConfLabel->setObjectName("inferConfLabel");

        gridLayout_inferControls->addWidget(inferConfLabel, 4, 0, 1, 1);

        inferConfSpinBox = new QDoubleSpinBox(inferGroupBox);
        inferConfSpinBox->setObjectName("inferConfSpinBox");
        inferConfSpinBox->setDecimals(2);
        inferConfSpinBox->setMinimum(0.010000000000000);
        inferConfSpinBox->setMaximum(0.990000000000000);
        inferConfSpinBox->setSingleStep(0.050000000000000);
        inferConfSpinBox->setValue(0.250000000000000);

        gridLayout_inferControls->addWidget(inferConfSpinBox, 4, 1, 1, 1);

        inferImageSizeSpinBox = new QSpinBox(inferGroupBox);
        inferImageSizeSpinBox->setObjectName("inferImageSizeSpinBox");
        inferImageSizeSpinBox->setMinimum(32);
        inferImageSizeSpinBox->setMaximum(4096);
        inferImageSizeSpinBox->setSingleStep(32);
        inferImageSizeSpinBox->setValue(640);

        gridLayout_inferControls->addWidget(inferImageSizeSpinBox, 4, 2, 1, 1);

        inferIouLabel = new QLabel(inferGroupBox);
        inferIouLabel->setObjectName("inferIouLabel");

        gridLayout_inferControls->addWidget(inferIouLabel, 5, 0, 1, 1);

        inferIouSpinBox = new QDoubleSpinBox(inferGroupBox);
        inferIouSpinBox->setObjectName("inferIouSpinBox");
        inferIouSpinBox->setDecimals(2);
        inferIouSpinBox->setMinimum(0.050000000000000);
        inferIouSpinBox->setMaximum(0.990000000000000);
        inferIouSpinBox->setSingleStep(0.050000000000000);
        inferIouSpinBox->setValue(0.450000000000000);

        gridLayout_inferControls->addWidget(inferIouSpinBox, 5, 1, 1, 1);

        inferDeviceComboBox = new QComboBox(inferGroupBox);
        inferDeviceComboBox->addItem(QString());
        inferDeviceComboBox->addItem(QString());
        inferDeviceComboBox->addItem(QString());
        inferDeviceComboBox->setObjectName("inferDeviceComboBox");

        gridLayout_inferControls->addWidget(inferDeviceComboBox, 5, 2, 1, 1);

        horizontalLayout_inferButtons = new QHBoxLayout();
        horizontalLayout_inferButtons->setObjectName("horizontalLayout_inferButtons");
        startInferenceBtn = new QPushButton(inferGroupBox);
        startInferenceBtn->setObjectName("startInferenceBtn");

        horizontalLayout_inferButtons->addWidget(startInferenceBtn);

        cppInferenceBtn = new QPushButton(inferGroupBox);
        cppInferenceBtn->setObjectName("cppInferenceBtn");

        horizontalLayout_inferButtons->addWidget(cppInferenceBtn);

        stopInferenceBtn = new QPushButton(inferGroupBox);
        stopInferenceBtn->setObjectName("stopInferenceBtn");

        horizontalLayout_inferButtons->addWidget(stopInferenceBtn);


        gridLayout_inferControls->addLayout(horizontalLayout_inferButtons, 6, 0, 1, 3);

        inferenceStatusLabel = new QLabel(inferGroupBox);
        inferenceStatusLabel->setObjectName("inferenceStatusLabel");
        inferenceStatusLabel->setWordWrap(true);

        gridLayout_inferControls->addWidget(inferenceStatusLabel, 7, 0, 1, 3);

        inferenceLogEdit = new QPlainTextEdit(inferGroupBox);
        inferenceLogEdit->setObjectName("inferenceLogEdit");
        inferenceLogEdit->setReadOnly(true);

        gridLayout_inferControls->addWidget(inferenceLogEdit, 8, 0, 1, 3);


        horizontalLayout_inferMain->addLayout(gridLayout_inferControls);

        verticalLayout_inferResult = new QVBoxLayout();
        verticalLayout_inferResult->setObjectName("verticalLayout_inferResult");
        inferenceImageTitle = new QLabel(inferGroupBox);
        inferenceImageTitle->setObjectName("inferenceImageTitle");

        verticalLayout_inferResult->addWidget(inferenceImageTitle);

        inferenceImageLabel = new QLabel(inferGroupBox);
        inferenceImageLabel->setObjectName("inferenceImageLabel");
        inferenceImageLabel->setMinimumSize(QSize(360, 240));
        inferenceImageLabel->setFrameShape(QFrame::Shape::StyledPanel);
        inferenceImageLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_inferResult->addWidget(inferenceImageLabel);

        inferenceResultTitle = new QLabel(inferGroupBox);
        inferenceResultTitle->setObjectName("inferenceResultTitle");

        verticalLayout_inferResult->addWidget(inferenceResultTitle);

        inferenceResultEdit = new QPlainTextEdit(inferGroupBox);
        inferenceResultEdit->setObjectName("inferenceResultEdit");
        inferenceResultEdit->setReadOnly(true);

        verticalLayout_inferResult->addWidget(inferenceResultEdit);


        horizontalLayout_inferMain->addLayout(verticalLayout_inferResult);


        verticalLayout_deployPage->addWidget(inferGroupBox);

        mainTabWidget->addTab(deployTab, QString());
        datasetManagerTab = new QWidget();
        datasetManagerTab->setObjectName("datasetManagerTab");
        verticalLayout_datasetManager = new QVBoxLayout(datasetManagerTab);
        verticalLayout_datasetManager->setSpacing(10);
        verticalLayout_datasetManager->setObjectName("verticalLayout_datasetManager");
        datasetOverviewLabel = new QLabel(datasetManagerTab);
        datasetOverviewLabel->setObjectName("datasetOverviewLabel");
        datasetOverviewLabel->setWordWrap(true);

        verticalLayout_datasetManager->addWidget(datasetOverviewLabel);

        horizontalLayout_datasetButtons = new QHBoxLayout();
        horizontalLayout_datasetButtons->setObjectName("horizontalLayout_datasetButtons");
        refreshDatasetBtn = new QPushButton(datasetManagerTab);
        refreshDatasetBtn->setObjectName("refreshDatasetBtn");

        horizontalLayout_datasetButtons->addWidget(refreshDatasetBtn);

        openLabelsFolderBtn = new QPushButton(datasetManagerTab);
        openLabelsFolderBtn->setObjectName("openLabelsFolderBtn");

        horizontalLayout_datasetButtons->addWidget(openLabelsFolderBtn);

        deleteCurrentLabelFileBtn = new QPushButton(datasetManagerTab);
        deleteCurrentLabelFileBtn->setObjectName("deleteCurrentLabelFileBtn");

        horizontalLayout_datasetButtons->addWidget(deleteCurrentLabelFileBtn);

        horizontalSpacer_datasetButtons = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_datasetButtons->addItem(horizontalSpacer_datasetButtons);


        verticalLayout_datasetManager->addLayout(horizontalLayout_datasetButtons);

        datasetSplitter = new QSplitter(datasetManagerTab);
        datasetSplitter->setObjectName("datasetSplitter");
        datasetSplitter->setOrientation(Qt::Orientation::Vertical);
        datasetTablesPanel = new QWidget(datasetSplitter);
        datasetTablesPanel->setObjectName("datasetTablesPanel");
        verticalLayout_datasetTablesPanel = new QVBoxLayout(datasetTablesPanel);
        verticalLayout_datasetTablesPanel->setSpacing(8);
        verticalLayout_datasetTablesPanel->setObjectName("verticalLayout_datasetTablesPanel");
        verticalLayout_datasetTablesPanel->setContentsMargins(0, 0, 0, 0);
        datasetImageTableTitle = new QLabel(datasetTablesPanel);
        datasetImageTableTitle->setObjectName("datasetImageTableTitle");

        verticalLayout_datasetTablesPanel->addWidget(datasetImageTableTitle);

        datasetImageTable = new QTableWidget(datasetTablesPanel);
        if (datasetImageTable->columnCount() < 4)
            datasetImageTable->setColumnCount(4);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        datasetImageTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        datasetImageTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        datasetImageTable->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        datasetImageTable->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        datasetImageTable->setObjectName("datasetImageTable");
        datasetImageTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        datasetImageTable->setAlternatingRowColors(true);
        datasetImageTable->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        datasetImageTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);

        verticalLayout_datasetTablesPanel->addWidget(datasetImageTable);

        datasetClassTableTitle = new QLabel(datasetTablesPanel);
        datasetClassTableTitle->setObjectName("datasetClassTableTitle");

        verticalLayout_datasetTablesPanel->addWidget(datasetClassTableTitle);

        datasetClassTable = new QTableWidget(datasetTablesPanel);
        if (datasetClassTable->columnCount() < 2)
            datasetClassTable->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        datasetClassTable->setHorizontalHeaderItem(0, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        datasetClassTable->setHorizontalHeaderItem(1, __qtablewidgetitem5);
        datasetClassTable->setObjectName("datasetClassTable");
        datasetClassTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        datasetClassTable->setAlternatingRowColors(true);
        datasetClassTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);

        verticalLayout_datasetTablesPanel->addWidget(datasetClassTable);

        datasetSplitter->addWidget(datasetTablesPanel);
        datasetPreviewPanel = new QWidget(datasetSplitter);
        datasetPreviewPanel->setObjectName("datasetPreviewPanel");
        verticalLayout_datasetPreviewPanel = new QVBoxLayout(datasetPreviewPanel);
        verticalLayout_datasetPreviewPanel->setObjectName("verticalLayout_datasetPreviewPanel");
        verticalLayout_datasetPreviewPanel->setContentsMargins(0, 0, 0, 0);
        datasetPreviewLabel = new QLabel(datasetPreviewPanel);
        datasetPreviewLabel->setObjectName("datasetPreviewLabel");
        datasetPreviewLabel->setMinimumSize(QSize(0, 320));
        datasetPreviewLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_datasetPreviewPanel->addWidget(datasetPreviewLabel);

        datasetSplitter->addWidget(datasetPreviewPanel);

        verticalLayout_datasetManager->addWidget(datasetSplitter);

        mainTabWidget->addTab(datasetManagerTab, QString());
        trainingMetricsTab = new QWidget();
        trainingMetricsTab->setObjectName("trainingMetricsTab");
        verticalLayout_trainingMetrics = new QVBoxLayout(trainingMetricsTab);
        verticalLayout_trainingMetrics->setSpacing(10);
        verticalLayout_trainingMetrics->setObjectName("verticalLayout_trainingMetrics");
        trainingMetricsLabel = new QLabel(trainingMetricsTab);
        trainingMetricsLabel->setObjectName("trainingMetricsLabel");
        trainingMetricsLabel->setWordWrap(true);

        verticalLayout_trainingMetrics->addWidget(trainingMetricsLabel);

        refreshTrainingMetricsBtn = new QPushButton(trainingMetricsTab);
        refreshTrainingMetricsBtn->setObjectName("refreshTrainingMetricsBtn");

        verticalLayout_trainingMetrics->addWidget(refreshTrainingMetricsBtn);

        trainingMetricsSplitter = new QSplitter(trainingMetricsTab);
        trainingMetricsSplitter->setObjectName("trainingMetricsSplitter");
        trainingMetricsSplitter->setOrientation(Qt::Orientation::Vertical);
        trainingMetricsTablePanel = new QWidget(trainingMetricsSplitter);
        trainingMetricsTablePanel->setObjectName("trainingMetricsTablePanel");
        verticalLayout_trainingMetricsTablePanel = new QVBoxLayout(trainingMetricsTablePanel);
        verticalLayout_trainingMetricsTablePanel->setObjectName("verticalLayout_trainingMetricsTablePanel");
        verticalLayout_trainingMetricsTablePanel->setContentsMargins(0, 0, 0, 0);
        trainingMetricsTable = new QTableWidget(trainingMetricsTablePanel);
        if (trainingMetricsTable->columnCount() < 2)
            trainingMetricsTable->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        trainingMetricsTable->setHorizontalHeaderItem(0, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        trainingMetricsTable->setHorizontalHeaderItem(1, __qtablewidgetitem7);
        trainingMetricsTable->setObjectName("trainingMetricsTable");
        trainingMetricsTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        trainingMetricsTable->setAlternatingRowColors(true);
        trainingMetricsTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);

        verticalLayout_trainingMetricsTablePanel->addWidget(trainingMetricsTable);

        trainingMetricsSplitter->addWidget(trainingMetricsTablePanel);
        trainingResultsImagePanel = new QWidget(trainingMetricsSplitter);
        trainingResultsImagePanel->setObjectName("trainingResultsImagePanel");
        verticalLayout_trainingResultsImagePanel = new QVBoxLayout(trainingResultsImagePanel);
        verticalLayout_trainingResultsImagePanel->setObjectName("verticalLayout_trainingResultsImagePanel");
        verticalLayout_trainingResultsImagePanel->setContentsMargins(0, 0, 0, 0);
        trainingResultsImageLabel = new QLabel(trainingResultsImagePanel);
        trainingResultsImageLabel->setObjectName("trainingResultsImageLabel");
        trainingResultsImageLabel->setMinimumSize(QSize(0, 320));
        trainingResultsImageLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_trainingResultsImagePanel->addWidget(trainingResultsImageLabel);

        trainingMetricsSplitter->addWidget(trainingResultsImagePanel);

        verticalLayout_trainingMetrics->addWidget(trainingMetricsSplitter);

        mainTabWidget->addTab(trainingMetricsTab, QString());
        resultsTab = new QWidget();
        resultsTab->setObjectName("resultsTab");
        verticalLayout_results = new QVBoxLayout(resultsTab);
        verticalLayout_results->setSpacing(10);
        verticalLayout_results->setObjectName("verticalLayout_results");
        statsOverviewLabel = new QLabel(resultsTab);
        statsOverviewLabel->setObjectName("statsOverviewLabel");
        statsOverviewLabel->setWordWrap(true);

        verticalLayout_results->addWidget(statsOverviewLabel);

        classStatsLabel = new QLabel(resultsTab);
        classStatsLabel->setObjectName("classStatsLabel");
        classStatsLabel->setWordWrap(true);

        verticalLayout_results->addWidget(classStatsLabel);

        refreshStatisticsBtn = new QPushButton(resultsTab);
        refreshStatisticsBtn->setObjectName("refreshStatisticsBtn");

        verticalLayout_results->addWidget(refreshStatisticsBtn);

        resultsSplitter = new QSplitter(resultsTab);
        resultsSplitter->setObjectName("resultsSplitter");
        resultsSplitter->setOrientation(Qt::Orientation::Vertical);
        resultsTablePanel = new QWidget(resultsSplitter);
        resultsTablePanel->setObjectName("resultsTablePanel");
        verticalLayout_resultsTablePanel = new QVBoxLayout(resultsTablePanel);
        verticalLayout_resultsTablePanel->setSpacing(6);
        verticalLayout_resultsTablePanel->setObjectName("verticalLayout_resultsTablePanel");
        verticalLayout_resultsTablePanel->setContentsMargins(0, 0, 0, 0);
        resultsTableTitle = new QLabel(resultsTablePanel);
        resultsTableTitle->setObjectName("resultsTableTitle");

        verticalLayout_resultsTablePanel->addWidget(resultsTableTitle);

        resultsTable = new QTableWidget(resultsTablePanel);
        if (resultsTable->columnCount() < 8)
            resultsTable->setColumnCount(8);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(0, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(1, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(2, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(3, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(4, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(5, __qtablewidgetitem13);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(6, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        resultsTable->setHorizontalHeaderItem(7, __qtablewidgetitem15);
        resultsTable->setObjectName("resultsTable");
        resultsTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        resultsTable->setAlternatingRowColors(true);
        resultsTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);

        verticalLayout_resultsTablePanel->addWidget(resultsTable);

        resultsSplitter->addWidget(resultsTablePanel);
        resultsPreviewPanel = new QWidget(resultsSplitter);
        resultsPreviewPanel->setObjectName("resultsPreviewPanel");
        verticalLayout_resultsPreviewPanel = new QVBoxLayout(resultsPreviewPanel);
        verticalLayout_resultsPreviewPanel->setSpacing(6);
        verticalLayout_resultsPreviewPanel->setObjectName("verticalLayout_resultsPreviewPanel");
        verticalLayout_resultsPreviewPanel->setContentsMargins(0, 0, 0, 0);
        resultsPreviewTitle = new QLabel(resultsPreviewPanel);
        resultsPreviewTitle->setObjectName("resultsPreviewTitle");

        verticalLayout_resultsPreviewPanel->addWidget(resultsPreviewTitle);

        resultsPreviewLabel = new QLabel(resultsPreviewPanel);
        resultsPreviewLabel->setObjectName("resultsPreviewLabel");
        resultsPreviewLabel->setMinimumSize(QSize(0, 260));
        resultsPreviewLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);
        resultsPreviewLabel->setWordWrap(true);

        verticalLayout_resultsPreviewPanel->addWidget(resultsPreviewLabel);

        resultsSplitter->addWidget(resultsPreviewPanel);

        verticalLayout_results->addWidget(resultsSplitter);

        mainTabWidget->addTab(resultsTab, QString());

        verticalLayout_main->addWidget(mainTabWidget);


        retranslateUi(Dialog);

        mainTabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Dialog);
    } // setupUi

    void retranslateUi(QDialog *Dialog)
    {
        Dialog->setWindowTitle(QCoreApplication::translate("Dialog", "AI Desktop Tool", nullptr));
        openFolderBtn->setText(QCoreApplication::translate("Dialog", "Open Folder", nullptr));
        prevBtn->setText(QCoreApplication::translate("Dialog", "Previous", nullptr));
        nextBtn->setText(QCoreApplication::translate("Dialog", "Next", nullptr));
        saveBtn->setText(QCoreApplication::translate("Dialog", "Save", nullptr));
        deleteBtn->setText(QCoreApplication::translate("Dialog", "Delete Box", nullptr));
        folderLabel->setText(QCoreApplication::translate("Dialog", "Folder: (none)", nullptr));
        labelInputTitle->setText(QCoreApplication::translate("Dialog", "Label", nullptr));
        labelEdit->setText(QCoreApplication::translate("Dialog", "hat", nullptr));
        annotationListTitle->setText(QCoreApplication::translate("Dialog", "Annotations", nullptr));
        imageInfoLabel->setText(QCoreApplication::translate("Dialog", "Image: 0 / 0", nullptr));
        mousePosLabel->setText(QCoreApplication::translate("Dialog", "Mouse: (-, -)", nullptr));
        statusLabel->setText(QCoreApplication::translate("Dialog", "Status: Ready", nullptr));
        mainTabWidget->setTabText(mainTabWidget->indexOf(annotationTab), QCoreApplication::translate("Dialog", "Annotation", nullptr));
        pythonPathTitle->setText(QCoreApplication::translate("Dialog", "Python Executable", nullptr));
        pythonPathEdit->setText(QCoreApplication::translate("Dialog", "python", nullptr));
        pythonPathEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "For example: python or C:/Python311/python.exe", nullptr));
        browsePythonBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        scriptPathTitle->setText(QCoreApplication::translate("Dialog", "Training Script", nullptr));
        scriptPathEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "Select a Python training script", nullptr));
        browseScriptBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        datasetPathTitle->setText(QCoreApplication::translate("Dialog", "Dataset Folder", nullptr));
        datasetPathEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "Select the annotated dataset folder", nullptr));
        browseDatasetBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        epochsLabel->setText(QCoreApplication::translate("Dialog", "Epochs", nullptr));
        batchSizeLabel->setText(QCoreApplication::translate("Dialog", "Batch Size", nullptr));
        imageSizeLabel->setText(QCoreApplication::translate("Dialog", "Image Size", nullptr));
        learningRateLabel->setText(QCoreApplication::translate("Dialog", "Learning Rate", nullptr));
        trainSplitLabel->setText(QCoreApplication::translate("Dialog", "Train Split", nullptr));
        trainSplitEdit->setText(QCoreApplication::translate("Dialog", "train", nullptr));
        trainSplitEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "train", nullptr));
        valSplitLabel->setText(QCoreApplication::translate("Dialog", "Val Split", nullptr));
        valSplitEdit->setText(QCoreApplication::translate("Dialog", "val", nullptr));
        valSplitEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "val", nullptr));
        valRatioLabel->setText(QCoreApplication::translate("Dialog", "Val Ratio", nullptr));
        valRatioEdit->setText(QCoreApplication::translate("Dialog", "0.2", nullptr));
        valRatioEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "0.2", nullptr));
        deviceLabel->setText(QCoreApplication::translate("Dialog", "Device", nullptr));
        deviceComboBox->setItemText(0, QCoreApplication::translate("Dialog", "cpu", nullptr));
        deviceComboBox->setItemText(1, QCoreApplication::translate("Dialog", "cuda", nullptr));
        deviceComboBox->setItemText(2, QCoreApplication::translate("Dialog", "cuda:0", nullptr));

        outputDirLabel->setText(QCoreApplication::translate("Dialog", "Output Dir", nullptr));
        outputDirEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "Training output folder", nullptr));
        extraArgsLabel->setText(QCoreApplication::translate("Dialog", "Extra Args", nullptr));
        extraArgsEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "For example: --weights best.pt", nullptr));
        startTrainingBtn->setText(QCoreApplication::translate("Dialog", "Start Training", nullptr));
        stopTrainingBtn->setText(QCoreApplication::translate("Dialog", "Stop Training", nullptr));
        trainingStatusLabel->setText(QCoreApplication::translate("Dialog", "Training status: idle", nullptr));
        trainingLogTitle->setText(QCoreApplication::translate("Dialog", "Training Log", nullptr));
        trainingLogEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "Training output will be displayed here in real time...", nullptr));
        mainTabWidget->setTabText(mainTabWidget->indexOf(trainingTab), QCoreApplication::translate("Dialog", "Training", nullptr));
        quantGroupBox->setTitle(QCoreApplication::translate("Dialog", "Model Quantization", nullptr));
        quantScriptLabel->setText(QCoreApplication::translate("Dialog", "Quant Script", nullptr));
        browseQuantScriptBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        trainedModelLabel->setText(QCoreApplication::translate("Dialog", "Source Model", nullptr));
        browseModelBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        calibrationDirLabel->setText(QCoreApplication::translate("Dialog", "Calibration Dir", nullptr));
        browseCalibrationBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        quantOutputDirLabel->setText(QCoreApplication::translate("Dialog", "Output Dir", nullptr));
        browseQuantOutputDirBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        quantMethodLabel->setText(QCoreApplication::translate("Dialog", "Method", nullptr));
        quantMethodComboBox->setItemText(0, QCoreApplication::translate("Dialog", "fp16", nullptr));
        quantMethodComboBox->setItemText(1, QCoreApplication::translate("Dialog", "dynamic_int8", nullptr));
        quantMethodComboBox->setItemText(2, QCoreApplication::translate("Dialog", "static_int8", nullptr));

        quantImageSizeSpinBox->setPrefix(QCoreApplication::translate("Dialog", "imgsz=", nullptr));
        quantPerChannelCheckBox->setText(QCoreApplication::translate("Dialog", "Per Channel", nullptr));
        quantReduceRangeCheckBox->setText(QCoreApplication::translate("Dialog", "Reduce Range", nullptr));
        quantCalibCountSpinBox->setPrefix(QCoreApplication::translate("Dialog", "calib=", nullptr));
        quantCalibMethodLabel->setText(QCoreApplication::translate("Dialog", "Calib Method", nullptr));
        quantCalibMethodComboBox->setItemText(0, QCoreApplication::translate("Dialog", "percentile", nullptr));
        quantCalibMethodComboBox->setItemText(1, QCoreApplication::translate("Dialog", "entropy", nullptr));
        quantCalibMethodComboBox->setItemText(2, QCoreApplication::translate("Dialog", "minmax", nullptr));

        startQuantizationBtn->setText(QCoreApplication::translate("Dialog", "Start Quantization", nullptr));
        stopQuantizationBtn->setText(QCoreApplication::translate("Dialog", "Stop", nullptr));
        quantCalibCountLabel->setText(QCoreApplication::translate("Dialog", "Calibration image count controls how many representative images are sampled for static INT8 PTQ.", nullptr));
        quantStatusLabel->setText(QCoreApplication::translate("Dialog", "Quantization status: idle", nullptr));
        quantLogEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "Quantization progress and logs will be displayed here...", nullptr));
        inferGroupBox->setTitle(QCoreApplication::translate("Dialog", "Quantized Model Inference", nullptr));
        quantizedModelLabel->setText(QCoreApplication::translate("Dialog", "Quantized Model", nullptr));
        browseQuantizedModelBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        inferScriptLabel->setText(QCoreApplication::translate("Dialog", "Infer Script", nullptr));
        browseInferScriptBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        inferImageLabel->setText(QCoreApplication::translate("Dialog", "Input Image", nullptr));
        browseInferImageBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        inferOutputDirLabel->setText(QCoreApplication::translate("Dialog", "Output Dir", nullptr));
        browseInferOutputDirBtn->setText(QCoreApplication::translate("Dialog", "Browse", nullptr));
        inferConfLabel->setText(QCoreApplication::translate("Dialog", "Confidence", nullptr));
        inferImageSizeSpinBox->setPrefix(QCoreApplication::translate("Dialog", "imgsz=", nullptr));
        inferIouLabel->setText(QCoreApplication::translate("Dialog", "IoU", nullptr));
        inferDeviceComboBox->setItemText(0, QCoreApplication::translate("Dialog", "cpu", nullptr));
        inferDeviceComboBox->setItemText(1, QCoreApplication::translate("Dialog", "cuda", nullptr));
        inferDeviceComboBox->setItemText(2, QCoreApplication::translate("Dialog", "cuda:0", nullptr));

        startInferenceBtn->setText(QCoreApplication::translate("Dialog", "Start Inference", nullptr));
        cppInferenceBtn->setText(QCoreApplication::translate("Dialog", "Start C++ Inference", nullptr));
        stopInferenceBtn->setText(QCoreApplication::translate("Dialog", "Stop", nullptr));
        inferenceStatusLabel->setText(QCoreApplication::translate("Dialog", "Inference status: idle", nullptr));
        inferenceLogEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "Inference process log will be displayed here...", nullptr));
        inferenceImageTitle->setText(QCoreApplication::translate("Dialog", "Result Image", nullptr));
        inferenceImageLabel->setText(QCoreApplication::translate("Dialog", "Inference result image will be shown here.", nullptr));
        inferenceResultTitle->setText(QCoreApplication::translate("Dialog", "Result Summary", nullptr));
        inferenceResultEdit->setPlaceholderText(QCoreApplication::translate("Dialog", "Structured inference result will be shown here...", nullptr));
        mainTabWidget->setTabText(mainTabWidget->indexOf(deployTab), QCoreApplication::translate("Dialog", "Quantize & Infer", nullptr));
        datasetOverviewLabel->setText(QCoreApplication::translate("Dialog", "Open an image folder to manage annotations.", nullptr));
        refreshDatasetBtn->setText(QCoreApplication::translate("Dialog", "Refresh Dataset", nullptr));
        openLabelsFolderBtn->setText(QCoreApplication::translate("Dialog", "Open Labels Folder", nullptr));
        deleteCurrentLabelFileBtn->setText(QCoreApplication::translate("Dialog", "Delete Current Label File", nullptr));
        datasetImageTableTitle->setText(QCoreApplication::translate("Dialog", "Annotated Images", nullptr));
        QTableWidgetItem *___qtablewidgetitem = datasetImageTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("Dialog", "Image", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = datasetImageTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("Dialog", "Status", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = datasetImageTable->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("Dialog", "Boxes", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = datasetImageTable->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("Dialog", "Labels", nullptr));
        datasetClassTableTitle->setText(QCoreApplication::translate("Dialog", "Class Summary", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = datasetClassTable->horizontalHeaderItem(0);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("Dialog", "Class", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = datasetClassTable->horizontalHeaderItem(1);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("Dialog", "Box Count", nullptr));
        datasetPreviewLabel->setText(QCoreApplication::translate("Dialog", "Current labeled image preview will be shown here.", nullptr));
        mainTabWidget->setTabText(mainTabWidget->indexOf(datasetManagerTab), QCoreApplication::translate("Dialog", "Dataset Manager", nullptr));
        trainingMetricsLabel->setText(QCoreApplication::translate("Dialog", "Training metrics will appear after a YOLO run finishes.", nullptr));
        refreshTrainingMetricsBtn->setText(QCoreApplication::translate("Dialog", "Refresh Training Metrics", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = trainingMetricsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("Dialog", "Metric", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = trainingMetricsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("Dialog", "Value", nullptr));
        trainingResultsImageLabel->setText(QCoreApplication::translate("Dialog", "Training curves will be shown here.", nullptr));
        mainTabWidget->setTabText(mainTabWidget->indexOf(trainingMetricsTab), QCoreApplication::translate("Dialog", "Training Metrics", nullptr));
        statsOverviewLabel->setText(QCoreApplication::translate("Dialog", "No inference statistics yet.", nullptr));
        classStatsLabel->setText(QCoreApplication::translate("Dialog", "Class statistics will appear after inference.", nullptr));
        refreshStatisticsBtn->setText(QCoreApplication::translate("Dialog", "Refresh Statistics", nullptr));
        resultsTableTitle->setText(QCoreApplication::translate("Dialog", "Recent detection records", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = resultsTable->horizontalHeaderItem(0);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("Dialog", "Time", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = resultsTable->horizontalHeaderItem(1);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("Dialog", "Image", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = resultsTable->horizontalHeaderItem(2);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("Dialog", "Class", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = resultsTable->horizontalHeaderItem(3);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("Dialog", "Confidence", nullptr));
        QTableWidgetItem *___qtablewidgetitem12 = resultsTable->horizontalHeaderItem(4);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("Dialog", "Box x1", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = resultsTable->horizontalHeaderItem(5);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("Dialog", "Box y1", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = resultsTable->horizontalHeaderItem(6);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("Dialog", "Box x2", nullptr));
        QTableWidgetItem *___qtablewidgetitem15 = resultsTable->horizontalHeaderItem(7);
        ___qtablewidgetitem15->setText(QCoreApplication::translate("Dialog", "Box y2", nullptr));
        resultsPreviewTitle->setText(QCoreApplication::translate("Dialog", "Selected result preview", nullptr));
        resultsPreviewLabel->setText(QCoreApplication::translate("Dialog", "Select a result row to preview image and detections.", nullptr));
        mainTabWidget->setTabText(mainTabWidget->indexOf(resultsTab), QCoreApplication::translate("Dialog", "Results", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Dialog: public Ui_Dialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DIALOG_H
