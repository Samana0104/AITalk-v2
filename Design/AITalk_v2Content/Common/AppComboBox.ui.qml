import QtQuick
import QtQuick.Controls
import AITalk_v2

ComboBox {
    id: root

    property string tip: ""
    property int cornerRadius: 8

    flat: true
    font.pointSize: Theme.fontSmall
    palette.highlight: Theme.lineStrong
    palette.highlightedText: Theme.ink

    ToolTip.text: tip
    ToolTip.visible: hovered && tip !== "" && !popup.visible
    ToolTip.delay: 500

    indicator: Text {
        x: root.width - width - 12
        y: (root.height - height) / 2
        text: "▾"
        color: Theme.muted
        font.pointSize: Theme.fontSmall
    }

    background: Rectangle {
        implicitWidth: 110
        implicitHeight: 30
        radius: root.cornerRadius
        color: root.hovered && !root.editable ? Theme.hover : Theme.surface
        border.color: root.editable && root.activeFocus ? Theme.accent : Theme.lineStrong
    }
}
