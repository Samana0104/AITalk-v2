import QtQuick
import "../Common"

// "● Claude 입력 중"
Rectangle {
    id: root

    property string name: "Claude"
    property string activityText: "status.typing"

    implicitWidth: label.implicitWidth + 20
    implicitHeight: label.implicitHeight + 6
    radius: height / 2
    color: Theme.surface
    border.color: Theme.line

    Text {
        id: label
        anchors.centerIn: parent
        text: "● " + root.name + " " + root.activityText + "…"
        color: Theme.muted
        font.pointSize: Theme.fontTiny
    }

    SequentialAnimation {
        running: root.visible
        loops: Animation.Infinite

        NumberAnimation {
            target: label
            property: "opacity"
            to: 0.45
            duration: 700
        }

        NumberAnimation {
            target: label
            property: "opacity"
            to: 1
            duration: 700
        }
    }
}
