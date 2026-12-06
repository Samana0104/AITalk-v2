pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import AITalk
import AITalk_v2
import AITalk_v2Content

// 왼쪽 세션 목록의 동작
Item {
    id: root

    required property AApplication app
    required property SessionPanel form

    signal exportRequested(string sessionId)
    signal doctorRequested()

    Component.onCompleted: {
        // 미리보기용 모델을 먼저 치워야 필수 속성이 빈 항목이 생기지 않는다.
        form.sessionList.model = null;
        form.sessionList.delegate = sessionDelegate;
        form.sessionList.model = app.sessions;
    }

    Component {
        id: sessionDelegate

        SessionItem {
            id: item

            required property string sessionId
            required title
            required preview
            required timeText
            required isCurrent

            width: ListView.view.width
            onClicked: root.app.sessions.SelectSession(sessionId)

            TapHandler {
                acceptedButtons: Qt.RightButton
                onTapped: eventPoint => {
                    sessionMenu.sessionId = item.sessionId;
                    sessionMenu.sessionTitle = item.title;
                    sessionMenu.popup(item, eventPoint.position.x, eventPoint.position.y);
                }
            }
        }
    }

    Binding {
        target: root.app.sessions
        property: "query"
        value: root.form.searchField.text
    }

    Connections {
        target: root.form.newButton

        function onClicked() {
            root.form.searchField.clear();
            root.app.sessions.CreateSession();
        }
    }

    Connections {
        target: root.form.doctorButton

        function onClicked() {
            root.doctorRequested();
        }
    }

    Connections {
        target: root.form.rescanButton

        function onClicked() {
            root.app.RescanCli();
        }
    }

    AppMenu {
        id: sessionMenu

        property string sessionId
        property string sessionTitle

        AppMenuItem {
            text: qsTr("sessions.rename")
            onTriggered: renameDialog.open()
        }

        AppMenuItem {
            text: qsTr("common.exportMarkdown")
            onTriggered: root.exportRequested(sessionMenu.sessionId)
        }

        MenuSeparator {}

        AppMenuItem {
            text: qsTr("common.delete")
            onTriggered: deleteDialog.open()
        }
    }

    AppDialog {
        id: renameDialog

        title: qsTr("sessions.rename")
        acceptText: qsTr("common.ok")
        onAboutToShow: {
            nameField.text = sessionMenu.sessionTitle;
            nameField.selectAll();
            nameField.forceActiveFocus();
        }
        onAccepted: root.app.sessions.RenameSession(sessionMenu.sessionId, nameField.text)

        Column {
            spacing: 6

            Text {
                text: qsTr("sessions.nameLabel")
                color: Theme.muted
                font.pointSize: Theme.fontSmall
            }

            AppTextField {
                id: nameField

                width: 320
                onAccepted: renameDialog.accept()
            }
        }
    }

    AppDialog {
        id: deleteDialog

        title: qsTr("sessions.deleteTitle")
        acceptText: qsTr("common.delete")
        onAccepted: root.app.sessions.RemoveSession(sessionMenu.sessionId)

        Text {
            width: 360
            text: qsTr("sessions.deleteConfirm").arg(sessionMenu.sessionTitle)
            textFormat: Text.PlainText
            wrapMode: Text.Wrap
            color: Theme.ink
            font.pointSize: Theme.fontBase
        }
    }
}
