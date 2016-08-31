import QtQuick 2.3
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.2

import Piper 1.0
import piper.AnthropometryModule 1.0

ModuleLayout
{
    id: root

    AnthropometryModule {
        id:myAnthropometryModule
    }

    content: GroupBox {
        title: "Octave testing"
        GridLayout {
            columns: 2
            Label {text: "a:"}
            TextField {
                id: aValue
            }

            Label {text: "b:"}
            TextField {
                id: bValue
                width: 20
            }
            Button {
                Layout.columnSpan: 2
                Layout.fillWidth: true
                text: "Compute"
                onClicked: {
                    myAnthropometryModule.testOctaveCompute(aValue.text, bValue.text);
                }
            }

            Label {text: "a+b:"}
            TextField {
                id: resValue
                text: myAnthropometryModule.testOctaveComputeResult
            }
        }
    }
}
