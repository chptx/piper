import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.4
import QtQml.Models 2.2


TextField{
    id: searchComponent
    objectName: "searchComponent"

    //list model to refer to for the search
    property var refModel // must have a function getMatches(text) that returns a list of indexList form
    //text to display at the beggining, default value "Search..."
    property string defaultText : "Search ..."

    property var indexList : [] //indexList[i] has attributes index, data and synonym
    property int currentIndex : 0
//    property var textTemp : ""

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
        indexList = refModel.getMatches(this.text)
    }
    onTextChanged: if(focus) indexList = refModel.getMatches(this.text)
    onFocusChanged:{
        currentIndex = 0
        if(focus) indexList = refModel.getMatches(this.text)
//        if(focus && (textTemp !== "")) text = textTemp //if textTemp used
    }

    //Function to use to check if an item of the model list matches the value of the text field
    function matchIndex(index){
        for(var i = 0; i < this.indexList.length; i++){
//            console.log(i, " is not index no ", index, ", list = ", indexList.length, ", refIndex = ", indexList[index].index)
            if(index === indexList[i].index) return true
        }
        return false
    }

    function current(){
        console.log(" current is ", currentIndex)
        if((indexList.length > currentIndex)&&(0 <= currentIndex)){
//            if(textTemp === "")           //if textTemp used
//                textTemp = this.text

//            console.log(" current is OK, indexList is  ", indexList.length, indexList[currentIndex], indexList[currentIndex].index)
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
