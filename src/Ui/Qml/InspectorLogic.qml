pragma ComponentBehavior: Bound

import QtQuick
import AITalk
import AITalk_v2Content

// 오른쪽 패널의 동작: 멤버 상태 표시, 메모 읽고 쓰기
Item {
    id: root

    required property AApplication app
    required property InspectorPanel form

    property string savedNote: ""
    readonly property string memberId: form.noteMemberBox.currentValue ?? ""
    readonly property bool isNoteEdited: form.noteArea.text !== savedNote

    function loadNote() {
        form.noteArea.text = app.room.ReadNote(memberId);
        savedNote = form.noteArea.text;
    }

    onMemberIdChanged: loadNote()

    Component.onCompleted: {
        form.memberList.model = null;
        form.memberList.delegate = memberDelegate;
        form.memberList.model = app.members;
        form.noteMemberBox.model = app.members;
        form.noteMemberBox.currentIndex = 0;
    }

    Binding {
        target: root.form.saveNoteButton
        property: "enabled"
        value: root.isNoteEdited
    }

    Connections {
        target: root.form.saveNoteButton

        function onClicked() {
            root.savedNote = root.form.noteArea.text;
            root.app.room.WriteNote(root.memberId, root.savedNote);
        }
    }

    Connections {
        target: root.app.room

        function onSessionChanged() {
            root.loadNote();
        }

        // 멤버가 스스로 메모를 고쳤을 때. 편집 중인 글은 덮어쓰지 않는다.
        function onNoteChanged(memberId: string) {
            if (memberId === root.memberId && !root.isNoteEdited) {
                root.loadNote();
            }
        }
    }

    Component {
        id: memberDelegate

        MemberCard {
            required name
            required avatarSource
            required avatarColor
            required status
            required statusText
            required modelName
            required statsText
            required lastError

            width: ListView.view.width
        }
    }
}
