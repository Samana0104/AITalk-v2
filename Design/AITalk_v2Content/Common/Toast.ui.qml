import QtQuick
import AITalk_v2

Rectangle {
    id: root

    property string message: "toast.settingsSaved"
    property int maxWidth: 600

    implicitWidth: label.width + 32
    implicitHeight: label.height + 16
    radius: 8
    color: Theme.accent

    Text {
        id: label
        anchors.centerIn: parent
        width: Math.min(implicitWidth, root.maxWidth - 32)
        text: root.message
        wrapMode: Text.Wrap
        color: Theme.accentInk
        font.pointSize: Theme.fontBase
    }
}
