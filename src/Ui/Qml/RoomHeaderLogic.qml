pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import AITalk
import AITalk_v2Content

// 방 헤더의 동작: 이름 바꾸기, 켜기, 속도, 진심모드, 참가자 메뉴
Item {
    id: root

    required property AApplication app
    required property RoomHeader form
    readonly property ARoomController room: app.room

    signal agentSettingsRequested(string memberId)

    readonly property list<var> speedOptions: [
        { text: qsTr("speed.slow"), value: "slow" },
        { text: qsTr("room.speedNormal"), value: "normal" },
        { text: qsTr("speed.fast"), value: "fast" }
    ]
    readonly property list<var> boostOptions: [
        { text: qsTr("room.boostAuto"), value: "auto" },
        { text: qsTr("room.boostManual"), value: "manual" },
        { text: qsTr("room.boostOff"), value: "off" }
    ]

    function findOption(options: var, value: string): int {
        return Math.max(0, options.findIndex(option => option.value === value));
    }

    function selectOptions() {
        form.speedBox.currentIndex = findOption(speedOptions, room.speed);
        form.boostBox.currentIndex = findOption(boostOptions, room.boostMode);
    }

    function commitRename() {
        if (!form.isRenaming) {
            return;
        }
        form.isRenaming = false;
        const title = form.titleField.text.trim();
        if (title !== "") {
            room.title = title;
        }
    }

    Component.onCompleted: {
        form.speedBox.model = speedOptions;
        form.boostBox.model = boostOptions;
        selectOptions();
        form.chipRepeater.model = null;
        form.chipRepeater.delegate = chipDelegate;
        form.chipRepeater.model = app.members;
    }

    Binding {
        target: root.form
        property: "title"
        value: root.room.title
    }

    Binding {
        target: root.form
        property: "isRunning"
        value: root.room.isRunning
    }

    Binding {
        target: root.form
        property: "isSleeping"
        value: root.room.isSleeping
    }

    Connections {
        target: root.room

        function onRoomChanged() {
            root.selectOptions();
        }
    }

    Connections {
        target: root.form.titleArea

        function onDoubleClicked() {
            root.form.titleField.text = root.room.title;
            root.form.isRenaming = true;
            root.form.titleField.selectAll();
            root.form.titleField.forceActiveFocus();
        }
    }

    Connections {
        target: root.form.titleField

        function onEditingFinished() {
            root.commitRename();
        }
    }

    Connections {
        target: root.form.powerButton

        function onClicked() {
            root.room.isRunning = !root.room.isRunning;
        }
    }

    Connections {
        target: root.form.speedBox

        function onActivated(index: int) {
            root.room.speed = root.speedOptions[index].value;
        }
    }

    Connections {
        target: root.form.boostBox

        function onActivated(index: int) {
            root.room.boostMode = root.boostOptions[index].value;
        }
    }

    Component {
        id: chipDelegate

        AgentChip {
            id: chip

            required property string memberId
            required property string statusText
            required property string modelName
            required name
            required avatarSource
            required avatarColor
            required status
            required isBoosting

            isCompact: root.form.isCompact
            tip: agentMenu.visible ? "" : statusText + "\n" + modelName
            onClicked: {
                agentMenu.memberId = memberId;
                agentMenu.summary = root.app.GetAgentSummary(memberId);
                agentMenu.isJoined = root.room.IsMemberEnabled(memberId);
                agentMenu.popup(chip, 0, chip.height + 4);
            }
        }
    }

    AppMenu {
        id: agentMenu

        property string memberId
        property var summary: ({})
        property bool isJoined: false

        width: 300

        AppMenuItem {
            checkable: true
            checked: agentMenu.isJoined
            enabled: Boolean(agentMenu.summary.cliPath)
            text: qsTr("agentMenu.join").arg(agentMenu.summary.name ?? "")
            onTriggered: root.room.SetMemberEnabled(agentMenu.memberId, !agentMenu.isJoined)
        }

        MenuSeparator {}

        InfoMenuItem {
            text: qsTr("agentMenu.model").arg(agentMenu.summary.model ?? "")
        }

        InfoMenuItem {
            visible: Boolean(agentMenu.summary.boostModel)
            text: qsTr("agentMenu.boost").arg(agentMenu.summary.boostModel ?? "")
        }

        InfoMenuItem {
            text: agentMenu.summary.cliPath ? qsTr("agentMenu.cli").arg(agentMenu.summary.cliPath) : qsTr("agentMenu.noCli")
        }

        InfoMenuItem {
            visible: Boolean(agentMenu.summary.lastError)
            text: qsTr("agentMenu.lastError").arg(agentMenu.summary.lastError ?? "")
        }

        MenuSeparator {}

        AppMenuItem {
            text: qsTr("agentMenu.settings")
            onTriggered: root.agentSettingsRequested(agentMenu.memberId)
        }
    }

    // 누를 수 없는 안내 줄
    component InfoMenuItem: AppMenuItem {
        enabled: false
    }
}
