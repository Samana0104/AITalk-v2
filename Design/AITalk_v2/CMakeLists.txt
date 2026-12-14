set_source_files_properties(Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_library(AITalk_v2 STATIC)
qt_add_qml_module(AITalk_v2
    URI AITalk_v2
    QML_FILES Theme.qml
)
target_link_libraries(AITalk_v2 PRIVATE Qt6::Quick)
