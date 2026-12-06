import QtQuick
import AITalk_v2Content

// Connects the Design Studio screens to the C++ ABackend.
// App.qml stays as the preview window for Design Studio.
Window {
    width: screen01.width
    height: screen01.height
    visible: true
    title: "AITalk"

    Screen01 {
        id: screen01
        anchors.centerIn: parent
        message: ABackend.greeting
    }
}
