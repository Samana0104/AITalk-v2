import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import "../Common"

Item {
    id: root

    property string summary: "doctor.summary"
    property string installText: "doctor.allFound"
    property alias checkList: checkList
    property alias recheckButton: recheckButton
    property alias okButton: okButton

    implicitWidth: 740
    implicitHeight: 400

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        Text {
            Layout.fillWidth: true
            text: root.summary
            wrapMode: Text.Wrap
            color: Theme.muted
            font.pointSize: Theme.fontSmall
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 8
            color: Theme.surface
            border.color: Theme.line

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 4
                spacing: 0

                DoctorRow {
                    Layout.fillWidth: true
                    isHeader: true
                    name: qsTr("doctor.colMember")
                    cli: "CLI"
                    statusText: qsTr("doctor.colStatus")
                    version: qsTr("doctor.colVersion")
                    path: qsTr("doctor.colPath")
                }

                ListView {
                    id: checkList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: 3

                    delegate: DoctorRow {
                        width: ListView.view.width
                    }
                }
            }
        }

        Text {
            Layout.fillWidth: true
            text: qsTr("doctor.installHeader")
            wrapMode: Text.Wrap
            color: Theme.ink
            font.pointSize: Theme.fontSmall
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.preferredHeight: 110

            TextArea {
                text: root.installText
                textFormat: TextArea.PlainText
                wrapMode: TextArea.Wrap
                readOnly: true
                selectByMouse: true
                font.family: "Consolas"
                font.pointSize: Theme.fontSmall

                background: Rectangle {
                    radius: 8
                    color: Theme.accentSoft
                    border.color: Theme.line
                }
            }
        }

        RowLayout {
            Layout.alignment: Qt.AlignRight
            spacing: 8

            AppButton {
                id: recheckButton
                text: qsTr("doctor.recheck")
            }

            AppButton {
                id: okButton
                isPrimary: true
                text: qsTr("common.ok")
            }
        }
    }
}
