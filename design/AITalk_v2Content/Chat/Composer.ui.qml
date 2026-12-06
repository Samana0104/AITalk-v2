import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import "../Common"

// 입력창: 인용 답장 미리보기, 자동 높이 입력칸, 보내기 버튼, @멘션 목록
Item {
    id: root

    property string replyAuthor: ""
    property string replyExcerpt: ""
    property bool isRoomRunning: false

    property alias input: input
    property alias sendButton: sendButton
    property alias clearReplyButton: clearReplyButton
    property alias mentionRepeater: mentionRepeater

    implicitWidth: 700
    implicitHeight: column.implicitHeight + 22

    ColumnLayout {
        id: column
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.leftMargin: 20
        anchors.rightMargin: 20
        anchors.topMargin: 6
        spacing: 6

        Rectangle {
            Layout.fillWidth: true
            implicitHeight: replyColumn.implicitHeight + 10
            visible: root.replyAuthor !== ""
            radius: 8
            color: Theme.accentSoft

            Rectangle {
                width: 3
                height: parent.height
                color: Theme.accent
            }

            ColumnLayout {
                id: replyColumn
                anchors.left: parent.left
                anchors.right: clearReplyButton.left
                anchors.leftMargin: 13
                y: 5
                spacing: 0

                Text {
                    text: "↪ " + root.replyAuthor
                    color: Theme.ink
                    font.pointSize: Theme.fontSmall
                    font.bold: true
                }

                Text {
                    Layout.fillWidth: true
                    text: root.replyExcerpt
                    elide: Text.ElideRight
                    textFormat: Text.PlainText
                    color: Theme.muted
                    font.pointSize: Theme.fontSmall
                }
            }

            IconButton {
                id: clearReplyButton
                anchors.right: parent.right
                anchors.rightMargin: 4
                y: 4
                icon.source: "../../../Res/Icons/close.svg"
                icon.width: 10
                icon.height: 10
                tip: qsTr("composer.clearReply")
            }
        }

        Rectangle {
            id: box
            Layout.fillWidth: true
            implicitHeight: Math.max(46, Math.min(input.implicitHeight, 180) + 12)
            radius: 14
            color: Theme.surface
            border.color: input.activeFocus ? Theme.accent : Theme.lineStrong

            ScrollView {
                anchors.left: parent.left
                anchors.right: sendButton.left
                anchors.leftMargin: 6
                anchors.rightMargin: 6
                anchors.verticalCenter: parent.verticalCenter
                height: Math.min(input.implicitHeight, 180)

                TextArea {
                    id: input
                    wrapMode: TextArea.Wrap
                    textFormat: TextArea.PlainText
                    placeholderText: root.isRoomRunning ? qsTr("composer.placeholder") : qsTr("composer.placeholderOff")
                    font.pointSize: Theme.fontBase
                    background: null
                }
            }

            AppButton {
                id: sendButton
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.margins: 6
                width: 34
                height: 34
                leftPadding: 0
                rightPadding: 0
                cornerRadius: 10
                isPrimary: true
                display: AbstractButton.IconOnly
                icon.source: "../../../Res/Icons/send.svg"
                icon.width: 16
                icon.height: 16
                focusPolicy: Qt.NoFocus
                ToolTip.text: qsTr("composer.sendTip")
                ToolTip.visible: hovered
                ToolTip.delay: 500
            }
        }
    }

    Rectangle {
        x: 28
        y: column.y + box.y - height - 6
        width: 220
        height: mentionColumn.height + 8
        visible: mentionRepeater.count > 0
        radius: 10
        color: Theme.surface
        border.color: Theme.lineStrong

        Column {
            id: mentionColumn
            x: 4
            y: 4

            Repeater {
                id: mentionRepeater
                model: 0

                MentionItem {}
            }
        }
    }
}
