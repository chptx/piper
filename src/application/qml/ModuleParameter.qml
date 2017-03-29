import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2

import Piper 1.0

Dialog {
    id: root
    title: "Modules Parameters"
    standardButtons: StandardButton.Close | StandardButton.RestoreDefaults | StandardButton.Help
    visible: false

    property var help_param_PhysPosi : [
        "",
        "",
        "",
        "",
        "Add an offset to collision computation (bone, capsule, ligament)",
        "Number of affine frames sampled per capsule",
        "Enable the distance constraints between the patella and the tibial tuberosity",
        "default stiffness value" ]

    property var help_param_PhysPosiInter : [
        "",
        "Enable frames and collisions for articular capsules and ligaments",
        "",
        "",
        "Must be on to be able to update HBM nodes position"
    ]

    property var help_param_PhysPosiDefo : [
        "",
        "Enable frames and collisions for articular capsules and ligaments",
        "",
        ""
    ]

    property var help_param_Kriging : [
        "Default nugget to assign to all points when doing kriging - note that individual tools might override this setting e.g. by automatic calculation of the nugget",
        "When computing nugget automatically, this defines the importance of bone/skin, i.e. which should be respected more. Takes value 0-1: if it is 0.5, both are treated equally, 1 = bones are assigned 0 nugget (are perfectly respected) while skin is assigned high nugget, i.e. all discontinuities in the deformation field are treated by moving the skin; if 0 = the other way around.",
        "Maximum amount of control points per box (box will be splitted if it has more)",
        "Maximum amount of all points per box (box will be splitted if it has more)",
        "Overlap of splitted boxes (0 = no overlap, 0.49 = the two boxes will share 98% of volume)",
        "Points around each point within this radius will be used to compute the overall displacement of the tested point; if the point has similar movement, it is insignificant and will be decimated",
        "Point will be decimated if the deviation is lower than this threshold. The average is computed in the vicinity of the point based on the influence radius parameter"
    ]

    property int helpLabelWidth : 200
    property var allHelpLabels: []

    Component {
        id: helpLabel
        Label {
            Layout.preferredWidth: root.helpLabelWidth
            Layout.column: 2
            visible: false
            wrapMode: Text.Wrap
        }
    }

    function initParameterHelp(layoutId, helpList) {
        for (var i=0; i<helpList.length; ++i) {
            var labelItem = helpLabel.createObject(layoutId, {"text": helpList[i], "Layout.row":i});
            allHelpLabels.push(labelItem);
        }
    }

    function initParameterValue() {
        param_PhysPosi_autoStopNbIterationMax.value = moduleParameter.PhysPosi_autoStopNbIterationMax;
        param_PhysPosi_autoStopVelocity.text = moduleParameter.PhysPosi_autoStopVelocity.toExponential();
        param_PhysPosi_voxelSize.value = moduleParameter.PhysPosi_voxelSize;
        param_PhysPosi_boneCollisionNbVertex.value = moduleParameter.PhysPosi_boneCollisionNbVertex;
        param_PhysPosi_boneCollisionOffset.text = moduleParameter.PhysPosi_boneCollisionOffset.toExponential();
        param_PhysPosi_nbAffinePerCapsule.value = moduleParameter.PhysPosi_nbAffinePerCapsule
        param_PhysPosi_tibiaPatellaConstraintEnabled.checked = moduleParameter.PhysPosi_tibiaPatellaConstraintEnabled;
        param_PhysPosi_softJointStiffness.text = moduleParameter.PhysPosi_softJointStiffness.toExponential();

        param_PhysPosiInter_boneCollisionEnabled.checked = moduleParameter.PhysPosiInter_boneCollisionEnabled;
        param_PhysPosiInter_capsuleEnabled.checked = moduleParameter.PhysPosiInter_capsuleEnabled
        param_PhysPosiInter_voxelCoarsening.value = moduleParameter.PhysPosiInter_voxelCoarsening;
        param_PhysPosiInter_affineDensity.value = moduleParameter.PhysPosiInter_affineDensity;
        param_PhysPosiInter_modelUpdateEnabled.checked = moduleParameter.PhysPosiInter_modelUpdateEnabled;
        param_PhysPosiInter_targetDefaultStiffness.setValue(moduleParameter.PhysPosiInter_targetDefaultStiffness);
        param_PhysPosiInter_spineTargetDefaultStiffness.setValue(moduleParameter.PhysPosiInter_spineTargetDefaultStiffness);

        param_PhysPosiDefo_boneCollisionEnabled.checked = moduleParameter.PhysPosiDefo_boneCollisionEnabled;
        param_PhysPosiDefo_capsuleEnabled.checked = moduleParameter.PhysPosiDefo_capsuleEnabled
        param_PhysPosiDefo_affineDensity.value = moduleParameter.PhysPosiDefo_affineDensity;
        param_PhysPosiDefo_targetDefaultStiffness.setValue(moduleParameter.PhysPosiDefo_targetDefaultStiffness);

        param_Kriging_defaultNugget.text = moduleParameter.Kriging_defaultNugget;
        param_Kriging_splitThresholdCP.text = moduleParameter.Kriging_splitThresholdCP;
        param_Kriging_splitThresholdAP.text = moduleParameter.Kriging_splitThresholdAP;
        param_Kriging_splitBoxOverlap.sliderValue = moduleParameter.Kriging_splitBoxOverlap;
        param_Kriging_decimationRadius.text = moduleParameter.Kriging_decimationRadius;
        param_Kriging_decimationDeviation.text = moduleParameter.Kriging_decimationDeviation;
        param_Kriging_nuggetBoneWeight.sliderValue = moduleParameter.Kriging_nuggetBoneWeight;

    }

    onVisibleChanged: {
        if (visible) initParameterValue();
    }

    onReset: {
        context.setDefaultModuleParameter();
        initParameterValue();
    }

    onHelp: {
        var margin = root.width - rootLayout.width;
        for (var i=0; i<allHelpLabels.length;  ++i) {
            allHelpLabels[i].visible = !allHelpLabels[i].visible;
        }
        root.width = rootLayout.width + margin;
    }

    Component.onCompleted: {
        initParameterHelp(layout_param_PhysPosi, help_param_PhysPosi);
        initParameterHelp(layout_param_PhysPosiInter, help_param_PhysPosiInter);
        initParameterHelp(layout_param_PhysPosiDefo, help_param_PhysPosiDefo);
        initParameterHelp(layout_param_Kriging, help_param_Kriging);
    }


    // TODO: present data to the user in a more convenient unit
    // TODO: document each parameter in the GUI
    ColumnLayout {
        id: rootLayout
        Layout.fillWidth: true
        GroupBox {
            Layout.fillWidth: true
            title: "Physics based Positioning - Common"
            GridLayout {
                id: layout_param_PhysPosi
                columns: 3
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 0
                    text: "max iterations:"
                }
                SpinBox {
                    id: param_PhysPosi_autoStopNbIterationMax
                    minimumValue: 0
                    maximumValue: 10000
                    decimals: 0
                    stepSize: 10
                    onValueChanged: { moduleParameter.PhysPosi_autoStopNbIterationMax=value; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 1
                    text: "velocity (m/s):"
                }
                TextField {
                    id: param_PhysPosi_autoStopVelocity
                    implicitWidth: 50
                    readOnly: false
                    validator: DoubleValidator {bottom: 0; top:1; notation:DoubleValidator.ScientificNotation}
                    onTextChanged: {
                        if (acceptableInput)
                            moduleParameter.PhysPosi_autoStopVelocity = parseFloat(text);
                    }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 2
                    text: "voxel size:"
                }
                SpinBox {
                    id: param_PhysPosi_voxelSize
                    minimumValue: 0
                    maximumValue: 0.1
                    decimals: 3
                    stepSize: 0.001 // 1 mm
                    suffix: "m"
                    onValueChanged: { moduleParameter.PhysPosi_voxelSize=value; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 3
                    text: "Number of collision vertices:"
                }
                SpinBox {
                    id: param_PhysPosi_boneCollisionNbVertex
                    minimumValue: 1
                    maximumValue: 10000
                    decimals: 0
                    stepSize: 1
                    value: moduleParameter.PhysPosi_boneCollisionNbVertex
                    onValueChanged: { moduleParameter.PhysPosi_boneCollisionNbVertex = parseInt(value); }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 4
                    text: "Collision offset (m):"
                }
                TextField {
                    id: param_PhysPosi_boneCollisionOffset
                    implicitWidth: 50
                    readOnly: false
                    validator: DoubleValidator {bottom: 0; top: 1; notation: DoubleValidator.ScientificNotation}
                    onTextChanged: {
                        if (acceptableInput)
                            moduleParameter.PhysPosi_boneCollisionOffset = parseFloat(text);
                    }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 5
                    text: "Number frames per capsule:"
                }
                SpinBox {
                    id: param_PhysPosi_nbAffinePerCapsule
                    minimumValue: 1
                    maximumValue: 100
                    decimals: 0
                    stepSize: 1
                    value: moduleParameter.PhysPosi_nbAffinePerCapsule
                    onValueChanged: { moduleParameter.PhysPosi_nbAffinePerCapsule = parseInt(value); }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 6
                    text: "Tibia/Patella constraint:"
                }
                Switch {
                    id: param_PhysPosi_tibiaPatellaConstraintEnabled
                    onCheckedChanged: { moduleParameter.PhysPosi_tibiaPatellaConstraintEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 7
                    text: "soft joint stiffness:"
                }
                StiffnessInput {
                    id: param_PhysPosi_softJointStiffness
                    onValueChanged: {
                        moduleParameter.PhysPosi_softJointStiffness = value;
                    }
                }
            }
        }

        GroupBox {
            Layout.fillWidth: true
            title: "Pre-Position"
            GridLayout {
                id: layout_param_PhysPosiInter
                columns: 3
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 0
                    text: "bone collision:"
                }
                Switch {
                    id: param_PhysPosiInter_boneCollisionEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiInter_boneCollisionEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 1
                    text: "articular capsule:"
                }
                Switch {
                    id: param_PhysPosiInter_capsuleEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiInter_capsuleEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 2
                    text: "voxel coarsening:"
                }
                SpinBox {
                    id: param_PhysPosiInter_voxelCoarsening
                    minimumValue: 1
                    maximumValue: 10
                    decimals: 0
                    stepSize: 1
                    value:1
                    onValueChanged: { moduleParameter.PhysPosiInter_voxelCoarsening=value; }
                }

                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 3
                    text: "affine density:"
                }
                SpinBox {
                    id: param_PhysPosiInter_affineDensity
                    minimumValue: 0
                    maximumValue: 10000
                    stepSize: 100
                    suffix: "/m3"
                    onValueChanged: { moduleParameter.PhysPosiInter_affineDensity = value; }
                }

                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 4
                    text: "HBM nodes update:"
                }
                Switch {
                    id: param_PhysPosiInter_modelUpdateEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiInter_modelUpdateEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 5
                    text: "Target stiffness:"
                }
                StiffnessInput {
                    id: param_PhysPosiInter_targetDefaultStiffness
                    onValueChanged: {
                        moduleParameter.PhysPosiInter_targetDefaultStiffness = value;
                    }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 6
                    text: "Spine target stiffness:"
                }
                StiffnessInput {
                    id: param_PhysPosiInter_spineTargetDefaultStiffness
                    onValueChanged: {
                        moduleParameter.PhysPosiInter_spineTargetDefaultStiffness = value;
                    }
                }
            }
        }

        GroupBox {
            Layout.fillWidth: true
            title: "Fine-Position"
            GridLayout {
                id: layout_param_PhysPosiDefo
                columns: 2
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 0
                    text: "bone collision:"
                }
                Switch {
                    id: param_PhysPosiDefo_boneCollisionEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiDefo_boneCollisionEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 1
                    text: "articular capsule:"
                }
                Switch {
                    id: param_PhysPosiDefo_capsuleEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiDefo_capsuleEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 2
                    text: "affine density:"
                }
                SpinBox {
                    id: param_PhysPosiDefo_affineDensity
                    minimumValue: 0
                    maximumValue: 10000
                    stepSize: 100
                    suffix: "/m3"
                    onValueChanged: { moduleParameter.PhysPosiDefo_affineDensity = value; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 3
                    text: "Target stiffness:"
                }
                StiffnessInput {
                    id: param_PhysPosiDefo_targetDefaultStiffness
                    onValueChanged: {
                        moduleParameter.PhysPosiDefo_targetDefaultStiffness = value;
                    }
                }
            }
        }

        GroupBox
        {            
            Layout.fillWidth: true
            title: "Kriging"
            GridLayout 
			{
				id: layout_param_Kriging
                columns: 3
                Label
				{
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 0
                    text : qsTr("Default nugget:")
                    horizontalAlignment : Text.AlignRight
    	        }
                TextField 
				{
    		        id: param_Kriging_defaultNugget
                    horizontalAlignment : Text.AlignLeft
                    textColor: acceptableInput ? "black" : "red"
                    validator : DoubleValidator{ notation:DoubleValidator.ScientificNotation }
                    onTextChanged: 
					{
                        if (acceptableInput)
                            moduleParameter.Kriging_defaultNugget = -1.*Math.abs(parseFloat(text));
                    }
    	        }
                LabeledSlider
				{
                    id : param_Kriging_nuggetBoneWeight
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 1
					Layout.columnSpan : 2
					sliderMaxValue: 1
					sliderMinValue: 0.0
					sliderStep: 0.05
                    sliderText: "Bone-skin nugget distribution ratio:"
                    sliderValue:  moduleParameter.Kriging_nuggetBoneWeight
                    onSliderValueModified:
                    {
                        moduleParameter.Kriging_nuggetBoneWeight = sliderValue
                    }
                }
                Label
				{
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 2
                    text : "Maximum points per box:"
				}
				TextField
				{
                    id: param_Kriging_splitThresholdCP
					horizontalAlignment : Text.AlignRight
					validator: IntValidator {bottom: 0; }
                    onTextChanged: 
					{
                        if (acceptableInput)
                            moduleParameter.Kriging_splitThresholdCP = parseFloat(text);
                    }
				}
                Label
				{
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 3
                    text : "Maximum total points:"
				}
				TextField
				{
                    id: param_Kriging_splitThresholdAP
					validator: IntValidator {bottom: 0; }
                    horizontalAlignment : Text.AlignRight			
                    onTextChanged :
                    {
                        if (acceptableInput)
                            moduleParameter.Kriging_splitThresholdAP = parseFloat(text);
                    }
				}
				LabeledSlider
				{
                    id : param_Kriging_splitBoxOverlap
                    Layout.alignment: Qt.AlignRight
                    Layout.row: 4
					Layout.columnSpan : 2
					sliderMaxValue: 0.49
					sliderMinValue: 0.0
					sliderStep: 0.01
                    sliderText: "Overlap of splitted boxes:"
                    sliderValue:  moduleParameter.Kriging_splitBoxOverlap
                    onSliderValueModified:
                    {
                        moduleParameter.Kriging_splitBoxOverlap = sliderValue
                    }
                }
                Label
				{
					Layout.row: 5
					Layout.column : 0
					id: deciRadius
					text : qsTr("Influence radius of points when considering decimation: ")
				}
				TextField
				{
					Layout.row: 5
					Layout.column : 1
					id: param_Kriging_decimationRadius
                    validator : DoubleValidator{ bottom: 0; }
					font.pointSize : 9
                    horizontalAlignment : Text.AlignRight				
                    onTextChanged :
                    {
                        if (acceptableInput)
                            moduleParameter.Kriging_decimationRadius = parseFloat(text);
                    }
				}
                Label
				{
					Layout.row: 6
					Layout.column : 0
					id: deciDeviation
					text : qsTr("Maximal deviation from average displacement: ")
				}
				TextField
				{
					Layout.row: 6
					Layout.column : 1
					id: param_Kriging_decimationDeviation
                    validator : DoubleValidator{ bottom: 0; }
					font.pointSize : 9
                    horizontalAlignment : Text.AlignRight		
                    onTextChanged :
                    {
                        if (acceptableInput)
                            moduleParameter.Kriging_decimationDeviation = parseFloat(text);
                    }
				}
            }
        }
    }
}
