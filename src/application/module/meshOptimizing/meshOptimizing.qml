import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.0
import piper.meshOptimizing 1.0

Item {


    MeshOptimizing {
        id: myMeshoptimizing
    }

    Component.onCompleted: {
        visible = true;
		myMeshoptimizing.reset();
    }

    property int margin: 10
	

	SplitView {
		enabled:!myMeshoptimizing.isBusy
	    Layout.fillHeight: true
	    Layout.fillWidth: true
		Layout.minimumHeight: 100
		anchors.fill: parent
	    orientation: Qt.Vertical
		TableView {
			enabled:!myMeshoptimizing.isBusy
			id: listparamnames
			Layout.minimumHeight: 100
			Layout.fillWidth: true
			height: 150
			selectionMode:SelectionMode.SingleSelection
			model: myMeshoptimizing.getModel()
			//itemDelegate: editableDelegate
			TableViewColumn {
				id: partid
			    role: "Part Id"
			    title: "Part Id"
				movable: false
				resizable: true
			} // TableViewColumn
			TableViewColumn {
				id: partname
				role: "Part Name"
				title: "Part Name"
				movable: false
				resizable: true
			} // TableViewColumn
			TableViewColumn {
				id: numbefore
				role: "Number of elements before Optimization"
				title: "Number of elements before Optimization"
				movable: false
				resizable: true
			} // TableViewColumn
			TableViewColumn {
				id: numafter
				role: "Number of elements after Optimization"
				title: "Number of elements after Optimization"
				movable: false
				resizable: true
				visible: true
			} // TableViewColumn
		} // TableView
	


		TextArea {
			enabled:!myMeshoptimizing.isBusy
		    id: optimMessage
		    textFormat: TextEdit.RichText
		    readOnly: true
		    text:myMeshoptimizing.optimMessage
			height: 250
			Layout.minimumHeight: 100
			Layout.fillWidth: true
		    Button {
			   id: applyMeshOptim
		       anchors.top: parent.top
		       anchors.topMargin: 30
		       anchors.right: parent.right
		       anchors.rightMargin: 30
		       action: applyMeshOptimAction
		    } // Button
		} // TextArea
	} // SplitViewVertical

    Action {
        id: applyMeshOptimAction
        text: qsTr("Apply Mesh Optimization")
        shortcut: StandardKey.Refresh
        onTriggered: myMeshoptimizing.doingMeshOptim()
    }

	//BusyIndicator {
    //    id: busyIndicatorOptim
    //    anchors.centerIn: parent
    //    width: 100
    //    height: width
    //    running: myMeshoptimizing.isBusy
    //}
}
