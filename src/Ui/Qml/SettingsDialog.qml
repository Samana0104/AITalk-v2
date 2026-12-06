pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import AITalk
import AITalk_v2Content

AppDialog {
    id: root

    required property AApplication app

    readonly property list<var> speedOptions: [
        { text: qsTr("speed.slow"), value: "slow" },
        { text: qsTr("speed.normal"), value: "normal" },
        { text: qsTr("speed.fast"), value: "fast" }
    ]
    readonly property list<var> boostOptions: [
        { text: qsTr("boost.auto"), value: "auto" },
        { text: qsTr("boost.manual"), value: "manual" },
        { text: qsTr("boost.off"), value: "off" }
    ]
    readonly property list<var> themeOptions: [
        { text: qsTr("theme.light"), value: "light" },
        { text: qsTr("theme.dark"), value: "dark" }
    ]

    // memberId 를 주면 에이전트 탭의 그 멤버 자리에서 연다.
    function openFor(memberId: string) {
        load();
        form.tabBar.currentIndex = memberId === "" ? 0 : 1;
        open();
        if (memberId !== "") {
            Qt.callLater(focusAgent, memberId);
        }
    }

    function focusAgent(memberId: string) {
        for (let i = 0; i < form.agentRepeater.count; ++i) {
            const item = form.agentRepeater.itemAt(i) as AgentFields;
            if (item.memberId === memberId) {
                const flickable = form.agentScroll.contentItem as Flickable;
                flickable.contentY = Math.max(0, Math.min(item.y, flickable.contentHeight - flickable.height));
                item.modelField.forceActiveFocus();
            }
        }
    }

    function selectValue(box: ComboBox, options: var, value: string) {
        box.model = options;
        box.currentIndex = Math.max(0, options.findIndex(option => option.value === value));
    }

    function load() {
        const config = app.config;
        form.userNameField.text = config.userName;
        form.roomNameField.text = config.defaultRoomName;
        selectValue(form.speedBox, speedOptions, config.speed);
        selectValue(form.boostBox, boostOptions, config.boost.mode);
        form.autoSleepBox.value = config.autoSleepMinutes;
        form.maxInFlightBox.value = config.maxInFlight;
        form.historyBox.value = config.historyForPrompt;
        form.turnTimeoutBox.value = config.turnTimeoutSec;
        form.sparkCheck.checked = config.spark.enabled;

        for (let i = 0; i < form.agentRepeater.count; ++i) {
            const item = form.agentRepeater.itemAt(i) as AgentFields;
            const agent = config.agents[item.memberId];
            item.modelField.text = agent.model;
            item.effortBox.editText = agent.effort;
            item.boostModelField.text = agent.boost.model;
            item.boostEffortBox.editText = agent.boost.effort;
            item.pathField.text = config.bins[item.cli];
            item.detectedPath = app.GetAgentSummary(item.memberId).cliPath;
        }

        selectValue(form.languageBox, app.GetLanguageOptions(), app.GetSelectedLanguage());
        selectValue(form.themeBox, themeOptions, config.ui.theme);
        form.fontSizeBox.value = config.ui.fontSize;
        form.closeToTrayCheck.checked = config.ui.closeToTray;
    }

    function save() {
        const config = app.config; // 화면에 없는 값은 그대로 둔다
        config.userName = form.userNameField.text.trim();
        config.defaultRoomName = form.roomNameField.text.trim();
        config.speed = form.speedBox.currentValue;
        config.boost.mode = form.boostBox.currentValue;
        config.autoSleepMinutes = form.autoSleepBox.value;
        config.maxInFlight = form.maxInFlightBox.value;
        config.historyForPrompt = form.historyBox.value;
        config.turnTimeoutSec = form.turnTimeoutBox.value;
        config.spark.enabled = form.sparkCheck.checked;

        for (let i = 0; i < form.agentRepeater.count; ++i) {
            const item = form.agentRepeater.itemAt(i) as AgentFields;
            const agent = config.agents[item.memberId];
            agent.model = item.modelField.text.trim();
            agent.effort = item.effortBox.editText.trim();
            agent.boost.model = item.boostModelField.text.trim();
            agent.boost.effort = item.boostEffortBox.editText.trim();
            config.bins[item.cli] = item.pathField.text.trim();
        }

        config.ui.language = form.languageBox.currentValue;
        config.ui.theme = form.themeBox.currentValue;
        config.ui.fontSize = form.fontSizeBox.value;
        config.ui.closeToTray = form.closeToTrayCheck.checked;
        app.SaveConfig(config);
    }

    title: qsTr("settings.title")
    width: 660
    height: Math.min(640, parent ? parent.height - 40 : 640)
    onAccepted: save()

    contentItem: SettingsForm {
        id: form

        saveButton.onClicked: root.accept()
        cancelButton.onClicked: root.reject()
        agentRepeater.model: root.app.members
        agentRepeater.delegate: AgentFields {}
    }

    component AgentFields: AgentSettings {
        id: fields

        required property string memberId
        required name

        Layout.fillWidth: true
        cli: root.app.GetAgentSummary(memberId).cli
        browseButton.onClicked: {
            pathDialog.field = fields.pathField;
            pathDialog.open();
        }
    }

    FileDialog {
        id: pathDialog

        property TextField field

        title: qsTr("settings.pickBin")
        onAccepted: field.text = root.app.ToLocalPath(selectedFile)
    }
}
