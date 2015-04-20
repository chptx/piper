import tempfile
import os.path

import Sofa
import SofaPython.units
import SofaPython.Tools
import SofaPiper.sml
import Anatomy.sml

import piper.common
import piper.hbm

def meshLoader(parentNode, filename, name=None, **args):
    if name is None:
        _name="loader_"+filename
    else:
        _name=name
    return parentNode.createObject('PiperMeshLoader', entityName=filename, name=_name, **args)

SofaPython.Tools.meshLoader = meshLoader

def getFirstVertex(mesh):
    hbmModel = piper.common.Context.instance().model()
    entity = hbmModel.metadata().entities()[mesh]
    if len(entity.groupElement2D) > 0:
        vertex = entity.getOneVertex(hbmModel.fem())
        return vertex
    else:
        print "[getFirstVertex] ERROR: no groupElement2D in entity", mesh
    return

Anatomy.Tools.getFirstVertex = getFirstVertex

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
    scene.param.showRigidScale=0.05
    scene.param.showOffset=True
    scene.param.showOffsetScale=0.05
    scene.param.showAffine=True
    scene.param.showAffineScale=0.01
    scene.param.nbAffineFrames = 10
    scene.param.nbGaussPoints = 30
    scene.createScene()

    rootNode.createObject('CompliantAttachButtonSetting' )
    rootNode.createObject('CompliantImplicitSolver', name='odesolver',stabilization=1)
    rootNode.createObject('MinresSolver', name='numsolver', iterations='250', precision='1e-14');
    rootNode.findData('gravity').value='0 0 0'
    scene.rigids["Pelvis"].node.createObject('FixedConstraint') # TODO: user should select which bones to fix

    return rootNode
