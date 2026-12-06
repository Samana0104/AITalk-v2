import QtQuick
import QtQuick.Controls
import AITalk_v2

// 숨기면 메뉴에서 자리도 차지하지 않는다.
MenuItem {
    id: root

    height: visible ? implicitHeight : 0
    topPadding: 6
    bottomPadding: 6
    leftPadding: 10
    rightPadding: 10
    font.pointSize: Theme.fontSmall
    palette.windowText: enabled ? Theme.ink : Theme.muted

    background: Rectangle {
        implicitWidth: 180
        implicitHeight: 30
        radius: 6
        color: root.highlighted ? Theme.hover : "transparent"
    }
}
