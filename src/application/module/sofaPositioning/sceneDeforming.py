import Sofa
import Anatomy.sml.rigidAffineFem

import sceneCommon

def createSceneAndController(rootNode):
    tmpDir = piper.app.tempDirectoryPath(sceneCommon.currentModule)
    if not os.path.exists(tmpDir):
        print "[sofaPositionning] ERROR: run prepare first"
        return

    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    sceneCommon.scene = Anatomy.sml.rigidAffineFem.SceneSimu(rootNode, sceneCommon.model, tmpDir)

    param = sceneCommon.scene.param # shortcut
    # material
    param.GPType = "332"
    param.behaviorLaw = 'hooke' # 'projective'
    param.strainMeasure="Corotational" # 'Green'
    param.useStrainOffset = False

    param.behaviorLaw_FEM = 'projective' # 'hooke'
    param.strainMeasure_FEM="Corotational" # 'Green'
    param.useStrainOffset_FEM = False
    param.unidirectionalCoupling = True

    # collision
    param.contactCompliance = 1e-3
    param.collisionNbClosestVertex = 5

    # display
    rootNode.createObject("VisualStyle", displayFlags="showVisualModels hideCollisionModels showBehaviorModels")
    param.showRigid=False
    param.showRigidScale=0.05
    param.showOffset=False
    param.showOffsetScale=0.04
    param.showAffine=False
    param.showAffineScale=0.02
    param.showGP=False
    param.showGPScale=0.005
    param.showHexa=True
    param.color["skin"]=[1.,0.75,0.75,0.7]

    sceneCommon.scene.createScene()

    # controllers


    # solver

    return rootNode

def bwdInitGraph(node):
#    piper.app.logInfo("Size of the system - rigids: {0} | affines: {1}".format(
#        0 if sceneCommon.scene.nodes["dofRigid"] is None else len(sceneCommon.scene.nodes["dofRigid"].getObject("dofs").position),
#        0 if sceneCommon.scene.nodes["dofAffine"] is None else len(sceneCommon.scene.nodes["dofAffine"].getObject("dofs").position),
#    ))
    piper.app.logDone("")
    return node
