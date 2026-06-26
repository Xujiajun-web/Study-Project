/****************************************************************************
** Meta object code from reading C++ file 'dialog.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../dialog.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dialog.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN6DialogE_t {};
} // unnamed namespace

template <> constexpr inline auto Dialog::qt_create_metaobjectdata<qt_meta_tag_ZN6DialogE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Dialog",
        "on_openFolderBtn_clicked",
        "",
        "on_saveBtn_clicked",
        "on_prevBtn_clicked",
        "on_nextBtn_clicked",
        "on_deleteBtn_clicked",
        "on_labelEdit_textChanged",
        "text",
        "refreshAnnotationList",
        "onCanvasSelectionChanged",
        "index",
        "on_annotationListWidget_itemClicked",
        "QListWidgetItem*",
        "item",
        "updateMousePosition",
        "QPoint",
        "pos",
        "valid",
        "on_browsePythonBtn_clicked",
        "on_browseScriptBtn_clicked",
        "on_browseDatasetBtn_clicked",
        "on_startTrainingBtn_clicked",
        "on_stopTrainingBtn_clicked",
        "readTrainingStdout",
        "readTrainingStderr",
        "handleTrainingStarted",
        "handleTrainingFinished",
        "exitCode",
        "QProcess::ExitStatus",
        "exitStatus",
        "handleTrainingError",
        "QProcess::ProcessError",
        "error",
        "on_browseQuantScriptBtn_clicked",
        "on_browseModelBtn_clicked",
        "on_browseCalibrationBtn_clicked",
        "on_browseQuantOutputDirBtn_clicked",
        "on_startQuantizationBtn_clicked",
        "on_stopQuantizationBtn_clicked",
        "readQuantizationStdout",
        "readQuantizationStderr",
        "handleQuantizationStarted",
        "handleQuantizationFinished",
        "handleQuantizationError",
        "on_browseQuantizedModelBtn_clicked",
        "on_browseInferScriptBtn_clicked",
        "on_browseInferImageBtn_clicked",
        "on_browseInferOutputDirBtn_clicked",
        "on_startInferenceBtn_clicked",
        "on_cppInferenceBtn_clicked",
        "on_stopInferenceBtn_clicked",
        "on_refreshDatasetBtn_clicked",
        "on_openLabelsFolderBtn_clicked",
        "on_deleteCurrentLabelFileBtn_clicked",
        "on_refreshTrainingMetricsBtn_clicked",
        "on_refreshStatisticsBtn_clicked",
        "on_datasetImageTable_cellClicked",
        "row",
        "column",
        "on_resultsTable_cellClicked",
        "runCppInference",
        "refreshDatasetManagerView",
        "openLabelsFolder",
        "deleteCurrentImageAnnotationFile",
        "readInferenceStdout",
        "readInferenceStderr",
        "handleInferenceStarted",
        "handleInferenceFinished",
        "handleInferenceError",
        "on_datasetSplitter_splitterMoved"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'on_openFolderBtn_clicked'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_saveBtn_clicked'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_prevBtn_clicked'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_nextBtn_clicked'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_deleteBtn_clicked'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_labelEdit_textChanged'
        QtMocHelpers::SlotData<void(const QString &)>(7, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 8 },
        }}),
        // Slot 'refreshAnnotationList'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onCanvasSelectionChanged'
        QtMocHelpers::SlotData<void(int)>(10, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 11 },
        }}),
        // Slot 'on_annotationListWidget_itemClicked'
        QtMocHelpers::SlotData<void(QListWidgetItem *)>(12, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 13, 14 },
        }}),
        // Slot 'updateMousePosition'
        QtMocHelpers::SlotData<void(const QPoint &, bool)>(15, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 16, 17 }, { QMetaType::Bool, 18 },
        }}),
        // Slot 'on_browsePythonBtn_clicked'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_browseScriptBtn_clicked'
        QtMocHelpers::SlotData<void()>(20, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_browseDatasetBtn_clicked'
        QtMocHelpers::SlotData<void()>(21, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_startTrainingBtn_clicked'
        QtMocHelpers::SlotData<void()>(22, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_stopTrainingBtn_clicked'
        QtMocHelpers::SlotData<void()>(23, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'readTrainingStdout'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'readTrainingStderr'
        QtMocHelpers::SlotData<void()>(25, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleTrainingStarted'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleTrainingFinished'
        QtMocHelpers::SlotData<void(int, QProcess::ExitStatus)>(27, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 28 }, { 0x80000000 | 29, 30 },
        }}),
        // Slot 'handleTrainingError'
        QtMocHelpers::SlotData<void(QProcess::ProcessError)>(31, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 32, 33 },
        }}),
        // Slot 'on_browseQuantScriptBtn_clicked'
        QtMocHelpers::SlotData<void()>(34, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_browseModelBtn_clicked'
        QtMocHelpers::SlotData<void()>(35, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_browseCalibrationBtn_clicked'
        QtMocHelpers::SlotData<void()>(36, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_browseQuantOutputDirBtn_clicked'
        QtMocHelpers::SlotData<void()>(37, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_startQuantizationBtn_clicked'
        QtMocHelpers::SlotData<void()>(38, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_stopQuantizationBtn_clicked'
        QtMocHelpers::SlotData<void()>(39, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'readQuantizationStdout'
        QtMocHelpers::SlotData<void()>(40, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'readQuantizationStderr'
        QtMocHelpers::SlotData<void()>(41, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleQuantizationStarted'
        QtMocHelpers::SlotData<void()>(42, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleQuantizationFinished'
        QtMocHelpers::SlotData<void(int, QProcess::ExitStatus)>(43, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 28 }, { 0x80000000 | 29, 30 },
        }}),
        // Slot 'handleQuantizationError'
        QtMocHelpers::SlotData<void(QProcess::ProcessError)>(44, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 32, 33 },
        }}),
        // Slot 'on_browseQuantizedModelBtn_clicked'
        QtMocHelpers::SlotData<void()>(45, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_browseInferScriptBtn_clicked'
        QtMocHelpers::SlotData<void()>(46, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_browseInferImageBtn_clicked'
        QtMocHelpers::SlotData<void()>(47, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_browseInferOutputDirBtn_clicked'
        QtMocHelpers::SlotData<void()>(48, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_startInferenceBtn_clicked'
        QtMocHelpers::SlotData<void()>(49, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_cppInferenceBtn_clicked'
        QtMocHelpers::SlotData<void()>(50, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_stopInferenceBtn_clicked'
        QtMocHelpers::SlotData<void()>(51, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_refreshDatasetBtn_clicked'
        QtMocHelpers::SlotData<void()>(52, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_openLabelsFolderBtn_clicked'
        QtMocHelpers::SlotData<void()>(53, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_deleteCurrentLabelFileBtn_clicked'
        QtMocHelpers::SlotData<void()>(54, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_refreshTrainingMetricsBtn_clicked'
        QtMocHelpers::SlotData<void()>(55, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_refreshStatisticsBtn_clicked'
        QtMocHelpers::SlotData<void()>(56, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_datasetImageTable_cellClicked'
        QtMocHelpers::SlotData<void(int, int)>(57, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 58 }, { QMetaType::Int, 59 },
        }}),
        // Slot 'on_resultsTable_cellClicked'
        QtMocHelpers::SlotData<void(int, int)>(60, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 58 }, { QMetaType::Int, 59 },
        }}),
        // Slot 'runCppInference'
        QtMocHelpers::SlotData<void()>(61, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'refreshDatasetManagerView'
        QtMocHelpers::SlotData<void()>(62, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'openLabelsFolder'
        QtMocHelpers::SlotData<void()>(63, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'deleteCurrentImageAnnotationFile'
        QtMocHelpers::SlotData<void()>(64, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'readInferenceStdout'
        QtMocHelpers::SlotData<void()>(65, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'readInferenceStderr'
        QtMocHelpers::SlotData<void()>(66, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleInferenceStarted'
        QtMocHelpers::SlotData<void()>(67, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'handleInferenceFinished'
        QtMocHelpers::SlotData<void(int, QProcess::ExitStatus)>(68, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 28 }, { 0x80000000 | 29, 30 },
        }}),
        // Slot 'handleInferenceError'
        QtMocHelpers::SlotData<void(QProcess::ProcessError)>(69, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 32, 33 },
        }}),
        // Slot 'on_datasetSplitter_splitterMoved'
        QtMocHelpers::SlotData<void(int, int)>(70, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 17 }, { QMetaType::Int, 11 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Dialog, qt_meta_tag_ZN6DialogE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Dialog::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN6DialogE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN6DialogE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN6DialogE_t>.metaTypes,
    nullptr
} };

void Dialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Dialog *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->on_openFolderBtn_clicked(); break;
        case 1: _t->on_saveBtn_clicked(); break;
        case 2: _t->on_prevBtn_clicked(); break;
        case 3: _t->on_nextBtn_clicked(); break;
        case 4: _t->on_deleteBtn_clicked(); break;
        case 5: _t->on_labelEdit_textChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 6: _t->refreshAnnotationList(); break;
        case 7: _t->onCanvasSelectionChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->on_annotationListWidget_itemClicked((*reinterpret_cast<std::add_pointer_t<QListWidgetItem*>>(_a[1]))); break;
        case 9: _t->updateMousePosition((*reinterpret_cast<std::add_pointer_t<QPoint>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 10: _t->on_browsePythonBtn_clicked(); break;
        case 11: _t->on_browseScriptBtn_clicked(); break;
        case 12: _t->on_browseDatasetBtn_clicked(); break;
        case 13: _t->on_startTrainingBtn_clicked(); break;
        case 14: _t->on_stopTrainingBtn_clicked(); break;
        case 15: _t->readTrainingStdout(); break;
        case 16: _t->readTrainingStderr(); break;
        case 17: _t->handleTrainingStarted(); break;
        case 18: _t->handleTrainingFinished((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QProcess::ExitStatus>>(_a[2]))); break;
        case 19: _t->handleTrainingError((*reinterpret_cast<std::add_pointer_t<QProcess::ProcessError>>(_a[1]))); break;
        case 20: _t->on_browseQuantScriptBtn_clicked(); break;
        case 21: _t->on_browseModelBtn_clicked(); break;
        case 22: _t->on_browseCalibrationBtn_clicked(); break;
        case 23: _t->on_browseQuantOutputDirBtn_clicked(); break;
        case 24: _t->on_startQuantizationBtn_clicked(); break;
        case 25: _t->on_stopQuantizationBtn_clicked(); break;
        case 26: _t->readQuantizationStdout(); break;
        case 27: _t->readQuantizationStderr(); break;
        case 28: _t->handleQuantizationStarted(); break;
        case 29: _t->handleQuantizationFinished((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QProcess::ExitStatus>>(_a[2]))); break;
        case 30: _t->handleQuantizationError((*reinterpret_cast<std::add_pointer_t<QProcess::ProcessError>>(_a[1]))); break;
        case 31: _t->on_browseQuantizedModelBtn_clicked(); break;
        case 32: _t->on_browseInferScriptBtn_clicked(); break;
        case 33: _t->on_browseInferImageBtn_clicked(); break;
        case 34: _t->on_browseInferOutputDirBtn_clicked(); break;
        case 35: _t->on_startInferenceBtn_clicked(); break;
        case 36: _t->on_cppInferenceBtn_clicked(); break;
        case 37: _t->on_stopInferenceBtn_clicked(); break;
        case 38: _t->on_refreshDatasetBtn_clicked(); break;
        case 39: _t->on_openLabelsFolderBtn_clicked(); break;
        case 40: _t->on_deleteCurrentLabelFileBtn_clicked(); break;
        case 41: _t->on_refreshTrainingMetricsBtn_clicked(); break;
        case 42: _t->on_refreshStatisticsBtn_clicked(); break;
        case 43: _t->on_datasetImageTable_cellClicked((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 44: _t->on_resultsTable_cellClicked((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 45: _t->runCppInference(); break;
        case 46: _t->refreshDatasetManagerView(); break;
        case 47: _t->openLabelsFolder(); break;
        case 48: _t->deleteCurrentImageAnnotationFile(); break;
        case 49: _t->readInferenceStdout(); break;
        case 50: _t->readInferenceStderr(); break;
        case 51: _t->handleInferenceStarted(); break;
        case 52: _t->handleInferenceFinished((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QProcess::ExitStatus>>(_a[2]))); break;
        case 53: _t->handleInferenceError((*reinterpret_cast<std::add_pointer_t<QProcess::ProcessError>>(_a[1]))); break;
        case 54: _t->on_datasetSplitter_splitterMoved((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        default: ;
        }
    }
}

const QMetaObject *Dialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Dialog::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN6DialogE_t>.strings))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int Dialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 55)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 55;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 55)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 55;
    }
    return _id;
}
QT_WARNING_POP
