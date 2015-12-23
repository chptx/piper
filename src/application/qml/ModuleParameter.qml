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
                    text: "bone collision: "
                }
                Switch {
                    checked: moduleParameter.PhysPosi_boneCollision
                    onCheckedChanged: {
                        moduleParameter.PhysPosi_boneCollision=checked;
                    }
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
                    minimumValue: 0
                    maximumValue: 0.1
                    decimals: 3
                    stepSize: 0.001 // 1 mm
                    suffix: "m"
                    value: moduleParameter.PhysPosiInter_voxelSize
                    onValueChanged: {
                        moduleParameter.PhysPosiInter_voxelSize=value;
                    }
                }
                Label {
                    text: "affine density: "
                }
                SpinBox {
                    minimumValue: 0
                    maximumValue: 10000
                    suffix: "/m3"
                    value: moduleParameter.PhysPosiInter_affineDensity
                    onValueChanged: {
                        moduleParameter.PhysPosiInter_affineDensity=value;
                    }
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
                    minimumValue: 0
                    maximumValue: 0.1
                    decimals: 3
                    stepSize: 0.001 // 1 mm
                    suffix: "m"
                    value: moduleParameter.PhysPosiDefo_voxelSize
                    onValueChanged: {
                        moduleParameter.PhysPosiDefo_voxelSize=value;
                    }
                }
                Label {
                    text: "affine density: "
                }
                SpinBox {
                    minimumValue: 0
                    maximumValue: 10000
                    suffix: "/m3"
                    value: moduleParameter.PhysPosiDefo_affineDensity
                    onValueChanged: {
                        moduleParameter.PhysPosiDefo_affineDensity=value;
                    }
                }
            }
        }
    }


}
