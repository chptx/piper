import numpy as np

import Sofa
import SofaPython.units
import SofaPython.Tools
import Compliant.StructuralAPI
import ContactMapping.StructuralAPI
import Anatomy.Tools
import Anatomy.Constraint
import Anatomy.boneFrameISB

import SofaPiper.sml
import SofaPiper.tools

import piper.anatomyDB
import piper.app
import piper.sofa

SofaPython.Tools.meshLoader = SofaPiper.tools.meshLoader
Anatomy.Tools.getFirstVertex = SofaPiper.tools.getFirstVertex
SofaPython.mass.RigidMassInfo.setFromMesh = SofaPiper.tools.RigidMassInfo_setFromMesh
Compliant.StructuralAPI.GenericRigidJoint.PositionController = Anatomy.Constraint.ProgressivePositionController

model=None
scene=None
jointControllers = dict()
landmarkControllers = dict()
frameControllers = dict()
controllableFrames = dict() # frameName -> Compliant.Frame.Frame or Compliant.StructuralAPI.RigidBody
controllableLandmarks = dict() # landmarkName -> Compliant.StructuralAPI.RigidBody.MappedPoint or Compliant.StructuralAPI.RigidBody

spine = ContactMapping.StructuralAPI.ContactObject() # to constrain the shape of the spine
spineReferencePoints=dict() # reference point mapped under vertebra
allNodes = None # sofa node which contains all nodes from model

currentModule = None # physPosiInter or physPosiDeform

def dofToTargetIndex(dofIndex, mask):
    """from a dofIndex and the mask, get the target index
     ex: dofIndex=4, mask=[0,0,0,1,1,1]
     targetIndex is 1              ^
    """
    if not mask[dofIndex]: return None
    targetIndex=-1
    for dofCurrentIndex, dofMask in enumerate(mask):
        if dofMask: targetIndex+=1
        if dofCurrentIndex==dofIndex: return targetIndex
    return None

def init() :
    jointControllers.clear()
    frameControllers.clear()
    controllableFrames.clear()
    SofaPython.units.setLocalUnits(length=piper.sofa.project().model().metadata().lengthUnitStr())
    global model
    model = SofaPiper.sml.Model()
    global scene
    scene = None
    global allNodes
    allNodes = None

def findLandmarkRigid(landmark):
    """ @return the bone rigid to which the landmark belongs
    """
    rigid=None
    dbEntityList = piper.anatomyDB.getLandmarkBoneList(landmark)
    for dbEntity in dbEntityList:
        if dbEntity in scene.rigids:
            rigid = scene.rigids[dbEntity]
            break
    return rigid

def addVisualStyle():
    for bone in scene.rigids.values():
        for visual in bone.visuals.values():
            visual.node.createObject("VisualStyle", name="visualStyle", displayFlags="hideWireframe")
    for solid in model.solidsByTag["skin"]:
        for visual in scene.visuals[solid.id].values():
            visual.node.createObject("VisualStyle", name="visualStyle", displayFlags="hideWireframe")

def addLandmarks():
    for (name,landmark) in piper.sofa.project().model().metadata().landmarks().iteritems():
        if not piper.anatomyDB.exists(name) or not piper.anatomyDB.isLandmark(name):
            piper.app.logWarning("Unknown landmark: {0} - ignored".format(name))
            continue
        rigid = findLandmarkRigid(name)
        if rigid is None:
            piper.app.logWarning("No anatomical entity found to attach landmark {0} - ignored".format(name))
            continue
        mappedPoint = rigid.addAbsoluteMappedPoint(name, np.array(landmark.position(piper.sofa.project().model().fem())).reshape(3))
        mappedPoint.dofs.drawMode = 1 # to draw a sphere
        mappedPoint.dofs.showColor = SofaPython.Tools.listToStr(scene.param.showLandmarkColor)
        mappedPoint.dofs.showObjectScale = SofaPython.units.length_from_SI(scene.param.showLandmarkScale)

        controllableLandmarks[name] = mappedPoint

def addControllableFrameBones():
    """ add bones inertia frame as controllableFrames """
    for name,rigid in scene.rigids.items():
        frameUIName = "B_"+name
        controllableFrames[frameUIName] = rigid

def addControllableFrameWorld():
    """ add a world reference frame in [0,0,0,0,0,0,1] """
    controllableFrames["W_Origin"] = Compliant.StructuralAPI.RigidBody(scene.node, "Origin")
    controllableFrames["W_Origin"].setManually([0,0,0,0,0,0,1])
    controllableFrames["W_Origin"].dofs.showObjectScale = SofaPython.units.length_from_SI(scene.param.showRigidScale)
    controllableFrames["W_Origin"].setFixed()

def addAnatomicalFrames():
    """add anatomical frames to the scene"""
    # get landmarks
    landmarks=dict() # landmarkName -> position as a numpy vector (1D array)
    for landmark in piper.sofa.project().model().metadata().landmarks().values():
        landmarks[landmark.name()] = np.array(landmark.position(piper.sofa.project().model().fem())).reshape(3)

    # create anatomical bone frames
    addedFrames = list()
    for frame in Anatomy.boneFrameISB.list():
        missingLandmarks=list()
        framePosition = Anatomy.boneFrameISB.compute(frame, landmarks, missingLandmarks)
#        if framePosition is None:
#            piper.app.logWarning("Missing landmarks {0} - Anatomical frame ignored: {1}".format(str(missingLandmarks),frame))
        if not framePosition is None:
            # to which bone belongs this landmark ?
            if not piper.anatomyDB.exists(Anatomy.boneFrameISB.frameLandmarks(frame)[0]) or not piper.anatomyDB.isLandmark(Anatomy.boneFrameISB.frameLandmarks(frame)[0]):
                print "ERROR: unknown landmark:", Anatomy.boneFrameISB.frameLandmarks(frame)[0]
                continue
            # look for the correct bone to attach the anatomical frame to
            rigid = findLandmarkRigid(Anatomy.boneFrameISB.frameLandmarks(frame)[0])
            if rigid is None:
                print "ERROR: no entity for landmark:", Anatomy.boneFrameISB.frameLandmarks(frame)[0]
                continue
            frameUIName = "A_"+frame
            controllableFrames[frameUIName] = rigid.addAbsoluteOffset(frame, framePosition)
            controllableFrames[frameUIName].dofs.showObjectScale = SofaPython.units.length_from_SI(scene.param.showRigidScale)
            addedFrames.append(frame)
    piper.app.logInfo("{0} anatomical frames added".format(len(addedFrames)))
    if len(addedFrames): piper.app.logDebug(", ".join(addedFrames))

def addSpineReferencePoints():
    spine.node = None
    spineReferencePoints.clear()
    vertebraList = list() # used for log debug
    allInput=""
    allIndexPairs=""
    i=0
    for name,rigid in scene.rigids.iteritems():
        if piper.anatomyDB.isEntityPartOf(name,"Spine"):
            refName = piper.anatomyDB.getReferenceName(name)
            vertebraList.append(name)
            spineReferencePoints[refName] = rigid.addAbsoluteMappedPoint("com", position=rigid.framecom.translation)
            if spine.node is None:
                spine.node = spineReferencePoints[refName].node.createChild("spine")
            else :
                spineReferencePoints[refName].node.addChild(spine.node)
            allInput += '@'+spineReferencePoints[refName].node.getPathName()+" "
            allIndexPairs += str(i) + " 0 "
            i+=1
    if len(spineReferencePoints)==0:
        piper.app.logInfo("No vertebra found")
    else:
        piper.app.logInfo("{0} vertebra found".format(len(spineReferencePoints)))
        piper.app.logDebug("Vertebra: {0}".format(vertebraList))
    if not spine.node is None :
        spine.dofs = spine.node.createObject("MechanicalObject", template="Vec3")
        spine.dofs.showObject = False
        spine.dofs.showObjectScale = SofaPython.units.length_from_SI(0.005)
        spine.dofs.drawMode = 1
        spine.node.createObject('SubsetMultiMapping', template = "Vec3,Vec3", name="mapping", input = allInput , output = '@./', indexPairs = allIndexPairs, applyRestPosition=True )

