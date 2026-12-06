pragma ComponentBehavior: Bound

import QtQuick

// 프레임 없는 창의 가장자리를 잡아 크기를 바꾼다.
Item {
    id: root

    readonly property int gripSize: 5

    Repeater {
        // 모서리가 변보다 위에 오도록 뒤에 둔다.
        model: [Qt.LeftEdge, Qt.RightEdge, Qt.TopEdge, Qt.BottomEdge,
            Qt.LeftEdge | Qt.TopEdge, Qt.RightEdge | Qt.BottomEdge, Qt.RightEdge | Qt.TopEdge, Qt.LeftEdge | Qt.BottomEdge]

        MouseArea {
            required property int modelData
            readonly property bool isLeft: (modelData & Qt.LeftEdge) !== 0
            readonly property bool isRight: (modelData & Qt.RightEdge) !== 0
            readonly property bool isTop: (modelData & Qt.TopEdge) !== 0
            readonly property bool isBottom: (modelData & Qt.BottomEdge) !== 0
            readonly property bool isSide: isLeft || isRight
            readonly property bool isFlat: isTop || isBottom

            x: isRight ? root.width - width : 0
            y: isBottom ? root.height - height : 0
            width: isSide ? root.gripSize : root.width
            height: isFlat ? root.gripSize : root.height
            cursorShape: !isFlat ? Qt.SizeHorCursor : !isSide ? Qt.SizeVerCursor : isLeft === isTop ? Qt.SizeFDiagCursor : Qt.SizeBDiagCursor
            onPressed: root.Window.window.startSystemResize(modelData)
        }
    }
}
