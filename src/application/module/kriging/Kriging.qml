import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.2

import piper.Kriging 1.0
import Piper 1.0
import VtkQuick 1.0



ModuleLayout
{
    id: root
    anchors.fill: parent

    Kriging
    {
        id: myKriging
    }
    Component.onCompleted:
    {
        visible = true;
    }


    Action {
        id: applyKriging
        text: "ApplyKriging"
        shortcut: StandardKey.Refresh
        onTriggered: {
            if (myKriging.doKriging()===true) {
                myModelValidator.open()
            }
        }
    }
    Action {
        id: loadCtrlPtSrcAction
        text: qsTr("Load CtrlPtSrc")
        tooltip: qsTr("Load Source Control Point")
        onTriggered: openCtrlPtSrc.open()
    }

    Action {
        id: loadCtrlPtDestAction
        text: qsTr("Load CtrlPtDest")
        tooltip: qsTr("Load Target Control Point")
        onTriggered: openCtrlPtDest.open()
    }
    ModelHistoryNameDialog {
        id: myModelValidator
        text: context.getValidHistoryName("Model_Kriging")
        onAccepted: warningDialog.open()
    }


    MessageDialog {
        id: warningDialog
        title: "WARNING:"
        icon: StandardIcon.Warning
        text: "Kriging module does not support model History. History will be reset. Do you want to continue?"
        standardButtons: StandardButton.Yes | StandardButton.No
        onYes: myKriging.setResultinHistory(qsTr("*"+myModelValidator.text))
        onNo: context.logInfo(qsTr("Model is not saved in history"))
    }

    content: defaultViewerContent

    toolbar:
        ColumnLayout  {
        Button
        {
            id: applyButton
            anchors.top: parent.top
            action: applyKriging
        }

    }

    FileDialog {
        id: openCtrlPtSrc
        title: qsTr("Open source control point...")
        nameFilters: ["Model files (*.*)"]
        onAccepted: {
            console.log("Open source control point")
            myKrigingCtrlPtLoader.loadCtrlPtSrc(openCtrlPtSrc.fileUrl)
        }
    }
    FileDialog {
        id: openCtrlPtDest
        title: qsTr("Open target control point...")
        nameFilters: ["Model files (*.*)"]
        onAccepted: {
            console.log("Open target control point.")
            myKrigingCtrlPtLoader.loadCtrlPtDest(openCtrlPtDest.fileUrl)
        }
    }

}
