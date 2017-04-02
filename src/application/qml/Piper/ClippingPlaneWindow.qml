import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow {
    title: "Clipping Plane Options"
    minimumWidth: 250

    ColumnLayout {
        RowLayout {
            GroupBox {
                title: "Activate Global Clipping"

                RowLayout {
                    ExclusiveGroup {
                        id: useGlobalClippingGroup
                    }
                    RadioButton {
                        text: "Activate"
                        id: activateGlobalClipping
                        exclusiveGroup: useGlobalClippingGroup
                        onCheckedChanged: {
                            if (checked === true) {
                                clippilngTools.enabled = true
                                contextVtkDisplay.UseGlobalClipping(true);
                                contextVtkDisplay.Refresh(false);
                            }
                        }
                    }
                    RadioButton {
                        text: "Deactivate"
                        id: deactivateGlobalClipping
                        checked: true
                        exclusiveGroup: useGlobalClippingGroup
                        onCheckedChanged: {
                            if (checked === true) {
                                clippilngTools.enabled = false
                                contextVtkDisplay.UseGlobalClipping(false);
                                contextVtkDisplay.Refresh(false);
                            }
                        }
                    }
                }
            }
        }

        RowLayout {
            GroupBox {
                title: "Tools"
                id: clippilngTools
                enabled: false

                GroupBox {
                    title: "Choose Clipping Plane"
                    ColumnLayout{
                        RowLayout {
                            ExclusiveGroup {
                                id: clippingPlaneGroup
                            }
                            RadioButton {
                                text: "X"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(1, 0, 0);
                                        contextVtkDisplay.Refresh(false);
                                    }
                                }
                            }
                            RadioButton {
                                text: "-X"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(-1, 0, 0);
                                        contextVtkDisplay.Refresh(false);
                                    }
                                }
                            }
                            RadioButton {
                                text: "Y"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(0, 1, 0);
                                        contextVtkDisplay.Refresh(false);
                                    }
                                }
                            }
                            RadioButton {
                                text: "-Y"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(0, -1, 0);
                                        contextVtkDisplay.Refresh(false);
                                    }
                                }
                            }
                            RadioButton {
                                text: "Z"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(0, 0, 1);
                                        contextVtkDisplay.Refresh(false);
                                    }
                                }
                            }
                            RadioButton {
                                text: "-Z"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(0, 0, -1);
                                        contextVtkDisplay.Refresh(false);
                                    }
                                }
                            }
                        }
                        RowLayout{
                            Label { text: "Distance:" }
                            SpinBox {
                                id: distance
                                minimumValue: -1000.000
                                maximumValue: 1000.000
                                decimals: 3
                                stepSize: 0.001
                                onValueChanged: {
                                    contextVtkDisplay.SetGlobalClipPlanePosition(distance.value);
                                    contextVtkDisplay.Refresh(false);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
