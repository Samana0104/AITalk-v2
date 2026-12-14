import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../Common"

ItemDelegate {
    id: root

    property string title: "AI 단톡방"
    property string preview: "Claude: 안녕하세요"
    property string timeText: "방금"
    property bool isCurrent: false

    implicitWidth: 240
    topPadding: 7
    bottomPadding: 7
    leftPadding: 10
    rightPadding: 10

    background: Rectangle {
        radius: 10
        color: root.isCurrent ? Theme.surface : root.hovered ? Theme.hover : "transparent"
    }

    contentItem: ColumnLayout {
        spacing: 1

        RowLayout {
            spacing: 6

            Text {
                Layout.fillWidth: true
                text: root.title
                elide: Text.ElideRight
                textFormat: Text.PlainText
                color: Theme.ink
                font.pointSize: Theme.fontBase
                font.bold: true
            }

            Text {
                text: root.timeText
                color: Theme.muted
                font.pointSize: Theme.fontTiny
            }
        }

        Text {
            Layout.fillWidth: true
            text: root.preview
            elide: Text.ElideRight
            textFormat: Text.PlainText
            color: Theme.muted
            font.pointSize: Theme.fontTiny
        }
    }
}
