import QtQuick
import AITalk_v2

// Qt Design Studio 미리보기용 창. 실제 앱은 Src/Ui/Qml/Main.qml 이 띄운다.
Window {
    width: mainScreen.width
    height: mainScreen.height

    visible: true
    title: "AITalk_v2"

    MainScreen {
        id: mainScreen

        anchors.centerIn: parent
    }
}
