add_subdirectory(studio_stub)

qt_add_executable(AITalk main.cpp)
qt_add_qml_module(AITalk
    URI AITalk
    QML_FILES Main.qml
    SOURCES ABackend.h ABackend.cpp
)
qt_add_resources(AITalk controls_conf
    PREFIX /
    BASE ${PROJECT_SOURCE_DIR}/design
    FILES ${PROJECT_SOURCE_DIR}/design/qtquickcontrols2.conf
)

set_target_properties(AITalk PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    WIN32_EXECUTABLE $<NOT:$<CONFIG:Debug>>   # keep a console for qDebug in Debug
)
target_link_libraries(AITalk PRIVATE
    Qt6::Quick
    Qt6::QuickControls2
    AITalk_v2plugin
    AITalk_v2Contentplugin
    StudioApplicationStubplugin
)
