import QtQuick.Controls 1.4

Action {
    property string moduleSource
    enabled: !context.isBusy
}
