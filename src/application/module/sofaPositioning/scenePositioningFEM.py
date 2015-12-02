import Sofa
import SofaPython.Tools

import SofaPython.Tools
import Flexible.API
import Compliant.StructuralAPI
import Anatomy.sml
import SofaPiper.tools

import piper.common

import sceneCommon

Compliant.StructuralAPI.geometric_stiffness = 2

def createScene(rootNode):
    piper.common.logStart("Loading physics based positioning (FEM)...")

    sceneCommon.init()

    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    rootNode.createObject('RequiredPlugin', name='Anatomy')

    sceneCommon.scene = Anatomy.sml.SceneFEM(rootNode, sceneCommon.model)

    sceneCommon.scene.param.voxelSize= piper.common.Context.instance().moduleParameter().getFloat("PhysPosiDefo","voxelSize") # m
    print "VOXEL SIZE", sceneCommon.scene.param.voxelSize
    sys.stdout.flush()

    sceneCommon.scene.param.coarseningFactor=1
    sceneCommon.scene.param.showHexa =True
    sceneCommon.scene.param.behaviorLaw = 'hooke'
    sceneCommon.scene.param.gridType='branching'
#    sceneCommon.scene.param.contactCompliance=1E-5

    sceneCommon.scene.param.GPType = "332"

    sceneCommon.scene.createScene()

    rootNode.findData('gravity').value='0 0 0'

#    rootNode.createObject('CompliantImplicitSolver', name='odesolver', stabilization=1, neglecting_compliance_forces_in_geometric_stiffness=False)
    rootNode.createObject('CompliantPseudoStaticSolver', name='odesolver', iterations=1)
    rootNode.createObject('SequentialSolver', name='numsolver', iterations=250, precision=1e-14, iterateOnBilaterals=True)
    rootNode.createObject('LDLTResponse', name='response')

    rootNode.createObject('PythonScriptController', name="fixedBonesInteractor", filename="interactors.py", classname="FixedBonesQmlInteractor")
    rootNode.createObject('PythonScriptController', name="jointControllerInteractor", filename="interactors.py", classname="JointControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="frameControllerInteractor", filename="interactors.py", classname="FrameControllersQmlInteractor")


    # all model nodes, to be exported
    sceneCommon.allNodes = sceneCommon.scene.nodes["FEM"].createChild("allNodes")
    # export all nodes mapped on flesh
    modelNode = sceneCommon.allNodes.createChild("model_allNodes")
    modelNode.createObject("PiperMeshLoader", name="loader", loadAllNodes=True)
    allNodesMO = modelNode.createObject("MechanicalObject", name="allNodes", src="@loader", showObject=True)
    modelNode.createObject("BranchingCellOffsetsFromPositions", template="BranchingImageUC", name="cell", position ="@allNodes.position", src="@"+SofaPython.Tools.getObjectPath(sceneCommon.scene.labelImage.branchingImage), labels=SofaPython.Tools.listToStr(sceneCommon.scene.skinLabels), useGlobalIndices=True)
    Flexible.API.insertLinearMapping(modelNode,
        dofAffineNode=sceneCommon.scene.nodes["FEM"], cell="@cell.cell" ) # position=allNodesMO,
    modelNode.createObject("PiperExporter", template="Vec3", name="exporter", guiEventName="exportFullModel", positions="@allNodes.position", positionsId="@loader.positionId")

    # export entities nodes
    # TODO: for bones, use a RigidMapping under each bone Rigid3
    for solid in sceneCommon.model.solids.values():
        if not "bone" in solid.tags:
            continue
        print solid.id+"_allNodes"
        boneNode = sceneCommon.allNodes.createChild(solid.id+"_allNodes")
        SofaPiper.tools.meshLoader(boneNode, filename=solid.id, name="loader")
        allNodesMO = boneNode.createObject("MechanicalObject", name="allNodes", src="@loader", showObject=True)
        boneNode.createObject("BranchingCellOffsetsFromPositions", template="BranchingImageUC", name="cell", position ="@allNodes.position",
            src="@"+SofaPython.Tools.getObjectPath(sceneCommon.scene.labelImage.branchingImage),
            labels=SofaPython.Tools.listToStr(sceneCommon.scene.entitiesProp.entities[solid.id].allLabels()), useGlobalIndices=True)
        Flexible.API.insertLinearMapping(boneNode,
            dofAffineNode=sceneCommon.scene.nodes["FEM"], cell="@cell.cell" ) # position=allNodesMO,
        boneNode.createObject("PiperExporter", template="Vec3", name="exporter", guiEventName="exportEntities", positions="@allNodes.position", positionsId="@loader.positionId")

    sceneCommon.addControllableFrameBones()
    sceneCommon.addControllableFrameWorld()

    return rootNode
