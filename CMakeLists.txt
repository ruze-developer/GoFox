cmake_minimum_required(VERSION 3.24)
project(GoFox VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.6 REQUIRED COMPONENTS Quick QuickControls2 WebEngineQuick Sql)
qt_standard_project_setup(REQUIRES 6.6)

qt_add_executable(GoFox
    src/main.cpp
    src/BrowserController.h
    src/BrowserController.cpp
    src/HistoryStore.h
    src/HistoryStore.cpp
)

qt_add_qml_module(GoFox
    URI GoFox
    VERSION 1.0
    QML_FILES qml/Main.qml
)

target_link_libraries(GoFox PRIVATE
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::WebEngineQuick
    Qt6::Sql
)

install(TARGETS GoFox
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
