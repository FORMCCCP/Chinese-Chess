cmake_minimum_required(VERSION 4.1)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")
# cmake_minimum_required(VERSION 4.3.2)
# set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "451f2fe2-a8a2-47c3-bc32-94786d8fc91b")
set(CMAKE_CXX_MODULE_STD ON)

project(Chinese_Chess VERSION 0.1 LANGUAGES CXX)
set(QT_QML_GENERATE_QMLLS_INI ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network QuickControls2 Qml)
qt_standard_project_setup(REQUIRES 6.11)

qt_add_executable(appChinese_Chess  WIN32)
target_sources(appChinese_Chess PRIVATE image.qrc)
qt_add_qml_module(appChinese_Chess
    URI Chinese_Chess
    VERSION 1.0
    SOURCES     main.cpp

    SOURCES chessgame.h chessgame.cpp
    SOURCES appcontroller.h appcontroller.cpp
    SOURCES enginemanger.h enginemanger.cpp
    SOURCES roomdiscovery.h roomdiscovery.cpp
    SOURCES roommodel.h roommodel.cpp
    SOURCES step.h

    QML_FILES   Main.qml GamePage.qml
)



target_compile_features(appChinese_Chess PRIVATE cxx_std_23)
target_link_libraries(appChinese_Chess
    PRIVATE Qt6::Quick
            Qt6::QuickControls2
            Qt6::Network
            Qt6::Qml
)

set_target_properties(appChinese_Chess PROPERTIES
    AUTORCC TRUE
)

set(CMAKE_INSTALL_PREFIX "/opt/${PROJECT_NAME}" CACHE PATH "Install path prefix" FORCE)
install(TARGETS appChinese_Chess
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)


