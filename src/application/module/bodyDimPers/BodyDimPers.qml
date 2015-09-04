import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import piper.BodyDimPers 1.0

Item {

   // BodyDimPers {
    //    id: myBodyDimPers
   // }

    Component.onCompleted: {
        visible = true;
    }

    property int margin: 10

    	SplitView {
		id: splitViewDisplayTools
		anchors.fill: parent
		orientation: Qt.Vertical

        Rectangle {

            Layout.fillWidth: true
            height:250
            GroupBox {
                Layout.fillWidth: true
                RowLayout {
                    //   anchors.fill: parent
                    ExclusiveGroup { id: radioGroup }
                    RadioButton {id: subjectChildBtn; text: "child"; exclusiveGroup: radioGroup ; 
                            onClicked:{
                            }
                        }
                    RadioButton {id: subjectMaleBtn; text: "male"; exclusiveGroup: radioGroup ; 
                            onClicked:{
                                
                            }
                    }
                    RadioButton {id: subjectFemaleBtn; text: "female"; exclusiveGroup: radioGroup ; 
                            onClicked:{
                                
                            }
                    }
                }
            }

        }

	    RowLayout {
            anchors.fill: parent
            TextArea {
                id: display
                anchors.fill: parent
                textFormat: TextEdit.RichText
                readOnly: true
                text:myBodyDimPers.info
                Button {
                    anchors.top: parent.top
                    anchors.topMargin: margin
                    anchors.right: parent.right
                    anchors.rightMargin: margin
                    action: applyBodyDimPers
                }
            }
		  //  DynamicSplitView {
		//	    id: dynamicSplitView
		//	    anchors.fill: parent
		//	    uiId: 1
		//	    sourceComponent: Component {
		//		    DynamicContent {
		//			    defaultContentName: "Viewer"
		//			    sourceDir: "qrc:/SofaWidgets"
         //               properties: {"scene": sofaScene, "culling": false, "defaultCameraOrthographic": true}
		//		    }
		//	    }
		//    }
	    }
}


    Action {
        id: applyBodyDimPers
        text: qsTr("applyBodyDimPers")
        shortcut: StandardKey.Refresh
        onTriggered: myBodyDimPers.doBodyDimPers()
    }

}
