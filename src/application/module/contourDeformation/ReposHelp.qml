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
                           " Load ContourCL file :   It loads the contourCL metadata. It is required for generation of contours around the body and the information require to position the model. In current piper application contourCL is the yellow highlighted line segment. It is basically made up by joining the anatomical landmarks of the human body.\n " +
                           " Load Contours File icon : User can externally load the contours. Curently It is used when one wants to the the repositioning at hip joint. \n " +
                           " Module Opacity : It controls the opacity of human body model.\n " +
                           " Contour CL opacity : It controls the opacity of contourCL and generated contours. \n " +
                           " Repositioning Parameters : This section does the positioning of the model by asking the user to selct the joint at which he wants to do the positioning, the type of movement, the side(left/right) and the angle(with respect to the current position).\n " +
                           " \tSelect joint : Select the joint from a list of joints- Knee, Ankle, Hip, Neck, Elbow or Wrist \n" +
                           " \tSelect side : Left or Right Side\n" +
                           " \tSelect type : Type of movement- Flexion/Extension, Inversion/Aversion, Lateral Rotation or Lateral Flexion etc. \n" +
                           " \tAngle : Angle must be given with respect to the current position. eg. A value of 10degree at LEFT KNEE joint shall do a flexion of knee by an angle of 10 degree. \n" +
                           " \tGenerate Contours : •	Contours are typically closed non-intersecting curves like circle, ellipse or a polyline enveloping the HBM. In some cases they can also be open cubic splines. The contour modification routines shall modify them accordingly.
•	Typically, the contours should not be on the skin but slightly bigger and away from surface of mesh. Generate contour will create these contours.
   \n" +
                           " \tDeform Contours : Contours and Bones will be deformed by the input angle at the selected joint. \n" +
                           " \tReposition : model will be repositioned. \n";
                   }

               }

           }


       }

}
