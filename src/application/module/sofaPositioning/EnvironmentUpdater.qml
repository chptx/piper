import QtQuick 2.5

QtObject {

    function onEnvChanged() {
        if (sofaScene.ready)
            sofaScene.sofaPythonInteractor.call("displayInteractor", "updateEnvironment");
    }

}
