import QtQuick 2.0
import QtQuick.Controls 1.3
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2

Dialog {
    title: "Model Properties..."
    standardButtons: StandardButton.Ok | StandardButton.Cancel
    visible: false

    Component.onCompleted: {width=500;
        resetPropertyWindow();
        context.modelChanged.connect(resetPropertyWindow);}

    property alias modelLengthUnit : lengthUnitCombo.currentText


    GridLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        columns: 3
   
        Label {
            Layout.alignment: Qt.AlignRight
            text: "Model units: "
        }
        ComboBox {
            id: lengthUnitCombo
            currentIndex: 3
            model: ListModel {
                ListElement {text: "m"}
                ListElement {text: "dm"}
                ListElement {text: "cm"}
                ListElement {text: "mm"}
            }
        }

    }

      function setLengthUnitComboIndex(){
        switch(context.modelLengthUnit){
            case "m":
            lengthUnitCombo.currentIndex = 0;
            break;
            case "dm":
            lengthUnitCombo.currentIndex = 1;
            break;
            case "cm":
            lengthUnitCombo.currentIndex = 2;
            break;
            case "mm":
            lengthUnitCombo.currentIndex = 3;
            break;
        }
            
      }

    function resetPropertyWindow(){
       setLengthUnitComboIndex();
     }

}
