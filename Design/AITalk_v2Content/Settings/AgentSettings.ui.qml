import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import "../Common"

// 설정 → 에이전트 탭의 멤버 한 명
Rectangle {
    id: root

    property string name: "Claude"
    property string cli: "claude"
    property string detectedPath: ""

    property alias modelField: modelField
    property alias effortBox: effortBox
    property alias boostModelField: boostModelField
    property alias boostEffortBox: boostEffortBox
    property alias pathField: pathField
    property alias browseButton: browseButton

    implicitWidth: 560
    implicitHeight: column.implicitHeight + 24
    radius: 10
    color: Theme.surface
    border.color: Theme.line

    ColumnLayout {
        id: column
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 12
        spacing: 8

        Text {
            text: root.name + "  ·  " + root.cli + " CLI"
            color: Theme.ink
            font.pointSize: Theme.fontBase
            font.bold: true
        }

        SettingRow {
            Layout.fillWidth: true
            label: qsTr("settings.model")

            AppTextField {
                id: modelField
                Layout.fillWidth: true
            }
        }

        SettingRow {
            Layout.fillWidth: true
            label: "effort"

            AppComboBox {
                id: effortBox
                Layout.fillWidth: true
                editable: true
                model: ["", "low", "medium", "high", "xhigh", "max"]
                tip: qsTr("settings.effortHint")
            }
        }

        SettingRow {
            Layout.fillWidth: true
            label: qsTr("settings.boostModel")

            AppTextField {
                id: boostModelField
                Layout.fillWidth: true
                placeholderText: qsTr("settings.sameModel")
            }
        }

        SettingRow {
            Layout.fillWidth: true
            label: qsTr("settings.boostEffort")

            AppComboBox {
                id: boostEffortBox
                Layout.fillWidth: true
                editable: true
                model: ["", "low", "medium", "high", "xhigh", "max"]
                tip: qsTr("settings.effortHint")
            }
        }

        SettingRow {
            Layout.fillWidth: true
            label: qsTr("settings.binPath")

            AppTextField {
                id: pathField
                Layout.fillWidth: true
                placeholderText: root.detectedPath === "" ? qsTr("settings.binNotFound") : qsTr("settings.binAuto").arg(root.detectedPath)
            }

            AppButton {
                id: browseButton
                text: qsTr("common.browse")
            }
        }
    }
}
