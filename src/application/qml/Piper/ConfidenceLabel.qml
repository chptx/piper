import QtQuick 2.5
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.3

RowLayout {
    id: root
    property string highConfidenceText: "High confidence"
    property string mediumConfidenceText: "Medium confidence"
    property string lowConfidenceText: "Low confidence"

    property int confidence: 0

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
        if (0 === root.confidence) {
            image.source = "qrc:///icon/greenCircle.png";
            label.text = highConfidenceText;
        }
        else if (1 == root.confidence) {
            image.source = "qrc:///icon/orangeCircle.png";
            label.text = mediumConfidenceText;
        }
        else if  (2 == root.confidence) {
            image.source = "qrc:///icon/redCircle.png";
            label.text = lowConfidenceText;
        }
        else
            console.warn("Invalid confidence value", root.confidence);
    }

    onConfidenceChanged: update()

    Component.onCompleted: update()

}
