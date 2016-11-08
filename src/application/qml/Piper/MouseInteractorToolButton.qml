import QtQuick 2.0
import QtQuick.Controls 1.4

ToolButton {
    id: root
    checkable: true
    iconSource: "qrc:/icon/cursor.png"
    /// set the default interactor to come back to when this one is clicked again
    property Action defaultInteractor: null
    property bool isCurrentInteractor: false
    Label {
        anchors.fill: parent
        anchors.margins: 2
        horizontalAlignment: Text.AlighLeft
        verticalAlignment: Text.AlignBottom
        text: parent.text
    }
//    onClicked: {
//        if (null === defaultInteractor) return;
//        if (isCurrentInteractor) {
//            isCurrentInteractor = false;
//            defaultInteractor.trigger();
//        }
////        else
////            isCurrentInteractor = true;
//    }
//    Connections {
//        target: action
//        onTriggered: {
//            if (null === source) return;
//            console.log("onTriggered begin", source, root, checked, isCurrentInteractor, text);
//            if (isCurrentInteractor && null !== defaultInteractor) {
//                isCurrentInteractor = false;
//                defaultInteractor.trigger();
//            }
//            else
//                isCurrentInteractor = checked;
//            console.log("onTriggered end", checked, isCurrentInteractor, text);
//        }
//    }
}
