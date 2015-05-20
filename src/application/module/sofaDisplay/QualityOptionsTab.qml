import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

ScrollView {
    id: displayToolsTab
    horizontalScrollBarPolicy: Qt.ScrollBarAlwaysOff
    Layout.fillWidth: true

    Component.onCompleted: {
        sofaScene.statusChanged.connect(resetQualityMenus)
	}

    Rectangle {
      //  anchors.fill: parent
        Layout.fillWidth: true
        height:childrenRect.height
        ColumnLayout {
        Layout.fillWidth: true
        height:childrenRect.height
        GroupBox {
            Layout.fillWidth: true
            // anchors.fill: parent
            RowLayout {
                CheckBox {id: lightChkbx; text: "draw quality with lights"; checked: false; 
                    onClicked:
                    {
                        mySofaDisplay.setQualityLightActivated(sofaScene,checked)
                    } 
                }
                CheckBox {id: alphaChkbx; text: "draw quality with transparency"; checked: false; 
                    onClicked:
                    {
                        mySofaDisplay.setQualityAlphaActivated(sofaScene,checked)
                        sofaScene.step()
                    } 
                }
            }
        }

        GroupBox {
            Layout.fillWidth: true
            // anchors.fill: parent
            RowLayout {
            ColumnLayout {
                 RowLayout {
                    CheckBox {id: range1Chkbx; text: "range1"; checked: true; 
                        onClicked:
                        {
                            mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/dataDisplayTopo","displayRange1",checked)
                            sofaScene.step()
                        } 
                    }
                    SpinBox { id: range1Lbx; 
                        value: -1
                        decimals: 2
                        minimumValue: -99
                        stepSize: 0.1
                        onEditingFinished:{
                        }
                    }
                    SpinBox { id: range1Ubx; 
                        decimals: 2
                        minimumValue: -99
                        stepSize: 0.1
                        value: 0.5
                        onEditingFinished:{
                        range2Lbx.value = value
                        }
                    }
                    

                     
                }
                RowLayout {
                    CheckBox {id: range2Chkbx; text: "range2"; checked: true; 
                        onClicked:
                        {
                            mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/dataDisplayTopo","displayRange2",checked)
                            sofaScene.step()
                        } 
                    }
                    SpinBox { id: range2Lbx; 
                        decimals: 2
                        minimumValue: -99
                        stepSize: 0.1
                        value: 0.5
                        enabled: false

                    }
                    SpinBox { id: range2Ubx; 
                        decimals: 2
                        minimumValue: -99
                        stepSize: 0.1
                        value: 0.8

                        enabled: false
                    }
                }
                RowLayout {
                    CheckBox {id: range3Chkbx; text: "range3"; checked: true; 
                        onClicked:
                        {
                            mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/dataDisplayTopo","displayRange3",checked)
                            sofaScene.step()
                        } 
                    }
                    SpinBox { id: range3Lbx; 
                        decimals: 2
                        minimumValue: -99
                        stepSize: 0.1
                        value: 0.8
                        onEditingFinished:{
                            range2Ubx.value = value;
                        }
                    }
                    SpinBox { id: range3Ubx; 
                        decimals: 2
                        minimumValue: -99
                        stepSize: 0.1
                        value: 1.2
                        onEditingFinished:{
                        }
                    }
                }
            }
            Button {
		        text: "ok"
		        tooltip: "update range values"
	  
		        onClicked: {
                    updateRanges()
		        }
		    }
            }
        }
        }
    }
    function resetQualityMenus(){
       lightChkbx.checked = false
       alphaChkbx.checked = false
       range1Chkbx.checked = true
       range2Chkbx.checked = true
       range3Chkbx.checked = true
    }

    function updateRanges(){
        mySofaDisplay.setModelAndEntityItemProperty(sofaScene,"displayQuality/dataDisplayTopo","userRange",[[[range1Lbx.value,range1Ubx.value,range3Lbx.value,range3Ubx.value]]])
        sofaScene.step()
    }
}