import tempfile
import os.path
import math
import numpy as np

import Sofa
import SofaPython.units
import SofaPython.Tools
import SofaPiper.sml
import SofaPiper.tools
import Anatomy.sml
import Anatomy.Constraint
import Anatomy.boneFrameISB
import SofaPiper.catalog
import Flexible.API
import Compliant.StructuralAPI

import piper.common
import piper.hbm

SofaPython.Tools.meshLoader = SofaPiper.tools.meshLoader
Anatomy.Tools.getFirstVertex = SofaPiper.tools.getFirstVertex
SofaPython.mass.RigidMassInfo.setFromMesh = SofaPiper.tools.RigidMassInfo_setFromMesh
Compliant.StructuralAPI.GenericRigidJoint.PositionController = Anatomy.Constraint.ProgressivePositionController

jointsController = dict()
anatomicalFramesControllers = dict()
landmarks = dict() # landmarkName -> position as a numpy vector (1D array)
anatomicalFrames = dict() # frameName -> Compliant.Frame.Frame

def createScene(rootNode):
    piper.common.logInfo("Positioning")

    tmpDir = os.path.join(tempfile.gettempdir(),"piper")
    if not os.path.exists(tmpDir):
        print "[sofaPositionning] ERROR: run prepare first"
        return

    SofaPython.units.setLocalUnits(length=piper.common.Context.instance().model().metadata().lengthUnit())

    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    rootNode.createObject("VisualStyle", displayFlags="hideCollisionModels")

    global scene
    scene = Anatomy.sml.SceneSimu(rootNode, model, tmpDir)

    scene.param.showRigid=False
    scene.param.showRigidScale=0.05
    scene.param.showOffset=False
    scene.param.showOffsetScale=0.04
    scene.param.showAffine=False
    scene.param.showAffineScale=0.02
    scene.param.showGP=False
    scene.param.showGPScale=0.005
    scene.param.color["skin"]=[1.,0.75,0.75,0.7]

    scene.param.GPType = "332"

    scene.material.data["fat"]["youngModulus"]=50e3

    scene.createScene()

    rootNode.createObject('PythonScriptController', name="fixedBonesInteractor", filename=__file__, classname="FixedBonesQmlInteractor")
    rootNode.createObject('PythonScriptController', name="jointControllersInteractor", filename=__file__, classname="JointControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="anatomicalFramesControllersInteractor", filename=__file__, classname="AnatomicalFramesControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="displayInteractor", filename=__file__, classname="DisplayQmlInteractor")
    rootNode.createObject('RequiredPlugin', name='Anatomy')

    rootNode.createObject('CompliantImplicitSolver', name='odesolver', stabilization=1)
#    rootNode.createObject('CompliantPseudoStaticSolver', name='odesolver', iterations=50)
#    rootNode.createObject('LDLTSolver', name='numsolver')
#    rootNode.createObject('MinresSolver', name='numsolver', iterations=200, precision=1e-14)
    rootNode.createObject('SequentialSolver', name='numsolver', iterations=100)
    rootNode.findData('gravity').value='0 0 0'

    # display of sliding contacts via DistanceToMeshMultiMapping
    for slidingContact in scene.slidingContacts.values():
        slidingContact.node.createObject('VisualStyle', name="visualStyle", displayFlags="hideMapping")

    # all model nodes, to be exported
    global allNodes
    allNodes = scene.nodes["dof"].createChild("allNodes")
    # export all nodes mapped on flesh
    modelNode = allNodes.createChild("model_allNodes")
    modelNode.createObject("PiperMeshLoader", name="loader", loadAllNodes=True)
    allNodesMO = modelNode.createObject("MechanicalObject", name="allNodes", src="@loader", showObject=True)
    modelNode.createObject("BranchingCellOffsetsFromPositions", template="BranchingImageUC", name="cell", position ="@allNodes.position", src="@"+SofaPython.Tools.getObjectPath(scene.labelImage.branchingImage), labels=SofaPython.Tools.listToStr(scene.skinLabels))
    Flexible.API.insertLinearMapping(modelNode,
        dofRigidNode=scene.nodes["dofRigid"], dofAffineNode=scene.nodes["dofAffine"],
        position=allNodesMO, cell="@cell.cell" )
    modelNode.createObject("PiperExporter", template="Vec3", name="exporter", guiEventName="exportFullModel", positions="@allNodes.position", positionsId="@loader.positionId")

    # export entities nodes
    # TODO: for bones, use a IdentityMapping under each bone Rigid3
    for solid in model.solids.values():
        if not "bone" in solid.tags:
            continue
        print solid.id+"_allNodes"
        boneNode = allNodes.createChild(solid.id+"_allNodes")
        SofaPiper.tools.meshLoader(boneNode, filename=solid.id, name="loader")
        allNodesMO = boneNode.createObject("MechanicalObject", name="allNodes", src="@loader", showObject=True)
        boneNode.createObject("BranchingCellOffsetsFromPositions", template="BranchingImageUC", name="cell", position ="@allNodes.position",
            src="@"+SofaPython.Tools.getObjectPath(scene.labelImage.branchingImage),
            labels=SofaPython.Tools.listToStr(scene.entitiesProp.entities[solid.id].allLabels()) )
        Flexible.API.insertLinearMapping(boneNode,
            dofRigidNode=scene.nodes["dofRigid"], dofAffineNode=scene.nodes["dofAffine"],
            position=allNodesMO, cell="@cell.cell" )
        boneNode.createObject("PiperExporter", template="Vec3", name="exporter", guiEventName="exportEntities", positions="@allNodes.position", positionsId="@loader.positionId")

    # get landmarks
    for landmark in piper.common.Context.instance().model().metadata().landmarks().values():
        landmarks[landmark.name()] = np.array(landmark.position(piper.common.Context.instance().model().fem())).reshape(3)

    # create anatomical bone frames
    for frame in Anatomy.boneFrameISB.list():
        missingLandmarks=list()
        framePosition = Anatomy.boneFrameISB.compute(frame, landmarks, missingLandmarks)
        if framePosition is None:
            piper.common.logWarning("Missing landmarks {0} - Anatomical frame ignored: {1}".format(str(missingLandmarks),frame))
        else:
            # to which bone belongs this landmark ? # TODO more checks...
            if not Anatomy.boneFrameISB.frameLandmarks(frame)[0] in SofaPiper.catalog.landmarkToEntity:
                print "ERROR: missing landmark in landmarkToEntity", Anatomy.boneFrameISB.frameLandmarks(frame)[0]
                continue
            rigid = scene.rigids[SofaPiper.catalog.landmarkToEntity[Anatomy.boneFrameISB.frameLandmarks(frame)[0]]]
            frameUIName = "A_"+frame
            anatomicalFrames[frameUIName] = rigid.addAbsoluteOffset(frame, framePosition)
            anatomicalFrames[frameUIName].dofs.showObjectScale = SofaPython.units.length_from_SI(scene.param.showRigidScale)
            piper.common.logInfo("Anatomical frame added: {0}".format(frame))

    # add bones inertia frame as anatomicalFrames
    for name,rigid in scene.rigids.items():
        frameUIName = "B_"+name
        anatomicalFrames[frameUIName] = rigid
    # add a world reference frame in [0,0,0,0,0,0,1]
    anatomicalFrames["W_Origin"] = Compliant.StructuralAPI.RigidBody(scene.node, "Origin")
    anatomicalFrames["W_Origin"].setManually([0,0,0,0,0,0,1])
    anatomicalFrames["W_Origin"].setFixed()

    return rootNode

class FixedBonesQmlInteractor(Sofa.PythonScriptController) :

    def getBoneIds(self):
        global model
        bones=[]
        for solid in model.solidsByTag["bone"]:
            bones.append(solid.id)
        return sorted(bones)

    def setBoneFixed(self, boneId, isFixed):
        global scene
        isFixedConstraintCreated = scene.rigids[boneId].fixedConstraint is None and isFixed
        scene.rigids[boneId].setFixed(isFixed)
        if isFixedConstraintCreated:
            scene.rigids[boneId].fixedConstraint.init()
            scene.rigids[boneId].dofs.velocity=[0,0,0,0,0,0]

class JointControllersQmlInteractor(Sofa.PythonScriptController) :

    def getJointIds(self):
        global model
        return sorted(model.genericJoints.keys())

    def getJointMask(self, jointName):
        global scene
        return scene.joints[jointName].mask

    def getJointCurrentPosition(self, jointName):
        global scene
        return scene.joints[jointName].dofs.position[0]

    def addJointController(self, jointName):
        global scene
        global jointsController
        if jointName in jointsController:
            print "Joints {0} already controlled".format(jointName)
            return False
        jointsController[jointName]=scene.joints[jointName].addGenericPositionController()
        return True

    def setJointTarget(self, jointName, index, value):
        global jointsController
        targetOrig=jointsController[jointName].progressiveTarget.target
        target=list()
        for t in targetOrig:
            target+=t
        target[index]=value
        jointsController[jointName].setTarget(target)

class AnatomicalFramesControllersQmlInteractor(Sofa.PythonScriptController) :

    def getFrameNames(self):
        global anatomicalFrames
        return sorted(anatomicalFrames.keys())

    def addController(self, name, frame1, frame2, mask):
        global anatomicalFrames
        global anatomicalFramesControllers
        anatomicalFramesControllers[name] = Anatomy.Constraint.RigidTransformation(name, anatomicalFrames[frame1], anatomicalFrames[frame2], mask, compliance=1e-6, isCompliance=False)
        print "AnatomicalFramesControllersQmlInteractor - mask", mask
        if int(mask[0])==1:
            anatomicalFramesControllers[name].progressiveTarget.step = 1
            anatomicalFramesControllers[name].progressiveTarget.tolerance = 1e-1
        else:
            anatomicalFramesControllers[name].progressiveTarget.step = math.radians(1)
            anatomicalFramesControllers[name].progressiveTarget.tolerance = math.radians(1e-1)

    def getCurrentPosition(self, name):
        global anatomicalFramesControllers
        return anatomicalFramesControllers[name].dofs.position[0]

    def setTarget(self, name, index, value):
        global anatomicalFramesControllers
        targetOrig=anatomicalFramesControllers[name].progressiveTarget.target
        target=list()
        for t in targetOrig:
            target+=t
        target[int(index)]=value
        anatomicalFramesControllers[name].setTarget(target)

class DisplayQmlInteractor(Sofa.PythonScriptController) :

    def setShowBonesRigids(self, show):
        global scene
        for bone in scene.rigids.values():
            bone.dofs.showObject = show

    def setShowAnatomicalFrames(self, show):
        global anatomicalFrames
        for name,frame in anatomicalFrames.items():
            if "A_" in name:
                frame.dofs.showObject = show

    def setShowJointsOffset(self, show):
        global scene
        for joint in scene.joints.values():
            joint.node.getParents()[0].getObject("dofs").showObject = show
            joint.node.getParents()[1].getObject("dofs").showObject = show


    def setShowGaussPoint(self, show):
        global scene
        for behavior in scene.behaviors.values():
            behavior.sampler.showSamples = show

    def setShowBones(self, show):
        global scene
        for bone in scene.rigids.values():
            for visual in bone.visuals.values():
                visual.node.activated = show

    def setShowSkin(self, show):
        global scene
        global model
        for solid in model.solidsByTag["skin"]:
            for visual in scene.visuals[solid.id].values():
                visual.node.activated = show

    def setShowSlidingContact(self, show):
        global scene
        for slidingContact in scene.slidingContacts.values():
            slidingContact.node.getObject("visualStyle").displayFlags="showMapping" if show else "hideMapping"
