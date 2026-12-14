import QtQuick
import QtQuick.Controls
import AITalk_v2

SpinBox {
    id: root

    implicitWidth: 120
    implicitHeight: 30
    leftPadding: 30
    rightPadding: 30
    font.pointSize: Theme.fontSmall

    up.indicator: Text {
        x: root.width - width
        width: 30
        height: root.height
        text: "+"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        color: !enabled ? Theme.lineStrong : root.up.hovered ? Theme.ink : Theme.muted
        font.pointSize: Theme.fontLarge
    }

    down.indicator: Text {
        width: 30
        height: root.height
        text: "−"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        color: !enabled ? Theme.lineStrong : root.down.hovered ? Theme.ink : Theme.muted
        font.pointSize: Theme.fontLarge
    }

    background: Rectangle {
        radius: 8
        color: Theme.surface
        border.color: root.activeFocus ? Theme.accent : Theme.lineStrong
    }
}
