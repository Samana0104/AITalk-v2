pragma ComponentBehavior: Bound

import QtCore
import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import AITalk
import AITalk_v2
import AITalk_v2Content

// 메인 창. 모양은 Design 의 MainScreen 이 그리고, 여기서는 각 부분에 동작(*Logic.qml)을 붙인다.
ApplicationWindow {
    id: window

    required property AApplication app
    readonly property bool isMaximized: visibility === Window.Maximized || visibility === Window.FullScreen
    property bool isQuitting: false

    function showWindow() {
        if (uiState.isMaximized) {
            showMaximized();
        } else {
            showNormal();
        }
        raise();
        requestActivate();
    }

    function toggleMaximized() {
        if (isMaximized) {
            showNormal();
        } else {
            showMaximized();
        }
    }

    function saveUiState() {
        if (!isMaximized) {
            uiState.x = x;
            uiState.y = y;
            uiState.width = width;
            uiState.height = height;
        }
        uiState.isMaximized = isMaximized;
        uiState.splitter = mainScreen.splitView.saveState();
    }

    function restoreUiState() {
        width = uiState.width;
        height = uiState.height;
        // 모니터 구성이 바뀌어 제목 줄이 화면 밖으로 나가면 저장한 위치를 쓰지 않는다.
        const centerX = uiState.x + uiState.width / 2;
        const isOnScreen = Application.screens.some(s => centerX >= s.virtualX && centerX < s.virtualX + s.width
            && uiState.y >= s.virtualY && uiState.y < s.virtualY + s.height);
        if (uiState.isPlaced && isOnScreen) {
            x = uiState.x;
            y = uiState.y;
        }
        uiState.isPlaced = true;
        if (uiState.splitter) {
            mainScreen.splitView.restoreState(uiState.splitter);
        }
    }

    function quit() {
        isQuitting = true;
        Qt.quit();
    }

    function exportSession(sessionId: string) {
        exportDialog.sessionId = sessionId;
        exportDialog.selectedFile = app.GetExportUrl(sessionId);
        exportDialog.open();
    }

    width: 1240
    height: 800
    minimumWidth: 820
    minimumHeight: 520
    flags: Qt.Window | Qt.FramelessWindowHint
    title: Qt.application.name
    color: Theme.page
    font.pointSize: Theme.fontBase

    palette {
        window: Theme.surface
        windowText: Theme.ink
        base: Theme.surface
        text: Theme.ink
        button: Theme.surface
        buttonText: Theme.ink
        brightText: Theme.accentInk
        light: Theme.hover
        midlight: Theme.hover
        mid: Theme.lineStrong
        dark: Theme.muted
        highlight: Theme.accent
        highlightedText: Theme.accentInk
        placeholderText: Theme.muted
        toolTipBase: Theme.surface
        toolTipText: Theme.ink
        link: Theme.link
    }

    Component.onCompleted: {
        restoreUiState();
        showWindow();
    }

    onClosing: close => {
        saveUiState();
        if (isQuitting) {
            return;
        }
        if (app.config.ui.closeToTray && tray.available) {
            close.accepted = false;
            hide();
            tray.showStillRunning();
        } else {
            quit();
        }
    }

    Settings {
        id: uiState

        property int x
        property int y
        property int width: 1240
        property int height: 800
        property bool isPlaced: false
        property bool isMaximized: false
        property bool isInspectorVisible: true
        property var splitter

        location: window.app.uiSettingsUrl
        category: "quickWindow" // v1 의 window 그룹과 섞이지 않게 한다
    }

    Binding {
        target: Theme
        property: "isDark"
        value: window.app.config.ui.theme === "dark"
    }

    Binding {
        target: Theme
        property: "fontBase"
        value: window.app.config.ui.fontSize
    }

    // 링크 색과 파일 대화상자도 테마를 따라가게 한다.
    Binding {
        target: Application.styleHints
        property: "colorScheme"
        value: Theme.isDark ? Qt.Dark : Qt.Light
    }

    MainScreen {
        id: mainScreen

        anchors.fill: parent
        isMaximized: window.isMaximized
        inspectorPanel.visible: uiState.isInspectorVisible
        chatPanel.header.inspectorButton.isActive: uiState.isInspectorVisible
        chatPanel.header.inspectorButton.onClicked: uiState.isInspectorVisible = !uiState.isInspectorVisible
        chatPanel.header.exportButton.onClicked: window.exportSession(window.app.room.sessionId)

        titleBar.settingsButton.onClicked: settingsDialog.openFor("")
        titleBar.minimizeButton.onClicked: window.showMinimized()
        titleBar.maximizeButton.onClicked: window.toggleMaximized()
        titleBar.closeButton.onClicked: window.close()
        titleBar.dragArea.onDoubleClicked: window.toggleMaximized()
        titleBar.dragArea.onPositionChanged: window.startSystemMove()
    }

    SessionPanelLogic {
        app: window.app
        form: mainScreen.sessionPanel
        onExportRequested: sessionId => window.exportSession(sessionId)
        onDoctorRequested: doctorDialog.open()
    }

    RoomHeaderLogic {
        app: window.app
        form: mainScreen.chatPanel.header
        onAgentSettingsRequested: memberId => settingsDialog.openFor(memberId)
    }

    MessageListLogic {
        id: messageList

        app: window.app
        list: mainScreen.chatPanel.messageList
        typingRepeater: mainScreen.chatPanel.typingRepeater
        onReplyRequested: messageId => composer.startReply(messageId)
    }

    ComposerLogic {
        id: composer

        app: window.app
        form: mainScreen.chatPanel.composer
        onSent: messageList.scrollToNewest()
    }

    InspectorLogic {
        app: window.app
        form: mainScreen.inspectorPanel
    }

    ResizeFrame {
        anchors.fill: parent
        visible: !window.isMaximized
    }

    Toast {
        id: toast

        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 90
        maxWidth: window.width - 80
        opacity: toastTimer.running ? 1 : 0
        visible: opacity > 0

        Behavior on opacity {
            NumberAnimation {
                duration: 150
            }
        }

        Timer {
            id: toastTimer

            interval: 2600
        }
    }

    Connections {
        target: window.app

        function onToastRequested(text: string) {
            toast.message = text;
            toastTimer.restart();
        }
    }

    SettingsDialog {
        id: settingsDialog

        app: window.app
    }

    DoctorDialog {
        id: doctorDialog

        app: window.app
    }

    FileDialog {
        id: exportDialog

        property string sessionId

        title: qsTr("common.exportMarkdown")
        fileMode: FileDialog.SaveFile
        nameFilters: ["Markdown (*.md)"]
        defaultSuffix: "md"
        onAccepted: window.app.ExportSession(sessionId, selectedFile)
    }

    TrayIcon {
        id: tray

        app: window.app
        onOpenRequested: window.showWindow()
        onQuitRequested: window.quit()
    }
}
