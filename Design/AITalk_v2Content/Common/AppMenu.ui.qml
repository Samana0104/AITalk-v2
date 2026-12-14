import QtQuick
import QtQuick.Controls
import AITalk_v2

Menu {
    id: root

    padding: 4
    delegate: AppMenuItem {}

    background: Rectangle {
        implicitWidth: 188
        radius: 10
        color: Theme.surface
        border.color: Theme.lineStrong
    }
}
