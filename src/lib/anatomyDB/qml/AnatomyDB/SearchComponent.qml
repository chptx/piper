import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.4
import QtQml.Models 2.2

Rectangle{
    id: searchComponent
    objectName: "searchComponent"

    //default values :
    height: 30
    radius: 5
    color: "lightgrey"

    //list model to refer to for the search
    property var refListModel
    //text to display at the beggining, default value "Search..."
    property string defaultText : "Search ..."


    TextField{
        id: searchField
        anchors.fill: parent
        anchors.margins: 3

        objectName: "searchfield"
        cursorPosition: 4

        placeholderText: defaultText

        style: TextFieldStyle{
            textColor: "black"
            background: Rectangle {
                color: "white"
                radius: 2
            }
        }
    }


    //Function to use to check if an item of the model list matches the value of the text field
    function matchIndex(i){
        var keyword = searchField.text;
        if(keyword == "") return false;//If no keyword, no match

        var itemword = refListModel.getListValue(i);
        var match = itemword.toLowerCase().indexOf(keyword.toLowerCase());
        if(match>=0) {
            return true;
        }
        else return false;
    }
}
