import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2

Dialog {
    id: root
    title: "Modules Parameters"
    standardButtons: StandardButton.Close
    visible: false
    width: 400

    function initParameterValue() {
        param_PhysPosiInter_autoStopNbIterationMax.value = moduleParameter.PhysPosi_autoStopNbIterationMax;
        param_PhysPosiInter_autoStopVelocity.value = moduleParameter.PhysPosi_autoStopVelocity;
        param_PhysPosi_boneCollision.checked = moduleParameter.PhysPosi_boneCollision;
        param_PhysPosiInter_voxelSize.value = moduleParameter.PhysPosiInter_voxelSize;
        param_PhysPosiInter_affineDensity.value = moduleParameter.PhysPosiInter_affineDensity;
        param_PhysPosiDefo_voxelSize.value = moduleParameter.PhysPosiDefo_voxelSize;
        param_PhysPosiDefo_affineDensity.value = moduleParameter.PhysPosiDefo_affineDensity;
    }

    onVisibleChanged: {
        if (visible) initParameterValue();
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
                    text: "maximum number of iterations: "
                }
                SpinBox {
                    id: param_PhysPosiInter_autoStopNbIterationMax
                    minimumValue: 0
                    maximumValue: 10000
                    decimals: 0
                    stepSize: 10
                    onValueChanged: { moduleParameter.PhysPosi_autoStopNbIterationMax=value; }
                }
                Label {
                    text: "velocity: "
                }
                SpinBox {
                    id: param_PhysPosiInter_autoStopVelocity
                    minimumValue: 0
                    maximumValue: 1
                    decimals: 14
                    stepSize: 1e-14
                    suffix: "m/s"
                    onValueChanged: { moduleParameter.PhysPosi_autoStopVelocity=value; }
                }
                Label {
                    text: "bone collision: "
                }
                Switch {
                    id: param_PhysPosi_boneCollision
                    onCheckedChanged: { moduleParameter.PhysPosi_boneCollision = checked; }
                }
            }
        }

        GroupBox {
            Layout.fillWidth: true
            title: "Physics based Positioning - Interactive "
            GridLayout {
                columns: 2
                Label {
                    text: "voxel size: "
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
                    text: "affine density: "
                }
                SpinBox {
                    id: param_PhysPosiInter_affineDensity
                    minimumValue: 0
                    maximumValue: 10000
                    suffix: "/m3"
                    onValueChanged: { moduleParameter.PhysPosiInter_affineDensity = value; }
                }
            }
        }

        GroupBox {
            Layout.fillWidth: true
            title: "Physics based Positioning - Deformation"
            GridLayout {
                columns: 2
                Label {
                    text: "voxel size: "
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
                    text: "affine density: "
                }
                SpinBox {
                    id: param_PhysPosiDefo_affineDensity
                    minimumValue: 0
                    maximumValue: 10000
                    suffix: "/m3"
                    onValueChanged: { moduleParameter.PhysPosiDefo_affineDensity = value; }
                }
            }
        }
    }


}
