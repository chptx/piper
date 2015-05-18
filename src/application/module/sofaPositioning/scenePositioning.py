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

    model = piper.common.Context.instance().model()

    SofaPython.units.local_length = SofaPython.units.length_mm
    model = SofaPiper.sml.Model()

    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    scene = Anatomy.sml.SceneSimu(rootNode, model, tmpDir)

    scene.param.showRigid=True
    scene.param.showRigidScale=0.1
    scene.param.showOffset=True
    scene.param.showOffsetScale=0.05
    scene.param.GPType = "332"

    scene.createScene()

    rootNode.createObject('CompliantAttachButtonSetting' )
    rootNode.createObject('CompliantImplicitSolver', name='odesolver',stabilization=1)
    rootNode.createObject('MinresSolver', name='numsolver', iterations='250', precision='1e-14');
    rootNode.findData('gravity').value='0 0 0'
    scene.rigids["Pelvis"].node.createObject('FixedConstraint') # TODO: user should select which bones to fix

    return rootNode
