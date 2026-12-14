import QtQuick
import QtQuick.Layouts
import AITalk_v2

// 프레임 없는 창의 제목 줄
Rectangle {
    id: root

    property bool isMaximized: false
    property alias dragArea: dragArea
    property alias settingsButton: settingsButton
    property alias minimizeButton: minimizeButton
    property alias maximizeButton: maximizeButton
    property alias closeButton: closeButton

    implicitWidth: 1240
    implicitHeight: 38
    color: Theme.sidebar

    MouseArea {
        id: dragArea
        anchors.fill: parent
    }

    Rectangle {
        anchors.bottom: parent.bottom
        width: parent.width
        height: 1
        color: Theme.line
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 12
        spacing: 0

        Image {
            source: "../../../Res/Icons/app.svg"
            sourceSize.width: 16
            sourceSize.height: 16
        }

        Text {
            Layout.fillWidth: true
            Layout.leftMargin: 8
            text: "AITalk"
            color: Theme.inkSoft
            font.pointSize: Theme.fontSmall
            font.bold: true
        }

        IconButton {
            id: settingsButton
            implicitWidth: 46
            Layout.fillHeight: true
            cornerRadius: 0
            icon.source: "../../../Res/Icons/settings.svg"
            icon.width: 15
            icon.height: 15
            tip: qsTr("title.settings")
        }

        IconButton {
            id: minimizeButton
            implicitWidth: 46
            Layout.fillHeight: true
            cornerRadius: 0
            icon.source: "../../../Res/Icons/minimize.svg"
            icon.width: 10
            icon.height: 10
            tip: qsTr("title.minimize")
        }

        IconButton {
            id: maximizeButton
            implicitWidth: 46
            Layout.fillHeight: true
            cornerRadius: 0
            icon.source: root.isMaximized ? "../../../Res/Icons/restore.svg" : "../../../Res/Icons/maximize.svg"
            icon.width: 10
            icon.height: 10
            tip: root.isMaximized ? qsTr("title.restore") : qsTr("title.maximize")
        }

        IconButton {
            id: closeButton
            implicitWidth: 46
            Layout.fillHeight: true
            cornerRadius: 0
            hoverColor: "#e81123"
            icon.source: "../../../Res/Icons/close.svg"
            icon.width: 10
            icon.height: 10
            tip: qsTr("title.close")
        }
    }
}
