import Sofa
import Flexible.API
import Anatomy.sml.rigidAffineFem

import sceneCommon

def createSceneAndController(rootNode):
    tmpDir = piper.app.tempDirectoryPath(sceneCommon.currentModule)
    if not os.path.exists(tmpDir):
        print "[sofaPositionning] ERROR: run prepare first"
        return

    rootNode.createObject('RequiredPlugin', name='Anatomy')
    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    sceneCommon.scene = Anatomy.sml.rigidAffineFem.SceneSimu(rootNode, sceneCommon.model, tmpDir)

    ##
    # parameters
    ##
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

    ##
    # scene creation
    ##
    sceneCommon.scene.createScene()

    rootNode.findData('gravity').value='0 0 0'

    # controllers
    rootNode.createObject('PythonScriptController', name="simulationControlInteractor", filename="interactors.py",classname="SimulationControlInteractor")
    rootNode.createObject('PythonScriptController', name="fixedBonesInteractor", filename="interactors.py", classname="FixedBonesQmlInteractor")
    rootNode.createObject('PythonScriptController', name="jointControllerInteractor", filename="interactors.py", classname="JointControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="frameControllerInteractor", filename="interactors.py", classname="FrameControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="displayInteractor", filename="interactors.py", classname="DisplayQmlInteractor")

    # solvers
    if param.unidirectionalCoupling:
        # affine + rigid
        sceneCommon.scene.nodes['Frames'].createObject('CompliantPseudoStaticSolver', name='odesolver', iterations=1, neglecting_compliance_forces_in_geometric_stiffness=False)
        sceneCommon.scene.nodes['Frames'].createObject('SequentialSolver', name="numsolver", iterations =250, precision=1e-14, iterateOnBilaterals=True)
        sceneCommon.scene.nodes['Frames'].createObject('LDLTResponse', name='response')
        # FEM
        sceneCommon.scene.nodes['FEM'].createObject('ConstantCompliantImplicitSolver', name='odesolver')
        sceneCommon.scene.nodes['FEM'].createObject('MinresSolver', name="numsolver", iterations =25, precision=1e-14)
    else:
        rootNode.createObject('CompliantImplicitSolver', name='odesolver',stabilization=1)
        rootNode.createObject('SequentialSolver', name="numsolver", iterations =25, precision=1e-14)
        #rootNode.createObject('MinresSolver', name='numsolver', iterations='250', precision='1e-14')


    # map model nodes
    # all nodes
    sceneCommon.allNodes = sceneCommon.scene.nodes["all_FEM"].createChild("allNodes")
    # export all nodes mapped on flesh
    modelNode = sceneCommon.allNodes.createChild("model_allNodes")
    modelNode.createObject("PiperMeshLoader", name="loader", loadAllNodes=True)
    allNodesMO = modelNode.createObject("MechanicalObject", name="allNodes", src="@loader", showObject=True)
    Flexible.API.insertLinearMapping(modelNode, dofAffineNode=sceneCommon.scene.nodes["all_FEM"])
    # TODO map nodes under bones (and simulated soft entities)

    sceneCommon.addAnatomicalFrames()
    sceneCommon.addControllableFrameBones()
    sceneCommon.addControllableFrameWorld()

    # TODO environment


    return rootNode

def bwdInitGraph(node):
    piper.app.logInfo("Size of the system - rigids: {0} | affines: {1}".format(
        0 if sceneCommon.scene.nodes["dofRigid"] is None else len(sceneCommon.scene.nodes["dofRigid"].getObject("dofs").position),
        0 if sceneCommon.scene.nodes["dofAffine"] is None else len(sceneCommon.scene.nodes["dofAffine"].getObject("dofs").position),
    ))
    piper.app.logDone("")
    return node
