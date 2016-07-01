import QtQuick 2.4
import QtQuick.Controls 1.4
import QtQuick.Controls.Styles 1.4
import QtQml.Models 2.2
import QtQuick.Window 2.2

import AnatomyDB 1.0
import AnatomicTreeModel 1.0

ApplicationWindow {
    visible: true
    width: 800
    height: 700
    title: qsTr("Anatomy DB Navigation")

    /** Function used to insert the list of values in the model with the provided roles.
            This function is based on AnatomicTreeModel getDataRole function. The list must be an anatomydb entity.**/

     function insertList(model,list,roles){ //List is a QStringList
         model.clear();

         var list_size = list.length;
         for( var i=0; i < list_size ; ++i ) {
             if(model === modelSearch){
                 model.append({"name" : list[i],"synonym" : anatomicTree.getDataRole("Synonyms",list[i])});
             }else{
                 model.append({"name" : list[i]});

                 for(var j = 0; j < roles.length; j++){
                     var data = anatomicTree.getDataRole(roles[j],list[i]);
                     model.setProperty(i,roles[j],data);
    //                 console.log(list[i], " has ", roles[j], " : ", model.get(i).roles[j]);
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
    }

    ListModel {
         id: modelSearch
        objectName: "modelSearch"

        function getListValue(index){
            return this.get(index) ? this.get(index).name : "";
        }
    }

    AnatomicTreeModel {
        id: anatomicTree
        model: initAnatomicTree.model
        className: initAnatomicTree.className
        roles: initAnatomicTree.roles
        qdataList: initAnatomicTree.qdataList

        // Model is reloaded with every change
        onRolesChanged: {
//            console.log(anatomicTree.roles);
            anatomicTree.reloadModelTree();
        }
        onClassNameChanged: anatomicTree.reloadModelTree()
        onListChanged: {
            anatomicTree.reloadModelTree()
            insertList(modelList,this.qdataList,this.roles) //reloads the modelList according to anatomicTree list changes
        }

        function getListValue(index){
            return model.data(index,0) ? model.data(index,0) : "";
        }
    }

    TabView {
        id: tabs

        anchors.top: searchBar.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: tools.top
        anchors.margins: 3

        property var modelTab : anatomicTree.model  // This is used by the SearchComponent

        Tab {
            id: tree
            title: "Tree"

            TreeView {
                id: treeView
//                title: "treeView"

                anchors.right: parent.right
                anchors.left: parent.left
                anchors.bottom: parent.bottom

                //To remove if use of Dynamic roles option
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
                     title: "Joints"
                     visible: jointCheck.checked
                 }
                model: anatomicTree.model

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
            }

            onVisibleChanged: { // ModelTab is updated
                if(visible){
                    tabs.modelTab = anatomicTree
                }
            }
        }
        Tab {
            title: "List"
            id: list

            function gotoIndex(index){
                this.positionViewAtRow(index,ListView.Contain );
            }

            TableView { //Same behavior that treeView
                     id:listView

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
                          title: "Joints"
                          visible: jointCheck.checked
                      }

//                     resources: tabs.setResources(this.id);

                     anchors.bottomMargin: -2
                     clip: true

                     anchors.fill: parent

                     model: modelList

                     itemDelegate: Item{//searchComponent.searchDelegate
                        Text{
                             id: delText
                             text: styleData.value
                             verticalAlignment: Text.AlignVCenter
                             font.pointSize: 10
                             font.bold: searchComponent.matchIndex(styleData.row)
                            }
                    }
            }

            onVisibleChanged: {
                if(visible){
                    tabs.modelTab = modelList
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
        color: "lightgrey"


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
                    results.visible = false
                    listSuggest.currentIndex = -1
                    tabs.forceActiveFocus()
//                    position the treeview to the first matching item (knowing index thanks to indexList :
//                     treeView.positionViewAtRow(searchComponent.indexList[0])
                }
            }
        }


        Rectangle {
            id: searchField
            color: "white"
//            opacity: 0.9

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

//                anchors.top: parent.top
//                anchors.left: parent.left
//                anchors.verticalCenter: parent.verticalCenter
//                width: searchBar.width - 10

                anchors.fill : parent

                property var indexList: []
                property var currentIndex: 0


                refListModel: tabs.modelTab
                defaultText: qsTr("Search for an entity")

                onTextChanged: {
                    insertList(modelSearch,anatomicTree.searchTree(text,synSearch.checked),anatomicTree.roles)
                    results.visible = (text !== "")
                    listSuggest.positionViewAtBeginning()
                }
    //            onFocusChanged: {
    //                if(!listSuggest.visible)
    //                    listSuggest.visible=true;
    //            }
                onFocusChanged: {
                    insertList(modelSearch,anatomicTree.searchTree(text,synSearch.checked),anatomicTree.roles)
                    listSuggest.positionViewAtBeginning()
                    results.visible = this.focus || results.focus
//                    if(focus)
//                        listSuggest.currentItem = listSuggest.
                }
                onEditingFinished: {
                    results.visible = false
                    // Goto first index of the indexlist of reflistmodel
//                    var item = listSuggest.currentItem
//                    console.log("edit finished - current item : ", listSuggest.currentItem, "index : ", listSuggest.currentIndex)
                }
//                onIndexListChanged: {
//                    for(var i = 0; i < indexList.length; i++)
//                    console.log("index ", i, " : ", indexList[i])
//                }

//                onDownPressed: {
//                    listSuggest.forceActiveFocus()
//                }

//                function setVisibleList(){ //Fills modelSearch with the results of searchTree
//                    results.visible = (text !== "")
//                }

            }
        }

        Rectangle {
            id: results

            anchors.top : searchField.bottom
            anchors.left: searchField.left
//            anchors.verticalCenter: searchField.verticalCenter
//            anchors.horizontalCenter: parent.horizontalCenter
            width: searchField.width

            visible: false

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
//                    console.log("height : ", listSuggest.contentItem.children[child].height, ", ", listSuggest.height, " rows : ", nbRow)
                }
                return nbRow;
            }
            //listSuggest.height

            border.width: 1
            border.color: "lightgrey"
            color: "white"
            opacity: 0.9
//            visible: listSuggest.visible

            Component {
                id: suggestDelegate
                Rectangle {
                    id: rectDelegate
                    height: 20
//                    color: "#f2f6f9"
                    //                    color: transparent
                    width: listSuggest.width
                    focus: false
                    color: ((index === listSuggest.currentIndex)&&this.focus) ? "#f2f6f9" : "transparent"

                    Row{
        //                id: rowEntity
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
                            font.italic: true
                           }
    //                    Text{
    //                        text: index
    //                        verticalAlignment: Text.AlignVCenter
    //                        font.pointSize: 10
    //                        font.bold: true
    //                       }

                        }
                    MouseArea {
                            anchors.fill: parent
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

//                anchors.top: parent.top
//                anchors.left: parent.left
//                anchors.right: parent.right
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
//            anchors.top: parent.top
//            anchors.bottom: parent.bottom
            anchors.verticalCenter: parent.verticalCenter
            anchors.margins: 5
            width: previousArrow.width + nextArrow.width

            height: parent.height
            color: "transparent"
    //       radius: 5

            Button{
                id: previousArrow

                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                height: parent.height

                text: "previous match"
                onClicked:  {
                    console.log("Previous activated !")
                }
            }

            Button{
                id: nextArrow

                anchors.left: previousArrow.right
                anchors.verticalCenter: parent.verticalCenter
                height: parent.height

                text: "next match"
                onClicked: {
                    console.log("Next activated !")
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
            //This checkbox is available for the searchTab only, allows the user to indicate if he wants to include the synonyms in its research
            CheckBox {
                id: synSearch

//                anchors.horizontalCenter: searchBar.horizontalCenter
                anchors.verticalCenter: parent.verticalCenter
//                         anchors.right: searchBar.right
//                anchors.fill: parent
//                anchors.margins: 5
        //        width: 100
                text: qsTr("Check syn.")
                checked: true
                visible: true
                onCheckedChanged: {
                    insertList(modelSearch,anatomicTree.searchTree(searchComponent.text,this.checked),anatomicTree.roles)
                }
            }
        }

    }


    Rectangle {
        id: tools
        objectName: "tools"

        anchors.right: parent.right
        anchors.left: parent.left
//        anchors.margins: 5
        anchors.bottom: parent.bottom

        height: 30
        radius: 5
        color: "lightgrey"


        // Selection tool to narrow the class of the entities to display on the views - not available for the list Tab, this tab displays qdataList of anatomicTree
        ComboBox {
            id: classSelection
            currentIndex: 0
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            anchors.margins: 5

            visible: !list.visible

            model: ListModel {
                id: classes
                ListElement { text: "Anatomical_entity"}
                ListElement { text: "Region"}
                ListElement { text: "Bone"}
                ListElement { text: "Joint"}
            }
            width: 300
            height: 20
            onCurrentIndexChanged: {
                anatomicTree.className = classes.get(currentIndex).text
                insertList(modelSearch,anatomicTree.searchTree(searchComponent.text,synSearch.checked),anatomicTree.roles)
            }
        }


// Selection tools for the roles to display on the views - not available for the search Tab
        Row {
            id: checks

            anchors.left: classSelection.right
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter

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
                text: qsTr("Joints")
                checked: false
            }

        }

    }


}

