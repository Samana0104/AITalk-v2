# Constants.qml imports QtQuick.Studio.Application, which ships only with
# Qt Design Studio. This stand-in lets the same file load in the real app.
qt_add_library(StudioApplicationStub STATIC)
qt_add_qml_module(StudioApplicationStub
    URI QtQuick.Studio.Application
    QML_FILES StudioApplication.qml
)
target_link_libraries(StudioApplicationStub PRIVATE Qt6::Quick)
