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

                    Layout.row: 1
                    Layout.column : 0
                    text: "Undo last"
                    onClicked:
                    {
                        context.Unblank(false)
                    }
                }
                Button
                {

                    Layout.row: 1
                    Layout.column : 1
                    text: "Undo all "
                    onClicked:
                    {
                        context.Unblank(true)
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

