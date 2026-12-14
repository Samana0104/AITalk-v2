import QtQuick
import QtQuick.Effects
import AITalk_v2

// 모서리가 둥근 프로필 그림
Item {
    id: root

    property string source: "../../../Res/Avatars/claude.png"
    property color backgroundColor: "#f7d9c8"
    property int size: 44

    implicitWidth: size
    implicitHeight: size

    Rectangle {
        id: picture
        anchors.fill: parent
        color: root.backgroundColor
        visible: false
        layer.enabled: true

        Image {
            anchors.fill: parent
            source: root.source
            sourceSize.width: root.size * 2
            sourceSize.height: root.size * 2
            fillMode: Image.PreserveAspectCrop
            mipmap: true
        }
    }

    Rectangle {
        id: mask
        anchors.fill: parent
        radius: root.size * 0.32
        visible: false
        layer.enabled: true
    }

    MultiEffect {
        anchors.fill: parent
        source: picture
        maskEnabled: true
        maskSource: mask
        maskThresholdMin: 0.5
        maskSpreadAtMin: 1
    }
}
