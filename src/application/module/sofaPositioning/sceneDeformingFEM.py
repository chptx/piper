import os.path

import Sofa
import SofaPython.Tools

import SofaPython.Tools
import Flexible.API
import Compliant.StructuralAPI
import Anatomy.sml
import Anatomy.sml.rigidAffineFem
import SofaPiper.tools

import piper.app
import piper.hbm
import piper.sofa

import sceneCommon

Compliant.StructuralAPI.geometric_stiffness = 2

def createSceneAndController(rootNode):
    piper.app.logDebug("Loading simulation...")

    dataDir = piper.app.tempDirectoryPath(sceneCommon.currentModule)
    if not os.path.exists(dataDir):
        print "[sofaPositionning] ERROR: run prepare first"
        return

    rootNode.createObject("RequiredPlugin", name="ContactMapping")
    rootNode.createObject("RequiredPlugin", name="Anatomy")
    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    rootNode.createObject("VisualStyle", displayFlags="showVisualModels hideCollisionModels showBehaviorModels")

    sceneCommon.scene = Anatomy.sml.rigidAffineFem.SceneSimu(rootNode, sceneCommon.model, dataDir)

    param = sceneCommon.scene.param # shortcut

    param.GPType = "332"
    param.behaviorLaw = 'hooke' # 'projective'
    param.strainMeasure= "Corotational" # 'Green'
    param.useStrainOffset = False
    param.behaviorLaw_FEM = 'hooke' # 'projective'
    param.strainMeasure_FEM="Corotational" # 'Green'
    param.useStrainOffset_FEM = False
    param.unidirectionalCoupling = False
    param.loadShapeFunction = True

    # display
    param.showRigid=False
    param.showRigidScale=0.05
    param.showOffset=False
    param.showOffsetScale=0.04
    param.showHexa=True
    param.showGPScale=0
    param.showLandmarkColor = [0.7,0.7,0.,1.]
    param.showLandmarkScale = 0.01

    param.unidirectionalCoupling = False

    sceneCommon.scene.createScene()

    # solvers
    if param.unidirectionalCoupling:
        sceneCommon.scene.nodes['Frames'].createObject('CompliantPseudoStaticSolver', name='odesolver', iterations=1, neglecting_compliance_forces_in_geometric_stiffness=False)
        sceneCommon.scene.nodes['Frames'].createObject('SequentialSolver', name='numsolver', iterations=250, precision=1e-14, iterateOnBilaterals=True)
        sceneCommon.scene.nodes['Frames'].createObject('LDLTResponse', name='response')
        sceneCommon.scene.nodes['FEM'].createObject('ConstantCompliantPseudoStaticSolver', name='odesolver', iterations=1)
        sceneCommon.scene.nodes['FEM'].createObject('MinresSolver', name="numsolver", iterations =250, precision=1e-14)
    else:
        rootNode.createObject('CompliantPseudoStaticSolver', name='odesolver', iterations=1, stabilization="pre-stabilization", neglecting_compliance_forces_in_geometric_stiffness=False)
        rootNode.createObject('SequentialSolver', name='numsolver', iterations=250, precision=1e-14, iterateOnBilaterals=True)
        rootNode.createObject('LDLTResponse', name='response')
        rootNode.createObject('SequentialSolver', name="numsolver", iterations =25, precision=1e-14)



    rootNode.findData('gravity').value='0 0 0'

#    rootNode.createObject('CompliantImplicitSolver', name='odesolver', stabilization=1, neglecting_compliance_forces_in_geometric_stiffness=False)
#    rootNode.createObject('CompliantPseudoStaticSolver', name='odesolver', iterations=1)
#    rootNode.createObject('SequentialSolver', name='numsolver', iterations=250, precision=1e-14, iterateOnBilaterals=True)
#    rootNode.createObject('LDLTResponse', name='response')

    rootNode.createObject('PythonScriptController', name="simulationControlInteractor", filename="interactors.py",classname="SimulationControlInteractor")
    rootNode.createObject('PythonScriptController', name="fixedBonesInteractor", filename="interactors.py", classname="FixedBonesQmlInteractor")
    rootNode.createObject('PythonScriptController', name="jointControllerInteractor", filename="interactors.py", classname="JointControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="landmarkControllerInteractor", filename="interactors.py", classname="LandmarkControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="frameControllerInteractor", filename="interactors.py", classname="FrameControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="displayInteractor", filename="interactors.py", classname="DisplayQmlInteractor")

    rootNode.createObject("OrderIndependentTransparencyManager")

    sceneCommon.addVisualStyle()
    sceneCommon.setBoneVisualTag()
    sceneCommon.addAnatomicalFrames()
    sceneCommon.addLandmarks()
    sceneCommon.addControllableFrameBones()
    sceneCommon.addControllableFrameWorld()

    return rootNode

    # entities
    skinLabels = sceneCommon.scene.entitiesProp.getSolidLabelsByTag(sceneCommon.model, "skin")
    # all model nodes, to be exported
    sceneCommon.allNodes = sceneCommon.scene.nodes["FEM"].createChild("allNodes")
    # export all nodes mapped on flesh
    modelNode = sceneCommon.allNodes.createChild("model_allNodes")
    sceneCommon.scene.nodes["all_FEM"].addChild(modelNode)
    modelNode.createObject("PiperMeshLoader", name="loader", loadAllNodes=True)
    allNodesMO = modelNode.createObject("MechanicalObject", name="allNodes", src="@loader", showObject=True)
#    modelNode.createObject("BranchingCellOffsetsFromPositions", template="BranchingImageUC", name="cell", position ="@allNodes.position", src=sceneCommon.scene.labelImage.getImagePath(), labels=SofaPython.Tools.listToStr(skinLabels), useGlobalIndices=True)
    Flexible.API.insertLinearMapping(modelNode,
        dofAffineNode=sceneCommon.scene.nodes["all_FEM"], isMechanical=False ) # position=allNodesMO, cell="@cell.cell"
    modelNode.createObject("PiperExporter", template="Vec3", name="exporter", guiEventName="exportFullModel", positions="@allNodes.position", positionsId="@loader.positionId")

    # export entities nodes
    # TODO: for bones, use a RigidMapping under each bone Rigid3
    for solid in sceneCommon.model.solids.values():
        if "bone" in solid.tags:
            boneNode = sceneCommon.allNodes.createChild(solid.id+"_allNodes")
            SofaPiper.tools.meshLoader(boneNode, filename=solid.id, name="loader")
            allNodesMO = boneNode.createObject("MechanicalObject", name="allNodes", src="@loader", showObject=True)
            sceneCommon.scene.rigids[solid.id].node.addChild(boneNode)
            boneNode.createObject("RigidMapping", name="mapping",
                input="@"+sceneCommon.scene.rigids[solid.id].node.getPathName(),
                output="@.",
                assemble=True, mapForces=False, mapConstraints=False, mapMasses=False, globalToLocalCoords=True)
            boneNode.createObject("PiperExporter", template="Vec3", name="exporter", guiEventName="exportEntities", positions="@allNodes.position", positionsId="@loader.positionId")
        else :
            piper.app.logWarning("Unsupported entity {0} - ignored".format(solid.name))
            continue

    sceneCommon.addAnatomicalFrames()
    sceneCommon.addControllableFrameBones()
    sceneCommon.addControllableFrameWorld()

    return rootNode

def bwdInitGraph(node):
    piper.app.logDone("")
    return node
    boneNoHexaVertex=list()
    for solid in sceneCommon.model.solidsByTag["bone"]:
        if not solid.id in sceneCommon.scene.rigids:
            print "[scenePositioningFEM] WARNING: "+solid.name+" is not a bone"
            continue
        print solid.name, len(sceneCommon.scene.rigids[solid.id].dofsHexa.findData('position').value)
        if not len(sceneCommon.scene.rigids[solid.id].dofsHexa.findData('position').value):
            boneNoHexaVertex.append(solid.name)
    if len(boneNoHexaVertex):
        piper.app.logWarning("The following bones does not have any hexehedron vertex")
        piper.app.logWarning(", ".join(boneNoHexaVertex))
        piper.app.logWarning("Try to reduce the 'hexahedron size' in Module Parameters")
    piper.app.logDone("")
    sys.stdout.flush()
    return node
