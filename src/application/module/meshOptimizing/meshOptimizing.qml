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
    }

    property int margin: 10


    SplitView {
        enabled:!myMeshoptimizing.isBusy
        anchors.fill: parent
        orientation: Qt.Horizontal
        Rectangle {
            Layout.minimumWidth: 400
            Layout.fillHeight: true
            Layout.fillWidth: true
            id:rect
            //width: parent.width
            //height: parent.height
            TableView {
                enabled:!myMeshoptimizing.isBusy
                id: tablevtk
                Layout.minimumWidth: rect.width
                Layout.fillHeight: true
                Layout.fillWidth: true
                //height: rect.height
                //width: rect.width
                anchors.fill: rect
                //anchors.top: rect.top
                //anchors.left: rect.left
                selectionMode:SelectionMode.NoSelection
                model: myMeshoptimizing.getModel()
                visible: true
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
                    role: "Nb Elements before Optimization"
                    title: "Nb Elements before"
                    movable: false
                    resizable: false
                } // TableViewColumn
                TableViewColumn {
                    id: numafter
                    role: "Nb Elements after Optimization"
                    title: "Nb Elements after"
                    movable: false
                    resizable: false
                    visible: false
                } // TableViewColumn
            } // TableView VTK
            TableView {
                enabled:!myMeshoptimizing.isBusy
                id: tablemesquite
                Layout.minimumWidth: rect.width
                Layout.fillHeight: true
                Layout.fillWidth: true
                //height: rect.height
                //width: rect.width
                anchors.fill: rect
                //anchors.top: rect.top
                //anchors.left: rect.left
                selectionMode:SelectionMode.NoSelection
                model: myMeshoptimizing.getModel()
                visible: false
                //itemDelegate: editableDelegate
                TableViewColumn {
                    id: partidmes
                    role: "Part Id"
                    title: "Part Id"
                    movable: false
                    resizable: true
                } // TableViewColumn
                TableViewColumn {
                    id: partnamemes
                    role: "Part Name"
                    title: "Part Name"
                    movable: false
                    resizable: true
                } // TableViewColumn
                TableViewColumn {
                    id: invbefore
                    role: "Nb Elements Inverted before Optimization"
                    title: "Nb Elements Inverted before"
                    movable: false
                    resizable: false
                } // TableViewColumn
                TableViewColumn {
                    id: meanrationbefore
                    role: "MeanRatio before Optimization"
                    title: "MeanRatio before"
                    movable: false
                    resizable: false
                } // TableViewColumn
                TableViewColumn {
                    id: invafter
                    role: "Nb Elements Inverted after Optimization"
                    title: "Nb Elements Inverted after"
                    movable: false
                    resizable: false
                    visible: false
                } // TableViewColumn
                TableViewColumn {
                    id: meanrationafter
                    role: "MeanRatio after Optimization"
                    title: "MeanRatio after"
                    movable: false
                    resizable: false
                    visible: false
                } // TableViewColumn
            } // TableView Mesquite

        }//Rectangle



        Rectangle {
            enabled:!myMeshoptimizing.isBusy
            id: optimGUI
            width: 300
            color: "#aaa2a2"
            //border.color: "black"
            //Layout.maximumWidth: 300
            Layout.minimumWidth: 300
            Layout.fillHeight: true
            anchors.top: parent.top
            anchors.right: parent.right
            function reset() {
                rectVTK.visible=false
                rectMES.visible=false
                applySaveQuality.visible=false
            }
            function update() {
                if (selectMetric.currentIndex===0) {
                    rectVTK.visible=true
                    rectMES.visible=false
                    vtkjacobian.maximumValue=myMeshoptimizing.getMaxMetricValue(qsTr("scaledjacobian"))
                    vtkjacobian.minimumValue=myMeshoptimizing.getMinMetricValue(qsTr("scaledjacobian"))
                    vtkjacobian.value=myMeshoptimizing.getThreshold(qsTr("scaledjacobian"))
                }
                else if (selectMetric.currentIndex===1) {
                    rectVTK.visible=false
                    rectMES.visible=true
                    mesmeanratio.maximumValue=myMeshoptimizing.getMaxMetricValue(qsTr("meanratio"))
                    mesmeanratio.minimumValue=myMeshoptimizing.getMinMetricValue(qsTr("meanratio"))
                    mesmeanratio.value=myMeshoptimizing.getThreshold(qsTr("meanratio"))
                    applyMeshOptim.visible=true
                }
                applySaveQuality.visible=true
            }
            Component.onCompleted: {
                context.modelChanged.connect(optimGUI.reset);
                optioninverted.setoptionInverted.connect(myMeshoptimizing.setoptionInverted)
                optionmeanratio.setoptionMeanRatio.connect(myMeshoptimizing.setoptionMeanRatio)
                optionbones.setoptionBones.connect(myMeshoptimizing.setoptioncomputeBoneQuality)
                myMeshoptimizing.computeQualityDone.connect(optimGUI.update)
            }



            ComboBox {
                id: selectMetric
                model: [ "VTK", "Mesquite" ]
                //currentIndex: 0
                anchors.top: optimGUI.top
                anchors.topMargin: 10
                anchors.right: optimGUI.right
                anchors.rightMargin: 10
                anchors.left: optimGUI.left
                anchors.leftMargin: 10

                onCurrentIndexChanged: {
                    if (currentIndex===0) {
                        //console.info("active vtk " + currentText)
                        myMeshoptimizing.setMetric( model[currentIndex])
                        tablevtk.model=myMeshoptimizing.getModel()
                        if (myMeshoptimizing.isQualityComputed()) {
                            rectVTK.visible=true
                           applySaveQuality.visible=true
                        }
                        else {
                            rectVTK.visible=false
                            applySaveQuality.visible=false
                        }
                        rectMES.visible=false
                        tablemesquite.visible=false
                        tablevtk.visible=true
                        tablevtk.width=tablemesquite.width
                        applyMeshOptim.visible=false;
                    }
                    else if (currentIndex===1) {
                        //console.info("active mesquite")
                        myMeshoptimizing.setMetric( model[currentIndex])
                        tablemesquite.model=myMeshoptimizing.getModel()
                        rectVTK.visible=false
                        if (myMeshoptimizing.isQualityComputed()) {
                            rectMES.visible=true
                            applyMeshOptim.visible=true
                            applySaveQuality.visible=true
                        }
                        else {
                            rectMES.visible=false
                            applyMeshOptim.visible=false
                            applySaveQuality.visible=false
                        }
                        tablemesquite.visible=true
                        tablevtk.visible=false
                        tablemesquite.width=tablevtk.width
                        applyMeshOptim.visible=false;
                    }
                }
            } // Button

            CheckBox {
                id: optionbones
                anchors.top: selectMetric.bottom
                anchors.topMargin: 10
                anchors.right: optimGUI.right
                anchors.rightMargin: 10
                anchors.left: optimGUI.left
                anchors.leftMargin: 10
				text: qsTr("Compute Quality for Skeleton")
                checked: true
                signal setoptionBones(bool value)
                onClicked: {
                    optimGUI.reset()
                    optionbones.setoptionBones(optionbones.checked)
                }
            }
			
			
			Button {
                id: computeQuality
                anchors.top: optionbones.bottom
                anchors.topMargin: 10
                anchors.right: optimGUI.right
                anchors.rightMargin: 10
                anchors.left: optimGUI.left
                anchors.leftMargin: 10
                action:  computeQualityAction
            } // Button
            Button {
                id: applyMeshOptim
                anchors.top: applySaveQuality.bottom
                anchors.topMargin: 10
                anchors.right: optimGUI.right
                anchors.rightMargin: 10
                anchors.left: optimGUI.left
                anchors.leftMargin: 10
                action: applyMeshOptimAction
                visible: false
            } // Button
            Button {
                id: applySaveQuality
                anchors.top: rectVTK.bottom
                anchors.topMargin: 10
                anchors.right: optimGUI.right
                anchors.rightMargin: 10
                anchors.left: optimGUI.left
                anchors.leftMargin: 10
                action: applySaveQualityAction
                visible: true
            } // Button


            property double valueSlider : 50
            Rectangle {
                id: rectVTK
                visible: false
                border.color: "black"
                anchors.top: computeQuality.bottom
                anchors.topMargin: 10
                anchors.bottom: optimGUI.bottom
                anchors.bottomMargin: 80
                anchors.right: optimGUI.right
                anchors.rightMargin: 5
                anchors.left: optimGUI.left
                anchors.leftMargin: 5
                Text {
                    id: thresholdmetric
                    text:"Scaled Jacobian Threshold: "
                    font.pointSize: 9
                    horizontalAlignment: Text.AlignLeft
                    width: 2*parent.width/3
                    anchors.top: rectVTK.top
                    anchors.topMargin: 10
                    anchors.left: rectVTK.left
                    anchors.leftMargin: 10
                }

                TextInput {
                    id: thresholdjaco
                    text:vtkjacobian.value.toPrecision(5)
                    font.pointSize: 9
                    //width: parent.width/3
                    anchors.top: rectVTK.top
                    anchors.topMargin: 10
                    anchors.right: rectVTK.right
                    anchors.rightMargin: 10
                    anchors.left: thresholdmetric.right
                    anchors.leftMargin: 10
                    horizontalAlignment: Text.AlignLeft
                }
                Slider {
                    id: vtkjacobian
                    stepSize: 0
                    //tickmarksEnabled: true
                    anchors.top: rectVTK.top
                    anchors.topMargin: 50
                    anchors.right: rectVTK.right
                    anchors.rightMargin: 10
                    anchors.left: rectVTK.left
                    anchors.leftMargin: 10
                    maximumValue: 1.0
                    minimumValue: 0.0
                    //value: 0.15
                    updateValueWhileDragging: true
                    onPressedChanged: {
                        if (pressed==false) {
                            myMeshoptimizing.setThreshold(qsTr("scaledjacobian"),value)
                            myMeshoptimizing.computeQuality()
                        }
                    }
                }
            }//rectVTK
            Rectangle {
                id: rectMES
                visible: false
                border.color: "black"
                anchors.top: computeQuality.bottom
                anchors.topMargin: 10
                anchors.bottom: optimGUI.bottom
                anchors.bottomMargin: 80
                anchors.right: optimGUI.right
                anchors.rightMargin: 5
                anchors.left: optimGUI.left
                anchors.leftMargin: 5
                Text {
                    id: thresholdmetricMes
                    text: qsTr("Mean Ratio Threshold: ")
                    font.pointSize: 9
                    horizontalAlignment: Text.AlignLeft
                    width: 2*parent.width/3
                    anchors.top: rectMES.top
                    anchors.topMargin: 10
                    anchors.left: rectMES.left
                    anchors.leftMargin: 10
                }
                TextInput {
                    id: thresholdmeanratio
                    text:mesmeanratio.value.toPrecision(5)
                    font.pointSize: 9
                    width: parent.width
                    anchors.top: rectMES.top
                    anchors.topMargin: 10
                    anchors.right: rectMES.right
                    anchors.rightMargin: 10
                    anchors.left: thresholdmetricMes.right
                    anchors.leftMargin: 10
                    horizontalAlignment: Text.AlignHCenter
                }
                Slider {
                    id: mesmeanratio
                    stepSize: 0
                    //tickmarksEnabled: true
                    anchors.top: rectMES.top
                    anchors.topMargin: 50
                    anchors.right: rectMES.right
                    anchors.rightMargin: 10
                    anchors.left: rectMES.left
                    anchors.leftMargin: 10
                    maximumValue: 1.0
                    minimumValue: 0.0
                    //value: 0.15
                    updateValueWhileDragging: true
                    onPressedChanged: {
                        if (pressed==false) {
                            meanrationafter.visible=false
                            invafter.visible=false
                            myMeshoptimizing.setThreshold(qsTr("meanratio"),value)
                            myMeshoptimizing.computeQuality()
                        }
                    }
                }
                Column {
                    anchors.top: mesmeanratio.bottom
                    anchors.topMargin: 10
                    anchors.left: rectMES.left
                    anchors.leftMargin: 5
                    id: mesoptionoptim
                    CheckBox {
                        id: optioninverted
                        text: qsTr("Remove inverted elements")
                        checked: true
                        signal setoptionInverted(bool value)
                        onClicked: {
                            optioninverted.setoptionInverted(optioninverted.checked)
                        }
                    }
                    CheckBox {
                        id: optionmeanratio
                        text: qsTr("Improve mean ratio")
                        checked: true
                        signal setoptionMeanRatio(bool value)
                        onClicked: {
                            optionmeanratio.setoptionMeanRatio(optionmeanratio.checked)
                        }
                    }
                }
            }//rectMES
        } // Rectangle
    } // SplitViewVertical

    Action {
        id: computeQualityAction
        text: qsTr("Compute Quality")
        shortcut: StandardKey.Refresh
        onTriggered: {
            myMeshoptimizing.computeQuality()
            //if (myMeshoptimizing.computeQuality()===true) {

            }
        //}
    }

    Action {
        id: applyMeshOptimAction
        text: qsTr("Apply Mesh Optimization")
        shortcut: StandardKey.Refresh
        onTriggered: {
            myMeshoptimizing.optimMesh()
            if (selectMetric.currentIndex===1) {
                meanrationafter.visible=true
                invafter.visible=true
            }
        }
    }

    Action {
        id: applySaveQualityAction
        text: qsTr("Save Quality")
        shortcut: StandardKey.Refresh
        onTriggered: {
            saveQualityDialog.open()
        }
    }

    FileDialog {
        id: saveQualityDialog
        title: qsTr("Save quality as...")
        selectExisting: false
        nameFilters: ["Quality files (*.csv)"]
        onAccepted: {
            myMeshoptimizing.exportQuality(saveQualityDialog.fileUrl)
        }
    }
}
