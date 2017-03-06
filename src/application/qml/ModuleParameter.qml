import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2

import Piper 1.0

Dialog {
    id: root
    title: "Modules Parameters"
    standardButtons: StandardButton.Close | StandardButton.RestoreDefaults
    visible: false

    function initParameterValue() {
        param_PhysPosi_autoStopNbIterationMax.value = moduleParameter.PhysPosi_autoStopNbIterationMax;
        param_PhysPosi_autoStopVelocity.text = moduleParameter.PhysPosi_autoStopVelocity.toExponential();
        param_PhysPosi_boneCollisionNbVertex.value = moduleParameter.PhysPosi_boneCollisionNbVertex;
        param_PhysPosi_boneCollisionOffset.text = moduleParameter.PhysPosi_boneCollisionOffset.toExponential();
        param_PhysPosi_nbAffinePerCapsule.value = moduleParameter.PhysPosi_nbAffinePerCapsule
        param_PhysPosi_tibiaPatellaConstraintEnabled.checked = moduleParameter.PhysPosi_tibiaPatellaConstraintEnabled;
        param_PhysPosi_softJointStiffness.text = moduleParameter.PhysPosi_softJointStiffness.toExponential();

        param_PhysPosiInter_boneCollisionEnabled.checked = moduleParameter.PhysPosiInter_boneCollisionEnabled;
        param_PhysPosiInter_capsuleEnabled.checked = moduleParameter.PhysPosiInter_capsuleEnabled
        param_PhysPosiInter_voxelSize.value = moduleParameter.PhysPosiInter_voxelSize;
        param_PhysPosiInter_voxelCoarsening.value = moduleParameter.PhysPosiInter_voxelCoarsening;
        param_PhysPosiInter_affineDensity.value = moduleParameter.PhysPosiInter_affineDensity;
        param_PhysPosiInter_modelUpdateEnabled.checked = moduleParameter.PhysPosiInter_modelUpdateEnabled;
        param_PhysPosiInter_targetDefaultStiffness.setValue(moduleParameter.PhysPosiInter_targetDefaultStiffness);
        param_PhysPosiInter_spineTargetDefaultStiffness.setValue(moduleParameter.PhysPosiInter_spineTargetDefaultStiffness);

        param_PhysPosiDefo_boneCollisionEnabled.checked = moduleParameter.PhysPosiDefo_boneCollisionEnabled;
        param_PhysPosiDefo_capsuleEnabled.checked = moduleParameter.PhysPosiDefo_capsuleEnabled
        param_PhysPosiDefo_voxelSize.value = moduleParameter.PhysPosiDefo_voxelSize;
        param_PhysPosiDefo_affineDensity.value = moduleParameter.PhysPosiDefo_affineDensity;
        param_PhysPosiDefo_targetDefaultStiffness.setValue(moduleParameter.PhysPosiDefo_targetDefaultStiffness);

        param_Kriging_defaultNugget.text = moduleParameter.Kriging_defaultNugget;
    }

    onVisibleChanged: {
        if (visible) initParameterValue();
    }

    onReset: {
        context.setDefaultModuleParameter();
        initParameterValue();
    }


    // TODO: present data to the user in a more convenient unit
    // TODO: document each parameter in the GUI
    // TODO: add a "default value" action
    ColumnLayout {
        GroupBox {
            Layout.fillWidth: true
            title: "Physics based Positioning - Common"
            GridLayout {
                columns: 2
                Label {
                    Layout.alignment: Qt.AlignRight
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
                    text: "Tibia/Patella constraint:"
                }
                Switch {
                    id: param_PhysPosi_tibiaPatellaConstraintEnabled
                    onCheckedChanged: { moduleParameter.PhysPosi_tibiaPatellaConstraintEnabled = checked; }
                    ToolTip {
                        text: "Enable the distance constraints between the patella and the tibial tuberosity"
                    }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    text: "soft joint stiffness:"
                }
                TextField {
                    id: param_PhysPosi_softJointStiffness
                    readOnly: false
                    validator: DoubleValidator {bottom: 1; top:1e10; notation:DoubleValidator.ScientificNotation}
                    onTextChanged: {
                        if (acceptableInput)
                            moduleParameter.PhysPosi_softJointStiffness = parseFloat(text);
                    }
                    ToolTip {
                        text: "default stiffness value"
                    }
                }                
            }
        }

        GroupBox {
            Layout.fillWidth: true
            title: "Pre-Position"
            GridLayout {
                columns: 2
                Label {
                    Layout.alignment: Qt.AlignRight
                    text: "bone collision:"
                }
                Switch {
                    id: param_PhysPosiInter_boneCollisionEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiInter_boneCollisionEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    text: "articular capsule:"
                }
                Switch {
                    id: param_PhysPosiInter_capsuleEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiInter_capsuleEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    text: "voxel size:"
                }
                SpinBox {
                    id: param_PhysPosiInter_voxelSize
                    minimumValue: 0
                    maximumValue: 0.1
                    decimals: 3
                    stepSize: 0.001 // 1 mm
                    suffix: "m"
                    onValueChanged: { moduleParameter.PhysPosiInter_voxelSize=value; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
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
                    text: "HBM nodes update:"
                }
                Switch {
                    id: param_PhysPosiInter_modelUpdateEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiInter_modelUpdateEnabled = checked; }
                    ToolTip {
                        text: "Enable the HBM nodes update functionnality"
                    }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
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
                columns: 2
                Label {
                    Layout.alignment: Qt.AlignRight
                    text: "bone collision:"
                }
                Switch {
                    id: param_PhysPosiDefo_boneCollisionEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiDefo_boneCollisionEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    text: "articular capsule:"
                }
                Switch {
                    id: param_PhysPosiDefo_capsuleEnabled
                    onCheckedChanged: { moduleParameter.PhysPosiDefo_capsuleEnabled = checked; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
                    text: "voxel size:"
                }
                SpinBox {
                    id: param_PhysPosiDefo_voxelSize
                    minimumValue: 0
                    maximumValue: 0.1
                    decimals: 3
                    stepSize: 0.001 // 1 mm
                    suffix: "m"
                    onValueChanged: { moduleParameter.PhysPosiDefo_voxelSize = value; }
                }
                Label {
                    Layout.alignment: Qt.AlignRight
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
            RowLayout
            {
                Text {
                    text : qsTr("Default nugget:")
                    horizontalAlignment : Text.AlignRight
    	        }
                TextField {
    		        id: param_Kriging_defaultNugget
                    horizontalAlignment : Text.AlignLeft
                    textColor: acceptableInput ? "black" : "red"
                    validator : DoubleValidator{ notation:DoubleValidator.ScientificNotation }
                    onTextChanged: {
                        if (acceptableInput)
                            moduleParameter.Kriging_defaultNugget = -1.*Math.abs(parseFloat(text));
                    }
    	        }
            }
        }
    }


}
