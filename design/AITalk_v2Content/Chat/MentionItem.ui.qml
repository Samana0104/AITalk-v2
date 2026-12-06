import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import "../Common"

ItemDelegate {
    id: root

    property string name: "Claude"
    property string avatarSource: "../../../Res/Avatars/claude.png"
    property color avatarColor: "#f7d9c8"
    property bool isCurrent: false

    implicitWidth: 212
    padding: 5
    focusPolicy: Qt.NoFocus

    background: Rectangle {
        radius: 6
        color: root.isCurrent || root.hovered ? Theme.hover : "transparent"
    }

    contentItem: RowLayout {
        spacing: 8

        Avatar {
            size: 22
            source: root.avatarSource
            backgroundColor: root.avatarColor
        }

        Text {
            Layout.fillWidth: true
            text: "@" + root.name
            color: Theme.ink
            font.pointSize: Theme.fontBase
        }
    }
}
