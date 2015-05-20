import tempfile
import os.path

import Sofa
import SofaPython.units
import SofaPython.Tools
import SofaPiper.sml
import SofaPiper.tools
import Anatomy.sml

import piper.common
import piper.hbm

SofaPython.Tools.meshLoader = SofaPiper.tools.meshLoader
Anatomy.Tools.getFirstVertex = SofaPiper.tools.getFirstVertex
SofaPython.mass.RigidMassInfo.setFromMesh = SofaPiper.tools.RigidMassInfo_setFromMesh

def createScene(rootNode):
    print "createScene - simu"

    tmpDir = os.path.join(tempfile.gettempdir(),"piper")
    if not os.path.exists(tmpDir):
        print "[sofaPositionning] ERROR: run prepare first"
        return

    global model
    model = piper.common.Context.instance().model()

    SofaPython.units.local_length = SofaPython.units.length_mm
    model = SofaPiper.sml.Model()

    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    global scene
    scene = Anatomy.sml.SceneSimu(rootNode, model, tmpDir)

    scene.param.showRigid=True
    scene.param.showRigidScale=0.1
    scene.param.showOffset=True
    scene.param.showOffsetScale=0.05
    scene.param.GPType = "332"

    scene.createScene()

    rootNode.createObject('PythonScriptController', name="interactor", filename=__file__, classname="QmlInteractor")
    rootNode.createObject('CompliantAttachButtonSetting' )
    rootNode.createObject('CompliantImplicitSolver', name='odesolver',stabilization=1)
    rootNode.createObject('MinresSolver', name='numsolver', iterations='250', precision='1e-14');
    rootNode.findData('gravity').value='0 0 0'

    return rootNode

class QmlInteractor(Sofa.PythonScriptController) :

    def getBoneIds(self):
        global model
        bones=[]
        for solid in model.solidsByTag["bone"]:
            bones.append(solid.id)
        return bones

    def setBoneFixed(self, boneId, isFixed):
        global scene
        isFixedConstraintCreated = scene.rigids[boneId].fixedConstraint is None and isFixed
        scene.rigids[boneId].setFixed(isFixed)
        if isFixedConstraintCreated:
            scene.rigids[boneId].fixedConstraint.init()
            scene.rigids[boneId].dofs.velocity=[0,0,0,0,0,0]
