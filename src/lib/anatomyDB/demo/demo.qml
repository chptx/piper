import QtQuick 2.4
import QtQuick.Controls 1.4
import QtQuick.Controls.Styles 1.4
import QtQml.Models 2.2
import QtQuick.Window 2.2
//import QtQuick.Layouts 1.3

import AnatomyDB 1.0
import AnatomicTreeModel 1.0

ApplicationWindow {
    visible: true
    width: 800
    height: 700
    title: qsTr("Anatomy DB Navigation")
    property color mainColor : "#d8dbdb"
    property color darkColor : "#b2b8be"
    property color pastelColor : "#f4f9fd"
    property color flashColor : "#63dce0"

//    Rectangle{
//        color: "#f4f9fd"
//    }



    /** Function used to insert the list of values in the model with the provided roles.
            This function is based on AnatomicTreeModel getDataRole function. The list must be an anatomydb entity.**/

     function insertList(model,list,roles){ //List is a QStringList
         model.clear();

         var list_size = list.length;
         for( var i=0; i < list_size ; ++i ) {
             if(model === modelSearch){
                 model.append({"name" : list[i],"synonym" : modelTree.getDataRole("Synonyms",list[i])});
             }else{
                 model.append({"name" : list[i]});

                 if(model !== modelClass){
                     for(var j = 0; j < roles.length; j++){
                         var data = modelTree.getDataRole(roles[j],list[i]);
                         model.setProperty(i,roles[j],data);
//                         console.log(list[i], " has ", roles[j], " : ", model.get(i).roles[j]);
                     }
                 }
             }
         }
         return list_size;
     }


     /********************* Models definition *********************/
    ListModel {
         id: modelList
        objectName: "modelList"

        function getListValue(index){
            return this.get(index) ? this.get(index).name : "";
        }

        function getMatches(word){
            var returnList = []
            if(word !== ""){
                for(var i = 0; i < this.rowCount(); i ++){
                    var data = this.getListValue(i)
                    var match = data.toLowerCase().indexOf(word.toLowerCase());
                    var syn = modelTree.getDataRole("Synonyms",data)
                    var matchSyn = syn.toLowerCase().indexOf(word.toLowerCase());
                    if((match>=0)||(matchSyn >= 0)) {
                        var index = i
                        console.log("index ", index, "; data : ", data, "; synonym : ",syn)
                        var pair = {"index" : index, "name" : data, "synonym" : syn}
                        returnList.push(pair);
                    }
                }
            }
            return returnList;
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
                            console.log("item ", i, " to insert : ", list[i].name, list[i].synonym, list[i].index)
//                this.indexList.push(list[i].index)
                console.log("item ", i, " inserted : ", this.get(i).name, this.get(i).synonym, this.get(i).refIndex)
                        }
        }
    }

    ListModel {
        id: modelClass
        objectName: "modelClass"
    }

    AnatomicTreeModel {
        id: modelTree
        objectName: "modelTree"

        model: initAnatomicTree.model
        classToShow: []
        roles: initAnatomicTree.roles
        qdataList: initAnatomicTree.qdataList

        // Model is reloaded with every change
//        onRolesChanged: {
////            console.log(modelTree.roles)
//            this.reloadModelTree()
//        }
        onClassesChanged: {
            this.reloadModelTree()
//            insertList(modelSearch,this.searchTree(searchComponent.text,synSearch.checked),this.roles)
        }
        onListChanged: {
            this.reloadModelTree()
            insertList(modelList,this.qdataList,this.roles) //reloads the modelList according to modelTree list changes
        }

        function getListValue(index){
            return this.model.data(index,0) ? this.model.data(index,0) : ""
        }

        function searchIndexIn(value,parent){

            var parentValue = this.getListValue(parent)
    //        console.log(parent, " has value ", parentValue)
            var result
            if(parentValue !== ""){

                if(this.model.data(parent,0) === value){
    //            if(searchComponent.matchIndex(parent)){
//                    console.log(parent, "is the match for ", value)
                    return parent;
                }

                var rowCount = this.model.rowCount(parent)            //get the amount of rows in the model

    //            console.log(parent, " has ", rowCount, " kids")
                for(var i = 0; i < rowCount; i ++){
                    var index = this.model.child(parent,i)
                    result = this.searchIndexIn(value,index)
                    if(result) return result // If result is not undefined
                }
    //                searchComponent.matchIndex(i)
        //            model.addIndexToList(i,searchComponent.matchingIndexList)
            }

    //        return result
        }
        function searchIndex(value){
            var rowCount = this.model.rowCount()            //get the amount of rows in the model

//            console.log("search of ", value, " in model ", model)
            var result = 0
//            console.log("root has ", rowCount, " kids")
            for(var i = 0; i < rowCount; i ++){
                var index = this.model.index(i,0)
                result = this.searchIndexIn(value,index)
                if(result) return result // If result is not undefined
            }
            return result
        }

        function getMatches(word){
            if(word === "") return []
            var indexes = this.model.getAllIndexes()
            var returnList = []
            for(var i = 0; i < indexes.length; i ++){
                var index = indexes[i]
                var data = this.getListValue(index)

                var match = data.toLowerCase().indexOf(word.toLowerCase());
                var syn = modelTree.getDataRole("Synonyms",data)
                var matchSyn = syn.toLowerCase().indexOf(word.toLowerCase());
                if((match>=0)||(matchSyn >= 0)) {
                    console.log("index ", index, "; data : ", data, "; synonym : ",syn)
                    var values = {"index" : index, "name" : data, "synonym" : syn}
                    returnList.push(values);
                }
            }
            return returnList;
        }
    }


    SplitView{
        id: splitTabsTool
        anchors.top: searchBar.bottom
        anchors.bottom: parent.bottom
        anchors.margins: 5

        width: parent.width
//        height: 100

        Rectangle {
            id: views
            width: 600
            color: "transparent"
            anchors.margins: 3
            property var modelTab : modelTree  // This is used by the SearchComponent
            property var currentView : treeView
            property int currentIndex : -1

            onCurrentViewChanged: {
                var listVisible = (currentView === listView)
                listView.visible = listVisible
                treeView.visible = !listVisible
                modelTab = listVisible ? listView.model : modelTree
            }

            TreeView {
                id: treeView
    //                title: "treeView"

                anchors.fill : parent

                TableViewColumn {
                     role: "Name"
                     title: "Name"
                     width: 300
                 }
                TableViewColumn {
                     role: "Synonyms"
                     title: "Synonyms"
                     width: 300
                     visible: synCheck.checked
                 }
                TableViewColumn {
                     role: "Class"
                     title: "Class"
                     width: 300
                     visible: classCheck.checked
                 }
                TableViewColumn {
                     role: "Joints"
                     title: "Other parents"
                     visible: jointCheck.checked
                 }
                TableViewColumn {
                     role: "Bibliography"
                     title: "From Bibliography"
                     visible: bibliCheck.checked
                 }

                model: modelTree.model

                //replace with a list of indexes that match the search component
                itemDelegate: Component {
                                 Text{
                                      id: delText
                                      text: styleData.value
                                      verticalAlignment: Text.AlignVCenter
                                      font.pointSize: 10
                                      //We choosed to bolden the words matching the searchComponent text
                                      font.bold: searchComponent.matchIndex(styleData.index)
                                     }
                             }

                function expandAncestors(index) {
                    var parent = this.model.parent(index)
//                    console.log("item ", anatomicTree.getListValue(index), " has parent ", anatomicTree.getListValue(parent) )
                    if((parent) && (modelTree.getListValue(parent) !== "")){ //if index has a parent
                        this.expandAncestors(parent) //expansion of the parent
                        this.expand(parent) //expansion of the parent
                    }
                }

                function scrollTo(index){
                    expandAncestors(index)

                    var child = index
                    var parent = model.parent(child)
                    var i = 0

                    while((parent) && (modelTree.getListValue(parent) !== "")){
                        child = parent
                        parent = model.parent(child)
                        i ++
                    }
                    var row = model.rowInParent(child)
                    this.positionViewAtRow(row,ListView.Beginning)
                }

                function positionViewAtRow(row, mode) {
//                    console.log("positioning view at ", row)
//                    autre.positionViewAtIndex(row, mode)
                    __listView.positionViewAtIndex(row, mode)
//                    console.log("done")
                }
            }

            TableView { //Same behavior than treeView
                     id:listView

                     anchors.fill : parent

                     TableViewColumn {
                          role: "Name"
                          title: "Name"
                          width: 300
                      }
                     TableViewColumn {
                          role: "Synonyms"
                          title: "Synonyms"
                          width: 300
                          visible: synCheck.checked
                      }
                     TableViewColumn {
                          role: "Class"
                          title: "Class"
                          width: 300
                          visible: classCheck.checked
                      }
                     TableViewColumn {
                          role: "Joints"
                          title: "Other parents"
                          visible: jointCheck.checked
                      }
                     TableViewColumn {
                          role: "Bibliography"
                          title: "From Bibliography"
                          visible: bibliCheck.checked
                      }

                     anchors.bottomMargin: -2
                     clip: true

                     model: modelList

                     visible: false

                     itemDelegate: Item{//searchComponent.searchDelegate
                        Text{
                             id: delText
                             text: styleData.value
                             verticalAlignment: Text.AlignVCenter
                             font.pointSize: 10
                             font.bold: searchComponent.matchIndex(styleData.row)
                            }
                    }

                     function scrollTo(index){
                         this.positionViewAtRow(index,ListView.Contain );
                     }
            }

            Keys.onPressed: {

//                if(event.key == Qt.Key_Down){
//                        //Go to next index (current ++)
//                    console.log("Down key !")
//                }

//                if(event.key == Qt.Key_Up){
//                    //Go to previous
//                    console.log("Up key !")
//                }

                if(event.key == Qt.Key_Left){
                        //Go to previous matching index
                    console.log("Left key !")
//                    this.currentView.scrollTo(searchComponent.previous())
//                    searchComponent.focus = false
//                    views.forceActiveFocus()
                    var item = searchComponent.previous()
                    if(item !== 0){
                        views.currentView.scrollTo(item.index)
                        searchComponent.text = item.name
                    }
                }

                if(event.key == Qt.Key_Right){
                        //Go to next matching index
                    console.log("Right key !")
//                    this.currentView.scrollTo(searchComponent.next())
//                    searchComponent.focus = false
//                    views.forceActiveFocus()
                    var item = searchComponent.next()
                    if(item !== 0){
                        views.currentView.scrollTo(item.index)
                        searchComponent.text = item.name
                    }
                }

//                if(event.key == Qt.Key_Return){
//                    //Select current index
//                    console.log("Return key !")
//                }
            }

        }
        Rectangle {
            id: tools
            objectName: "tools"

//            visible: false
//            anchors.right: parent.right
//    //        anchors.left: parent.left
//            anchors.top: searchBar.bottom
//    //        anchors.margins: 5
//            anchors.bottom: parent.bottom
            anchors.margins: 5

            width: 150
            radius: 5
            color: mainColor

            Rectangle {
                id: switchItem

                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.margins: 5

                height: 30
                color: "transparent"
                border.color: darkColor
                border.width: 1
    //            opacity: 0.8
                radius: parent.radius

                ExclusiveGroup { id: tabPositionGroup }

                Button {
                    id: treeButton
                    anchors.right: listButton.left
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    anchors.left: parent.left
                    anchors.margins: parent.border.width

                    text: "Tree"
                    checked: true
                    checkable: true
                    exclusiveGroup: tabPositionGroup
                    onCheckedChanged: {
                        if(this.checked){
                            views.currentView = treeView
                        }
                    }
                    style: ButtonStyle {
                        background: Rectangle{
                            height: parent.height
                            width: parent.width
                            color: "transparent"
                            Rectangle{
                                id: roundedRect
                                anchors.fill: parent
                                color: mainColor
                                radius: switchItem.radius
                                gradient: Gradient {
                                    GradientStop { position: 0 ; color: control.checked ? darkColor : mainColor }
                                    GradientStop { position: 1 ; color: control.checked ? pastelColor : darkColor }
                                }
                            }
                            Rectangle{
                                anchors.top: parent.top
                                anchors.bottom: parent.bottom
                                anchors.right: parent.right
                                width: roundedRect.radius
                                color: roundedRect.color
                                gradient: Gradient {
                                    GradientStop { position: 0 ; color: control.checked ? darkColor : mainColor }
                                    GradientStop { position: 1 ; color: control.checked ? pastelColor : darkColor }
                                }
                            }
                        }
                    }
                }

                Button {
                    id: listButton
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    anchors.margins: parent.border.width
                            width: parent.width / 2.0

                    text: "List"
                    checked: false
                    checkable: true
                    exclusiveGroup: tabPositionGroup
                    onCheckedChanged: {
                        if(this.checked){
                            views.currentView = listView
                        }
                    }
                    style: ButtonStyle {
                        background: Rectangle{
                            height: parent.height
                            width: parent.width
                            color: "transparent"
                            Rectangle{
                                id: roundedRectList
                                anchors.fill: parent
                                color: mainColor
                                radius: switchItem.radius
                                gradient: Gradient {
                                    GradientStop { position: 0 ; color: control.checked ? darkColor : mainColor }
                                    GradientStop { position: 1 ; color: control.checked ? pastelColor : darkColor }
                                }
                            }
                            Rectangle{
                                anchors.top: parent.top
                                anchors.bottom: parent.bottom
                                anchors.left: parent.left
                                width: roundedRectList.radius
                                color: roundedRectList.color
                                gradient: Gradient {
                                    GradientStop { position: 0 ; color: control.checked ? darkColor : mainColor }
                                    GradientStop { position: 1 ; color: control.checked ? pastelColor : darkColor }
                                }
                            }
                        }
                    }
                }
            }


            SplitView{
                anchors.top: switchItem.bottom
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.margins: 5

                orientation: Qt.Vertical
                width: parent.width

                handleDelegate: Component {
                    Rectangle {
                        height: 2
                        width: parent.width
                        color: darkColor
                        radius: 3
                    }
                }

                Rectangle {
                    id: classItem

//                    anchors.top: parent.top
//                    anchors.left: parent.left
//                    anchors.right: parent.right
//                    anchors.bottom: columnsItem.top
                    anchors.margins: 5

                    height: classTitle.height + classesChoice.height //+ allClasses.height
//                    color: "transparent"
                    opacity: 0.7
                    radius: 5
                    visible: (views.currentView !== listView)

                    Label {
                        id: classTitle

                        anchors.top: parent.top
//                        height: parent.height - 130

                        text: "Classes selection"
                        font.pixelSize: 16
                        font.italic: true
                    }

                    TableView {
                        id: classesChoice

                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: classTitle.bottom
//                        anchors.bottom: allClasses.top

                        headerVisible: false

                        TableViewColumn{
                            role: "name"
                        }

//                        onSelectionChanged: {
//                            console.log("selection changed, ", model.rowCount(), " rows")
//                            for(var row = 0; row < model.rowCount(); row ++){
//                                if(selection.contains(row)){
//                                    modelTree.addClass(model.get(row).name)
//                                    console.log("add class :", model.get(row).name)
//                                }else{
//                                    modelTree.removeClass(model.get(row).name)
//                                    console.log("remove class :", model.get(row).name)
//                                }
//                            }
//                        }

                        onClicked: {
                            if(selection.contains(row)){
                                modelTree.addClass(model.get(row).name)
                                console.log("add class :", model.get(row).name)
                            }else{
                                modelTree.removeClass(model.get(row).name)
                                console.log("remove class :", model.get(row).name)
                            }
                        }

//                        itemDelegate: Item{//searchComponent.searchDelegate
//                           Text{
//                                text: styleData.value
//                                verticalAlignment: Text.AlignVCenter
//                                font.pointSize: 10
//                                font.bold: styleData.selected
//                               }
//                        }

                        selectionMode: SelectionMode.MultiSelection

                        model: modelClass

                        Component.onCompleted:{
                            insertList(modelClass,initAnatomicTree.classToShow,modelTree.roles)
//                            selection.select(0)
//                            selection.selectAll()
                        }

                    }
                }

                Rectangle {
                    id: columnsItem

//                    anchors.left: parent.left
//                    anchors.right: parent.right
//                    anchors.top: classItem.bottom
                    anchors.margins: 5

                    height: 120
        //            color: parent.color
                    opacity: 0.7
                    radius: 5

                    Label {
                        id: columnsTitle

                        anchors.top: parent.top
                        height: 20

                        text: "Columns selection"
                        font.pixelSize: 16
                        font.italic: true
                    }


                    // Selection tools for the roles to display on the views - not available for the search Tab
                    Column {
                        id: checks

                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: columnsTitle.bottom
            //            anchors.verticalCenter: parent.verticalCenter

                        CheckBox {
                            id: synCheck
                            text: qsTr("Syn")
                            checked: true
                        }
                        CheckBox {
                            id: classCheck
                            text: qsTr("Class")
                            checked: false
                        }
                        CheckBox {
                            id: jointCheck
                            text: qsTr("Other parents")
                            checked: false
                        }
                        CheckBox {
                            id: bibliCheck
                            text: qsTr("From Bibliography")
                            checked: false
                        }
                    }
                }

                Rectangle {
                    id: otherTool

                    color: "transparent"
                }
            }

        }

    }



    Rectangle {
        id: searchBar
        objectName: "searchBar"

        anchors.right: parent.right
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.margins: 5

        height: 30
        radius: 5
        color: mainColor

        Keys.onPressed: {
//            console.log("Results focus is ", results.focus, ", and search's is ", searchField.focus)



            if(results.focus){
//                console.log("current index is : ", listSuggest.currentIndex)

                if(event.key == Qt.Key_Down){
                    if(listSuggest.currentIndex !== listSuggest.model.rowCount()-1){
                        listSuggest.incrementCurrentIndex()
//                        console.log("New index is : ", listSuggest.currentIndex)
                    }else{
                        searchComponent.forceActiveFocus()
                        listSuggest.currentIndex = -1
//                        console.log("New index is : ", listSuggest.currentIndex)
                    }
                }

                if(event.key == Qt.Key_Up){
                    if(listSuggest.currentIndex !== 0){
                        listSuggest.decrementCurrentIndex()
//                        console.log("New index is : ", listSuggest.currentIndex)
                    }else{
                        searchComponent.forceActiveFocus()
                        listSuggest.currentIndex = -1
//                        console.log("New index is : ", listSuggest.currentIndex)
                    }
                }

                if((event.key == Qt.Key_Left)||(event.key == Qt.Key_Right)){
                        searchComponent.forceActiveFocus()
                        listSuggest.currentIndex = -1
//                        console.log("New index is : ", listSuggest.currentIndex)
                }


                if(event.key == Qt.Key_Return){
//                    console.log("Return key pressed on results! ")
                    searchComponent.text = listSuggest.model.get(listSuggest.currentIndex).name
                    listSuggest.currentIndex = -1
                    searchComponent.forceActiveFocus()
                }

            }
            else{
                if(event.key == Qt.Key_Down){
                    results.forceActiveFocus()
                    listSuggest.currentIndex = 0;
//                    console.log("Down key pressed on searchField! current index is", listSuggest.currentIndex)
                }

                if(event.key == Qt.Key_Up){
                    results.forceActiveFocus()
                    listSuggest.positionViewAtEnd()
                    listSuggest.currentIndex = listSuggest.model.rowCount() -1
//                    console.log("Down key pressed on searchField! current index is", listSuggest.currentIndex)
                }

                if(event.key == Qt.Key_Return){
//                    console.log("Return key pressed ! ")
//                    results.visible = false
//                    listSuggest.currentIndex = -1
                    views.forceActiveFocus()
//                    position the treeview to the first matching item (knowing index thanks to indexList :
//                     treeView.positionViewAtRow(searchComponent.indexList[0])
//                    if(searchComponent.indexList.length > 0){
                        console.log(" index 0 : ", searchComponent.current().index)
//                        var index = searchComponent.indexList[0].index
//                        views.currentView.scrollTo(index)
                        views.currentView.scrollTo(searchComponent.current().index)
//                    }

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
            radius: 4
//            height : searchComponent.height + listSuggest.height
            width: parent.width - 20 - navigation.width - searchOptions.width

            Component.onCompleted: searchComponent.forceActiveFocus()

            SearchComponent {
                id: searchComponent
                anchors.fill : parent

//                property var indexList: []
//                property var currentIndex: 0

                refModel: views.modelTab
                defaultText: qsTr("Search for an entity")

                onTextChanged: {
//                    insertList(modelSearch,modelTree.searchTree(text,synSearch.checked),modelTree.roles)
//                    this.indexList = refModel.getMatches(this.text)
//                    results.visible = (text !== "")
                    listSuggest.positionViewAtBeginning()
                }

                onIndexListChanged: {
                    console.log("index list changed, insertList")
                    modelSearch.insertList(indexList)
                }

                onFocusChanged: {
//                    insertList(modelSearch,modelTree.searchTree(text,synSearch.checked),modelTree.roles)
                    console.log("List suggest is visible? ", listSuggest.visible, ", results are visible? ", results.visible)
                    listSuggest.positionViewAtBeginning()
//                    results.visible = this.focus || results.focus
                }
                onEditingFinished: {
//                    results.visible = false
                    this.focus = false
                    views.forceActiveFocus()
                }
            }
        }

        Rectangle {
            id: results

            anchors.top : searchField.bottom
            anchors.left: searchField.left
            width: searchField.width
            z: splitTabsTool.z + 100

            visible: (this.focus || searchComponent.focus || searchField.focus) && (searchComponent.text !== "")

            height: {
                var nbRow = 0;
                var nbMax = 5;
                if(searchComponent.text !== ""){
                    nbRow = listSuggest.model.rowCount();
                    if(nbRow < 1) return 0;
                    if(nbRow>nbMax) nbRow = nbMax;
                    var child;
                    for(child in listSuggest.contentItem.children) {
                        break;
                    }
                    nbRow = nbRow*listSuggest.contentItem.children[child].height;
                }
                return nbRow;
            }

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
//                    this.currentView.scrollTo(searchComponent.previous())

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
//                            anchors.fill: parent
                            onClicked: {
                                results.focus = true
                                if(listSuggest) listSuggest.currentIndex = index
                                console.log("Current index : ", listSuggest.currentIndex)
                            }
                        }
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
            }
        }

        Rectangle {
            id: navigation

            anchors.left: searchField.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.margins: 5
            width: 50

            height: parent.height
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

                text: "<"

                onClicked: {
                    searchComponent.focus = false
                    views.forceActiveFocus()
                    var item = searchComponent.previous()
                    if(item !== 0){
                        views.currentView.scrollTo(item.index)
                        searchComponent.text = item.name
                    }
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

                text: ">"

                onClicked: {
                    searchComponent.focus = false
                    views.forceActiveFocus()
                    var item = searchComponent.next()
                    if(item !== 0){
                        views.currentView.scrollTo(item.index)
                        searchComponent.text = item.name
                    }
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
//                    insertList(modelSearch,modelTree.searchTree(searchComponent.text,this.checked),modelTree.roles)
                }
            }
        }

     }


}

