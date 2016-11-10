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
                           model: [ "Repositioning", "Personalization" ]
                           onCurrentIndexChanged: {

                               if(currentText=="Repositioning"){
                                    textArea.text = "Repos Text"
                                    image.source = ".\application\module\contourDeformation\image1.png"
                               }
                               if(currentText=="Personalization"){
                                    textArea.text = "Personalization Text"
                                    image.source = ".\application\module\contourDeformation\image1.png"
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
                       width: 240
                       text:
                           "Lorem ipsum dolor sit amet, consectetur adipisicing elit, " +
                           "sed do eiusmod tempor incididunt ut labore et dolore magna " +
                           "aliqua. Ut enim ad minim veniam, quis nostrud exercitation " +
                           "ullamco laboris nisi ut aliquip ex ea commodo cosnsequat. ";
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
