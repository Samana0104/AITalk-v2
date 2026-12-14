import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../Common"

// 가운데 채팅 영역
Rectangle {
    id: root

    property alias header: header
    property alias messageList: messageList
    property alias typingRepeater: typingRepeater
    property alias composer: composer

    implicitWidth: 700
    implicitHeight: 760
    color: Theme.page

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        RoomHeader {
            id: header
            Layout.fillWidth: true
        }

        ListView {
            id: messageList
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            // 0번이 가장 최근 메시지라서 아래에서 위로 쌓는다.
            verticalLayoutDirection: ListView.BottomToTop
            model: 3

            ScrollBar.vertical: ScrollBar {}

            // 위아래 여백. margin 으로 주면 맨 아래에 있는지 판정이 어긋난다.
            header: Item {
                implicitHeight: 12
            }

            footer: Item {
                implicitHeight: 12
            }

            delegate: MessageBubble {
                width: ListView.view.width
            }
        }

        Row {
            Layout.leftMargin: 20
            Layout.topMargin: 2
            spacing: 6

            Repeater {
                id: typingRepeater
                model: 1

                TypingPill {}
            }
        }

        Composer {
            id: composer
            Layout.fillWidth: true
        }
    }
}
