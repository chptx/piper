import QtQuick 2.5

import QtQuick.Dialogs 1.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import QtQml.Models 2.2

import VtkQuick 1.0
import Piper 1.0

import piper.AnthroChildScaling 1.0

ModuleToolWindow
{
    title: "Child Scaling"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property alias controlpointset: listControlPoints.currentText;

    AnthroChildScaling
    {
        id:myAnthroChildScaling
    }

    function refresh() {
        myAnthroChildScaling.generatePreview() // preview needs to be generated to see target points
        myAnthroChildScaling.displayPreview(previewButton.checked, false)
        myAnthroChildScaling.displayControlPointsSource(listControlPoints.currentText, displaySource.checked, false)
        myAnthroChildScaling.displayControlPointsTarget(listControlPoints.currentText, displayTarget.checked, true)
    }

    onVisibleChanged: {
        if (visible)
            refresh()
        else {
            myAnthroChildScaling.generatePreview() // preview needs to be generated to see target points
            myAnthroChildScaling.displayPreview(previewButton.checked, false)
            myAnthroChildScaling.displayControlPointsSource(listControlPoints.currentText, false, false)
            myAnthroChildScaling.displayControlPointsTarget(listControlPoints.currentText, false, true)
        }
    }

    Connections {
        target: context
        onVisDataLoaded: {
            myAnthroChildScaling.init()
        }
    }
    Connections {
        target: myAnthroChildScaling
        onPreviewModelChanged: refresh()
        onDeformed:
        {
            myModelValidator.text = context.getValidHistoryName("Model_Scaling")
            myModelValidator.open()
        }
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins : itemMargin
        ColumnLayout {
            //anchors.fill: parent
            anchors.margins : itemMargin

            SpinSliderComponent 
			{
                id: ageTarget
                title: "Target Age in months"
                Layout.fillWidth : true
                incValue: 1
				minValue: 18
                maxValue: 144
                decimals: 1
                Component.onCompleted: ageTarget.valueComponent = myAnthroChildScaling.getModelAge()
                updateValueWhileDragging: true
                Connections 
				{
                    target: context
                    onMetadataChanged: 
					{
                        ageTarget.valueComponent = myAnthroChildScaling.getModelAge()
                    }
                }
                onValueFinalized: 
				{
					myAnthroChildScaling.setTargetAge(ageTarget.valueComponent)

					if(ageTarget.valueComponent>=18 && ageTarget.valueComponent<36)
						heightTarget.valueComponent= (((ageTarget.valueComponent-18)*146.5)/18)+805.5
					if(ageTarget.valueComponent>=36 && ageTarget.valueComponent<=144)
						heightTarget.valueComponent= (((ageTarget.valueComponent-36)*519)/108)+952
				}	
            }
			
			SpinSliderComponent 
			{
                id: heightTarget
                title: "Target Height in mm"
                Layout.fillWidth : true
                incValue: 1
				minValue: 805
                maxValue: 1471
                decimals: 1
                //Component.onCompleted: valueComponent = ssmyAnthroChildScaling.getModelAge()
                updateValueWhileDragging: true
                Connections 
				{
                    target: context
                }
				onValueFinalized:
				{
					if(heightTarget.valueComponent>=805.5 && heightTarget.valueComponent<952)
						ageTarget.valueComponent= (((heightTarget.valueComponent-805.5)*18)/146.5)+18
 					if(heightTarget.valueComponent>=952.1 && heightTarget.valueComponent<=1471)
						ageTarget.valueComponent= (((heightTarget.valueComponent-952)*108)/519)+36
				}
            }
			
            RowLayout 
			{
                Label 
				{
                    Layout.fillWidth : true
                    text: "Set of Control Points"
                    horizontalAlignment: TextInput.AlignHCenter
                }
                ComboBox {
                    id: listControlPoints
                    model: myAnthroChildScaling.getListControlpointset()
                    currentIndex: find(controlpointset)
                    onCurrentIndexChanged: {
                        if (currentIndex > 0) {
                            myAnthroChildScaling.setListControlpointset(textAt(currentIndex))
                            krigingAutoLoaControlPointsName = textAt(currentIndex)
                        }
                        else {
                            krigingAutoLoaControlPointsName = "none"
                            myAnthroChildScaling.setListControlpointset("")
                        }
                    }
                    Connections {
                        target: myAnthroChildScaling
                        onInitialized: {
                            listControlPoints.model = myAnthroChildScaling.getListControlpointset()
                            listControlPoints.currentIndex = listControlPoints.find(controlpointset)
                            if (listControlPoints.currentIndex > 0)
                            {
                                krigingAutoLoaControlPointsName = controlpointset
                                myAnthroChildScaling.setListControlpointset(controlpointset)
                            }
                            else
                                krigingAutoLoaControlPointsName = "none"
                        }
                    }
                }
            }
            CheckBox {
                id:previewButton
                enabled: listControlPoints.currentIndex > 0
                anchors.margins : itemMargin
                Layout.fillWidth : true
                checked: false
                text: qsTr("Preview")
                onCheckedChanged : {
                   myAnthroChildScaling.displayPreview(previewButton.checked, true)
                }
            }
            Button
            {
                id: applyKrigingButton
                action: applyKrigingAction
                anchors.margins : itemMargin
                Layout.fillWidth : true
            }
            Button {
                id: goKrigingButton
                anchors.margins : itemMargin
                Layout.fillWidth : true
                iconSource: "qrc:///icon/arrow-right.png"
                text: "Go to Kriging Module"
                onClicked: krigingAction.trigger();

            }
        }
        GroupBox {
            title: "Display Control Points"
            enabled: listControlPoints.currentIndex > 0
            ColumnLayout {
                //anchors.fill: parent
                anchors.margins : itemMargin
                CheckBox {
                    id: displaySource
                    text: qsTr("Source Control Points")
                    Layout.fillWidth: true
                    checked: true
                    onCheckedChanged: {
                        myAnthroChildScaling.displayControlPointsSource(listControlPoints.currentText, checked, true)
                    }
                }
                CheckBox {
                    id: displayTarget
                    text: qsTr("Target Control Points")
                    Layout.fillWidth: true
                    checked: true
                    onCheckedChanged: {
                        myAnthroChildScaling.generatePreview() // preview needs to be generated to see target points
                        myAnthroChildScaling.displayControlPointsTarget(listControlPoints.currentText, checked, true)
                    }
                }
            }
        }
    }

    Action {
        id: applyKrigingAction
        enabled: listControlPoints.currentIndex > 0
        text: "Apply"
        shortcut: StandardKey.Refresh
        onTriggered: {
            myAnthroChildScaling.krige()
        }
    }
    ModelHistoryNameDialog {
        id: myModelValidator
        onAccepted: myAnthroChildScaling.setResultinHistory(text)
    }

    Component.onCompleted: {
        adjustWindowSizeToContent();
    }
}
