cmake_minimum_required(VERSION 3.21)
project(AITalk VERSION 0.1 LANGUAGES CXX)

# Install to build/dist by default. Program Files needs administrator rights.
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX ${PROJECT_SOURCE_DIR}/build/dist CACHE PATH "Install folder" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick QuickControls2 Svg)
qt_standard_project_setup(REQUIRES 6.8)

# All QML modules end up here, so tools need only one import path.
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml)
# Write .qmlls.ini so the QML language server finds Qt and the build folder,
# whether the project is configured by a VSCode kit or from a terminal.
set(QT_QML_GENERATE_QMLLS_INI ON)

# UI made in Qt Design Studio
add_subdirectory(Design/AITalk_v2)
add_subdirectory(Design/AITalk_v2Content)

# C++ application
add_subdirectory(Src)
