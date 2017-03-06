import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.3

RowLayout {
    Image {
        id: image
        sourceSize.width: 24
        sourceSize.height: 24
        fillMode: Image.Stretch
    }
    Label {
        id: label
    }

    function update() {
        label.text = "Target list size: "
        if (project.targetSize()>0) {
            image.source = "qrc:///icon/greenCircle.png"
            label.text += project.targetSize();
        }
        else {
            image.source = "qrc:///icon/redCircle.png"
            label.text += "empty";
        }
    }

    Component.onCompleted: update()
    Connections {
        target: context
        onTargetChanged: update()
    }

}
