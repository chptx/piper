import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

import Piper 1.0

ModuleToolWindow {
       id : root
       height: 400
       title : "GEBOD Personalization "

       ColumnLayout{


           GroupBox{

               ColumnLayout{

                   TextArea {
                       id:textArea
                       width: 240
                       height: root.height
                       text:
                           "\nWEIGHT " +
                           "\nSTANDING HEIGHT " +
                           "\nSHOULDER HEIGHT " +
                           "\nARMPIT HEIGHT " +
                           "\nWAIST HEIGHT " +
                           "\nSEATED HEIGHT " +
                           "\nHEAD LENGTH " +
                           "\nHEAD BREADTH " +
                           "\nHEAD TO CHIN HEIGHT " +
                           "\nNECK CIRCUMFERENCE " +
                           "\nSHOULDER BREADTH " +
                           "\nCHEST DEPTH " +
                           "\nCHEST BREADTH " +
                           "\nWAIST DEPTH " +
                           "\nWAIST BREADTH " +
                           "\nBUTTOCK DEPTH " +
                           "\nHIP BREADTH, STANDING " +
                           "\nSHOULDER TO ELBOW LENGTH " +
                           "\nFOREARM-HAND LENGTH " +
                           "\nBICEPS CIRCUMFERENCE " +
                           "\nELBOW CIRCUMFERENCE " +
                           "\nFOREARM CIRCUMFERENCE " +
                           "\nWRIST CIRCUMFERENCE " +
                           "\nKNEE HEIGHT, SEATED " +
                           "\nTHIGH CIRCUMFERENCE " +
                           "\nUPPER LEG CIRCUMFERENCE " +
                           "\nKNEE CIRCUMFERENCE " +
                           "\nCALF CIRCUMFERENCE " +
                           "\nANKLE CIRCUMFERENCE " +
                           "\nANKLE HEIGHT, OUTSIDE " +
                           "\nFOOT BREADTH " +
                           "\nFOOT LENGTH " +
                           "\nHAND BREADTH " +
                           "\nHAND LENGTH " +
                           "\nHAND DEPTH ";



                   }

               }

           }


       }

}
