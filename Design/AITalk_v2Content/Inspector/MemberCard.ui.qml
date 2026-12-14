import QtQuick
import QtQuick.Layouts
import AITalk_v2
import "../Common"

// 오른쪽 패널의 멤버 상태 카드
Rectangle {
    id: root

    property string name: "Claude"
    property string avatarSource: "../../../Res/Avatars/claude.png"
    property color avatarColor: "#f7d9c8"
    property string status: "idle"
    property string statusText: "status.idle"
    property string modelName: "sonnet"
    property string statsText: "member.noCalls"
    property string lastError: ""

    implicitWidth: 260
    implicitHeight: row.implicitHeight + 20
    radius: 12
    color: Theme.surface
    border.color: Theme.line

    RowLayout {
        id: row
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 10
        spacing: 10

        Avatar {
            Layout.alignment: Qt.AlignTop
            size: 34
            source: root.avatarSource
            backgroundColor: root.avatarColor
        }

        ColumnLayout {
            spacing: 2

            RowLayout {
                spacing: 6

                Text {
                    text: root.name
                    color: Theme.ink
                    font.pointSize: Theme.fontBase
                    font.bold: true
                }

                StatusDot {
                    status: root.status
                }

                Text {
                    Layout.fillWidth: true
                    text: root.statusText
                    elide: Text.ElideRight
                    color: Theme.muted
                    font.pointSize: Theme.fontTiny
                }
            }

            Text {
                Layout.fillWidth: true
                text: root.modelName
                wrapMode: Text.Wrap
                color: Theme.muted
                font.pointSize: Theme.fontTiny
            }

            Text {
                Layout.fillWidth: true
                text: root.statsText
                wrapMode: Text.Wrap
                color: Theme.muted
                font.pointSize: Theme.fontTiny
            }

            Text {
                Layout.fillWidth: true
                visible: root.lastError !== ""
                text: root.lastError
                wrapMode: Text.Wrap
                textFormat: Text.PlainText
                maximumLineCount: 4
                elide: Text.ElideRight
                color: Theme.danger
                font.pointSize: Theme.fontTiny
            }
        }
    }
}
