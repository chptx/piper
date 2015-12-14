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
        sofaScene.statusChanged.connect(resetToolsMenus)
        sofaScene.statusChanged.connect(updateSofa)
	}
    Rectangle {
        Layout.fillWidth: true
        height:childrenRect.height
            GroupBox {
            Layout.fillWidth: true
            title: "Clipping plane"
            ColumnLayout{
                  GroupBox{
                      title: " "
                     RowLayout{
                        Button {
			                id: clipPlaneBtn
			                text: "clipPlane"
                            tooltip: "activate ClippingPlane"
                            checkable : true
                            checked: false
                            onClicked: {
				                mySofaDisplay.setItemProperty(sofaScene, "Clip","active",clipPlaneBtn.checked)
			                }
		                }
                        Button {
			                id: clipPlaneUpdateBtn
			                text: "update"
                            tooltip: "update ClipPlane normal/position"
                            onClicked: {
				                updateSofa()
			                }
		                }
                     }
                  }

                RowLayout{
                    GroupBox{
                        title:"Normal"
                        RowLayout{
                            Label{ text:"X"}
                        SpinBox { id: normalX; 
                            decimals: 2
                            minimumValue: -999
                            maximumValue: 999
                            stepSize: 1
                            value: 0
                            onValueChanged: {
                                updateSofa()    
                            }
                        }
                        Label{ text:"Y"}
                        SpinBox { id: normalY; 
                            decimals: 2
                            minimumValue: -999
                            maximumValue: 999
                            stepSize: 1
                            value: -1
                            onValueChanged: {
                                updateSofa()  
                            }
                        }
                        Label{ text:"Z"}
                        SpinBox { id: normalZ; 
                            decimals: 2
                            minimumValue: -999
                            maximumValue: 999
                            stepSize: 1
                            value: 0
                            onValueChanged: {
                                updateSofa()  
                            }
                        }
                    }
                    }
                    GroupBox{
                        title:"Position"
                        RowLayout{
                        Label{ text:"X"}
                        SpinBox { id: posX; 
                            decimals: 2
                            minimumValue: -999
                            maximumValue: 999
                            stepSize: 1
                            value: 0
                            onValueChanged:{
                                updateSofa()  
                            }
                        }
                        Label{ text:"Y"}
                        SpinBox { id: posY; 
                            decimals: 2
                            minimumValue: -999
                            maximumValue: 999
                            stepSize: 1
                            value: -50
                            onValueChanged:{
                                updateSofa()  
                            }
                        }
                        Label{ text:"Z"}
                        SpinBox { id: posZ; 
                            decimals: 2
                            minimumValue: -999
                            maximumValue: 999
                            stepSize: 1
                            value: 0
                            onValueChanged:{
                                updateSofa()  
                            }
                        }
                    }
                }
                }
                }
            }
        }

    function resetToolsMenus(){
      clipPlaneBtn.checked = false
    }

    function updateSofa(){
        mySofaDisplay.setItemProperty(sofaScene,"Clip","normal",[[[normalX.value,normalY.value,normalZ.value]]])
        mySofaDisplay.setItemProperty(sofaScene,"Clip","position",[[[posX.value,posY.value,posZ.value]]])
        sofaScene.step()
    }


} 

