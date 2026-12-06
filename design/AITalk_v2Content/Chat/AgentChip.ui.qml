import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import "../Common"

// 방 헤더의 참가자 칩
AbstractButton {
    id: root

    property string name: "Claude"
    property string avatarSource: "../../../Res/Avatars/claude.png"
    property color avatarColor: "#f7d9c8"
    property string status: "idle"
    property string tip: ""
    property bool isBoosting: false
    property bool isCompact: false // 이름 없이 프로필만
    property bool isJoined: status !== "disabled" && status !== "missing"

    topPadding: 4
    bottomPadding: 4
    leftPadding: 5
    rightPadding: 10
    hoverEnabled: true

    ToolTip.text: tip
    ToolTip.visible: hovered && tip !== ""
    ToolTip.delay: 500

    background: Rectangle {
        radius: height / 2
        color: root.hovered ? Theme.hover : root.isJoined ? Theme.surface : Theme.page
        border.width: 1
        border.color: root.isJoined ? Theme.lineStrong : Theme.line
    }

    contentItem: RowLayout {
        spacing: 6

        Avatar {
            size: 22
            source: root.avatarSource
            backgroundColor: root.avatarColor
            opacity: root.isJoined ? 1 : 0.5
        }

        Text {
            visible: !root.isCompact
            text: root.isBoosting ? root.name + " 🔥" : root.name
            color: root.isJoined ? Theme.ink : Theme.muted
            font.pointSize: Theme.fontSmall
            font.weight: Font.DemiBold
        }

        StatusDot {
            status: root.status
        }
    }
}
