import QtQuick 2.5

Rectangle {
    id: root
    border.width: 1
    border.color: "gainsboro"
    color: "transparent"
    radius: 3
    property int contentMargin: 8
    width: children[0].width + 2*contentMargin
    height: children[0].height + 2*contentMargin
}
