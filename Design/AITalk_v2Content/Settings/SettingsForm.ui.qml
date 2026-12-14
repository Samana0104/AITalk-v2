import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import "../Common"

Item {
    id: root

    property alias tabBar: tabBar
    property alias userNameField: userNameField
    property alias roomNameField: roomNameField
    property alias speedBox: speedBox
    property alias boostBox: boostBox
    property alias autoSleepBox: autoSleepBox
    property alias maxInFlightBox: maxInFlightBox
    property alias historyBox: historyBox
    property alias turnTimeoutBox: turnTimeoutBox
    property alias sparkCheck: sparkCheck
    property alias agentScroll: agentScroll
    property alias agentRepeater: agentRepeater
    property alias languageBox: languageBox
    property alias themeBox: themeBox
    property alias fontSizeBox: fontSizeBox
    property alias closeToTrayCheck: closeToTrayCheck
    property alias saveButton: saveButton
    property alias cancelButton: cancelButton

    implicitWidth: 620
    implicitHeight: 560

    ColumnLayout {
        anchors.fill: parent
        spacing: 12

        TabBar {
            id: tabBar
            Layout.fillWidth: true
            background: null

            AppTabButton {
                text: qsTr("settings.tabGeneral")
            }

            AppTabButton {
                text: qsTr("settings.tabAgents")
            }

            AppTabButton {
                text: qsTr("settings.tabAppearance")
            }
        }

        StackLayout {
            currentIndex: tabBar.currentIndex

            ScrollView {
                id: generalScroll
                contentWidth: availableWidth

                ColumnLayout {
                    width: generalScroll.availableWidth - 12
                    spacing: 10

                    SettingRow {
                        Layout.fillWidth: true
                        label: qsTr("settings.userName")
                        hint: qsTr("settings.userNameHint")

                        AppTextField {
                            id: userNameField
                            Layout.fillWidth: true
                        }
                    }

                    SettingRow {
                        Layout.fillWidth: true
                        label: qsTr("settings.roomName")

                        AppTextField {
                            id: roomNameField
                            Layout.fillWidth: true
                        }
                    }

                    SettingRow {
                        Layout.fillWidth: true
                        label: qsTr("settings.roomSpeed")

                        AppComboBox {
                            id: speedBox
                            Layout.fillWidth: true
                            textRole: "text"
                            valueRole: "value"
                        }
                    }

                    SettingRow {
                        Layout.fillWidth: true
                        label: qsTr("settings.roomBoost")

                        AppComboBox {
                            id: boostBox
                            Layout.fillWidth: true
                            textRole: "text"
                            valueRole: "value"
                        }
                    }

                    SettingRow {
                        Layout.fillWidth: true
                        label: qsTr("settings.autoSleep")
                        hint: qsTr("settings.autoSleepHint")

                        AppSpinBox {
                            id: autoSleepBox
                            to: 600
                            editable: true
                        }

                        Text {
                            Layout.fillWidth: true
                            text: autoSleepBox.value === 0 ? qsTr("settings.neverSleep") : qsTr("unit.minutes")
                            color: Theme.muted
                        }
                    }

                    SettingRow {
                        Layout.fillWidth: true
                        label: qsTr("settings.maxInFlight")

                        AppSpinBox {
                            id: maxInFlightBox
                            from: 1
                            to: 4
                        }

                        Text {
                            Layout.fillWidth: true
                            text: qsTr("unit.members")
                            color: Theme.muted
                        }
                    }

                    SettingRow {
                        Layout.fillWidth: true
                        label: qsTr("settings.history")

                        AppSpinBox {
                            id: historyBox
                            from: 8
                            to: 200
                            editable: true
                        }

                        Text {
                            Layout.fillWidth: true
                            text: qsTr("unit.messages")
                            color: Theme.muted
                        }
                    }

                    SettingRow {
                        Layout.fillWidth: true
                        label: qsTr("settings.turnTimeout")

                        AppSpinBox {
                            id: turnTimeoutBox
                            from: 30
                            to: 900
                            editable: true
                        }

                        Text {
                            Layout.fillWidth: true
                            text: qsTr("unit.seconds")
                            color: Theme.muted
                        }
                    }

                    SettingRow {
                        Layout.fillWidth: true
                        label: qsTr("settings.spark")

                        CheckBox {
                            id: sparkCheck
                            text: qsTr("settings.sparkCheck")
                        }
                    }
                }
            }

            ScrollView {
                id: agentScroll
                contentWidth: availableWidth

                ColumnLayout {
                    width: agentScroll.availableWidth - 12
                    spacing: 10

                    Text {
                        Layout.fillWidth: true
                        text: qsTr("settings.agentsHint")
                        wrapMode: Text.Wrap
                        color: Theme.muted
                        font.pointSize: Theme.fontSmall
                    }

                    Repeater {
                        id: agentRepeater
                        model: 3

                        AgentSettings {
                            Layout.fillWidth: true
                        }
                    }
                }
            }

            ColumnLayout {
                spacing: 10

                SettingRow {
                    Layout.fillWidth: true
                    label: qsTr("settings.language")
                    hint: qsTr("settings.languageHint")

                    AppComboBox {
                        id: languageBox
                        Layout.fillWidth: true
                        textRole: "text"
                        valueRole: "value"
                    }
                }

                SettingRow {
                    Layout.fillWidth: true
                    label: qsTr("settings.theme")

                    AppComboBox {
                        id: themeBox
                        Layout.fillWidth: true
                        textRole: "text"
                        valueRole: "value"
                    }
                }

                SettingRow {
                    Layout.fillWidth: true
                    label: qsTr("settings.fontSize")

                    AppSpinBox {
                        id: fontSizeBox
                        from: 8
                        to: 18
                    }

                    Text {
                        Layout.fillWidth: true
                        text: "pt"
                        color: Theme.muted
                    }
                }

                SettingRow {
                    Layout.fillWidth: true
                    label: qsTr("settings.closeBehavior")

                    CheckBox {
                        id: closeToTrayCheck
                        text: qsTr("settings.closeToTray")
                    }
                }

                Item {
                    Layout.fillHeight: true
                }
            }
        }

        RowLayout {
            Layout.alignment: Qt.AlignRight
            spacing: 8

            AppButton {
                id: cancelButton
                text: qsTr("common.cancel")
            }

            AppButton {
                id: saveButton
                isPrimary: true
                text: qsTr("common.save")
            }
        }
    }
}
