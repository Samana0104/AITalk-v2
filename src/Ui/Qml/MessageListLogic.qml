pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQml.Models
import AITalk
import AITalk_v2Content

// 대화 목록의 동작: 답장, 복사, 반응, 링크 열기, 새 메시지 따라가기
Item {
    id: root

    required property AApplication app
    required property ListView list
    required property Repeater typingRepeater

    readonly property list<string> quickReactions: ["👍", "😂", "❤️", "😮", "😢", "🔥"]

    signal replyRequested(real messageId)

    // 맨 아래를 보고 있을 때만 새 메시지를 따라간다. 사용자가 스크롤할 때만 바뀐다.
    property bool isFollowing: true

    function scrollToNewest() {
        isFollowing = true;
        Qt.callLater(list.positionViewAtBeginning); // 0번이 가장 최근 메시지다
    }

    function keepFollowing() {
        if (isFollowing) {
            scrollToNewest();
        }
    }

    Component.onCompleted: {
        list.model = null;
        list.delegate = messageChooser;
        list.model = app.messages;
        typingRepeater.model = null;
        typingRepeater.delegate = typingDelegate;
        typingRepeater.model = app.members;
    }

    Connections {
        target: root.list

        function onContentYChanged() {
            if (root.list.moving || root.list.ScrollBar.vertical.pressed) {
                root.isFollowing = root.list.atYEnd;
            }
        }

        function onMovementEnded() {
            root.isFollowing = root.list.atYEnd;
        }

        function onContentHeightChanged() {
            root.keepFollowing();
        }

        function onHeightChanged() {
            root.keepFollowing();
        }
    }

    Connections {
        target: root.app.messages

        function onModelReset() {
            root.scrollToNewest();
        }
    }

    DelegateChooser {
        id: messageChooser

        role: "isSystem"

        DelegateChoice {
            roleValue: true

            SystemNotice {
                required body
                required kind

                width: ListView.view.width
            }
        }

        DelegateChoice {
            roleValue: false

            MessageBubble {
                id: bubble

                required property real messageId
                required property var reactions
                required isUser
                required authorName
                required authorColor
                required avatarSource
                required avatarColor
                required meta
                required body
                required isBoosted
                required emoticonSource
                required replyText

                width: ListView.view.width
                replyButton.onClicked: root.replyRequested(messageId)
                copyButton.onClicked: root.app.messages.CopyMessage(messageId)
                bodyText.onLinkActivated: link => Qt.openUrlExternally(link)
                bubbleArea.onClicked: mouse => {
                    messageMenu.bubble = bubble;
                    messageMenu.messageId = bubble.messageId;
                    messageMenu.hasSelection = bubble.bodyText.selectedText !== "";
                    messageMenu.popup(bubble.bubbleArea, mouse.x, mouse.y);
                }
                reactionRepeater.model: reactions
                reactionRepeater.delegate: ReactionPill {
                    required property var modelData

                    emoji: modelData.emoji
                    count: modelData.count
                    names: modelData.names
                    isMine: modelData.isMine
                    onClicked: root.app.room.React(bubble.messageId, emoji)
                }
            }
        }
    }

    Component {
        id: typingDelegate

        TypingPill {
            required name
            required activityText

            visible: activityText !== ""
        }
    }

    AppMenu {
        id: messageMenu

        property MessageBubble bubble
        property real messageId
        property bool hasSelection: false

        AppMenuItem {
            text: qsTr("message.reply")
            onTriggered: root.replyRequested(messageMenu.messageId)
        }

        AppMenuItem {
            text: qsTr("message.copy")
            onTriggered: root.app.messages.CopyMessage(messageMenu.messageId)
        }

        AppMenuItem {
            visible: messageMenu.hasSelection
            text: qsTr("message.copySelection")
            onTriggered: messageMenu.bubble?.bodyText.copy()
        }

        AppMenu {
            title: qsTr("message.react")
            width: 90

            Repeater {
                model: root.quickReactions

                AppMenuItem {
                    required property string modelData

                    text: modelData
                    onTriggered: root.app.room.React(messageMenu.messageId, modelData)
                }
            }
        }
    }
}
