import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow {

    id:root
    minimumHeight : 350
    minimumWidth : 750


    ColumnLayout{
        height : 350
        width:750

        RowLayout{

            Label{
                text:"Window : "
            }
            ComboBox {
                width : 500
                model: [ "Positioning", "Personalization" ]
                currentIndex: -1
                onCurrentIndexChanged: {

                    if(currentText=="Positioning"){
                         textArea.text = "Steps to re-position the model using the contour deformation module:\n\n"+
                         "\t1. Copy the contourCL.xml in the bin folder. \n"+
                         "\t2. Open up PIPER and load the GHBMC model.\n"+
                         "\t3. Open Repositioning window by clicking on the \"Repos\" button on the right panel.\n"+
                         "\t4. Click on the \"create contourCL\" check-box to create the contour control line.\n"+
                         "\t5. Select the joint to be re-positioned. **(Hip repositioning requires contour file to be loaded first)\n"+
                         "\t6. Select the side.\n"+
                         "\t7. Select the type of movement intended.\n"+
                         "\t8. Enter the angle.\n"+
                         "\t9. Click on the \"Generate contours\" button to create the contours and wait for the contours to be generated.\n"+
                         "\t10. Click on the \"Deform Contours\" button to deform the contours.\n"+
                         "\t11. Check the \"Perform  pre-processing\" check-box if pre-processed information is not present.\n"+
                         "\t12. Click on the \"Reposition\" button to re-position the model to the new position and wait for the re-positioning to be completed.\n"+
                         "\t13. Repeat steps from 4 through 11 to reposition in any other way.\n";

                    }
                    if(currentText=="Personalization"){
                         textArea.text = "Steps to personalize the model using the contour deformation module:\n\n"+
                         "\t1. Copy the contourCL.xml in the bin folder. \n"+
                         "\t2. Open up PIPER and load the GHBMC model.\n"+
                         "\t3. Open Repositioning window by clicking on the \"Repos\" button on the right panel.\n"+
                         "\t4. Click on the \"create contourCL\" check-box to create the contour control line.\n"+
                         "\t5. Select the joint to be re-positioned. **(Hip repositioning requires contour file to be loaded first)\n"+
                         "\t6. Select the side.\n"+
                         "\t7. Select the type of movement intended.\n"+
                         "\t8. Enter the angle.\n"+
                         "\t9. Click on the \"Generate contours\" button to create the contours and wait for the contours to be generated.\n"+
                         "\t10. Click on the \"Deform Contours\" button to deform the contours.\n"+
                         "\t11. Check the \"Perform  pre-processing\" check-box if pre-processed information is not present.\n"+
                         "\t12. Click on the \"Reposition\" button to re-position the model to the new position and wait for the re-positioning to be completed.\n"+
                         "\t13. Repeat steps from 4 through 11 to reposition in any other way.\n";

                    }

                }
            }

        }

        Rectangle{
            height : 350
            width: 750
            color : "transparent"
             TextArea {
                    id:textArea
                    anchors.fill : parent
                    text:"Steps to re-position the model using the contour deformation module:\n\n"+
                    "\t1. Copy the contourCL.xml in the bin folder. \n"+
                    "\t2. Open up PIPER and load the GHBMC model.\n"+
                    "\t3. Open Repositioning window by clicking on the \"Repos\" button on the right panel.\n"+
                    "\t4. Click on the \"create contourCL\" check-box to create the contour control line.\n"+
                    "\t5. Select the joint to be re-positioned. **(Hip repositioning requires contour file to be loaded first)\n"+
                    "\t6. Select the side.\n"+
                    "\t7. Select the type of movement intended.\n"+
                    "\t8. Enter the angle.\n"+
                    "\t9. Click on the \"Generate contours\" button to create the contours and wait for the contours to be generated.\n"+
                    "\t10. Click on the \"Deform Contours\" button to deform the contours.\n"+
                    "\t11. Check the \"Perform  pre-processing\" check-box if pre-processed information is not present.\n"+
                    "\t12. Click on the \"Reposition\" button to re-position the model to the new position and wait for the re-positioning to be completed.\n"+
                    "\t13. Repeat steps from 4 through 11 to reposition in any other way.\n";

             }
       }





       }

}
