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
                           "\nWEIGHT: " + "Subject stands on scales (nude or wearing lightweight undergarments) with
feet parallel and weight distributed equally on both feet." +
                           "\nSTANDING HEIGHT: " + "Subject stands erect, head in the Frankfort plane, heels together,
and weight distributed equally on both feet. With the arm of the anthropometer firmly
64 MADYMO Utilities Manual Release 7.5 touching the scalp, measure the vertical
distance from the standing surface to the top of the head." +
                           "\nSHOULDER HEIGHT " + "Subject stands erect looking straight ahead, heels together, and
weight distributed equally on both feet. With an anthropometer, measure the vertical
distance from the standing surface to the right acromial landmark.  " +
                           "\nARMPIT HEIGHT " + "Measurement derived by subtracting Scye Circumference divided
by π. from Shoulder Height (see above). Scye Circumference: Subject stands erect
looking straight ahead. The right arm is abducted sufficiently to allow placement of a
tape into the axilla. With a tape passing through the axilla, over the anterior and
posterior vertical scye landmarks and over the right acromial landmark, measure the
circumference of the scye. The axillary tissue is not compressed. " +
                           "\nWAIST HEIGHT " + "Subject stands erect, his head in the Frankfort plane.Using an
anthropometer, measure the distance from the standing surface to the omphalion
landmark. The subject must not pull in his stomach." +
                           "\nSEATED HEIGHT " + "Subject sits erect, head in the Frankfort plane, upper arms hanging
relaxed, forearms and hands extended forward horizontally. With the anthropometer
arm firmly touching the scalp, measure the vertical distance from the sitting surface to
the top of the head. " +
                           "\nHEAD LENGTH " + "Subject sits. With a spreading calliper, measure in the midsagittal
plane the maximum length of the head between the glabella landmark and the occiput." +
                           "\nHEAD BREADTH " + "Subject sits. With a spreading calliper measure the maximum
horizontal breadth of the head above the level of the ears." +
                           "\nHEAD TO CHIN HEIGHT " + "Subject stands under the headboard looking straight ahead.
The headboard is adjusted so that its vertical and horizontal planes are in firm contact
with the back and the top of the head. Positioning the head in the Frankfort plane and
using the special gauge, measure the vertical distance from the horizontal plane to the
menton landmark." +
                           "\nNECK CIRCUMFERENCE " + "" +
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
