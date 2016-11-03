import QtQuick 2.0
import QtQuick.Controls 1.4

ToolButton {
    checkable: true
    iconSource: "qrc:/icon/cursor.png"
    /// set the default interactor to come back to when this one is clicked again
    property Action defaultInteractor: null
    property bool isCurrentInteractor: false
    Label {
        anchors.fill: parent
        anchors.margins: 2
        horizontalAlignment: Text.AlighLeft
        verticalAlignment:   Text.AlignBottom
        text:parent.text
    }
    onClicked: {
        if (null === defaultInteractor) return;
        if (isCurrentInteractor) {
            isCurrentInteractor = false;
            defaultInteractor.trigger();
        }
        else
            isCurrentInteractor = true;
    }
}
