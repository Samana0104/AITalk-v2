import QtQuick
import QtQuick.Controls
import AITalk_v2
import "Chat"
import "Common"
import "Inspector"
import "Session"

//  ┌──────────────────── TitleBar ────────────────────┐
//  │ SessionPanel │       ChatPanel        │ Inspector │
//  └──────────────────────────────────────────────────┘
Rectangle {
    id: root

    property bool isMaximized: false
    property alias titleBar: titleBar
    property alias splitView: splitView
    property alias sessionPanel: sessionPanel
    property alias chatPanel: chatPanel
    property alias inspectorPanel: inspectorPanel

    width: 1240
    height: 800
    color: Theme.page
    border.width: isMaximized ? 0 : 1
    border.color: Theme.lineStrong

    TitleBar {
        id: titleBar
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: root.border.width
        isMaximized: root.isMaximized
    }

    SplitView {
        id: splitView
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: titleBar.bottom
        anchors.bottom: parent.bottom
        anchors.leftMargin: root.border.width
        anchors.rightMargin: root.border.width
        anchors.bottomMargin: root.border.width
        orientation: Qt.Horizontal

        // 보이는 선은 1px 이지만 9px 안에서 잡을 수 있다.
        handle: Rectangle {
            id: splitHandle
            implicitWidth: 1
            implicitHeight: 1
            color: Theme.line

            containmentMask: Item {
                x: -4
                width: 9
                height: splitHandle.height
            }
        }

        SessionPanel {
            id: sessionPanel
            SplitView.preferredWidth: 260
            SplitView.minimumWidth: 200
        }

        ChatPanel {
            id: chatPanel
            SplitView.fillWidth: true
            SplitView.minimumWidth: 360
        }

        InspectorPanel {
            id: inspectorPanel
            SplitView.preferredWidth: 280
            SplitView.minimumWidth: 220
        }
    }
}
