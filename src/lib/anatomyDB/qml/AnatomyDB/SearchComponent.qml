import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.4
import QtQml.Models 2.2


TextField{

    id: searchComponent
    objectName: "searchComponent"

//    anchors.fill: parent
    //default values :
//    height: 30
//        radius: 5
//        color: "lightgrey"

    //list model to refer to for the search
    property var refModel // must have a function getMatches(text) that returns a list of indexList form
    //text to display at the beggining, default value "Search..."
    property string defaultText : "Search ..."

    property var indexList : [] //indexList[i] has attributes index, data and synonym
    property int currentIndex : 0
//    property var textTemp : ""

//        objectName: "searchfield"
    cursorPosition: 4

    placeholderText: defaultText

    style: TextFieldStyle{
        textColor: "black"
        background: Rectangle {
            color: "white"
            radius: 2
        }
    }
    onRefModelChanged: {
        console.log("Ref model changed, RAZ index list")
        indexList = []
    }
    onTextChanged: if(focus) indexList = refModel.getMatches(this.text)
    onFocusChanged:{
        currentIndex = 0
//        if(focus && (textTemp !== "")) text = textTemp //if textTemp used
    }

    //Function to use to check if an item of the model list matches the value of the text field
    function matchIndex(index){
//        var keyword = text;
//        if((keyword == "")||(!this.focus)) return false;//If no keyword or no current search, no match

//        console.log("Get list value from matchindex searchComponent")
        for(var i = 0; i < this.indexList.length; i++){
//            console.log(i, " is not index no ", index, ", list = ", indexList.length, ", refIndex = ", indexList[index].index)
            if(index === indexList[i].index) return true
        }
        return false

//        var itemword = refModel.getListValue(i);
//        var match = itemword.toLowerCase().indexOf(keyword.toLowerCase());
//        if(match>=0) {
////            indexList.push(i);
//            return true;
//        }
//        else return false;
    }

    function current(){
        console.log(" current is ", currentIndex)
        if((indexList.length > currentIndex)&&(0 <= currentIndex)){
//            if(textTemp === "")           //if textTemp used
//                textTemp = this.text
            console.log(" current is OK, indexList is  ", indexList.length, indexList[currentIndex], indexList[currentIndex].index)
            return indexList[currentIndex]
        }
        console.log("IndexList access out of bounds !")
        return 0
    }

    function next(){
        currentIndex ++
        if(currentIndex === indexList.length)
            currentIndex = 0
        return current()
    }
    function previous(){
        currentIndex --
        if(currentIndex === -1)
            currentIndex = indexList.length -1
        return current()
    }
}
