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
             model.append({"name" : list[i]});

             for(var j = 0; j < roles.length; j++){
                 var data = anatomicTree.getDataRole(j,list[i]);
//                   var data = anatomicTree.getDataRole(j,"Blablabla"); // throws an instance of 'std::runtime_error'
//                 console.log(list[i], " has ", roles[j], " : ", data);
                 model.setProperty(i,roles[j],data);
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

    AnatomicTreeModel{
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


    //Dynamic roles option -- intend to be used next (for now cannot be linked to checkboxes above)
//    Component
//    {
//        id: columnComponent
//        TableViewColumn{width: 300
//                    resizable: true
// //                    visible: eval("check" + this.role + ".checked")
// //                    visible: checks.getChecked(this.role)
//                    visible: {
//                        if(role === "Name") return true; //the name is empty
//                        if(role === "") return false; //the name is empty

// //                        console.log(" there are ", checks.children.length, " checkboxes ");

//                        for (var i = 0; i < checks.children.length; i++)
//                        {
//                            var item = checks.children[i];
//                            if(item.text === role)
//                                return item.visible;
// //                            console.log(" the item ", item.text, " is visible : ", item.visible);
//                        }
//                        return false;
//                    }
//        }
//    }

    TabView{
        id: tabs

        anchors.top: searchBar.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: tools.top
        anchors.margins: 3

        property var modelTab : anatomicTree.model  // This is used by the SearchComponent

        // Dynamic roles option -- the function to set the roles, linked to columnComponent, not used for the same reason
        function setResources(view){    //Create as many table view columns as there are roles in the anatomicTree
            var roleList = anatomicTree.roles
            var temp = []
            for(var i=0; i<roleList.length; i++)
            {
                var role  = roleList[i]
                temp.push(columnComponent.createObject(view, {"id": role, "role": role, "title": role}))
//                console.log("role number ",i," : ", role) //, " is visible : ", tools.isChecked(role))
            }
            return temp
        }

//        function setVisible(role,val){
////            eval(role + ".visible = val")
//            if(treeView) treeView.role.visible = val
//        }

        Tab {
            id: tree
            title: "Tree"

            TreeView {
                id: treeView
//                title: "treeView"

                anchors.right: parent.right
                anchors.left: parent.left
//                anchors.top: searchBar.top
                anchors.bottom: parent.bottom

//                resources: tabs.setResources(this.id); //Dynamic roles option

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
//                TableViewColumn {
//                     role: "Test"
//                     title: "Test"
//                     visible: testCheck.checked
//                 }

                model: anatomicTree.model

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
        Tab {
            id: search
            title: "Search Results"

            TableView {
                id: searchView
                anchors.fill: parent
                model: modelSearch

                TableViewColumn {
                    role: "Name"
                    title: "Name"
                    width: 300
                }

                TableViewColumn {
                    role: "Synonyms"
                    title: "Synonyms"
                    visible: synSearch.checked
                }

//                resources: tabs.setResources(this.id);

                itemDelegate: Item{//searchComponent.searchDelegate
                   Text{
                        text: styleData.value
                        verticalAlignment: Text.AlignVCenter
                        font.pointSize: 10
//                        font.bold: searchComponent.matchIndex(styleData.row)
                       }
               }
            }

            onVisibleChanged: {
                if(visible){
                    tabs.modelTab = modelSearch
                    checks.visible = false
                }
                else{
                    checks.visible = true
                }
            }
        }
    }

    Rectangle{
        id: searchBar
        objectName: "searchBar"

        anchors.right: parent.right
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.margins: 5

        height: 30
        radius: 5
        color: "lightgrey"
        SearchComponent {
            id: searchComponent

            anchors.margins: 4
            anchors.left: parent.left
//            anchors.right: synSearch.visible ? synSearch.left : parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom

            refListModel: tabs.modelTab
            defaultText: qsTr("Search for an entity")

            onTextChanged: {    //Fills modelSearch with the results of searchTree
                insertList(modelSearch,anatomicTree.searchTree(text,synSearch.checked),anatomicTree.roles)
//                    modelSearch.insertResultList(anatomicTree.roles);
            }
        }
    }

   //This checkbox is available for the searchTab only, allows the user to indicate if he wants to include the synonyms in its research
    CheckBox {
        id: synSearch

        anchors.top: searchBar.bottom
        anchors.right: parent.right
        anchors.margins: 5
//        width: 100
        text: qsTr("Include synonyms")
        checked: true
        visible: search.visible
        onCheckedChanged: {
            insertList(modelSearch,anatomicTree.searchTree(searchComponent.text,this.checked),anatomicTree.roles)
        }
    }

    //Dynamic roles option --component used for the checkboxes creation
    Component
    {
        id: checkComponent
        CheckBox {
            text: qsTr("")
            checked: true
        }
    }

    Rectangle{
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


//            resources: this.setResources()

            CheckBox {
                id: synCheck
                text: qsTr("Syn")
                checked: false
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
//            CheckBox {
//                id: testCheck
//                text: qsTr("Test")
//                checked: false
//                visible: tree.visible
//            }


            function getChecked(checkName){
                if(checkName === "Name") return true; //the name is empty
                if(checkName === "") return false; //the name is empty

//                console.log(" there are ", checks.children.length, " checkboxes ");

                for (var i = 0; i < checks.children.length; i++)
                {
                    var item = checks.children[i];
                    if(item.text === checkName)
                        return item.visible;
                    console.log(" the item ", item.text, " is visible : ", item.visible);
                }
                return false;
            }

            function setResources(){    //Create as many table view columns as there are roles in the anatomicTree
                var roleList = anatomicTree.roles
                var temp = []
                for(var i=1; i<roleList.length; i++) //the first role is not an option
                {
                    var role  = roleList[i]
                    if(role !== ""){
                        var id = "check" + role
                        temp.push(checkComponent.createObject(checks, {"text": role, "id": id }))
                        console.log("check number ",i," : ", checks.childAt(0,i).text , " ", id," is checked ")
                    }
                }
                return temp
            }
        }

    }


}

