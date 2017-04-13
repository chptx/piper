import QtQuick.Controls 1.4

Action {
    property string moduleSource
    property string letter: "FIXME"
    property string color: "white"
    enabled: !context.isBusy
}
