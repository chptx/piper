import QtQuick 2.3
import QtQuick.Window 2.2
//import QtQuick.Dialogs 1.2
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import "qrc:/qml"

ModuleToolWindow {
    title: "Display Control"

    GridLayout {
        id: gridLayout1
        columns: 1

        CheckBox {
            id: checkBox1
            text: qsTr("Bones")
        }

        CheckBox {
            id: checkBox2
            text: qsTr("Skin")
        }

        CheckBox {
            id: checkBox3
            text: qsTr("Landmarks")
        }

        CheckBox {
            id: checkBox4
            text: qsTr("Frames")
        }
    }

}
