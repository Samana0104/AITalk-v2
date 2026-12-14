import QtQuick
import QtQuick.Controls
import AITalk_v2

// isPrimary: 강조 버튼, isFlat: 글자만 있는 버튼
Button {
    id: root

    property bool isPrimary: false
    property bool isFlat: false
    property int cornerRadius: 8
    property color textColor: !enabled ? Theme.muted : isPrimary ? Theme.accentInk : isFlat && !hovered ? Theme.muted : Theme.ink

    topPadding: 5
    bottomPadding: 5
    leftPadding: isFlat ? 6 : 12
    rightPadding: isFlat ? 6 : 12
    spacing: 5
    font.pointSize: Theme.fontSmall
    icon.width: 13
    icon.height: 13
    icon.color: textColor
    palette.buttonText: textColor

    background: Rectangle {
        radius: root.cornerRadius
        border.width: root.isFlat ? 0 : 1
        border.color: root.isPrimary && root.enabled ? Theme.accent : Theme.lineStrong
        color: root.isFlat ? "transparent" : root.isPrimary ? (root.enabled ? Theme.accent : Theme.lineStrong) : root.hovered ? Theme.hover : Theme.surface
    }
}
