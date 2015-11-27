import sys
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
import Flexible.API
import Compliant.StructuralAPI

import piper.common
import piper.hbm
import piper.anatomyDB

SofaPython.Tools.meshLoader = SofaPiper.tools.meshLoader
Anatomy.Tools.getFirstVertex = SofaPiper.tools.getFirstVertex
SofaPython.mass.RigidMassInfo.setFromMesh = SofaPiper.tools.RigidMassInfo_setFromMesh
Compliant.StructuralAPI.GenericRigidJoint.PositionController = Anatomy.Constraint.ProgressivePositionController

jointControllers = dict()
frameControllers = dict()
landmarks = dict() # landmarkName -> position as a numpy vector (1D array)
controllableFrames = dict() # frameName -> Compliant.Frame.Frame or Compliant.StructuralAPI.RigidBody

Compliant.StructuralAPI.geometric_stiffness = 2

def createScene(rootNode):

    jointControllers.clear()
    frameControllers.clear()
    landmarks.clear()
    controllableFrames.clear()

    tmpDir = os.path.join(tempfile.gettempdir(),"piper")
    if not os.path.exists(tmpDir):
        print "[sofaPositionning] ERROR: run prepare first"
        return

    SofaPython.units.setLocalUnits(length=piper.common.Context.instance().model().metadata().lengthUnit())

    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    rootNode.createObject("VisualStyle", displayFlags="showVisualModels hideCollisionModels showBehaviorModels")

    global scene
    scene = Anatomy.sml.SceneSimu(rootNode, model, tmpDir)

    scene.param.loadShapeFunction=True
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
    rootNode.createObject('PythonScriptController', name="jointControllerInteractor", filename=__file__, classname="JointControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="frameControllerInteractor", filename=__file__, classname="frameControllersQmlInteractor")
    rootNode.createObject('PythonScriptController', name="displayInteractor", filename=__file__, classname="DisplayQmlInteractor")
    rootNode.createObject('PythonScriptController', name="targetInteractor", filename=__file__, classname="TargetQmlInteractor")
    rootNode.createObject('RequiredPlugin', name='Anatomy')

#    rootNode.createObject('CompliantImplicitSolver', name='odesolver', stabilization=1, neglecting_compliance_forces_in_geometric_stiffness=False)
    rootNode.createObject('CompliantPseudoStaticSolver', name='odesolver', iterations=1)
#    rootNode.createObject('LDLTSolver', name='numsolver', regularization=1e-16)
#    rootNode.createObject('MinresSolver', name='numsolver', iterations=250, precision=1e-14)
    rootNode.createObject('SequentialSolver', name='numsolver', iterations=250, precision=1e-14, iterateOnBilaterals=True)
    rootNode.createObject('LDLTResponse', name='response')
    rootNode.findData('gravity').value='0 0 0'

    # display of sliding contacts via DistanceToMeshMultiMapping
    for slidingContact in scene.slidingContacts.values():
        slidingContact.node.createObject('VisualStyle', name="visualStyle", displayFlags="hideMapping")

    scene.nodes["dofRigid"].createObject('UniformVelocityDampingForceField', template="Rigid3", name="damping", dampingCoefficient=SofaPython.units.damping_from_SI(1))
    scene.nodes["dofAffine"].createObject('UniformVelocityDampingForceField', template="Affine", name="damping", dampingCoefficient=SofaPython.units.damping_from_SI(1))

    # all model nodes, to be exported
    global allNodes
    allNodes = scene.nodes["dof"].createChild("allNodes")
    # export all nodes mapped on flesh
    modelNode = allNodes.createChild("model_allNodes")
    modelNode.createObject("PiperMeshLoader", name="loader", loadAllNodes=True)
    allNodesMO = modelNode.createObject("MechanicalObject", name="allNodes", src="@loader", showObject=True)
    modelNode.createObject("BranchingCellOffsetsFromPositions", template="BranchingImageUC", name="cell", position ="@allNodes.position", src="@"+SofaPython.Tools.getObjectPath(scene.labelImage.branchingImage), labels=SofaPython.Tools.listToStr(scene.skinLabels))
    Flexible.API.insertLinearMapping(modelNode,
        dofRigidNode=scene.nodes["dofRigid"], dofAffineNode=scene.nodes["dofAffine"], cell="@cell.cell" ) # position=allNodesMO,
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
            dofRigidNode=scene.nodes["dofRigid"], dofAffineNode=scene.nodes["dofAffine"], cell="@cell.cell" ) # position=allNodesMO,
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
            # to which bone belongs this landmark ?
            if not piper.anatomyDB.isLandmark(Anatomy.boneFrameISB.frameLandmarks(frame)[0]):
                print "ERROR: unknown landmark:", Anatomy.boneFrameISB.frameLandmarks(frame)[0]
                continue
            rigid = None
            dbEntityList = piper.anatomyDB.getLandmarkBoneList(Anatomy.boneFrameISB.frameLandmarks(frame)[0])
            for dbEntity in dbEntityList:
                if dbEntity in scene.rigids:
                    rigid = scene.rigids[dbEntity]
                    break
            if rigid is None:
                print "ERROR: no entity for landmark:", Anatomy.boneFrameISB.frameLandmarks(frame)[0]
                continue
            frameUIName = "A_"+frame
            controllableFrames[frameUIName] = rigid.addAbsoluteOffset(frame, framePosition)
            controllableFrames[frameUIName].dofs.showObjectScale = SofaPython.units.length_from_SI(scene.param.showRigidScale)
            piper.common.logInfo("Anatomical frame added: {0}".format(frame))

    # add bones inertia frame as controllableFrames
    for name,rigid in scene.rigids.items():
        frameUIName = "B_"+name
        controllableFrames[frameUIName] = rigid
    # add a world reference frame in [0,0,0,0,0,0,1]
    controllableFrames["W_Origin"] = Compliant.StructuralAPI.RigidBody(scene.node, "Origin")
    controllableFrames["W_Origin"].setManually([0,0,0,0,0,0,1])
    controllableFrames["W_Origin"].dofs.showObjectScale = SofaPython.units.length_from_SI(scene.param.showRigidScale)
    controllableFrames["W_Origin"].setFixed()

    # display environment
    envNode = rootNode.createChild("environment")
    for envName in piper.common.Context.instance().environment().getListNames():
        myEnvNode = envNode.createChild("envName")
        myEnvNode.createObject("PiperMeshLoader", name="loader", environmentName=envName)
        myEnvNode.createObject("OglModel", name="visual", src="@loader")

    return rootNode

#def bwdInitGraph(node):
#    piper.common.logDone("")

class FixedBonesQmlInteractor(Sofa.PythonScriptController) :

    def getBoneIds(self):
        global model
        bones=[]
        for solid in model.solidsByTag["bone"]:
            bones.append(solid.id)
        return sorted(bones)

    def setBoneFixed(self, boneId, isFixed):
        global scene
        scene.rigids[boneId].setFixed(isFixed)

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
        global jointControllers
        if jointName in jointControllers:
            print "Joint {0} already controlled".format(jointName)
            return False
        jointControllers[jointName]=scene.joints[jointName].addGenericPositionController()
        return True

    def removeJointController(self, jointName):
        global jointControllers
        if not jointName in jointControllers:
            print "Joint {0} not controlled".format(jointName)
            return False
        jointControllers[jointName].node.detachFromGraph()
        del jointControllers[jointName]

    def setJointTarget(self, jointName, index, value):
        global jointControllers
        targetOrig=jointControllers[jointName].progressiveTarget.target
        target=list()
        for t in targetOrig:
            target+=t
        target[index]=value
        jointControllers[jointName].setTarget(target)

class frameControllersQmlInteractor(Sofa.PythonScriptController) :

    def getFrameNames(self):
        global controllableFrames
        return sorted(controllableFrames.keys())

    def addController(self, name, frame1, frame2, mask):
        global controllableFrames
        global frameControllers
        # translation, a Constraint.RigidTransformation is used
        if 1 in mask[0:3]:
            frameControllers[name] = Anatomy.Constraint.RigidTransformation(name, controllableFrames[frame1], controllableFrames[frame2], mask, compliance=1e-6, isCompliance=True)
            frameControllers[name].progressiveTarget.step = SofaPython.units.length_from_SI(0.01)
            frameControllers[name].progressiveTarget.tolerance = SofaPython.units.length_from_SI(0.001)
        elif 1 in mask[3:6]:
            frameControllers[name] = Anatomy.Constraint.RigidRigidRelativeRotation(name, controllableFrames[frame1], controllableFrames[frame2], mask, compliance=0, isCompliance=True) # TODO compliance should be s.t. like 1e-6
            frameControllers[name].progressiveTarget.step = math.radians(1)
            frameControllers[name].progressiveTarget.tolerance = math.radians(5)
        else:
            print "ERROR: controller: {0} - trying to control both translation and rotation in the same , mask: {1}".format(name, mask)
        frameControllers[name].frame1Name = frame1
        frameControllers[name].frame2Name = frame2
        sys.stdout.flush()

    def removeController(self, name):
        global frameControllers
        if not name in frameControllers:
            print "Frame {0} not controlled".format(name)
            return False
        frameControllers[name].detachFromGraph() # TODO should be doable in the __del__ of Constraint.RigidTransformation
        del frameControllers[name]

    def getCurrentPosition(self, name):
        global frameControllers
        print "frameControllers:", frameControllers
        return frameControllers[name].dofs.position[0]

    def setTarget(self, name, index, value):
        global frameControllers
        targetOrig=frameControllers[name].progressiveTarget.target
        target=list()
        for t in targetOrig:
            target+=t
        target[int(index)]=value
        frameControllers[name].setTarget(target)

class DisplayQmlInteractor(Sofa.PythonScriptController) :

    def setShowBonesRigids(self, show):
        global scene
        for bone in scene.rigids.values():
            bone.dofs.showObject = show

    def setShowAnatomicalFrames(self, show):
        global controllableFrames
        for name,frame in controllableFrames.items():
            if "A_" in name:
                frame.dofs.showObject = show

    def setShowWorldFrames(self, show):
        global controllableFrames
        for name,frame in controllableFrames.items():
            if "W_" in name:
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

class TargetQmlInteractor(Sofa.PythonScriptController) :
    def save(self, targetJointsAll=False, targetUserDefined=False):
        global model
        global scene
        global jointControllers

        piper.common.Context.instance().target().clear()
        nbSavedTargets = 0

        if targetUserDefined:
            # joints
            for jointName,controller in jointControllers.iteritems():
                print "joint",jointName
                target = piper.hbm.JointTarget()
                target.setName(jointName)
                target.joint=jointName
                dofValue = dict()
                maskIndex=0
                for dofIndex,dof in enumerate(scene.joints[jointName].mask):
                    if not dof:
                        dofValue[dofIndex]=controller.progressiveTarget.target[maskIndex][0]
                        maskIndex+=1
                target.setValue(piper.hbm.RigidTransformationTargetValueCont(dofValue))
                piper.common.Context.instance().target().joint.append(target)
                nbSavedTargets += 1
            # frames
            for frameToFrameName,controller in frameControllers.iteritems():
                print "frameToFrame", frameToFrameName
                target = piper.hbm.FrameToFrameTarget()
                target.setName(frameToFrameName)
                target.frameSource = controller.frame1Name
                target.frameTarget = controller.frame2Name
                dofValue = dict()
                maskIndex=0
                for dofIndex,dof in enumerate(controller.mask):
                    if dof:
                        dofValue[dofIndex]=controller.progressiveTarget.target[maskIndex][0]
                        maskIndex+=1
                target.setValue(piper.hbm.RigidTransformationTargetValueCont(dofValue))
                piper.common.Context.instance().target().frameToFrame.append(target)
                nbSavedTargets += 1
        if targetJointsAll:
            for name, joint in scene.joints.iteritems():
                target = piper.hbm.JointTarget()
                target.setName(name)
                target.joint=name
                dofValue = dict()
                for index,dof in enumerate(joint.mask):
                    if not dof:
                        dofValue[index]=joint.dofs.position[0][index]
                target.setValue(piper.hbm.RigidTransformationTargetValueCont(dofValue))
                piper.common.Context.instance().target().joint.append(target)
                nbSavedTargets += 1
        piper.common.logInfo("Saved {0} targets".format(nbSavedTargets))


