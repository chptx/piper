import QtQuick 2.5
import QtQuick.Layouts 1.3
import QtQuick.Controls 1.4

import SofaScene 1.0
import SofaApplication 1.0
import SofaInteractors 1.0
import SofaManipulators 1.0

import Piper 1.0

ModuleToolWindow {
    id: root

    title: "Skin Node Controller"

    property Action interactor: Action {
        checkable: true
        checked: false
        iconSource: "qrc:/icon/cursor.png"
        text: "N"
        tooltip: "Node interactor"
        property string leftButtonHelp: "click on a skin node to add a constraint, click on a target to move it by dragging the arrows"
        property string middleButtonHelp: cameraInteractor.middleButtonHelp
        property string rightButtonHelp: cameraInteractor.rightButtonHelp
        onToggled: {
            sofaScene.sofaPythonInteractor.call("skinNodeController", "setShowTarget", checked);
            if (checked)
                SofaApplication.interactorComponent = skinNodeInteractor;
        }
    }

    property Component skinNodeInteractor: UserInteractor_MoveCamera {
        hoverEnabled: true

        function init() {
            moveCamera_init();

            addMousePressedMapping(Qt.LeftButton, function(mouse, sofaViewer) {
//                if (null !== sofaScene.selectedComponent) {
//                    // if a component is selected, try to catch one of its manipulator
//                    var selectable = sofaViewer.pickObjectWithTags(Qt.point(mouse.x + 0.5, mouse.y + 0.5), ["manipulator"]);
//                    if(selectable && selectable.manipulator) {
//                        sofaScene.selectedManipulator = selectable.manipulator;
//                        if(sofaScene.selectedManipulator.mousePressed)
//                            sofaScene.selectedManipulator.mousePressed(mouse, sofaViewer);
//                        if(sofaScene.selectedManipulator.mouseMoved)
//                            setMouseMovedMapping(sofaScene.selectedManipulator.mouseMoved);
//                        return;
//                    }
//                }
                // try to catch a skin node
                var selectableParticle = sofaViewer.pickParticleWithTags(Qt.point(mouse.x + 0.5, mouse.y + 0.5), ["skin"]);
                if(selectableParticle && selectableParticle.sofaComponent) {
                    sofaScene.selectedComponent = selectableParticle.sofaComponent;
                    addController(selectableParticle.particleIndex);
                }
//                else {
//                    sofaScene.selectedComponent = null;
//                    sofaScene.selectedManipulator = null;
//                    root.currentLandmarkCtrlpName = "";
//                    // try to catch a landmark to select it in the landmark controller window
//                    selectableParticle = sofaViewer.pickParticleWithTags(Qt.point(mouse.x + 0.5, mouse.y + 0.5), ["landmark"]);
//                    if(selectableParticle && selectableParticle.sofaComponent) {
//                        var pathNameSplit = selectableParticle.sofaComponent.getPathName().split("/");
//                        root.selectLandmark(pathNameSplit[pathNameSplit.length-2]);
//                    }
//                }
            });

            addMouseReleasedMapping(Qt.LeftButton, function(mouse, sofaViewer) {
                if(sofaScene.selectedManipulator && sofaScene.selectedManipulator.mouseReleased)
                    selectedManipulator.mouseReleased(mouse, sofaViewer);
                sofaScene.selectedManipulator = null;
                setMouseMovedMapping(null);
            });
        }

    }

//    function removeManipulator(name) {
//        if (null !== sofaScene.selectedManipulator && name === sofaScene.selectedManipulator.objectName) {
//            // kind of impossible case, just in case
//            sofaScene.selectedManipulator = null;
//        }
//        if (name === root.currentLandmarkCtrlpName) {
//            sofaScene.selectedComponent = null;
//            root.currentLandmarkCtrlpName = "";
//        }
//        var manip = sofaScene.removeManipulatorByName(name);
//        manip[0].destroy();
//    }

    Component {
        id: manipulatorComponent

        Manipulator {
            id: manipulator

            property var sofaScene
            property int index: -1

            Manipulator3D_Translation {
                id: tx
                visible: manipulator.visible
                axis: "x"
                onPositionChanged: {
                    manipulator.position = position;
                }
            }

            Manipulator3D_Translation {
                id: ty
                visible: manipulator.visible
                axis: "y"
                onPositionChanged: {
                    manipulator.position = position;
                }
            }

            Manipulator3D_Translation {
                id: tz
                visible: manipulator.visible
                axis: "z"
                onPositionChanged: {
                    manipulator.position = position;
                }
            }

            function getPosition() {
                var positionArray = sofaScene.sofaPythonInteractor.call("landmarkControllerInteractor", "getCtrlpPosition", name);
                position = Qt.vector3d(positionArray[0], positionArray[1], positionArray[2]);
            }

            function updatePosition() {
                if (visible) getPosition();
            }

            Component.onCompleted: getPosition()

            onVisibleChanged: {
                if (visible) getPosition();
            }

            onPositionChanged: {
                sofaScene.sofaPythonInteractor.call("skinNodeController", "setTarget", index, position);
            }
        }

    }

    function addController(index) { // initialValue
        sofaScene.sofaPythonInteractor.call("skinNodeController", "addController", index);
//        var myManipulator = manipulatorComponent.createObject(root, {objectName:index, sofaScene: sofaScene, index: index, visible: Qt.binding(function () {return this.name === root.currentIndex;})})
//        myController.valueChangedByUser.connect(myManipulator.updatePosition); // to update manipulator position
//        sofaScene.onStepEnd.connect(myManipulator.updatePosition); // [TL] TODO sub optimal solution, send too many events
//        sofaScene.onReseted.connect(myManipulator.updatePosition);
//        sofaScene.addManipulator(myManipulator);
//        myController.removed.connect(root.removeManipulator);
    }
}
