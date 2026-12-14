import QtQuick
import QtQuick.Controls
import "../Common"

AbstractButton {
    id: root

    property string emoji: "👍"
    property int count: 1
    property string names: ""
    property bool isMine: false

    padding: 3
    leftPadding: 8
    rightPadding: 8
    hoverEnabled: true

    ToolTip.text: names
    ToolTip.visible: hovered && names !== ""
    ToolTip.delay: 300

    background: Rectangle {
        radius: height / 2
        color: Theme.surface
        border.color: root.isMine ? Theme.accent : root.hovered ? Theme.lineStrong : Theme.line
    }

    contentItem: Text {
        text: root.emoji + " " + root.count
        color: Theme.ink
        font.pointSize: Theme.fontTiny
    }
}
