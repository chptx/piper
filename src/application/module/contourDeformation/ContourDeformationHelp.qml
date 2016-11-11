import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow {

       ColumnLayout{

           GroupBox{

               ColumnLayout{

                   RowLayout{

                       Label{
                           text:"Window : "
                       }
                       ComboBox {
                           width: 200
                           model: [ "Positioning", "Personalization" ]
                           currentIndex: -1
                           onCurrentIndexChanged: {

                               if(currentText=="Positioning"){
                                    textArea.text = "Steps to re-position the model using the contour deformation module:\n"+
                                    +"1. Copy the contourCL.xml in the bin folder. \n"+
                                    +"2. Open up PIPER and load the GHBMC model.\n"+
                                    +"3. Open Repositioning window by clicking on the \"Repos\" button on the right panel.\n"+
                                    +"4. Click on the \"create contourCL\" check-box to create the contour control line.\n"+
                                    +"5. Select the joint to be re-positioned. **(Hip repositioning requires contour file to be loaded first)\n"+
                                    +"6. Select the side.\n"+
                                    +"7. Select the type of movement intended.\n"+
                                    +"8. Enter the angle.\n"+
                                    +"9. Click on the \"Generate contours\" button to create the contours and wait for the contours to be generated.\n"+
                                    +"10. Click on the \"Deform Contours\" button to deform the contours.\n"+
                                    +"11. Check the \"Perform  pre-processing\" check-box if pre-processed information is not present.\n"+
                                    +"12. Click on the \"Reposition\" button to re-position the model to the new position and wait for the re-positioning to be completed.\n"+
                                    +"13. Repeat steps from 4 through 11 to reposition in any other way.\n";
                                    image.source = "./application/module/contourDeformation/image1.png"
                               }
                               if(currentText=="Personalization"){
                                    textArea.text = "Personalization Text"
                                    image.source = "./application/module/contourDeformation/image1.png"
                               }

                           }
                       }

                   }

               }
           }
           GroupBox{

               ColumnLayout{

                   TextArea {
                       id:textArea
                       width: 500
                       text:"Steps to re-position the model using the contour deformation module:\n"+
                             +"1. Copy the contourCL.xml in the bin folder. \n"+
                             +"2. Open up PIPER and load the GHBMC model.\n"+
                             +"3. Open Repositioning window by clicking on the \"Repos\" button on the right panel.\n"+
                             +"4. Click on the \"create contourCL\" check-box to create the contour control line.\n"+
                             +"5. Select the joint to be re-positioned. **(Hip repositioning requires contour file to be loaded first)\n"+
                             +"6. Select the side.\n"+
                             +"7. Select the type of movement intended.\n"+
                             +"8. Enter the angle.\n"+
                             +"9. Click on the \"Generate contours\" button to create the contours and wait for the contours to be generated.\n"+
                             +"10. Click on the \"Deform Contours\" button to deform the contours.\n"+
                             +"11. Check the \"Perform  pre-processing\" check-box if pre-processed information is not present.\n"+
                             +"12. Click on the \"Reposition\" button to re-position the model to the new position and wait for the re-positioning to be completed.\n"+
                             +"13. Repeat steps from 4 through 11 to reposition in any other way.\n";
                   }

               }

           }
           GroupBox{

               ColumnLayout{

                   Image {
                       id : image
                       width: 130; height: 100
                       //source: ".\application\module\contourDeformation\qtlogo.png"
                   }

               }

           }

       }

}
