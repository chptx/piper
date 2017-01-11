import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import Piper 1.0
import piper.KinematicModule 1.0


ModuleLayout
{
    id: root

    KinematicModule {
        id:myKinematicModule
    }

    content: GroupBox {
        title: "Kinematic Module"
		Layout.fillWidth: true

    GridLayout 
    {
        anchors.left: parent.left
        anchors.right: parent.right
        columns: 4

			Label {
				Layout.alignment: Qt.AlignRight
				text: "Select Octave script file:"
			}

			TextField {
				id: octaveScriptFileText
				Layout.fillWidth: true
				placeholderText: qsTr("Select Octave script file")
			}
        Button 
        {
            tooltip: qsTr("Select Octave script file")
            iconSource: "qrc:///icon/document-open.png"
            onClicked: selectOctaveScriptFile.open()
        }

		FileDialog 
        {
            id: selectOctaveScriptFile
            title: qsTr("Select model description...")
            nameFilters: ["m (*.m)"]
            onAccepted: 
            {
                octaveScriptFileText.text = selectOctaveScriptFile.fileUrl
            }
        }
		        Button 
        {
            tooltip: qsTr("Execute Script")
            iconSource: "qrc:///icon/arrow-right.png"
            onClicked: {
				myKinematicModule.OctaveCompute(octaveScriptFileText.text,selectOctaveScriptFile.fileUrl);
			}
		}


            Button {
                Layout.columnSpan: 4
                Layout.fillWidth: true
                text: "Compute by using Inverse Kinematic"
                onClicked: {
                    myKinematicModule.InverseKinematicOctaveCompute();
                }
            }
			Button {
                Layout.columnSpan: 4
                Layout.fillWidth: true
                text: "Compute by using Direct Kinematic"
                onClicked: {
                    myKinematicModule.DirectKinematicOctaveCompute();
                }
            }


		}
    }
}
