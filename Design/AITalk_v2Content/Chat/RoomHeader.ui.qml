import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import "../Common"

// 1줄: 제목, 상태, 참가자 칩, 오른쪽 패널 토글
// 2줄: 방 켜기, 속도, 진심모드, 내보내기
Rectangle {
    id: root

    property string title: "AI 단톡방"
    property bool isRenaming: false
    property bool isRunning: false
    property bool isSleeping: false
    readonly property bool isCompact: width < Theme.fontBase * 56

    property alias titleArea: titleArea
    property alias titleField: titleField
    property alias chipRepeater: chipRepeater
    property alias inspectorButton: inspectorButton
    property alias powerButton: powerButton
    property alias speedBox: speedBox
    property alias boostBox: boostBox
    property alias exportButton: exportButton

    implicitWidth: 700
    implicitHeight: column.implicitHeight + 16
    color: Theme.surface

    Rectangle {
        anchors.bottom: parent.bottom
        width: parent.width
        height: 1
        color: Theme.line
    }

    ColumnLayout {
        id: column
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.leftMargin: 16
        anchors.rightMargin: 10
        anchors.topMargin: 8
        spacing: 6

        RowLayout {
            spacing: 6

            Text {
                Layout.fillWidth: true
                visible: !root.isRenaming
                text: root.title
                elide: Text.ElideRight
                textFormat: Text.PlainText
                color: Theme.ink
                font.pointSize: Theme.fontLarge
                font.bold: true

                MouseArea {
                    id: titleArea
                    anchors.fill: parent
                    hoverEnabled: true
                    ToolTip.text: qsTr("room.renameTip")
                    ToolTip.visible: containsMouse
                    ToolTip.delay: 500
                }
            }

            AppTextField {
                id: titleField
                Layout.fillWidth: true
                visible: root.isRenaming
            }

            Text {
                Layout.rightMargin: 6
                text: root.isRunning ? qsTr("room.stateRunning") : root.isSleeping ? qsTr("room.stateSleeping") : qsTr("room.stateOff")
                color: Theme.muted
                font.pointSize: Theme.fontTiny
            }

            Repeater {
                id: chipRepeater
                model: 3

                AgentChip {}
            }

            IconButton {
                id: inspectorButton
                icon.source: "../../../Res/Icons/sidebar-right.svg"
                tip: qsTr("room.inspectorTip")
            }
        }

        Flow {
            Layout.fillWidth: true
            spacing: 6

            AppButton {
                id: powerButton
                cornerRadius: 13
                isPrimary: root.isRunning
                icon.source: "../../../Res/Icons/power.svg"
                text: root.isRunning ? qsTr("room.powerOnState") : qsTr("room.powerOn")
            }

            AppComboBox {
                id: speedBox
                cornerRadius: 13
                implicitHeight: powerButton.implicitHeight
                implicitContentWidthPolicy: ComboBox.WidestText
                textRole: "text"
                valueRole: "value"
                tip: qsTr("room.speedTip")
            }

            AppComboBox {
                id: boostBox
                cornerRadius: 13
                implicitHeight: powerButton.implicitHeight
                implicitContentWidthPolicy: ComboBox.WidestText
                textRole: "text"
                valueRole: "value"
                tip: qsTr("room.boostTip")
            }

            AppButton {
                id: exportButton
                cornerRadius: 13
                icon.source: "../../../Res/Icons/export.svg"
                text: qsTr("room.export")
                ToolTip.text: qsTr("room.exportTip")
                ToolTip.visible: hovered
                ToolTip.delay: 500
            }
        }
    }
}
