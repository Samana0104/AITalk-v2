import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AITalk_v2
import "../Common"

// 오른쪽 패널: 멤버 상태 / 멤버가 스스로 적은 메모
Rectangle {
    id: root

    property alias memberList: memberList
    property alias noteMemberBox: noteMemberBox
    property alias noteArea: noteArea
    property alias saveNoteButton: saveNoteButton

    implicitWidth: 280
    implicitHeight: 760
    color: Theme.sidebar

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 8

        TabBar {
            id: tabBar
            Layout.fillWidth: true
            background: null

            AppTabButton {
                text: qsTr("inspector.tabMembers")
            }

            AppTabButton {
                text: qsTr("inspector.tabNotes")
            }
        }

        StackLayout {
            currentIndex: tabBar.currentIndex

            ListView {
                id: memberList
                clip: true
                spacing: 8
                boundsBehavior: Flickable.StopAtBounds
                model: 3

                delegate: MemberCard {
                    width: ListView.view.width
                }
            }

            ColumnLayout {
                spacing: 8

                AppComboBox {
                    id: noteMemberBox
                    Layout.fillWidth: true
                    textRole: "name"
                    valueRole: "memberId"
                }

                Text {
                    Layout.fillWidth: true
                    text: qsTr("inspector.notesHint")
                    wrapMode: Text.Wrap
                    color: Theme.muted
                    font.pointSize: Theme.fontSmall
                }

                ScrollView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    TextArea {
                        id: noteArea
                        wrapMode: TextArea.Wrap
                        textFormat: TextArea.PlainText
                        placeholderText: qsTr("inspector.notesEmpty")
                        font.pointSize: Theme.fontBase

                        background: Rectangle {
                            radius: 8
                            color: Theme.surface
                            border.color: noteArea.activeFocus ? Theme.accent : Theme.lineStrong
                        }
                    }
                }

                AppButton {
                    id: saveNoteButton
                    Layout.alignment: Qt.AlignRight
                    enabled: false
                    text: qsTr("inspector.saveNote")
                }
            }
        }
    }
}
