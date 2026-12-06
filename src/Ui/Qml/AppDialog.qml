import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import AITalk_v2Content

// 앱 공용 대화상자 틀. acceptText 를 비우면 아래쪽 버튼 줄을 만들지 않는다.
Dialog {
    id: root

    property string acceptText: ""

    parent: Overlay.overlay
    anchors.centerIn: parent
    modal: true
    padding: 16
    topPadding: 8

    Overlay.modal: Rectangle {
        color: "#80000000"
    }

    background: Rectangle {
        radius: 12
        color: Theme.page
        border.color: Theme.lineStrong
    }

    header: Text {
        leftPadding: 16
        topPadding: 14
        text: root.title
        color: Theme.ink
        font.pointSize: Theme.fontLarge
        font.bold: true
    }

    footer: Item {
        visible: root.acceptText !== ""
        implicitHeight: visible ? buttons.implicitHeight + 16 : 0

        RowLayout {
            id: buttons
            anchors.right: parent.right
            anchors.rightMargin: 16
            spacing: 8

            AppButton {
                text: qsTr("common.cancel")
                onClicked: root.reject()
            }

            AppButton {
                isPrimary: true
                text: root.acceptText
                onClicked: root.accept()
            }
        }
    }
}
