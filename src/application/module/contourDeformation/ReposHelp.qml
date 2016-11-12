import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow {
        id:root
       ColumnLayout{

           GroupBox{

               ColumnLayout{

                   TextArea {
                       id:textArea
                       width: 240
                       //anchors.fill: root
                       text:
                           " Load ContourCL file :   \n " +
                           " Use Targets : \n " +
                           " Module Opacity : \n " +
                           " Contour CL opacity : \n " +
                           " Repositioning Parameters : \n " +
                           " \tSelect joint \n" +
                           " \tSelect side \n" +
                           " \tSelect type \n" +
                           " \tAngle \n" +
                           " \tGenerate Contours \n" +
                           " \tDeform Contours \n" +
                           " \tReposition \n";
                   }

               }

           }


       }

}
