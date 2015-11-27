import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.1
import QtQuick.Dialogs 1.2

Dialog {
    id: root
    title: "Modules Parameters"
    standardButtons: StandardButton.Close
    visible: false
    width: 400

    GroupBox {
        title: "Physics based Interactive Positioning"
        GridLayout {
            columns: 2
            Label {
                text: "affine_density: "
            }
            SpinBox {
                id: affine_density
                minimumValue: 0
                maximumValue: 10000
                value: moduleParameter.PhysPosiInter_affineDensity
            }
        }
    }

}
