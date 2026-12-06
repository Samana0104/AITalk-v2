import QtQuick
import QtQuick.Controls
import AITalk_v2

TabButton {
    id: root

    topPadding: 7
    bottomPadding: 8
    font.pointSize: Theme.fontSmall

    contentItem: Text {
        text: root.text
        horizontalAlignment: Text.AlignHCenter
        color: root.checked || root.hovered ? Theme.ink : Theme.muted
        font.pointSize: root.font.pointSize
        font.bold: root.checked
    }

    background: Item {
        Rectangle {
            anchors.bottom: parent.bottom
            width: parent.width
            height: root.checked ? 2 : 1
            color: root.checked ? Theme.accent : Theme.line
        }
    }
}
