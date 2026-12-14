import QtQuick
import "../Common"

// 대화 가운데에 뜨는 작은 알림. kind: info | error | boost | sleep
Item {
    id: root

    property string body: "engine.sleep"
    property string kind: "info"

    implicitWidth: 600
    implicitHeight: pill.height + 12

    Rectangle {
        id: pill
        anchors.centerIn: parent
        width: label.width + 24
        height: label.height + 8
        radius: 10
        color: root.kind === "error" ? Theme.dangerSoft : root.kind === "boost" ? Theme.boostSoft : Theme.accentSoft

        Text {
            id: label
            anchors.centerIn: parent
            width: Math.min(implicitWidth, root.width - 56)
            text: root.body
            wrapMode: Text.Wrap
            horizontalAlignment: Text.AlignHCenter
            color: root.kind === "error" ? Theme.dangerInk : root.kind === "boost" ? Theme.boost : Theme.muted
            font.pointSize: Theme.fontTiny
        }
    }
}
