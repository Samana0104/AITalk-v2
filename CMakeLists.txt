cmake_minimum_required(VERSION 3.21)
project(AITalk VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick QuickControls2 Svg)
qt_standard_project_setup(REQUIRES 6.8)

# All QML modules end up here, so tools need only one import path.
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml)

# UI made in Qt Design Studio
add_subdirectory(design/AITalk_v2)
add_subdirectory(design/AITalk_v2Content)

# C++ application
add_subdirectory(Src)
