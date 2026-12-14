import QtQuick
import QtQuick.Controls
import AITalk_v2

ToolButton {
    id: root

    property string tip: ""
    property bool isActive: false
    property color hoverColor: Theme.hover
    property int cornerRadius: 6

    implicitWidth: 28
    implicitHeight: 28
    padding: 4
    display: AbstractButton.IconOnly
    icon.width: 16
    icon.height: 16
    icon.color: Theme.inkSoft

    ToolTip.text: tip
    ToolTip.visible: hovered && tip !== ""
    ToolTip.delay: 500

    background: Rectangle {
        radius: root.cornerRadius
        color: root.hovered ? root.hoverColor : root.isActive ? Theme.line : "transparent"
    }
}
