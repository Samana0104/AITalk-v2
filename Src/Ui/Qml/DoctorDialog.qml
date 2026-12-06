pragma ComponentBehavior: Bound

import QtQuick
import AITalk
import AITalk_v2Content

AppDialog {
    id: root

    required property AApplication app

    title: qsTr("doctor.title")
    width: 780
    height: 460
    onOpened: app.doctor.RunChecks()

    contentItem: DoctorForm {
        summary: root.app.doctor.summary
        installText: root.app.doctor.installText
        checkList.model: root.app.doctor
        checkList.delegate: DoctorRow {
            required name
            required cli
            required statusText
            required version
            required path

            width: ListView.view.width
        }
        recheckButton.onClicked: root.app.doctor.RunChecks()
        okButton.onClicked: root.close()
    }
}
