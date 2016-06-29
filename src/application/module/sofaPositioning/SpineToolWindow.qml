import QtQuick 2.0
import QtQuick.Controls 1.4
import QtQuick.Layouts 1.0

import SofaApplication 1.0
import SofaInteractors 1.0
import SofaManipulators 1.0

import Piper 1.0

ModuleToolWindow {
    id: root
    title: "Spine Controller"

    // current selected spline control point
    property int currentSplineCtrlpIndex: -1

    property Component selectSplineCtrlp: UserInteractor_MoveCamera {
        hoverEnabled: true

        function init() {
            console.log("selectSplineCtrlp init");

            moveCamera_init();

            addMousePressedMapping(Qt.LeftButton, function(mouse, sofaViewer) {
                var selectableParticle = sofaViewer.pickParticleWithTags(Qt.point(mouse.x + 0.5, mouse.y + 0.5), ["spine_ctrlp"]);
                if(selectableParticle && selectableParticle.sofaComponent) {
                    console.log("selectSplineCtrlp MousePressed ", selectableParticle.sofaComponent.name(), "tags ", selectableParticle.sofaComponent.tags(), selectableParticle.particleIndex);
                    sofaScene.selectedComponent = selectableParticle.sofaComponent;
                    root.currentSplineCtrlpIndex = selectableParticle.particleIndex;
                }
                else {
                    var selectable = sofaViewer.pickObjectWithTags(Qt.point(mouse.x + 0.5, mouse.y + 0.5), ["manipulator"]);
                    if(selectable && selectable.manipulator) {
                        console.log("selectSplineCtrlp MousePressed manipulator");
                        sofaScene.selectedManipulator = selectable.manipulator;
                        if(sofaScene.selectedManipulator.mousePressed)
                            sofaScene.selectedManipulator.mousePressed(mouse, sofaViewer);
                        if(sofaScene.selectedManipulator.mouseMoved)
                            setMouseMovedMapping(sofaScene.selectedManipulator.mouseMoved);
                    }
                    else {
                        sofaScene.selectedComponent = null;
                        sofaScene.selectedManipulator = null;
                        root.currentSplineCtrlpIndex = -1;
                    }
                }
            });

            addMouseReleasedMapping(Qt.LeftButton, function(mouse, sofaViewer) {
                console.log("selectSplineCtrlp MouseReleased");
                if(sofaScene.selectedManipulator && sofaScene.selectedManipulator.mouseReleased)
                    selectedManipulator.mouseReleased(mouse, sofaViewer);
                sofaScene.selectedManipulator = null;
                setMouseMovedMapping(null);
            });
        }
    }

    Component {
        id: manipulatorComponent

        Manipulator {
            id: manipulator

            property var sofaScene
            property int index: -1

            visible: manipulator.index===root.currentSplineCtrlpIndex

            Manipulator3D_Translation {
                id: tx
                visible: manipulator.visible
                axis: "x"
                onPositionChanged: manipulator.position = position;
            }

            Manipulator3D_Translation {
                id: ty
                visible: manipulator.visible
                axis: "y"
                onPositionChanged: manipulator.position = position;
            }

            Manipulator3D_Translation {
                id: tz
                visible: manipulator.visible
                axis: "z"
                onPositionChanged: manipulator.position = position;
            }

            function getPosition() {
                var positionArray = sofaScene.sofaPythonInteractor.call("spineControllerInteractor", "getCtrlpPosition", index);
                position = Qt.vector3d(positionArray[0], positionArray[1], positionArray[2]);
            }

            function setPosition() {
                sofaScene.sofaPythonInteractor.call("spineControllerInteractor", "setCtrlpPosition", index, [position.x, position.y, position.z]);
            }

            Component.onCompleted: getPosition()

            onVisibleChanged: {
                if (visible) getPosition();
            }

            onPositionChanged: setPosition()
        }
    }

    function init() {
        SofaApplication.addInteractor("Select spline knot", selectSplineCtrlp);
        SofaApplication.interactorComponent = selectSplineCtrlp
    }

    ColumnLayout {
        RowLayout {
            Switch {
                checked: false
                onCheckedChanged: {
                    if (checked) {
                        sofaScene.sofaPythonInteractor.call("spineControllerInteractor", "addController")
                        for(var i = 0; i < sofaScene.sofaPythonInteractor.call("spineControllerInteractor", "getNbCtrlp"); ++i) {
                            sofaScene.addManipulator(manipulatorComponent.createObject(root, {sofaScene: sofaScene, index: i, visible: Qt.binding(function () {return this.index === root.currentSplineCtrlpIndex;})}));
                            console.log("Manipulator added",i)
                        }
                    }
                    else {
                        sofaScene.sofaPythonInteractor.call("spineControllerInteractor", "removeController")
                        // TODO remove manipulators
                    }
                }
            }
            Label {text: "Spine controller"}
        }

    }
}
