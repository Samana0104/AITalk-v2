import QtQuick
import AITalk_v2

// status: idle | reading | typing | offline | disabled | missing
Rectangle {
    id: root

    property string status: "idle"
    property bool isHollow: status === "disabled" || status === "missing"
    property color dotColor: status === "reading" ? "#f59e0b" : status === "typing" ? "#3b82f6" : status === "offline" ? "#ef4444" : isHollow ? "#a1a1aa" : "#22c55e"

    implicitWidth: 8
    implicitHeight: 8
    radius: 4
    color: isHollow ? "transparent" : dotColor
    border.width: isHollow ? 1 : 0
    border.color: dotColor
}
