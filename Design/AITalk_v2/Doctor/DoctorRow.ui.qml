import QtQuick
import QtQuick.Layouts
import "../Common"

Item {
    id: root

    property string name: "Claude"
    property string cli: "claude"
    property string statusText: "doctor.statusOk"
    property string version: "1.0.0"
    property string path: "C:/claude.exe"
    property bool isHeader: false

    implicitWidth: 720
    implicitHeight: row.implicitHeight + 12

    RowLayout {
        id: row
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        anchors.leftMargin: 8
        anchors.rightMargin: 8
        spacing: 10

        Text {
            Layout.preferredWidth: 80
            text: root.name
            color: Theme.ink
            font.bold: root.isHeader
            font.pointSize: Theme.fontSmall
        }

        Text {
            Layout.preferredWidth: 60
            text: root.cli
            color: Theme.ink
            font.bold: root.isHeader
            font.pointSize: Theme.fontSmall
        }

        Text {
            Layout.preferredWidth: 110
            text: root.statusText
            color: Theme.ink
            font.bold: root.isHeader
            font.pointSize: Theme.fontSmall
        }

        Text {
            Layout.preferredWidth: 80
            text: root.version
            elide: Text.ElideRight
            color: Theme.ink
            font.bold: root.isHeader
            font.pointSize: Theme.fontSmall
        }

        Text {
            Layout.fillWidth: true
            text: root.path
            elide: Text.ElideMiddle
            color: Theme.ink
            font.bold: root.isHeader
            font.pointSize: Theme.fontSmall
        }
    }
}
