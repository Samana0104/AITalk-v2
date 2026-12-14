import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import "../Common"

// 왼쪽 세션 목록
Rectangle {
    id: root

    property alias newButton: newButton
    property alias searchField: searchField
    property alias sessionList: sessionList
    property alias doctorButton: doctorButton
    property alias rescanButton: rescanButton

    implicitWidth: 260
    implicitHeight: 760
    color: Theme.sidebar

    ColumnLayout {
        anchors.fill: parent
        anchors.leftMargin: 10
        anchors.rightMargin: 10
        anchors.topMargin: 12
        anchors.bottomMargin: 8
        spacing: 8

        RowLayout {
            Text {
                Layout.fillWidth: true
                text: qsTr("sessions.title")
                color: Theme.muted
                font.pointSize: Theme.fontTiny
                font.bold: true
                font.letterSpacing: 1
            }

            AppButton {
                id: newButton
                cornerRadius: 13
                icon.source: "../../../Res/Icons/plus.svg"
                text: qsTr("sessions.new")
            }
        }

        AppTextField {
            id: searchField
            Layout.fillWidth: true
            placeholderText: qsTr("sessions.search")
        }

        ListView {
            id: sessionList
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 2
            boundsBehavior: Flickable.StopAtBounds
            model: 3

            ScrollBar.vertical: ScrollBar {}

            delegate: SessionItem {
                width: ListView.view.width
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                y: 16
                visible: sessionList.count === 0
                text: qsTr("sessions.noResults")
                color: Theme.muted
                font.pointSize: Theme.fontSmall
            }
        }

        Flow {
            Layout.fillWidth: true
            spacing: 4

            AppButton {
                id: doctorButton
                isFlat: true
                text: qsTr("sessions.doctor")
            }

            AppButton {
                id: rescanButton
                isFlat: true
                text: qsTr("sessions.rescan")
                ToolTip.text: qsTr("sessions.rescanTip")
                ToolTip.visible: hovered
                ToolTip.delay: 500
            }
        }
    }
}
