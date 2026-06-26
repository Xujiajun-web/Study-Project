include("E:/learning/gcjsjc/4.4/43prj_application/build/Desktop_Qt_6_11_0_MinGW_64_bit-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/43prj_application-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "E:/learning/gcjsjc/4.4/43prj_application/build/Desktop_Qt_6_11_0_MinGW_64_bit-Debug/43prj_application.exe"
    GENERATE_QT_CONF
)
