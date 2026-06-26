cmake_minimum_required(VERSION 3.19)
project(43prj_application LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql)

set(ONNXRUNTIME_DIR "E:/learning/gcjsjc/4.4/onnxruntime-win-x64-1.26.0" CACHE PATH "ONNX Runtime root directory")

qt_standard_project_setup()

qt_add_executable(43prj_application
    WIN32 MACOSX_BUNDLE
    main.cpp
    dialog.cpp
    dialog.h
    dialog.ui
    onnx_detector.cpp
    onnx_detector.h
    seg.cpp
    seg.h
    train_model.py
    train_model_yolo.py
    quantize_infer_yolo.py
)

target_link_libraries(43prj_application
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Sql
        "${ONNXRUNTIME_DIR}/lib/onnxruntime.lib"
)

target_include_directories(43prj_application
    PRIVATE
        "${ONNXRUNTIME_DIR}/include"
)

install(TARGETS 43prj_application
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET 43prj_application
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
