import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.Kriging 1.0

ModuleToolWindow
{
    title: "Targets Points"
    Component.onCompleted: setCurrentWindowSizeFixed()
    id: window
    GridLayout
    {


    }

//        anchors.left: parent.left
//        anchors.right: parent.right
//        columns: 3
//        implicitWidth:500
//        implicitHeight:200
//        Label
//        {
//            Layout.alignment: Qt.AlignRight
//            text: "Execute octave script file:"
//        }


//        Button
//        {
//            tooltip: qsTr("Execute Script")
//            iconSource: "qrc:///icon/arrow-right.png"
//            /*anchors.top : outputFileText.bottom
//            anchors.bottom : window.bottom
//            anchors.left : window.left
//            anchors.topMargin: 5
//            anchors.leftMargin: 50
//            anchors.bottomMargin: 5*/
//            onClicked:
//            {
//                check.executeOctaveScript()
//                window.close()
//            }
//        }
//    }


//    FileDialog
//    {
//        id: selectOctaveScriptFile
//        title: qsTr("Select Octave script...")
//        nameFilters: ["m (*.m)"]
//        onAccepted:
//        {
//            octaveScriptFileText.text = selectOctaveScriptFile.fileUrl
//        }
//    }
//    FileDialog
//    {
//        id: defineScriptOutputFile
//        title: qsTr("Set output file as...")
//        selectExisting: false
//        nameFilters: ["Project files (*.ptt)"]
//        onAccepted:
//        {
//            outputFileText.text = defineScriptOutputFile.fileUrl
//        }
//    }

//    Check
//    {
//        id:check
//    }

}


