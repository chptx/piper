import QtQuick 2.3
import QtQuick.Controls 1.2
import QtQuick.Controls.Styles 1.4
import QtQml.Models 2.2

/**
  SearchTree component
  * Property to set :
            - treeModel, uses the model as the reference for the search. It is an AnatomicTreeModel.
  * Functions that can be used :
            - matchIndex(index) : Function to use to check if an item of the model list
                                matches the value of the text field.
            - showResults(show) : Set wether you wants to show or not the results (show is a boolean).
            - current() : returns currentSearchIndex if correct, 0 otherwise.
            - next() and previous() : set the current item to the next (resp. previous) item
                                        and returns its value, or 0 if currentSearchIndex is not correct.
  * Signals :
            - gotoCurrent : this signal is emitted when the arrows are pressed or
                            the search bar has finish editing.
  * Other properties :
            - the colors can be set as the component is used.
            - indexList and currentSearchIndex can be access outside of this component but shouldn't be.
  */



Rectangle {
    id: searchTree
    objectName: "searchTree"

    property color mainColor : "#d8dbdb"
    property color darkColor : "#b2b8be"
    property color pastelColor : "#f4f9fd"

    property var treeModel
    property var treeView
    property var indexList: []
    property int currentSearchIndex: 0

    signal gotoCurrent()

    onTreeModelChanged:{
        indexList = []
        indexList = getMatchesModelTree(search.text,synSearch.checked)
    }

    onIndexListChanged: {
        modelSearch.insertList(indexList)
    }

    //Function to use to check if an item of the model list matches the value of the text field
    function matchIndex(index){
        for(var i = 0; i < this.indexList.length; i++){
            if(index === indexList[i].index) return true
        }
        return false
    }

    function showResults(show){
        results.visible = show
    }

    function toCurrent(){        //scrollTo of view
        navigation.forceActiveFocus()
        if((indexList.length > currentSearchIndex)&&(0 <= currentSearchIndex)){
            var item = indexList[currentSearchIndex]
//            console.log("IndexList access , positionning view at row ", item.index, " for item ", item.name)
            scrollTo(item.index)
//            treeView.positionViewAtRow(item.index)
            search.text = item.name
        }else{
//            console.log("IndexList access out of bounds : ", currentSearchIndex, " for list of size ", indexList.length)
            return 0
        }
    }

//    function next(){
//        currentSearchIndex ++
//        if(currentSearchIndex === indexList.length)
//            currentSearchIndex = 0
//        return toCurrent()
//    }
//    function previous(){
//        currentSearchIndex --
//        if(currentSearchIndex === -1)
//            currentSearchIndex = indexList.length -1
//        return current()
//    }

    Action {
        id: next
        text: ">"

        onTriggered: {
            currentSearchIndex ++
            if(currentSearchIndex === indexList.length)
                currentSearchIndex = 0
            toCurrent()
//            console.log("next triggered !")
        }
    }
    Action {
        id: previous
        text: "<"
//        shortcut: StandardKey.Left
//        iconName: "edit-copy"
//        enabled: (navigation.focus)
        onTriggered: {
            currentSearchIndex --
            if(currentSearchIndex === -1)
                currentSearchIndex = indexList.length -1
            toCurrent()
//            console.log("Previous triggered !")
        }
    }

    function setCurrentSearchIndex(){
        currentSearchIndex = listSuggest.currentIndex
    }

    Keys.onPressed: {
        if(results.focus){

            if(event.key == Qt.Key_Down){
//                console.log("current index of list : ", listSuggest.currentIndex, " current index of search : ", currentSearchIndex)
                if(listSuggest.currentIndex !== listSuggest.model.rowCount()-1){
                    listSuggest.incrementCurrentIndex()
                    setCurrentSearchIndex()
                }else{
                    search.forceActiveFocus()
                    currentSearchIndex = 0
                }
            }

            if(event.key == Qt.Key_Up){
//                console.log("current index of list : ", listSuggest.currentIndex)
                if(listSuggest.currentIndex !== 0){
                    listSuggest.decrementCurrentIndex()
                    setCurrentSearchIndex()
                }else{
                    search.forceActiveFocus()
                    currentSearchIndex = 0
                }
//                console.log("new current index of list : ", listSuggest.currentIndex)
            }

            if((event.key == Qt.Key_Left)||(event.key == Qt.Key_Right)){
                search.forceActiveFocus()
                currentSearchIndex = 0
            }


            if(event.key == Qt.Key_Return){
//                    console.log("Return key pressed on results! ")
                search.forceActiveFocus()
                search.text = listSuggest.model.get(listSuggest.currentIndex).name
            }

        }else{
            if(search.focus){
                if(event.key == Qt.Key_Down){
                    results.forceActiveFocus()
                    listSuggest.currentIndex = 0;
//                        console.log("Down key pressed on searchField! current index is", listSuggest.currentIndex)
                }

                if(event.key == Qt.Key_Up){
                    results.forceActiveFocus()
                    listSuggest.positionViewAtEnd()
                    listSuggest.currentIndex = listSuggest.model.rowCount() -1
//                        console.log("Up key pressed on searchField! current index is", listSuggest.currentIndex)
                }

                if(event.key == Qt.Key_Return){
    //                gotoCurrent()
//                    console.log("Return key pressed on searchField! current index is", listSuggest.currentIndex)
                    //Focus arrows, current()
//                    toCurrent()
                    navigation.forceActiveFocus()
                    //trigger action next (or current?)
                }
            }else{
                if(navigation.focus){
                    if(event.key == Qt.Key_Left){
                        //Trigger action previous
                        previous.trigger()
                    }

                    if(event.key == Qt.Key_Right){
                        //Trigger action next
                        next.trigger()
                    }

                    if(event.key == Qt.Key_S){
                        resetCurrentSearchIndex()
                    }
                }
            }
        }
    }

    Rectangle {
        id: searchField
        color: "white"
        opacity: 0.9

        anchors.top: parent.top
        anchors.left: parent.left
        anchors.bottom: parent.bottom
        anchors.margins: 3
        radius: 5
        width: parent.width - 20 - navigation.width - searchOptions.width

        Component.onCompleted: search.forceActiveFocus()
        TextField {
            id: search
            anchors.fill : parent

            placeholderText: qsTr("Search field")

            property var initialText: ""

            onTextChanged: {
                listSuggest.positionViewAtBeginning()
                if(search.focus) indexList = getMatchesModelTree(this.text,synSearch.checked)
//                console.log(indexList.length, " indexes for ", text)
            }

            onFocusChanged: {
                listSuggest.positionViewAtBeginning()
                if(focus) text = initialText
                currentSearchIndex = 0
            }
            onEditingFinished: {
//                this.focus = false
                initialText = text
                navigation.forceActiveFocus()
                toCurrent()
            }
        }
    }

    Rectangle {
        id: results

        anchors.top : searchField.bottom
        anchors.left: searchField.left
        width: searchField.width
        z:1/*{
            treeView.z = -1
            return 1
        }*/

        visible: (this.focus || search.focus || searchField.focus) && (search.text !== "")

//        height: 100
//        onVisibleChanged: this.setHeight()

        function setHeight(){
            var nbRow = 0;
            var nbMax = 5;
            if(search.text !== ""){
                nbRow = listSuggest.model.rowCount();
//                    console.log("nb rows :", nbRow)
                if(nbRow>nbMax) nbRow = nbMax;

                nbRow = nbRow*itemHeight;
            }
            this.height = nbRow
        }

        property int itemHeight : 20

        border.width: 1
        border.color: mainColor
        color: "white"
        opacity: 0.9

        Component {
            id: suggestDelegate
            Rectangle {
                id: rectDelegate
                height: 20
                width: listSuggest.width
                focus: false
                color: ((index === listSuggest.currentIndex)&&this.focus) ? pastelColor : "transparent"

                Row{
                    spacing: 10
                    Text{
                        text: name
                        verticalAlignment: Text.AlignVCenter
                        font.pointSize: 10
                       }
                    Text{
                        text: synonym
                        verticalAlignment: Text.AlignVCenter
                        font.pointSize: 10
                        visible: synSearch.checked
                        font.italic: true
                       }
                    }
                MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            results.focus = true
                            if(listSuggest) listSuggest.currentIndex = index
                        }
                    }
            }
        }

        ListModel {
             id: modelSearch
            objectName: "modelSearch"

            function getListValue(index){
                return this.get(index) ? this.get(index).name : "";
            }

            function insertList(list){
                this.clear()
                for( var i=0; i < list.length ; ++i ) {
                    this.append({"name" : list[i].name,"synonym" : list[i].synonym, "refIndex" : list[i].index})
                            }
                results.setHeight()
            }
        }

        ListView {
            id: listSuggest

            anchors.fill: parent
            anchors.margins: 1

            currentIndex: -1

            model: modelSearch

            delegate: suggestDelegate

            clip : true

            onModelChanged: {
                parent.setHeight()
            }
        }
    }


    Rectangle {
        id: navigation

        anchors.left: searchField.right
        anchors.verticalCenter: parent.verticalCenter
        anchors.margins: 5
        width: 50
        height: parent.height - 5

        color: darkColor
        border.color: darkColor
        border.width: 1
        radius: 5

        Button {
            id: previousArrow

            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.margins: parent.border.width
            width: (parent.width / 2.0) - parent.border.width - 1

            action: previous
            onClicked: {
                navigation.forceActiveFocus()
            }

            style: ButtonStyle {
                background: Rectangle{
                    height: parent.height
                    width: parent.width
                    color: "transparent"
                    Rectangle{
                        id: roundedRectPrev
                        anchors.fill: parent
                        color: mainColor
                        radius: navigation.radius
                        gradient: Gradient {
                            GradientStop { position: 0 ; color: control.pressed ? darkColor : mainColor }
                            GradientStop { position: 1 ; color: control.pressed ? pastelColor : darkColor }
                        }
                    }
                    Rectangle{
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        anchors.right: parent.right
                        width: roundedRectPrev.radius
                        color: roundedRectPrev.color
                        gradient: Gradient {
                            GradientStop { position: 0 ; color: control.pressed ? darkColor : mainColor }
                            GradientStop { position: 1 ; color: control.pressed ? pastelColor : darkColor }
                        }
                    }
                }
            }
        }

        Button {
            id: nextArrow
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.margins: parent.border.width
            width: (parent.width / 2.0) - parent.border.width - 1

            action: next
            onClicked: {
                navigation.forceActiveFocus()
            }

            style: ButtonStyle {
                background: Rectangle{
                    height: parent.height
                    width: parent.width
                    color: "transparent"
                    Rectangle{
                        id: roundedRectNext
                        anchors.fill: parent
                        color: mainColor
                        radius: navigation.radius
                        gradient: Gradient {
                            GradientStop { position: 0 ; color: control.pressed ? darkColor : mainColor }
                            GradientStop { position: 1 ; color: control.pressed ? pastelColor : darkColor }
                        }
                    }
                    Rectangle{
                        anchors.top: parent.top
                        anchors.bottom: parent.bottom
                        anchors.left: parent.left
                        width: roundedRectNext.radius
                        color: roundedRectNext.color
                        gradient: Gradient {
                            GradientStop { position: 0 ; color: control.pressed ? darkColor : mainColor }
                            GradientStop { position: 1 ; color: control.pressed ? pastelColor : darkColor }
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        id: searchOptions

        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        anchors.margins: 5

        height: parent.height
        width: synSearch.width
        color: "transparent"

        CheckBox {
            id: synSearch

            anchors.verticalCenter: parent.verticalCenter
            text: qsTr("Check syn.")
            checked: true
            visible: true
            onCheckedChanged: {
                indexList = getMatchesModelTree(search.text,synSearch.checked)
            }
        }
    }

    function getMatchesModelTree(word, doSyn){
        if(word === "") return []
        var indexes = treeModel.model.getAllIndexes()
        var returnList = []
        for(var i = 0; i < indexes.length; i ++){
            var index = indexes[i]
            var data = getModelValue(index)

            var match = data.toLowerCase().indexOf(word.toLowerCase())
            var matchSyn = match
            var syn =""
            if(doSyn){
//                    console.log("syn search activated")
                syn = treeModel.getDataRole("Synonyms",data)
                matchSyn = syn.toLowerCase().indexOf(word.toLowerCase())
//                    if(matchSyn >= 0) console.log("syn search, matchsyn is positive")
            }
            if((match>=0)||(matchSyn >= 0)) {
//                    console.log("index ", index, "; data : ", data, "; synonym : ",syn)
                var values = {"index" : index, "name" : data, "synonym" : syn}
                returnList.push(values);
            }
        }
        return returnList;
    }

    function getModelValue(index){
        return treeModel.model.data(index,0) ? treeModel.model.data(index,0) : ""
    }

    function scrollTo(index){
            expandAncestors(index)

            var child = index
            var parent = treeView.model.parent(child)
            var i = 0

            while((parent) && (getModelValue(parent) !== "")){
                child = parent
                parent = treeView.model.parent(child)
                i ++
            }
            var row = treeView.model.rowInParent(child)
            treeView.positionViewAtRow(row,ListView.Beginning)
    }

    function expandAncestors(index) {
        var parent = treeView.model.parent(index)
//                    console.log("item ", anatomicTree.getListValue(index), " has parent ", anatomicTree.getListValue(parent) )
        if((parent) && (getModelValue(parent) !== "")){ //if index has a parent
            expandAncestors(parent) //expansion of the parent
            treeView.expand(parent) //expansion of the parent
        }
    }


}
