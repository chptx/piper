import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0
import QtQuick.Dialogs 1.1
import QtQml 2.2

ModuleToolWindow
{
    title: "Blanking"
    id: root
    width : childrenRect.width + 20
    height : childrenRect.height + 20
    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins : 10
        GroupBox
        {
            title:"Blank elements"
            GridLayout
            {
                anchors.centerIn: parent        
                Button
                {
                    Layout.row: 0
                    Layout.columnSpan : 2
                    text: "Blank selected elements"
                    anchors.horizontalCenter : parent.horizontalCenter      
                    onClicked:
                    {
                        context.BlankSelectedElements()
                    }
                }
                Button
                {
                    id: buttonUndoLast
                    Layout.row: 1
                    Layout.column : 0
                    text: "Undo last"
                    enabled: contextVtkDisplay.GetBlankLevel() > 0
                    onClicked:
                    {
                        context.Unblank(false)
                    }
                    Connections
                    {
                        target: contextVtkDisplay
                        onBlankLevelChanged: buttonUndoLast.enabled = contextVtkDisplay.GetBlankLevel() > 0
                    }
                }
                Button
                {
                    id: buttonUndoAll
                    Layout.row: 1
                    Layout.column : 1
                    text: "Undo all "
                    enabled : contextVtkDisplay.GetBlankLevel() > 0
                    onClicked:
                    {
                        context.Unblank(true)
                    }
                    Connections
                    {
                        target: contextVtkDisplay
                        onBlankLevelChanged: buttonUndoAll.enabled = contextVtkDisplay.GetBlankLevel() > 0
                    }
                }
            }
        }
    }
    Component.onCompleted:
    {
        adjustWindowSizeToContent(20, 20)
    }
}

