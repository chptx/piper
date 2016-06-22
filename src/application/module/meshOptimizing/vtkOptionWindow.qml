import Qt.labs.settings 1.0
import QtQuick.Dialogs 1.1
import QtQuick 2.3
import QtQuick.Window 2.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2
import Piper 1.0
import piper.VtkDisplay 1.0
import piper.meshOptimizing 1.0

ModuleToolWindow 
{
    title: "Vtk Options"
    Layout.fillWidth: true


        Rectangle 
        {
            id: rectVTK
            border.color: "black"
            anchors.top: computeQuality.bottom
            anchors.topMargin: 10
            anchors.bottomMargin: 80
            anchors.rightMargin: 5
            anchors.leftMargin: 5
            Layout.fillWidth: true
            Layout.fillHeight: true
            //Component.onCompleted: visible = myMeshoptimizing.qualityStatus
        
            Connections 
            {
                target: myMeshoptimizing
                onQualityStatusChanged: 
                {
                    //console.log(" qualityStatus : " + myMeshoptimizing.qualityStatus)
                    if (myMeshoptimizing.metric===qsTr("VTK")) 
                    {
                        rectVTK.visible = myMeshoptimizing.qualityStatus
                        if (myMeshoptimizing.qualityStatus) 
                        {
                            vtkjacobian.maximumValue=myMeshoptimizing.getMaxMetricValue(qsTr("scaledjacobian"))
                            vtkjacobian.minimumValue=myMeshoptimizing.getMinMetricValue(qsTr("scaledjacobian"))
                            vtkjacobian.value=myMeshoptimizing.getThreshold(qsTr("scaledjacobian"))
                        }
                    }
                    else
                        rectVTK.visible = false
                }
            }
            Text 
            {
                id: thresholdmetric
                text:"Scaled Jacobian Threshold: "
                font.pointSize: 9
                horizontalAlignment: Text.AlignLeft

            }

            TextInput 
            {
                id: thresholdjaco
                text:vtkjacobian.value.toPrecision(5)
                font.pointSize: 9
                //width: parent.width/3
                horizontalAlignment: Text.AlignLeft
            }
            Slider 
            {
                id: vtkjacobian
                stepSize: 0
                maximumValue: 1.0
                minimumValue: 0.0
                //value: 0.15
                updateValueWhileDragging: true
                onPressedChanged: 
                {
                    if (pressed==false) 
                    {
                        myMeshoptimizing.setThreshold(qsTr("scaledjacobian"),value)
                        myMeshoptimizing.computeQuality()
                    }
                }
            }
        
        }//rectVTK
    
    MeshOptimizing 
    {
        id: myMeshoptimizing
    }
}

       
