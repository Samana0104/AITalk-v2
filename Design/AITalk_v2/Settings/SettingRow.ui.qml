import QtQuick
import QtQuick.Layouts
import "../Common"

// 설정 한 줄: 왼쪽 이름 + 오른쪽 입력칸, 필요하면 아래에 설명
Item {
    id: root

    property string label: "settings.userName"
    property string hint: ""
    default property alias content: field.data

    implicitWidth: 560
    implicitHeight: column.implicitHeight

    ColumnLayout {
        id: column
        width: root.width
        spacing: 3

        RowLayout {
            spacing: 10

            Text {
                Layout.preferredWidth: 150
                text: root.label
                wrapMode: Text.Wrap
                color: Theme.ink
                font.pointSize: Theme.fontBase
            }

            RowLayout {
                id: field
                Layout.fillWidth: true
                spacing: 6
            }
        }

        Text {
            Layout.fillWidth: true
            Layout.leftMargin: 160
            visible: root.hint !== ""
            text: root.hint
            wrapMode: Text.Wrap
            color: Theme.muted
            font.pointSize: Theme.fontSmall
        }
    }
}
