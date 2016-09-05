import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

SplitView {
    id: myEditorTab
    anchors.fill: parent
    orientation: Qt.Horizontal

    property int nb_entities: 0;
    property int nb_landmarks: 0;
    property int nb_frames: 0;

    Rectangle {
        Layout.fillWidth: true
        height:childrenRect.height

        ColumnLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignTop
            RowLayout {
                GroupBox {
                    RowLayout {
                        CheckBox {
                             text: qsTr("Entities")
                             onClicked: {
                                 if(checked == true){
                                     entityBox.visible = true
                                     allEntitiesSelection();
                                     contextMetaManager.setDisplayModeActive(2, true); // turn on entity display
                                 }else{
                                     entityBox.visible = false
                                     noneEntitiesSelection();
                                     contextMetaManager.setDisplayModeActive(2, false); // turn off entity display
                                 }
                             }
                          }
                        CheckBox {
                             text: qsTr("Landmarks")
                             onClicked: {
                                 if(checked == true){
                                     landmarkBox.visible = true
                                      contextMetaManager.setDisplayModeActive(4, true); // turn on landmark display
                                     //landmarksTableView.selection.selectAll();
                                     //contextMetaManager.landmarkDisplay(1, 'all');
                                 }else{
                                     landmarkBox.visible = false
                                     landmarksTableView.selection.clear();
                                     contextMetaManager.landmarkDisplay(0, 'all', true);
                                     contextMetaManager.setDisplayModeActive(4, false); // turn off landmark display
                                 }
                             }
                          }
                        CheckBox {
                             text: qsTr("Frames")
                             onClicked: {
                                 if(checked == true){
                                     frameBox.visible = true
                                     allFramesSelection()
                                     framesTableView.selection.selectAll();
                                     contextMetaManager.setDisplayModeActive(16, true); // turn on axes display
                                 }else{
                                     frameBox.visible = false
                                     noneFramesSelection()
                                     framesTableView.selection.clear();
                                     contextMetaManager.setDisplayModeActive(16, false); // turn off axes display
                                 }
                             }
                          }
                        CheckBox {
                             text: qsTr("Contours")
                             onClicked: {
                                 if(checked == true){
                                     contourBox.visible = true
                                     contextMetaManager.setDisplayModeActive(8, true); // turn on points display to see landmark points
                                     contextMetaManager.setDisplayModeActive(2, true); // turn on entity display - polylines currently added as entities, maybe it is a good idea to create a new mode for it
                                 }else{
                                     contourBox.visible = false
                                     contextMetaManager.setDisplayModeActive(8, false); // turn off points display
                                 }
                             }
                          }
                        CheckBox {
                             text: qsTr("GenericMetadatas")
                             onClicked: {
                                 if(checked == true){
                                     genericMetadataBox.visible = true
                                     allGenericMetadataBoxsSelection();
                                     contextMetaManager.setDisplayModeActive(5, true); // turn on genericMetadata display
                                 }else{
                                     genericMetadataBox.visible = false
                                     noneGenericMetadatasSelection();
                                     contextMetaManager.setDisplayModeActive(5, false); // turn off genericMetadata display
                                 }
                             }
                          }
                    }
                }
                GroupBox {
                    RowLayout {
                        CheckBox {
                             text: qsTr("Full Model")
                             onClicked: {
                                 if(checked == true){
                                     contextMetaManager.setFullModelOpacity(fullModelOpacity.value);
                                     fullModelOpacity.enabled =true
                                     contextMetaManager.setDisplayModeActive(1, true); // turn on full mesh
                                 }else{
                                     fullModelOpacity.enabled = false
                                     contextMetaManager.setDisplayModeActive(1, false); // turn off full mesh
                                 }
                             }
                          }
                        Label{text:"Opacity"}
                        SpinBox {
                            id: fullModelOpacity;
                            enabled: false
                            decimals: 2
                            minimumValue: 0.00
                            maximumValue: 1.00
                            stepSize: 0.10
                            value: 1.00
                            onValueChanged: {
                                contextMetaManager.setFullModelOpacity(fullModelOpacity.value);
                            }
                        }
                    }
                }
            }
            RowLayout {
                id: displayTools
                Layout.alignment: Qt.AlignTop
                Layout.fillWidth: true

                GroupBox{
                    id: entityBox
                    title: "Entities"
                    visible: false
                    RowLayout {
                        Layout.alignment: Qt.AlignTop
                        ColumnLayout {
                            id: buttonsColumn
                            width:childrenRect.width
                            ColumnLayout {
                                id: entitiesButtonsColumn
                                width:childrenRect.width

                                Button {
                                    id: clearSelectionBtn
                                    text: "None"
                                    tooltip: "Clear Selection"

                                    onClicked: noneEntitiesSelection();
                                }

                                Button {
                                    id: selectAllBtn
                                    text: "All"
                                    tooltip: "select all"

                                    onClicked: allEntitiesSelection();
                                }

                                Button {
                                    id: invertSelectionBtn
                                    text: "Invert"
                                    tooltip: "Invert Selection"

                                    onClicked: invertEntitiesSelection();
                                }
                            }
                        }

                        ListModel{
                            id:entitiesList
                        }

                        TableView {
                            id: entitiesTableView
                            Layout.minimumHeight: 100
                            Layout.fillHeight: true
                            Layout.fillWidth: true
                            clip: true
                            focus: false
                            headerVisible:true
                            selectionMode:SelectionMode.MultiSelection
                            model: entitiesList
                            property variant vals;

                            function getList() {
                                vals = contextMetaManager.getEntityList();
                                for(var i =0; i<vals.length; i++){
                                    entitiesList.append({entity: vals[i]});
                                    nb_entities++;
                                }
                                entitiesTableView.selection.selectAll();
                            }

                            function toggleEntityDisplay(index) {
                                if(entitiesTableView.selection.contains(index)){
                                   contextMetaManager.entityDisplay(1, entitiesList.get(index).entity);
                                }
                                else {
                                   contextMetaManager.entityDisplay(0, entitiesList.get(index).entity);
                                }
                            }

                            TableViewColumn {
                                role: "entity"
                                title: "Entities"
                            }

                            onClicked:toggleEntityDisplay(row);

                            Component.onCompleted: {
                                getList();
                                entitiesTableView.selection.selectAll();
                            }
                        }
                    }
                    RowLayout{
                        Button {
                            text: "Edit Entities"
                            tooltip: "Edit Entities"
                            checkable: true
                            onClicked: {
                                if(entityEditSection.visible == true){
                                    entityEditSection.visible = false
                                }else{
                                    landmarkEditSection.visible = false
                                    frameEditSection.visible = false
                                    contourEditSection.visible = false
                                    entityEditSection.visible = true
                                }
                                if (checked == false) {
                                    myMetaEditor.SetPickingType(-1) // turn off picking in case user does not turn it off himself before closeing the "Edit entites" panel.
                                }
                            }
                        }
                    }
                }

                GroupBox{
                    id: landmarkBox
                    title: "Landmarks"
                    visible: false
                    RowLayout {
                        Layout.alignment: Qt.AlignTop

                        ColumnLayout {
                            id: landmarkButtonsColumn
                            width:childrenRect.width
                            ColumnLayout {
                                id: landmarksButtonsColumn
                                width:childrenRect.width

                                Button {
                                    text: "none"
                                    tooltip: "clear selection"

                                    onClicked: {
                                        landmarksTableView.selection.clear();
                                        contextMetaManager.landmarkDisplay(0, 'all', true);
                                    }
                                }

                                Button {
                                    text: "all"
                                    tooltip: "select all"

                                    onClicked: {
                                        landmarksTableView.selection.selectAll();
                                        contextMetaManager.landmarkDisplay(1, 'all', true);
                                    }
                                }

                                Button {
                                    text: "invert"
                                    tooltip: "invert selection"

                                    onClicked: {
                                        invertLandmarksSelection()
                                    }
                                }

                            }

                        }

                        ListModel{
                            id:landmarksList
                        }

                        TableView {
                            id: landmarksTableView
                            Layout.minimumHeight: 100
                            Layout.fillHeight: true
                            Layout.fillWidth: true
                            clip: true
                            focus: false
                            headerVisible:true
                            selectionMode:SelectionMode.MultiSelection
                            model: landmarksList
                            property variant vals;

                            function getList() {
                                vals = contextMetaManager.getLandmarkList();
                                for(var i =0; i<vals.length; i++){
                                    landmarksList.append({landmark: vals[i]});
                                    nb_landmarks++;
                                }
                                landmarksTableView.selection.selectAll();
                            }

                            function togglelandmarkDisplay(index) {
                                if(landmarksTableView.selection.contains(index)){
                                   contextMetaManager.landmarkDisplay(1, landmarksList.get(index).landmark, true);
                                }
                                else {
                                   contextMetaManager.landmarkDisplay(0, landmarksList.get(index).landmark, true);
                                }
                            }

                            TableViewColumn {
                                role: "landmark"
                                title: "Landmarks"
                            }

                            onClicked:togglelandmarkDisplay(row);

                            Component.onCompleted: {
                                getList();
                                landmarksTableView.selection.selectAll();
                            }
                        }

                        Button {
                            text: "Edit Landmarks"
                            tooltip: "Edit Landmarks"
                            checkable: true
                            onClicked: {
                                if(landmarkEditSection.visible == true){
                                    landmarkEditSection.visible = false
                                }else{
                                    entityEditSection.visible = false
                                    frameEditSection.visible = false
                                    contourEditSection.visible = false
                                    landmarkEditSection.visible = true
                                }
                                if (checked == false)
                                    myMetaEditor.SetPickingType(-1); // in case user does not turn it on himself before exiting the landmark editor
                            }
                        }

                    }
                }

                GroupBox{
                    id: frameBox
                    title: "Frames"
                    visible: false
                    RowLayout {
                        Layout.alignment: Qt.AlignTop

                        ColumnLayout {
                            width:childrenRect.width
                            ColumnLayout {
                                width:childrenRect.width

                                Button {
                                    text: "none"
                                    tooltip: "clear selection"

                                    onClicked: {
                                        framesTableView.selection.clear();
                                        noneFramesSelection();
                                    }
                                }

                                Button {
                                    text: "all"
                                    tooltip: "select all"

                                    onClicked: {
                                        framesTableView.selection.selectAll()
                                        allFramesSelection();
                                    }
                                }

                                Button {
                                    text: "invert"
                                    tooltip: "invert selection"

                                    onClicked: {
                                        invertFramesSelection()
                                    }
                                }

                            }

                        }

                        ListModel{
                            id:framesList
                        }

                        TableView {
                            id: framesTableView
                            Layout.minimumHeight: 100
                            Layout.fillHeight: true
                            Layout.fillWidth: true
                            clip: true
                            focus: false
                            headerVisible:true
                            selectionMode:SelectionMode.MultiSelection
                            model: framesList
                            property variant vals;

                            function getList() {
                                vals = contextMetaManager.getFrameList();
                                for(var i =0; i<vals.length; i++){
                                    framesList.append({frame: vals[i]});
                                    nb_frames++;
                                }
                            }

                            function toggleFrameDisplay(index) {
                                if(framesTableView.selection.contains(index)){
                                   contextMetaManager.frameDisplay(1, framesList.get(index).frame);
                                }
                                else {
                                   contextMetaManager.frameDisplay(0, framesList.get(index).frame);
                                }
                            }

                            TableViewColumn {
                                role: "frame"
                                title: "Frames"
                            }

                            onClicked:toggleFrameDisplay(row);

                            Component.onCompleted: {
                                getList();
                            }
                        }

                        Button {
                            text: "Edit Frames"
                            tooltip: "Edit Frames"
                            checkable: true
                            onClicked: {
                                if(frameEditSection.visible == true){
                                    frameEditSection.visible = false
                                }else{
                                    landmarkEditSection.visible = false
                                    entityEditSection.visible = false
                                    contourEditSection.visible = false
                                    frameEditSection.visible = true
                                }
                                if (checked == false) {
                                    myMetaEditor.SetPickingType(-1); // in case user does not turn it on himself before exiting the frame editor
                                    myMetaEditor.FramesActive(true);
                                }
                                else { 
                                    myMetaEditor.FramesActive(false);
                                }
                            }
                        }

                    }
                }

                GroupBox{
                    id: genericMetadataBox
                    title: "GenericMetadatas"
                    visible: false
                    RowLayout {
                        Layout.alignment: Qt.AlignTop
                        ColumnLayout {
                            id: genericMetadatasButtonsColumn
                            width:childrenRect.width
                            ColumnLayout {
                                id: genericMetadataButtonsColumn
                                width:childrenRect.width

                                Button {
                                    id: genericMetadatasClearSelectionBtn
                                    text: "None"
                                    tooltip: "Clear Selection"

                                    onClicked: noneGenericMetadatasSelection();
                                }

                                Button {
                                    id: genericMetadatasSelectAllBtn
                                    text: "All"
                                    tooltip: "select all"

                                    onClicked: allGenericMetadatasSelection();
                                }

                                Button {
                                    id: genericMetadatasInvertSelectionBtn
                                    text: "Invert"
                                    tooltip: "Invert Selection"

                                    onClicked: invertGenericMetadatasSelection();
                                }
                            }
                        }

                        ListModel{
                            id:genericMetadatasList
                        }

                        TableView {
                            id: genericMetadatasTableView
                            Layout.minimumHeight: 100
                            Layout.fillHeight: true
                            Layout.fillWidth: true
                            clip: true
                            focus: false
                            headerVisible:true
                            selectionMode:SelectionMode.MultiSelection
                            model: genericMetadatasList
                            property variant vals;

                            function getList() {
                                vals = contextMetaManager.getGenericMetadataList();
                                for(var i =0; i<vals.length; i++){
                                    genericMetadatasList.append({genericMetadata: vals[i]});
                                    nb_entities++;
                                }
                                genericMetadatasTableView.selection.selectAll();
                            }

                            function togglegenericMetadataDisplay(index) {
                                if(genericMetadatasTableView.selection.contains(index)){
                                   contextMetaManager.genericMetadataDisplay(1, genericMetadatasList.get(index).genericMetadata);
                                }
                                else {
                                   contextMetaManager.genericMetadataDisplay(0, genericMetadatasList.get(index).genericMetadata);
                                }
                            }

                            TableViewColumn {
                                role: "genericMetadata"
                                title: "GenericMetadatas"
                            }

                            onClicked:toggleGenericMetadataDisplay(row);

                            Component.onCompleted: {
                                getList();
                                genericMetadatasTableView.selection.selectAll();
                            }
                        }
                    }
                    RowLayout{
                        Button {
                            text: "Edit GenericMetadatas"
                            tooltip: "Edit GenericMetadatas"
                            checkable: true
                            onClicked: {
                                if(genericMetadataEditSection.visible == true){
                                    genericMetadataEditSection.visible = false
                                }else{
                                    landmarkEditSection.visible = false
                                    frameEditSection.visible = false
                                    contourEditSection.visible = false
                                    genericMetadataEditSection.visible = true
                                }
                                if (checked == false) {
                                    myMetaEditor.SetPickingType(-1) // turn off picking in case user does not turn it off himself before closeing the "Edit entites" panel.
                                }
                            }
                        }
                    }
                }

                GroupBox{
                    id: contourBox
                    title: "Contours"
                    visible: false
                    Layout.alignment: Qt.AlignTop
                    height:childrenRect.height
                    RowLayout {
                        Rectangle {
                            Layout.fillWidth: true
                            height:childrenRect.height
                            ColumnLayout {
                                Layout.fillWidth: true
                                Layout.alignment: Qt.AlignTop
                                RowLayout {
                                    Layout.alignment: Qt.AlignTop
                                    Layout.fillWidth: true

                                    ColumnLayout {
                                        width:childrenRect.width
                                        ColumnLayout {
                                            enabled:true
                                            width:childrenRect.width
                                            Action {
                                                id: openContourAction
                                                text: qsTr("Open Contour file")
                                                tooltip: qsTr("Open contour file")
                                                iconSource: "qrc:///icon/document-open.png"
                                                onTriggered: openContourDialog.open()
                                            }
                                            ToolButton { action: openContourAction }
                                            FileDialog {
                                                id: openContourDialog
                                                title: qsTr("Open Contour File...")
                                                nameFilters: ["Contour files (*.txt *.xml)"]
                                                onAccepted: {
                                                    contextMetaManager.openContour(openContourDialog.fileUrl);
                                                    contourTools.enabled = true;
                                                    listView.visible =true
                                                }
                                            }
                                            Action {
                                                id: saveConotourAction
                                                text: qsTr("Save Contour as")
                                                iconSource: "qrc:///icon/document-save.png"
                                                onTriggered: saveAsDialog.open()
                                            }
                                            ToolButton { action: saveConotourAction }
                                            FileDialog {
                                                id: saveAsDialog
                                                title: qsTr("Save contour as...")
                                                selectExisting: false
                                                nameFilters: ["Contour files (*.xml)"]
                                                onAccepted: {
                                                    contextMetaManager.saveContour(saveAsDialog.fileUrl)
                                                }
                                            }
                                        }
                                    }

                                    RowLayout{
                                        id: contourTools
                                        enabled: false
                                        ListModel {
                                            id: contourBRList
                                            ListElement {
                                                nb: 1
                                                contour: "Right_Foot"
                                            }
                                            ListElement {
                                                nb: 2
                                                contour: "Left_Foot"
                                            }
                                            ListElement {
                                                nb: 3
                                                contour: "Right_Ankle_to_Calf"
                                            }
                                            ListElement {
                                                nb: 4
                                                contour: "Left_Ankle_to_Calf"
                                            }
                                            ListElement {
                                                nb: 5
                                                contour: "Right_Knee_lower"
                                            }
                                            ListElement {
                                                nb: 6
                                                contour: "Left_Knee_lower"
                                            }
                                            ListElement {
                                                nb: 7
                                                contour: "Right_Knee_upper"
                                            }
                                            ListElement {
                                                nb: 8
                                                contour: "Left_Knee_upper"
                                            }
                                            ListElement {
                                                nb: 9
                                                contour: "Right_Thigh"
                                            }
                                            ListElement {
                                                nb: 10
                                                contour: "Left_Thigh"
                                            }
                                            ListElement {
                                                nb: 11
                                                contour: "Hip"
                                            }
                                            ListElement {
                                                nb: 12
                                                contour: "Abdomen"
                                            }
                                            ListElement {
                                                nb: 13
                                                contour: "Thorax"
                                            }
                                            ListElement {
                                                nb: 14
                                                contour: "Neck"
                                            }
                                            ListElement {
                                                nb: 15
                                                contour: "Head"
                                            }
                                            ListElement {
                                                nb: 16
                                                contour: "Right_Palm"
                                            }
                                            ListElement {
                                                nb: 17
                                                contour: "Left_Palm"
                                            }
                                            ListElement {
                                                nb: 18
                                                contour: "Right_Forearm"
                                            }
                                            ListElement {
                                                nb: 19
                                                contour: "Left_Forearm"
                                            }
                                            ListElement {
                                                nb: 20
                                                contour: "Right_Elbow_lower"
                                            }
                                            ListElement {
                                                nb: 21
                                                contour: "Left_Elbow_lower"
                                            }
                                            ListElement {
                                                nb: 22
                                                contour: "Right_Elbow_upper"
                                            }
                                            ListElement {
                                                nb: 23
                                                contour: "Left_Elbow_upper"
                                            }
                                            ListElement {
                                                nb: 24
                                                contour: "Right_Biceps"
                                            }
                                            ListElement {
                                                nb: 25
                                                contour: "Left_Biceps"
                                            }
                                            ListElement {
                                                nb: 26
                                                contour: "Right_biceps_to_shoulder"
                                            }
                                            ListElement {
                                                nb: 27
                                                contour: "Left_biceps_to_shoulder"
                                            }
                                            ListElement {
                                                nb: 28
                                                contour: "Hip_right"
                                            }
                                            ListElement {
                                                nb: 29
                                                contour: "Hip_left"
                                            }
                                            ListElement {
                                                nb: 30
                                                contour: "Keypoints"
                                            }
                                            ListElement {
                                                nb: 31
                                                contour: "Right_Abdomen"
                                            }
                                            ListElement {
                                                nb: 32
                                                contour: "Left_Abdomen"
                                            }
                                            ListElement {
                                                nb: 33
                                                contour: "Right_Thorax"
                                            }
                                            ListElement {
                                                nb: 34
                                                contour: "Left_Thorax"
                                            }
                                        }

                                        TableView  {
                                            id : listView
                                            visible: false
                                            Layout.minimumHeight: 100
                                            Layout.fillHeight: true
                                            Layout.fillWidth: true
                                            enabled: true
                                            clip: true
                                            focus: false
                                            property variant vals;
                                            function processClickedItem(index) {
                                                listView2.visible = true
                                                contoursColumn.title =  contourBRList.get(index).contour + " Contours"
                                                vals = contextMetaManager.getContourList(contourBRList.get(index).nb);
                                                contoursList.clear()
                                                for(var i =0; i<vals.length; i++){
                                                    contoursList.append({nb: i+1,contour: vals[i]});
                                                }
                                            }

                                            TableViewColumn {
                                                role: "nb"
                                                title: "No."
                                                width: 20
                                            }
                                            TableViewColumn {
                                                  role: "enabled"
                                                  width:20
                                                  delegate: CheckBox {
                                                     checked:true
                                                     onClicked: {
                                                         if(checked == true){
                                                             contextMetaManager.contourBodyRegionDisplay(1,model.nb - 1)
                                                         }else{
                                                             contextMetaManager.contourBodyRegionDisplay(0,model.nb - 1)
                                                         }
                                                     }
                                                  }
                                               }
                                            TableViewColumn {
                                                role: "contour"
                                                title: "Contour Body Regions"
                                            }
                                            model: contourBRList
                                            headerVisible:true
                                            onClicked:processClickedItem(row)
                                        }

                                        ListModel{
                                            id:contoursList
                                        }

                                        TableView {
                                            id: listView2
                                            visible: false
                                            Layout.minimumHeight: 100
                                            Layout.fillHeight: true
                                            Layout.fillWidth: true
                                            clip: true
                                            focus: false
                                            headerVisible:true
                                            model: contoursList
                                            property variant vals;
                                            function processClickedItem2(index) {
                                                listView3.visible = true
                                                contourPtsColumn.title = "Contour Points of "+ contoursList.get(index).contour
                                                vals = contextMetaManager.getContourList(listView.currentRow,index);
                                                contourPointsList.clear()
                                                for(var i =0; i<vals.length; i++){
                                                    contourPointsList.append({contour: vals[i]});
                                                }
                                            }

                                            TableViewColumn {
                                                role: "nb"
                                                title: "No."
                                                width: 20
                                            }
                                            TableViewColumn {
                                              role: "enabled"
                                              width:20
                                              delegate: CheckBox {
                                                 checked:true
                                                 onClicked: {
                                                     if(checked == true){
                                                         contextMetaManager.contourDisplay(1,listView.currentRow,model.nb - 1)
                                                     }else{
                                                         contextMetaManager.contourDisplay(0,listView.currentRow,model.nb - 1)
                                                     }
                                                 }
                                              }
                                           }
                                            TableViewColumn {
                                                id:contoursColumn
                                                role: "contour"
                                                title: "Contours"
                                            }
                                            onClicked:processClickedItem2(row)
                                        }

                                        ListModel{
                                            id:contourPointsList
                                        }

                                        TableView {
                                            id: listView3
                                            visible: false
                                            Layout.minimumHeight: 100
                                            Layout.fillHeight: true
                                            Layout.fillWidth: true
                                            clip: true
                                            focus: false
                                            headerVisible:true
                                            selectionMode:SelectionMode.MultiSelection
                                            model: contourPointsList

                                            function processClickedItem3(index) {
                                                if(listView3.selection.contains(index)){
                                                    contextMetaManager.contourPointDisplay(1,listView.currentRow,listView2.currentRow,index)
                                                }
                                                else {
                                                   contextMetaManager.contourPointDisplay(0,listView.currentRow,listView2.currentRow,index)
                                                }
                                            }

                                            TableViewColumn {
                                                id:contourPtsColumn
                                                role: "ValueRole"
                                                title: "Contour Points"
                                                movable: false
                                                resizable: false
                                            } // TableViewColumn
                                            onClicked:processClickedItem3(row)
                                        }
                                        /*
                                        GroupBox{
                                            title:"Contour Line Options"
                                            RowLayout{
                                                Label{ text:"Width"}
                                                SpinBox { id: lineWidth;
                                                    decimals: 2
                                                    minimumValue: 0
                                                    maximumValue: 999
                                                    stepSize: 1
                                                    value: 3.00
                                                    onValueChanged: {
                                                        updateLine()
                                                    }
                                                }
                                            }
                                        }*/
                                        Button {
                                            text: "Edit Contours"
                                            tooltip: "Edit Contours"
                                            checkable: true
                                            onClicked: {
                                                if(contourEditSection.visible == true){
                                                    contourEditSection.visible = false
                                                }else{
                                                    entityEditSection.visible = false
                                                    landmarkEditSection.visible = false
                                                    frameEditSection.visible = false
                                                    contourEditSection.visible = true
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        function clipping(){
                            contextMetaManager.setClipAxis(3);
                            contextMetaManager.clipPlane();
                        }

                        function slicing(){
                            contextMetaManager.setSliceAxis(3);
                            contextMetaManager.slicePlane();
                        }

                        function updateLine(){
                            contextMetaManager.updateContourLine(lineWidth.value)
                        }

                    }
                }
                /*
                GroupBox {
                    id:elementBox
                    title: "Element"

                    ColumnLayout {
                        CheckBox {id: barsChkBx;  text: "1d Bars"; checked: true;
                            onClicked:
                            {
                                contextMetaManager.setElementTypeActivated("bars",checked)
                            }
                        }
                        CheckBox {id: trianglesChkBx;  text: "2d Triangles"; checked: true;
                            onClicked:
                            {
                                contextMetaManager.setElementTypeActivated("triangles",checked)
                            }
                        }
                        CheckBox {id: quadsChkBx;  text: "2d Quads"; checked: true;
                            onClicked:
                            {
                                contextMetaManager.setElementTypeActivated("quads",checked)
                            }
                        }
                        CheckBox {id: tetraChkBx;  text: "3d Tetrahedra"; checked: true;
                            onClicked:
                            {
                                contextMetaManager.setElementTypeActivated("tetrahedra",checked)
                            }
                        }
                        CheckBox {id: hexaChkBx; text: "3d Hexahedra"; checked: true;
                            onClicked:
                            {
                                contextMetaManager.setElementTypeActivated("hexahedra",checked)
                            }
                        }
                        CheckBox {id: pentaChkBx; text: "3d Pentahedra"; checked: true;
                            onClicked:
                            {
                                contextMetaManager.setElementTypeActivated("pentahedra",checked)
                            }
                        }
                        CheckBox { id: pyramidsChkBx; text: "3d Pyramids"; checked: true;
                            onClicked:
                            {
                                contextMetaManager.setElementTypeActivated("pyramids",checked)
                            }
                        }
                    }
                }*/
            }
        }
    }

    Rectangle {
        id:entityEditSection
        visible: false
        width: 250
        Text {
            id:editorHeading
            text: "ENTITY EDITOR"
            anchors.left: parent.left
            anchors.top: parent.top
            width: parent.width
            horizontalAlignment : Text.AlignHCenter
        }
        ColumnLayout{
            width: parent.width
            anchors.top: editorHeading.bottom
            Layout.fillHeight: true
            RowLayout{
                width: parent.width
                Button{
                    text: "Select Elements"
                    tooltip: "Select Elements"
                    checkable: true
                    exclusiveGroup: group
                    onClicked:{
                        if (checked)
                            myMetaEditor.SetPickingType(2);
                        else myMetaEditor.SetPickingType(-1); // turn off when we turn it off
                    }
                }
            }
            RowLayout{
                Label {
                    text: "Name"
                }
                TextField {
                    id:addElementSetName;
                    placeholderText: qsTr("Name")
                }
                Button {
                    id: addElementSet
                    text: "Add"
                    tooltip: "Add"
                    onClicked: {
                        myMetaEditor.addElementSet(addElementSetName.text);
                        editorListView.getList();
                    }
                }
            }
            RowLayout{
                ListModel{
                    id:elementSetList
                }

                TableView {
                    id: editorListView
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: elementSetList
                    property variant vals;

                    function getList() {
                        elementSetList.clear();
                        vals = myMetaEditor.getElementSetList();
                        for(var i =0; i<vals.length; i++){
                            elementSetList.append({elementSets: vals[i]});
                        }
                    }

                    function processClickedItem(index) {
                        myMetaEditor.elementSetDisplay(index)
                    }

                    TableViewColumn {
                        role: "elementSets"
                        title: "Element Sets"
                    }
                    onClicked:processClickedItem(row)
                    Component.onCompleted: {
                        getList()
                    }
                }
            }
        }
    }

    Rectangle {
        id:landmarkEditSection
        visible: false
        width: 250
        Text {
            id:landmarkEditorHeading
            text: "LANDMARK EDITOR"
            anchors.left: parent.left
            anchors.top: parent.top
            width: parent.width
            horizontalAlignment : Text.AlignHCenter
        }
        ColumnLayout{
            width: parent.width
            anchors.top: landmarkEditorHeading.bottom
            Layout.fillHeight: true
            RowLayout{
                width: parent.width
                Button{
                    text: "Select Nodes"
                    tooltip: "Select Nodes"
                    checkable: true
                    exclusiveGroup: group
                    onClicked:{
                        if (checked) {
                            myMetaEditor.SetPickingType(6); // 6 == create points
                            contextMetaManager.setDisplayModeActive(8, true); // turn on points display
                        }
                        else {
                            myMetaEditor.SetPickingType(-1);
                            contextMetaManager.setDisplayModeActive(8, false); // turn off points display
                        }
                    }
                }
            }
            RowLayout{
                Label {
                    text: "Name"
                }
                TextField {
                    id:addPointSetName;
                    placeholderText: qsTr("Name")
                }
                Button {
                    id: addPointSet
                    text: "Add"
                    tooltip: "Add"
                    onClicked: {
                        myMetaEditor.addElementSet_LegacyForLandmarkEditor(addPointSetName.text);
                        pointSetView.getList();
                    }
                }
            }
            RowLayout{
                ListModel{
                    id:pointSetList
                }

                TableView {
                    id: pointSetView
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: pointSetList
                    property variant vals;

                    function getList() {
                        pointSetList.clear();
                        vals = myMetaEditor.getElementSetList();
                        for(var i =0; i<vals.length; i++){
                            pointSetList.append({landmark: vals[i]});
                        }
                    }

                    function processClickedItem(index) {
                        myMetaEditor.elementSetDisplay(index)
                    }

                    TableViewColumn {
                        role: "landmark"
                        title: "Landmarks"
                    }
                    onClicked:processClickedItem(row)
                    Component.onCompleted: {
                        getList()
                    }
                }
            }
        }
    }

    Rectangle {
        id:frameEditSection
        visible: false
        width: 250
        Text {
            id:frameEditorHeading
            text: "FRAME EDITOR"
            anchors.left: parent.left
            anchors.top: parent.top
            width: parent.width
            horizontalAlignment : Text.AlignHCenter
        }
        ColumnLayout{
            anchors.top: frameEditorHeading.bottom
            width: parent.width
            ColumnLayout{
                width: parent.width
                GroupBox{
                    title:"Create a Frame"
                ColumnLayout{
                    width: parent.width
                    Layout.fillHeight: true

                        RowLayout{
                            width: parent.width
                            Button{
                                text: "Select 3 Nodes"
                                tooltip: "Select 3 Nodes"
                                checkable: true
                                exclusiveGroup: group
                                onClicked:{
                                    if (checked) {
                                        myMetaEditor.SetPickingType(0);
                                        framesMake.enabled = true
                                    }
                                    else
                                        myMetaEditor.SetPickingType(-1);
                                }
                            }
                        }
                        RowLayout{
                            width: parent.width
                            Button{
                                id: framesMake
                                enabled: false
                                text: "Create a Frame"
                                tooltip: "Create a Frame"
                                checkable: true
                                exclusiveGroup: group
                                //iconSource: "qrc:///module/iitd/icon/frame_make.png"
                                onClicked:{
                                    //myMetaEditor.makeFrames(framesNumb.value);
                                    myMetaEditor.makeFrame();
                                }
                            }
                        }
                    }

                    /*
                    RowLayout{
                        width: parent.width
                        ColumnLayout{
                            anchors.centerIn: parent
                            GroupBox{
                                id: makeFramesOptions
                                title:"Make Frames"
                                ColumnLayout{
                                    RowLayout{
                                        Label{ text:"No. of Frames"}
                                        SpinBox { id: framesNumb;
                                            decimals: 0
                                            minimumValue: 1
                                            maximumValue: 999
                                            stepSize: 1
                                            value: 1
                                            onValueChanged: {
                                                frameNumb.maximumValue = framesNumb.value;
                                                myMetaEditor.makeFrames(framesNumb.value);
                                            }
                                        }
                                    }
                                    RowLayout{
                                        Label{ text:"Frame No."}
                                        SpinBox { id: frameNumb;
                                            decimals: 0
                                            minimumValue: 1
                                            maximumValue: 999
                                            stepSize: 1
                                            value: 1
                                        }
                                    }
                                }
                            }
                        }
                    }*/
                }
            }
            ColumnLayout{
                width:parent.width
                GroupBox{
                    title: "Instructions"
                    ColumnLayout{
                        width:parent.width
                        Label{
                            width:parent.width
                            text:"1) Select 3 points to create a Frame"
                        }
                        Label{
                            width:parent.width
                            text:"2) Click on Create frame"
                        }
                    }
                }
            }
        }
    }

    Rectangle {
        id:genericMetadataEditSection
        visible: false
        width: 250
        Text {
            id:genericMetadataHeading
            text: "GENERICMETADATA EDITOR"
            anchors.left: parent.left
            anchors.top: parent.top
            width: parent.width
            horizontalAlignment : Text.AlignHCenter
        }
        ColumnLayout{
            width: parent.width
            anchors.top: editorHeading.bottom
            Layout.fillHeight: true
            RowLayout{
                width: parent.width
                Button{
                    text: "Select Elements"
                    tooltip: "Select Elements"
                    checkable: true
                    exclusiveGroup: group
                    onClicked:{
                        if (checked)
                            myMetaEditor.SetPickingType(2);
                        else myMetaEditor.SetPickingType(-1); // turn off when we turn it off
                    }
                }
            }
            RowLayout{
                Label {
                    text: "Name"
                }
                TextField {
                    id:addgenericMetadataName;
                    placeholderText: qsTr("Name")
                }
                Button {
                    id: addGenericMetadata
                    text: "Add"
                    tooltip: "Add"
                    onClicked: {
                        myMetaEditor.addElementSet(addgenericMetadataName.text);
                        genericMetadataListView.getList();
                    }
                }
            }
            RowLayout{
                ListModel{
                    id:genericMetadataSetList
                }

                TableView {
                    id: genericMetadataListView
                    Layout.minimumHeight: 100
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    clip: true
                    focus: false
                    headerVisible:true
                    selectionMode:SelectionMode.MultiSelection
                    model: genericMetadataSetList
                    property variant vals;

                    function getList() {
                        genericMetadataSetList.clear();
                        vals = myMetaEditor.getElementSetList();
                        for(var i =0; i<vals.length; i++){
                            genericMetadataSetList.append({genericMetadatas: vals[i]});
                        }
                    }

                    function processClickedItem(index) {
                        myMetaEditor.elementSetDisplay(index)
                    }

                    TableViewColumn {
                        role: "genericMetadatas"
                        title: "GenericMetadatas"
                    }
                    onClicked:processClickedItem(row)
                    Component.onCompleted: {
                        getList()
                    }
                }
            }
        }
    }

    Rectangle {
        id:contourEditSection
        visible: false
        width: 250
        Text {
            id:contourEditorHeading
            text: "CONTOUR EDITOR"
            anchors.left: parent.left
            anchors.top: parent.top
            width: parent.width
            horizontalAlignment : Text.AlignHCenter
        }
        ColumnLayout{
            width: parent.width
            anchors.top: contourEditorHeading.bottom
            Layout.fillHeight: true
            RowLayout{
                width: parent.width
                /*
                Button{
                    tooltip: "Contour Editing"
                    checkable: true
                    exclusiveGroup: group
                    iconSource: "qrc:///module/iitd/icon/contour_pt_edit.png"
                    onClicked:{
                        myMetaEditor.selectBoxWidget(true);
                    }
                }*/
                Button {
                    id: makeContour
                    iconSource: "qrc:///module/iitd/icon/contour_make.png"
                    tooltip: "Make Contour"
                    onClicked: {
                        myMetaEditor.makeContour();
                    }
                }
            }
            GroupBox{
                title:"Add Contour"
                ColumnLayout{
                    Label{ text:"Body Region"}
                    ComboBox {
                        currentIndex: 0
                        model: ListModel {
                            id: cbItems
                            ListElement {text: "Right Foot";bodyRegion: "1";}
                            ListElement {text: "Left Foot";bodyRegion: "2";}
                            ListElement {text: "Right Ankle to Calf";bodyRegion: "3";}
                            ListElement {text: "Left Ankle to Calf";bodyRegion: "4";}
                            ListElement {text: "Right Knee lower";bodyRegion: "5";}
                            ListElement {text: "Left Knee lower";bodyRegion: "6";}
                            ListElement {text: "Right Knee upper";bodyRegion: "7";}
                            ListElement {text: "Left Knee upper";bodyRegion: "8";}
                            ListElement {text: "Right Thigh";bodyRegion: "9";}
                            ListElement {text: "Left Thigh";bodyRegion: "10";}
                            ListElement {text: "Hip";bodyRegion: "11";}
                            ListElement {text: "Abdomen";bodyRegion: "12";}
                            ListElement {text: "Thorax";bodyRegion: "13";}
                            ListElement {text: "Neck";bodyRegion: "14";}
                            ListElement {text: "Head";bodyRegion: "15";}
                            ListElement {text: "Right Palm";bodyRegion: "16";}
                            ListElement {text: "Left Palm";bodyRegion: "17";}
                            ListElement {text: "Right Forearm";bodyRegion: "18";}
                            ListElement {text: "Left Forearm";bodyRegion: "19";}
                            ListElement {text: "Right Elbow lower";bodyRegion: "20";}
                            ListElement {text: "Left Elbow lower";bodyRegion: "21";}
                            ListElement {text: "Right Elbow upper";bodyRegion: "22";}
                            ListElement {text: "Left Elbow upper";bodyRegion: "23";}
                            ListElement {text: "Right Biceps";bodyRegion: "24";}
                            ListElement {text: "Left Biceps";bodyRegion: "25";}
                            ListElement {text: "Right biceps to shoulder";bodyRegion: "26";}
                            ListElement {text: "Left biceps to shoulder";bodyRegion: "27";}
                            ListElement {text: "Hip right";bodyRegion: "28";}
                            ListElement {text: "Hip left";bodyRegion: "29";}
                            ListElement {text: "Keypoints";bodyRegion: "30";}
                            ListElement {text: "Right Abdomen";bodyRegion: "31";}
                            ListElement {text: "Left Abdomen";bodyRegion: "32";}
                            ListElement {text: "Right Thorax";bodyRegion: "33";}
                            ListElement {text: "Left Thorax";bodyRegion: "34";}
                        }
                        width: 200
                        //onCurrentIndexChanged: contextMetaManager.setBodyRegion(currentIndex+1)
                    }
                    Button {
                        id: addContour
                        text: "Add Contour"
                        tooltip: "Add Contour"
                        onClicked: {
                            contextMetaManager.displayModel();
                        }
                    }
                }
            }
        }
    }

    function invertEntitiesSelection(){
        for(var i=0;i<nb_entities;i++){
            if(entitiesTableView.selection.contains(i)){
                entitiesTableView.selection.deselect(i)
                contextMetaManager.entityDisplay(0, entitiesList.get(i).entity);
                }
            else{
                entitiesTableView.selection.select(i)
                contextMetaManager.entityDisplay(1, entitiesList.get(i).entity);
            }
        }
    }

    function noneEntitiesSelection(){
        entitiesTableView.selection.clear();
        for(var i=0;i<nb_entities;i++){
            contextMetaManager.entityDisplay(0, entitiesList.get(i).entity);
        }
    }

    function allEntitiesSelection(){
        entitiesTableView.selection.selectAll();
        for(var i=0;i<nb_entities;i++){
            contextMetaManager.entityDisplay(1, entitiesList.get(i).entity);
        }
    }

    function invertLandmarksSelection(){
        for(var i=0;i<nb_landmarks;i++){
            if(landmarksTableView.selection.contains(i)){
                landmarksTableView.selection.deselect(i)
                contextMetaManager.landmarkDisplay(0, landmarksList.get(i).landmark, true);
                }
            else{
                landmarksTableView.selection.select(i)
                contextMetaManager.landmarkDisplay(1, landmarksList.get(i).landmark, true);
            }
        }
    }

    function invertFramesSelection(){
        for(var i=0;i<nb_frames;i++){
            if(framesTableView.selection.contains(i)){
                framesTableView.selection.deselect(i)
                contextMetaManager.frameDisplay(0, framesList.get(i).frame);
                }
            else{
                framesTableView.selection.select(i)
                contextMetaManager.frameDisplay(1, framesList.get(i).frame);
            }
        }
    }

    function noneFramesSelection(){
        for(var i=0;i<nb_frames;i++){
            contextMetaManager.frameDisplay(0, framesList.get(i).frame);
        }
    }

    function allFramesSelection(){
        for(var i=0;i<nb_frames;i++){
            contextMetaManager.frameDisplay(1, framesList.get(i).frame);
        }
    }
}
