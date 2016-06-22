import QtQuick 2.0
import QtQuick.Layouts 1.0
import Qt.labs.settings 1.0
import QtQuick.Controls 1.2
import QtQuick.Dialogs 1.1

SplitView {
    id: myDisplayTab
    anchors.fill: parent
    orientation: Qt.Horizontal

    property int nb_entities: 0;
    property int nb_landmarks: 0;
    property int nb_frames: 0;
    property int nb_genericMetadatas: 0;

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
                             checked: true
                             onClicked: {
                                 if(checked == true){
                                     entityBox.visible = true
                                     allEntitiesSelection();
                                     metaDisplay.setDisplayModeActive(2, true); // turn on entity display
                                 }else{
                                     entityBox.visible = false
                                     noneEntitiesSelection();
                                     metaDisplay.setDisplayModeActive(2, false); // turn off entity display
                                 }
                             }
                          }
                        CheckBox {
                             text: qsTr("Landmarks")
                             onClicked: {
                                 if(checked == true){
                                     landmarkBox.visible = true
                                      metaDisplay.setDisplayModeActive(4, true); // turn on landmark display
                                     landmarksTableView.selection.selectAll();
                                     metaDisplay.landmarkDisplay(1, 'all', true);
                                 }else{
                                     landmarkBox.visible = false
                                     landmarksTableView.selection.clear();
                                     metaDisplay.landmarkDisplay(0, 'all', true);
                                     metaDisplay.setDisplayModeActive(4, false); // turn off landmark display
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
                                     metaDisplay.setDisplayModeActive(16, true); // turn on axes display
                                 }else{
                                     frameBox.visible = false
                                     noneFramesSelection()
                                     framesTableView.selection.clear();
                                     metaDisplay.setDisplayModeActive(16, false); // turn off axes display
                                 }
                             }
                          }
                        CheckBox {
                             text: qsTr("Contours")
                             onClicked: {
                                if (checked == true){
                                    contourBox.visible = true
                                    metaDisplay.setDisplayModeActive(8, true); // turn on points display to see landmark points
                                    metaDisplay.setDisplayModeActive(2, true); // turn on entity display - polylines currently added as entities, maybe it is a good idea to create a new mode for it
                                }
                                else{
                                    contourBox.visible = false
                                        metaDisplay.setDisplayModeActive(8, false); // turn off points display
                                }
                             }
                          }
                        CheckBox {
                             text: qsTr("GenericMetadata")
                             onClicked: {
                                 if(checked == true){
                                     genericMetadataBox.visible = true
                                     allGenericMetadatasSelection();
                                     metaDisplay.setDisplayModeActive(5, true); // turn on genericMetadata display
                                 }else{
                                     entityBox.visible = false
                                     noneGenericMetadatasSelection();
                                     metaDisplay.setDisplayModeActive(5, false); // turn off genericMetadata display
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
                                if (checked == true){
                                    metaDisplay.setOpacity(fullModelOpacity.value);
                                    fullModelOpacity.enabled = true
                                        metaDisplay.setDisplayModeActive(1, true); // turn on full mesh
                                }
                                else{
                                    fullModelOpacity.enabled = false
                                        metaDisplay.setDisplayModeActive(1, false); // turn off full mesh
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
                                metaDisplay.setOpacity(fullModelOpacity.value);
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
                                vals = metaDisplay.getEntityList();
                                for(var i =0; i<vals.length; i++){
                                    entitiesList.append({entity: vals[i]});
                                    nb_entities++;
                                }
                                entitiesTableView.selection.selectAll();
                            }

                            function toggleEntityDisplay(index) {
                                if(entitiesTableView.selection.contains(index)){
                                   metaDisplay.entityDisplay(1, entitiesList.get(index).entity);
                                }
                                else {
                                   metaDisplay.entityDisplay(0, entitiesList.get(index).entity);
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
                                        metaDisplay.landmarkDisplay(0, 'all', true);
                                    }
                                }

                                Button {
                                    text: "all"
                                    tooltip: "select all"

                                    onClicked: {
                                        landmarksTableView.selection.selectAll();
                                        metaDisplay.landmarkDisplay(1, 'all', true);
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
                                vals = metaDisplay.getLandmarkList();
                                for(var i =0; i<vals.length; i++){
                                    landmarksList.append({landmark: vals[i]});
                                    nb_landmarks++;
                                }
                                landmarksTableView.selection.selectAll();
                            }

                            function togglelandmarkDisplay(index) {
                                if(landmarksTableView.selection.contains(index)){
                                   metaDisplay.landmarkDisplay(1, landmarksList.get(index).landmark, true);
                                }
                                else {
                                   metaDisplay.landmarkDisplay(0, landmarksList.get(index).landmark, true);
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
                                vals = metaDisplay.getFrameList();
                                for(var i =0; i<vals.length; i++){
                                    framesList.append({frame: vals[i]});
                                    nb_frames++;
                                }
                            }

                            function toggleFrameDisplay(index) {
                                if(framesTableView.selection.contains(index)){
                                   metaDisplay.frameDisplay(1, framesList.get(index).frame);
                                }
                                else {
                                   metaDisplay.frameDisplay(0, framesList.get(index).frame);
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
                    }
                }

                GroupBox{
                    id: genericMetadataBox
                    title: "GenericMetadata"
                    visible: false
                    RowLayout {
                        Layout.alignment: Qt.AlignTop
                        ColumnLayout {
                            id: genericMetadatabuttonsColumn
                            width:childrenRect.width
                            ColumnLayout {
                                id: genericMetadatasButtonsColumn
                                width:childrenRect.width

                                Button {
                                    id: genericMetadataclearSelectionBtn
                                    text: "None"
                                    tooltip: "Clear Selection"

                                    onClicked: noneGenericMetadatasSelection();
                                }

                                Button {
                                    id: genericMetadataselectAllBtn
                                    text: "All"
                                    tooltip: "select all"

                                    onClicked: allGenericMetadatasSelection();
                                }

                                Button {
                                    id: genericMetadatainvertSelectionBtn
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
                                vals = metaDisplay.getGenericMetadataList();
                                for(var i =0; i<vals.length; i++){
                                    genericMetadatasList.append({genericMetadata: vals[i]});
                                    nb_genericMetadatas++;
                                }
                                genericMetadatasTableView.selection.selectAll();
                            }

                            function toggleGenericMetadataDisplay(index) {
                                if(genericMetadatasTableView.selection.contains(index)){
                                   metaDisplay.genericMetadataDisplay(1, genericMetadatasList.get(index).genericMetadata);
                                }
                                else {
                                   metaDisplay.genericMetadataDisplay(0, genericMetadatasList.get(index).genericMetadata);
                                }
                            }

                            TableViewColumn {
                                role: "genericMetadata"
                                title: "GenericMetadata"
                            }

                            onClicked:toggleGenericMetadataDisplay(row);

                            Component.onCompleted: {
                                getList();
                                genericMetadatasTableView.selection.selectAll();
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
                                                    metaDisplay.openContour(openContourDialog.fileUrl);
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
                                                    metaDisplay.saveContour(saveAsDialog.fileUrl)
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
                                                vals = metaDisplay.getContourList(contourBRList.get(index).nb);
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
                                                             metaDisplay.contourBodyRegionDisplay(1,model.nb - 1)
                                                         }else{
                                                             metaDisplay.contourBodyRegionDisplay(0,model.nb - 1)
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
                                                vals = metaDisplay.getContourList(listView.currentRow,index);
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
                                                         metaDisplay.contourDisplay(1,listView.currentRow,model.nb - 1)
                                                     }else{
                                                         metaDisplay.contourDisplay(0,listView.currentRow,model.nb - 1)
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
                                                    metaDisplay.contourPointDisplay(1,listView.currentRow,listView2.currentRow,index)
                                                }
                                                else {
                                                   metaDisplay.contourPointDisplay(0,listView.currentRow,listView2.currentRow,index)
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
                                    }
                                }
                            }
                        }
                        function clipping(){
                            metaDisplay.setClipAxis(3);
                            metaDisplay.clipPlane();
                        }

                        function slicing(){
                            metaDisplay.setSliceAxis(3);
                            metaDisplay.slicePlane();
                        }

                        function updateLine(){
                            metaDisplay.updateContourLine(lineWidth.value)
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
                                metaDisplay.setElementTypeActivated("bars",checked)
                            }
                        }
                        CheckBox {id: trianglesChkBx;  text: "2d Triangles"; checked: true;
                            onClicked:
                            {
                                metaDisplay.setElementTypeActivated("triangles",checked)
                            }
                        }
                        CheckBox {id: quadsChkBx;  text: "2d Quads"; checked: true;
                            onClicked:
                            {
                                metaDisplay.setElementTypeActivated("quads",checked)
                            }
                        }
                        CheckBox {id: tetraChkBx;  text: "3d Tetrahedra"; checked: true;
                            onClicked:
                            {
                                metaDisplay.setElementTypeActivated("tetrahedra",checked)
                            }
                        }
                        CheckBox {id: hexaChkBx; text: "3d Hexahedra"; checked: true;
                            onClicked:
                            {
                                metaDisplay.setElementTypeActivated("hexahedra",checked)
                            }
                        }
                        CheckBox {id: pentaChkBx; text: "3d Pentahedra"; checked: true;
                            onClicked:
                            {
                                metaDisplay.setElementTypeActivated("pentahedra",checked)
                            }
                        }
                        CheckBox { id: pyramidsChkBx; text: "3d Pyramids"; checked: true;
                            onClicked:
                            {
                                metaDisplay.setElementTypeActivated("pyramids",checked)
                            }
                        }
                    }
                }*/
            }
        }
        Component.onCompleted : { // by default, turn on entities
            entityBox.visible = true
            allEntitiesSelection();
        }
    }

    function invertEntitiesSelection(){
        for(var i=0;i<nb_entities;i++){
            if(entitiesTableView.selection.contains(i)){
                entitiesTableView.selection.deselect(i)
                metaDisplay.entityDisplay(0, entitiesList.get(i).entity);
                }
            else{
                entitiesTableView.selection.select(i)
                metaDisplay.entityDisplay(1, entitiesList.get(i).entity);
            }
        }
    }

    function noneEntitiesSelection(){
        entitiesTableView.selection.clear();
        for(var i=0;i<nb_entities;i++){
            metaDisplay.entityDisplay(0, entitiesList.get(i).entity);
        }
    }

    function allEntitiesSelection(){
        entitiesTableView.selection.selectAll();
        for(var i=0;i<nb_entities;i++){
            metaDisplay.entityDisplay(1, entitiesList.get(i).entity);
        }
    }

    function invertLandmarksSelection(){
        for(var i=0;i<nb_landmarks;i++){
            if(landmarksTableView.selection.contains(i)){
                landmarksTableView.selection.deselect(i)
                metaDisplay.landmarkDisplay(0, landmarksList.get(i).landmark, true);
                }
            else{
                landmarksTableView.selection.select(i)
                metaDisplay.landmarkDisplay(1, landmarksList.get(i).landmark, true);
            }
        }
    }

    function invertFramesSelection(){
        for(var i=0;i<nb_frames;i++){
            if(framesTableView.selection.contains(i)){
                framesTableView.selection.deselect(i)
                metaDisplay.frameDisplay(0, framesList.get(i).frame);
                }
            else{
                framesTableView.selection.select(i)
                metaDisplay.frameDisplay(1, framesList.get(i).frame);
            }
        }
    }

    function noneFramesSelection(){
        for(var i=0;i<nb_frames;i++){
            metaDisplay.frameDisplay(0, framesList.get(i).frame);
        }
    }

    function allFramesSelection(){
        for(var i=0;i<nb_frames;i++){
            metaDisplay.frameDisplay(1, framesList.get(i).frame);
        }
    }

    function invertGenericMetadatasSelection(){
        for(var i=0;i<nb_genericMetadatas;i++){
            if(genericMetadatasTableView.selection.contains(i)){
                genericMetadatasTableView.selection.deselect(i)
               metaDisplay.genericMetadataDisplay(0, genericMetadatasList.get(i).genericMetadata);
                }
            else{
                genericMetadatasTableView.selection.select(i)
                metaDisplay.genericMetadataDisplay(1, genericMetadatasList.get(i).genericMetadata);
            }
        }
    }

    function noneGenericMetadatasSelection(){
        genericMetadatasTableView.selection.clear();
        for(var i=0;i<nb_genericMetadatas;i++){
            metaDisplay.genericMetadataDisplay(0, genericMetadatasList.get(i).genericMetadata);
        }
    }

    function allGenericMetadatasSelection(){
        genericMetadatasTableView.selection.selectAll();
        for(var i=0;i<nb_genericMetadatas;i++){
            metaDisplay.genericMetadataDisplay(1, genericMetadatasList.get(i).genericMetadata);
        }
    }
}
