import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.BodySectionPersonalizing 1.0

ModuleToolWindow
{
    title: "Kriging Deformation"
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    id: window

    property BodySectionPersonalizing _myBodySectionPersonalizing

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : itemMargin

        GroupBox
        {
            id: smartKrigingOptions
            title : qsTr("Smart Kriging")
            ColumnLayout
            {
                CheckBox
                {
                    checked: _myBodySectionPersonalizing.useGeodesicSkin
                    text: qsTr("Use topology-aware distance")
                 //   tooltip: qsTr("When transforming the skin, distance determines the area of influence for each point. Using topology-aware distance will ensure that points that are close to each other in terms of euclidean distance won't affect each other if they are not also close topologically.")
                    Layout.fillWidth: true
                    onCheckedChanged :
                    {
                        _myBodySectionPersonalizing.useGeodesicSkin = checked
                        if (skinPreviewCheckbox.checked)
                            _myBodySectionPersonalizing.toggleSkinPreview(skinPreviewCheckbox.checked)
                    }
                }           
                CheckBox
                {
                    id: applyKrigingSkinTarget
                    checked: true
                    text: qsTr("Use skin as intermediate target")
               //     tooltip: qsTr("If set, skin will first be transformed based on the sections and then used as a target for the final kriging step, i.e. everything is transformed according to the skin")
                    Layout.fillWidth: true
                    onCheckedChanged: _myBodySectionPersonalizing.setSmartKrigingTarget(applyKrigingSkinTarget.checked, applyKrigingBonesTarget.checked)
                }
                CheckBox
                {
                    id: applyKrigingBonesTarget
                    checked: true
                    text : qsTr("Use bones as intermediate target")
               //     tooltip: qsTr("If set, bones will first be transformed based on the segments and then used as a target for the final kriging step, i.e. everything is transformed according to the bones")
                    Layout.fillWidth: true
                    onCheckedChanged: _myBodySectionPersonalizing.setSmartKrigingTarget(applyKrigingSkinTarget.checked, applyKrigingBonesTarget.checked)
                }
                GroupBox
                {
                    Layout.fillWidth: true
                    title: qsTr("Control points decimation")
                    ColumnLayout
                    {      
                        Layout.fillWidth: true
                        Label
				        {
					        id: deciRadius
					        text : qsTr("Influence radius of points when considering decimation: ")
				        }
				        TextField
				        {
                            //tooltip: qsTr("Points around each point within this radius will be used to compute the overall displacement of the tested point; if the point has similar movement, it is insignificant and will be decimated")
					        id: param_Kriging_decimationRadius
                            validator : DoubleValidator{ bottom: 0; }
					        font.pointSize : 9
                            horizontalAlignment : Text.AlignRight
                            text: qsTr("30")
                            onTextChanged :
                            {
                                if (acceptableInput && _myBodySectionPersonalizing)
                                    _myBodySectionPersonalizing.decimationRadius = parseFloat(text);
                            }
				        }
                        Label
				        {
					        id: deciDeviation
					        text : qsTr("Maximal deviation from average displacement: ")
				        }
				        TextField
				        {
					        id: param_Kriging_decimationDeviation
                            //tooltip : qsTr("Point will be decimated if the deviation is lower than this threshold. The average is computed in the vicinity of the point based on the influence radius parameter")
                            validator : DoubleValidator{ bottom: 0; }
					        font.pointSize : 9
                            horizontalAlignment : Text.AlignRight
                            text: qsTr("0.15")
                            onTextChanged :
                            {
                                if (acceptableInput && _myBodySectionPersonalizing)
                                    _myBodySectionPersonalizing.decimationDeviation = parseFloat(text);
                            }
				        }
                        CheckBox
                        {
                            id: visControlPointsCheckbox
                            //tooltip: qsTr("The preview models will be colored based on the nugget assigned to them")
                            text : qsTr("Visualize control points on intermediate targets")
                            Layout.fillWidth: true
                            onCheckedChanged:
                            {                
                                if (_myBodySectionPersonalizing)
                                {
                                    if (checked)
                                        _myBodySectionPersonalizing.visualizeCtrlPoints(skinPreviewCheckbox.checked, bonePreviewCheckbox.checked)
                                    else
                                        _myBodySectionPersonalizing.visualizeCtrlPointsOff(true, true)
                                }
                            }
                        }
                        Button
                        {
                            action: decimateCtrlPointsAction
                            tooltip: qsTr("Control points that do not significantly contribute to the transformation field will be not used as control points in order to save computation time")
                            Layout.fillWidth: true
                        }
                    }
                }
                CheckBox
                {
                    text: qsTr("Use default nugget on all control points")
                    checked: false
                    onCheckedChanged:
                    {
                        nuggetGroupBox.enabled = !checked

                    }
                }
                GroupBox
                {
                    id: nuggetGroupBox
                    Layout.fillWidth: true
                    title: qsTr("Nugget")                    
                    ColumnLayout
                    {
                        Layout.fillWidth: true
                        LabeledSlider
                        {
                            //tooltip: qsTr("The importance of bone/skin, i.e. which should be respected more. At 0.5, both are treated equally, 1 = bones are assigned 0 nugget (are perfectly respected) while skin is assigned high nugget, i.e. all discontinuities in the deformation field are treated by moving the skin; if 0 = the other way around.")
                            id : param_Kriging_nuggetBoneWeight
                            Layout.alignment: Qt.AlignRight
					        sliderMaxValue: 1
					        sliderMinValue: 0.0
					        sliderStep: 0.05
                            sliderText: "Bone-skin nugget distribution ratio:"
                            sliderValue:  _myBodySectionPersonalizing.nuggetBoneWeight
                            onSliderValueModified:
                            {
                                if (_myBodySectionPersonalizing)
                                    _myBodySectionPersonalizing.nuggetBoneWeight = sliderValue
                            }
                        }
                        Label
				        {
					        id: deciScale
					        text : qsTr("Scale factor by which to multiply the nugget: ")
				        }
				        TextField
				        {
					        id: param_Kriging_nuggetScale
                            validator : DoubleValidator{ bottom: 0; }
					        font.pointSize : 9
                            horizontalAlignment : Text.AlignRight
                            text: qsTr("1")
                            onTextChanged :
                            {
                                if (acceptableInput && _myBodySectionPersonalizing)
                                    _myBodySectionPersonalizing.nuggetScale = parseFloat(text);
                            }
				        }
                        Button
                        {
                            action: computeNuggetsAction
                            tooltip: qsTr("Control points that do not significantly contribute to the transformation field will be not used as control points in order to save computation time")
                            Layout.fillWidth: true
                        }
                        CheckBox
                        {
                            id: visNuggetCheckbox
                            enabled: (bonePreviewCheckbox.checked || skinPreviewCheckbox.checked)
                            //tooltip: qsTr("The preview models will be colored based on the nugget assigned to them")
                            text : qsTr("Visualize nuggets on intermediate targets")
                            Layout.fillWidth: true
                            onCheckedChanged:
                            {                
                                if (_myBodySectionPersonalizing)
                                {
                                    if (checked)
                                    {
                                        _myBodySectionPersonalizing.computeSmartNuggets()
                                        _myBodySectionPersonalizing.visualizeNuggets(skinPreviewCheckbox.checked, bonePreviewCheckbox.checked)
                                    }
                                    else
                                        _myBodySectionPersonalizing.visualizeNuggetsOff(true, true)
                                }
                            }
                            Connections
                            {
                                target: _myBodySectionPersonalizing
                                onKrigingReset: visNuggetCheckbox.enabled = false
                            }
                        }
                    }
                }
                CheckBox
                {
                    id: skinPreviewCheckbox
                    checked: false
                    text: qsTr("Display intermediate skin target")
                    Layout.fillWidth: true
                    onCheckedChanged :
                    {
                        _myBodySectionPersonalizing.toggleSkinPreview(checked)
                    }
                    Connections
                    {
                        target: _myBodySectionPersonalizing
                        onKrigingReset: skinPreviewCheckbox.checked = false
                    }
                }
                CheckBox
                {
                    id: bonePreviewCheckbox
                    checked: false
                    text: qsTr("Display intermediate bones target")
                    Layout.fillWidth: true
                    onCheckedChanged :
                    {
                        _myBodySectionPersonalizing.toggleBonePreview(checked)
                    }
                    Connections
                    {
                        target: _myBodySectionPersonalizing
                        onKrigingReset: bonePreviewCheckbox.checked = false
                    }
                }
                Button
                {
                    action: applySmartKrigingAction
                    tooltip: qsTr("Apply Kriging - bones and skin are first transformed separately based on the segments/sections and then used as a target for the final kriging step")
                    Layout.fillWidth: true
                }
            }
        }
        Button
        {
            id: applyKrigingButton
            action: applyKrigingAction
            tooltip: qsTr("Apply Kriging transformation without using any intermediate targets - the transformation field is dervied directly from the control points of the body section and segments")
            Layout.fillWidth: true
        }

        Button {
            id: saveControlPointsButton
            anchors.left: parent.left
            anchors.right: parent.right
            action: saveControlPointsAction

        }

        Button {
            id: applydeformationButton
            anchors.left: parent.left
            anchors.right: parent.right
            iconSource: "qrc:///icon/arrow-right.png"
            text: "Go to Kriging Module"
            onClicked: krigingAction.trigger();

        }

    }

    ControlPointsNameDialog {
        id: myControlPointsDialog
        text: _myBodySectionPersonalizing.getValidControlPointName()
        onAccepted: {
            krigingAutoLoaControlPointsName = text
            _myBodySectionPersonalizing.saveKrigingControlPoints(text)
        }
        onRejected: krigingAutoLoaControlPointsName = "none"
        onVisibleChanged: {
            if (visible) {
                text=_myBodySectionPersonalizing.getValidControlPointName()
            }
        }
    }

    Action {
        id: saveControlPointsAction
        text: qsTr("Save Control Points")
        onTriggered: {
            myControlPointsDialog.open()
        }
    }

    Action {
        id: applyKrigingAction
        text: "Apply - no intermediate targets"
        shortcut: StandardKey.Refresh
        onTriggered: {
            _myBodySectionPersonalizing.krige(false, false, false)
        }
    }
    
    Action {
        id: applySmartKrigingAction
        text: "Apply - with intermediate targets"
        onTriggered: {
            _myBodySectionPersonalizing.krige(true, true, true)
            visNuggetCheckbox.enabled = true
        }
    }

    Action {
        id: computeNuggetsAction 
        text: "Compute nuggets on skin and bones"
        onTriggered: {
            _myBodySectionPersonalizing.computeSmartNuggets()
            visNuggetCheckbox.enabled = true
        }
    }
    
    Action {
        id: decimateCtrlPointsAction 
        text: "Decimate control points"
        onTriggered: {
            _myBodySectionPersonalizing.decimateCtrlPoints()
            visNuggetCheckbox.enabled = false
        }
    }

    Component.onCompleted: {
        adjustWindowSizeToContent();
        setCurrentWindowSizeFixed();
    }

    Connections {
        target: _myBodySectionPersonalizing
        onDeformed:
        {
            myModelValidator.text = context.getValidHistoryName("Model_Scaling")
            myModelValidator.open()
        }
    }

    ModelHistoryNameDialog {
        id: myModelValidator
        onAccepted: _myBodySectionPersonalizing.setResultinHistory(text)
    }
}


