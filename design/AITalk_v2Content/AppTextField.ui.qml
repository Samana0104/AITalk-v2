import QtQuick
import QtQuick.Controls
import AITalk_v2

TextField {
    id: root

    implicitHeight: 30
    topPadding: 4
    bottomPadding: 4
    leftPadding: 10
    rightPadding: 10
    font.pointSize: Theme.fontSmall

    background: Rectangle {
        implicitWidth: 160
        radius: 8
        color: Theme.surface
        border.color: root.activeFocus ? Theme.accent : Theme.lineStrong
    }
}
