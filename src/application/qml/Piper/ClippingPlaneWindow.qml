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
                                contextVtkDisplay.Render();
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
                                contextVtkDisplay.Render();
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
                                        contextVtkDisplay.Render();
                                    }
                                }
                            }
                            RadioButton {
                                text: "-X"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(-1, 0, 0);
                                        contextVtkDisplay.Render();
                                    }
                                }
                            }
                            RadioButton {
                                text: "Y"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(0, 1, 0);
                                        contextVtkDisplay.Render();
                                    }
                                }
                            }
                            RadioButton {
                                text: "-Y"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(0, -1, 0);
                                        contextVtkDisplay.Render();
                                    }
                                }
                            }
                            RadioButton {
                                text: "Z"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(0, 0, 1);
                                        contextVtkDisplay.Render();
                                    }
                                }
                            }
                            RadioButton {
                                text: "-Z"
                                exclusiveGroup: clippingPlaneGroup
                                onCheckedChanged: {
                                    if (checked === true) {
                                        contextVtkDisplay.SetGlobalClipPlaneNormal(0, 0, -1);
                                        contextVtkDisplay.Render();
                                    }
                                }
                            }
                        }
                        RowLayout{
                            Label { text: "Distance:" }
                            SpinBox {
                                id: distance
                                decimals: 3
                                stepSize: 0.1
                                minimumValue: -99999999
                                maximumValue: 99999999
                                value: 0
                                onValueChanged: {
                                    contextVtkDisplay.SetGlobalClipPlanePosition(distance.value);
                                    contextVtkDisplay.Render();
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
