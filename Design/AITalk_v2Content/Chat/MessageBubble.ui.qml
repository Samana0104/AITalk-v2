import QtQuick
import QtQuick.Layouts
import AITalk_v2
import "../Common"

// 메시지 한 줄. AI 는 왼쪽(프로필 + 말풍선), 방장은 오른쪽(진한 말풍선).
Item {
    id: root

    property bool isUser: false
    property string authorName: "Claude"
    property color authorColor: "#d97a3a"
    property string avatarSource: "../../../Res/Avatars/claude.png"
    property color avatarColor: "#f7d9c8"
    property string meta: "12:34 · sonnet"
    property string body: "안녕하세요. **마크다운**도 보여요."
    property bool isBoosted: false
    property string emoticonSource: ""
    property string replyText: ""
    property int maxBubbleWidth: Math.max(240, width * 0.68)

    property alias bodyText: bodyText
    property alias bubbleArea: bubbleArea
    property alias replyButton: replyButton
    property alias copyButton: copyButton
    property alias reactionRepeater: reactionRepeater

    implicitWidth: 600
    implicitHeight: column.implicitHeight + 10

    HoverHandler {
        id: rowHover
    }

    Avatar {
        x: 16
        y: 5
        visible: !root.isUser
        source: root.avatarSource
        backgroundColor: root.avatarColor
    }

    ColumnLayout {
        id: column
        x: root.isUser ? 16 : 70
        y: 5
        width: root.width - x - 16
        spacing: 3

        RowLayout {
            Layout.alignment: root.isUser ? Qt.AlignRight : Qt.AlignLeft
            layoutDirection: root.isUser ? Qt.RightToLeft : Qt.LeftToRight
            spacing: 6

            Text {
                visible: !root.isUser
                text: root.authorName
                color: root.authorColor
                font.pointSize: Theme.fontSmall
                font.bold: true
            }

            Text {
                text: root.meta
                color: Theme.muted
                font.pointSize: Theme.fontTiny
            }

            Row {
                opacity: rowHover.hovered ? 1 : 0

                IconButton {
                    id: replyButton
                    implicitWidth: 22
                    implicitHeight: 22
                    icon.source: "../../../Res/Icons/reply.svg"
                    icon.width: 13
                    icon.height: 13
                    icon.color: Theme.muted
                    tip: qsTr("message.reply")
                }

                IconButton {
                    id: copyButton
                    implicitWidth: 22
                    implicitHeight: 22
                    icon.source: "../../../Res/Icons/copy.svg"
                    icon.width: 13
                    icon.height: 13
                    icon.color: Theme.muted
                    tip: qsTr("message.copy")
                }
            }
        }

        Rectangle {
            Layout.alignment: root.isUser ? Qt.AlignRight : Qt.AlignLeft
            implicitWidth: replyLabel.width + 19
            implicitHeight: replyLabel.height + 6
            visible: root.replyText !== ""
            radius: 6
            color: Theme.accentSoft

            Rectangle {
                width: 3
                height: parent.height
                color: Theme.lineStrong
            }

            Text {
                id: replyLabel
                x: 11
                y: 3
                width: Math.min(implicitWidth, root.maxBubbleWidth - 19)
                text: root.replyText
                wrapMode: Text.Wrap
                color: Theme.muted
                font.pointSize: Theme.fontTiny
            }
        }

        Rectangle {
            Layout.alignment: root.isUser ? Qt.AlignRight : Qt.AlignLeft
            implicitWidth: emoticon.visible ? emoticon.width : bodyText.width + 24
            implicitHeight: emoticon.visible ? emoticon.height : bodyText.height + 16
            radius: 14
            color: emoticon.visible ? "transparent" : root.isUser ? Theme.accent : Theme.surface
            border.width: emoticon.visible ? 0 : 1
            border.color: root.isBoosted ? Theme.boost : root.isUser ? Theme.accent : Theme.line

            Image {
                id: emoticon
                width: 100
                height: 100
                visible: root.emoticonSource !== ""
                source: root.emoticonSource
                sourceSize.width: 200
                sourceSize.height: 200
                fillMode: Image.PreserveAspectFit
                mipmap: true
            }

            TextEdit {
                id: bodyText
                x: 12
                y: 8
                width: Math.min(implicitWidth, root.maxBubbleWidth - 24)
                visible: !emoticon.visible
                text: root.body
                textFormat: root.isUser ? TextEdit.PlainText : TextEdit.MarkdownText
                wrapMode: TextEdit.Wrap
                readOnly: true
                selectByMouse: true
                color: root.isUser ? Theme.accentInk : Theme.ink
                selectionColor: root.isUser ? Theme.muted : Theme.accent
                selectedTextColor: Theme.accentInk
                font.pointSize: Theme.fontBase
            }

            MouseArea {
                id: bubbleArea
                anchors.fill: parent
                acceptedButtons: Qt.RightButton
                cursorShape: bodyText.hoveredLink !== "" ? Qt.PointingHandCursor : bodyText.visible ? Qt.IBeamCursor : Qt.ArrowCursor
            }
        }

        Row {
            Layout.alignment: root.isUser ? Qt.AlignRight : Qt.AlignLeft
            visible: reactionRepeater.count > 0
            spacing: 4

            Repeater {
                id: reactionRepeater
                model: 0

                ReactionPill {}
            }
        }
    }
}
