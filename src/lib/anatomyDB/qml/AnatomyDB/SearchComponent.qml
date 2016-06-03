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
    property ListModel refListModel     
    //role of the list model to match
    property string roleToTest
    //text to display at the beggining, default value "Search..."
    property string defaultText : "Search ..."

    TextField{
        id: searchField
        anchors.fill: parent
        anchors.margins: 3

        property int nbFound: 0

        objectName: "searchfield"
        cursorPosition: 4

        placeholderText: defaultText

        style: TextFieldStyle{
            textColor: "black"
            background: Rectangle {
                color: (searchField.nbFound == -1) ? "#ffdddd" : "white" //If no found lightred, else white
                radius: 2
            }
        }

        onTextChanged: {
            selectMatches(searchField.text);
        }
    }

    //Function to use only inside the component
    function insertSelectedValue(i,value){
        refListModel.set(i, {"selected":value});
    }

    //Function to use to check if an item of the model list matches the value of the text field
    function matchIndex(i){
        var keyword = searchField.text;
        if(keyword == "") return false;//If no keyword, no match
        if(refListModel.get(i).selected) return true;   //If match ...
        else return false;
    }

    //function used when the text field changes.
    function selectMatches(keyword){
        var length = refListModel.rowCount();
        var match;
        var nbMatches = 0;
        searchField.nbFound = 0;

        if(keyword == "") { //If no keyword
            for( var i=0; i < length ; ++i ) { //For each element of the list model
                insertSelectedValue(i,false);       //No selection
            }
        }else{
            for( var i=0; i < length ; ++i ) { //For each element of the list model
                //get the location of keyword in the test property of object i in the list
                match = eval("refListModel.get(i)." + roleToTest + ".toLowerCase().indexOf(keyword.toLowerCase())");
                if(match>=0){   //if the keyword was in the text
                    insertSelectedValue(i,true);    //set to true
                    nbMatches ++;
                }else{
                    insertSelectedValue(i,false);
                }
            }
            searchField.nbFound = (nbMatches==0) ? -1 : nbMatches;  // nbFound = 0 only if there is no text
        }

    }
}
