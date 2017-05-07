import QtQuick 2.5

QtObject {

    function onEnvChanged() {
        if (sofaScene.ready)
            sofaScene.sofaPythonInteractor.call("displayController", "updateEnvironment");
    }

    function onSceneReseted() {
        if (sofaScene.ready)
            sofaScene.sofaPythonInteractor.call("displayController", "updateAllEnvironmentPosition");
    }

    function onEnvTranslated(name, x, y, z) {
        if (sofaScene.ready) {
            sofaScene.sofaPythonInteractor.call("displayController", "setEnvironmentTranslation", name, x, y, z);
            sofaScene.step(); // TODO should not be required
        }
    }

    function onEnvRotated(name, rx, ry, rz) {
        if (sofaScene.ready) {
            sofaScene.sofaPythonInteractor.call("displayController", "setEnvironmentRotation", name, rx, ry, rz);
            sofaScene.step(); // TODO should not be required
        }
    }

    function onEnvScaled(name, sx, sy, sz) {
        if (sofaScene.ready) {
            sofaScene.sofaPythonInteractor.call("displayController", "setEnvironmentScale", name, sx, sy, sz);
            sofaScene.step(); // TODO should not be required
        }
    }

    function onEnvOpacityChanged(opacity) {
        if (sofaScene.ready) {
            sofaScene.sofaPythonInteractor.call("displayController", "setEnvironmentOpacity", opacity);
            sofaScene.step(); // TODO should not be required
        }
    }
}
