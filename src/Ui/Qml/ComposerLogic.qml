pragma ComponentBehavior: Bound

import QtQuick
import AITalk
import AITalk_v2Content

// 입력창의 동작: 보내기, 인용 답장, @멘션 자동완성
Item {
    id: root

    required property AApplication app
    required property Composer form

    property real replyTo: 0
    property var mentions: []
    property int mentionIndex: 0

    signal sent()

    function startReply(messageId: real) {
        const preview = app.messages.GetReplyPreview(messageId);
        if (!preview.author) {
            return;
        }
        replyTo = messageId;
        form.replyAuthor = preview.author;
        form.replyExcerpt = preview.excerpt;
        form.input.forceActiveFocus();
    }

    function clearReply() {
        replyTo = 0;
        form.replyAuthor = "";
        form.replyExcerpt = "";
    }

    function send() {
        InputMethod.commit(); // 조합 중인 한글까지 보낸다
        const text = form.input.text.trim();
        if (text === "") {
            return;
        }
        app.room.SendText(text, replyTo);
        form.input.clear();
        clearReply();
        sent();
    }

    function updateMentions() {
        const typed = form.input.text.slice(0, form.input.cursorPosition) + form.input.preeditText;
        const match = form.input.activeFocus ? typed.match(/@([^\s@]*)$/) : null;
        mentions = match ? app.members.FindMentions(match[1]) : [];
        mentionIndex = 0;
    }

    function acceptMention(name: string) {
        InputMethod.commit();
        const end = form.input.cursorPosition;
        const start = form.input.text.lastIndexOf("@", end - 1);
        if (start >= 0) {
            form.input.remove(start, end);
            form.input.insert(start, "@" + name + " ");
        }
        mentions = [];
    }

    Component.onCompleted: {
        form.mentionRepeater.delegate = mentionDelegate;
        form.input.Keys.forwardTo = [root];
        form.input.forceActiveFocus();
    }

    // 입력칸이 처리하기 전에 먼저 받는다.
    Keys.onPressed: event => {
        const isEnter = event.key === Qt.Key_Return || event.key === Qt.Key_Enter;
        if (mentions.length > 0) {
            if (event.key === Qt.Key_Up || event.key === Qt.Key_Down) {
                const step = event.key === Qt.Key_Down ? 1 : mentions.length - 1;
                mentionIndex = (mentionIndex + step) % mentions.length;
                event.accepted = true;
                return;
            }
            if (isEnter || event.key === Qt.Key_Tab) {
                acceptMention(mentions[mentionIndex].name);
                event.accepted = true;
                return;
            }
            if (event.key === Qt.Key_Escape) {
                mentions = [];
                event.accepted = true;
                return;
            }
        }
        if (isEnter && !(event.modifiers & Qt.ShiftModifier)) {
            send();
            event.accepted = true;
        }
    }

    Binding {
        target: root.form
        property: "isRoomRunning"
        value: root.app.room.isRunning
    }

    Binding {
        target: root.form.mentionRepeater
        property: "model"
        value: root.mentions
    }

    Connections {
        target: root.form.input

        function onTextChanged() {
            root.updateMentions();
        }

        function onPreeditTextChanged() {
            root.updateMentions();
        }

        function onCursorPositionChanged() {
            root.updateMentions();
        }

        function onActiveFocusChanged() {
            root.updateMentions();
        }
    }

    Connections {
        target: root.form.sendButton

        function onClicked() {
            root.send();
        }
    }

    Connections {
        target: root.form.clearReplyButton

        function onClicked() {
            root.clearReply();
        }
    }

    Connections {
        target: root.app.room

        function onSessionChanged() {
            root.clearReply();
            root.form.input.forceActiveFocus();
        }
    }

    Component {
        id: mentionDelegate

        MentionItem {
            required property var modelData
            required property int index

            name: modelData.name
            avatarSource: modelData.avatarSource
            avatarColor: modelData.avatarColor
            isCurrent: index === root.mentionIndex
            onClicked: root.acceptMention(name)
        }
    }
}
