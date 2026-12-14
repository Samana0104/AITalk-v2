import QtQuick
import Qt.labs.platform
import AITalk

SystemTrayIcon {
    id: root

    required property AApplication app
    property bool isHintShown: false

    signal openRequested()
    signal quitRequested()

    function showStillRunning() {
        if (!isHintShown) {
            showMessage(Qt.application.name, qsTr("tray.stillRunning"));
            isHintShown = true;
        }
    }

    visible: true
    icon.source: "qrc:/qt/Res/Icons/app.svg"
    tooltip: Qt.application.name
    onActivated: reason => {
        if (reason === SystemTrayIcon.Trigger || reason === SystemTrayIcon.DoubleClick) {
            root.openRequested();
        }
    }

    menu: Menu {
        MenuItem {
            text: qsTr("tray.open")
            onTriggered: root.openRequested()
        }

        MenuItem {
            text: root.app.room.isRunning ? qsTr("room.powerOff") : qsTr("room.powerOn")
            onTriggered: root.app.room.isRunning = !root.app.room.isRunning
        }

        MenuSeparator {}

        MenuItem {
            text: qsTr("tray.quit")
            onTriggered: root.quitRequested()
        }
    }
}
