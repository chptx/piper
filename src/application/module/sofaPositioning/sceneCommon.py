import numpy as np

import Sofa
import SofaPython.units
import Compliant.StructuralAPI
import Anatomy.Tools
import Anatomy.Constraint
import Anatomy.boneFrameISB

import SofaPiper.sml
import SofaPiper.tools

import piper.common

SofaPython.Tools.meshLoader = SofaPiper.tools.meshLoader
Anatomy.Tools.getFirstVertex = SofaPiper.tools.getFirstVertex
SofaPython.mass.RigidMassInfo.setFromMesh = SofaPiper.tools.RigidMassInfo_setFromMesh
Compliant.StructuralAPI.GenericRigidJoint.PositionController = Anatomy.Constraint.ProgressivePositionController

model=None
scene=None
jointControllers = dict()
frameControllers = dict()
landmarks = dict() # landmarkName -> position as a numpy vector (1D array)
controllableFrames = dict() # frameName -> Compliant.Frame.Frame or Compliant.StructuralAPI.RigidBody

allNodes = None # sofa node which contains all nodes from model

currentModule = None # physPosiInter or physPosiDeform

def dofToTargetIndex(dofIndex, mask, doInvertMask=False):
    """from a dofIndex and the mask, get the target index
     ex: dofIndex=4, mask=[0,0,0,1,1,1]
     targetIndex is 1              ^
    """
    if doInvertMask:
        _mask=[int(not m) for m in mask]
    else:
        _mask=mask
    if not _mask[dofIndex]: return None
    targetIndex=-1
    for dofCurrentIndex, dofMask in enumerate(_mask):
        if dofMask: targetIndex+=1
        if dofCurrentIndex==dofIndex: return targetIndex
    return None

def init() :
    jointControllers.clear()
    frameControllers.clear()
    landmarks.clear()
    controllableFrames.clear()
    SofaPython.units.setLocalUnits(length=piper.common.Context.instance().project().model().metadata().lengthUnit())
    global model
    model = SofaPiper.sml.Model()
    global scene
    scene = None
    global allNodes
    allNodes = None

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
    landmarks = dict()
    # get landmarks
    for landmark in piper.common.Context.instance().project().model().metadata().landmarks().values():
        landmarks[landmark.name()] = np.array(landmark.position(piper.common.Context.instance().project().model().fem())).reshape(3)

    # create anatomical bone frames
    for frame in Anatomy.boneFrameISB.list():
        missingLandmarks=list()
        framePosition = Anatomy.boneFrameISB.compute(frame, landmarks, missingLandmarks)
#        if framePosition is None:
#            piper.common.logWarning("Missing landmarks {0} - Anatomical frame ignored: {1}".format(str(missingLandmarks),frame))
        if not framePosition is None:
            # to which bone belongs this landmark ?
            if not piper.anatomyDB.exists(Anatomy.boneFrameISB.frameLandmarks(frame)[0]) or not piper.anatomyDB.isLandmark(Anatomy.boneFrameISB.frameLandmarks(frame)[0]):
                print "ERROR: unknown landmark:", Anatomy.boneFrameISB.frameLandmarks(frame)[0]
                continue
            rigid = None
            # look for the correct bone to attach the anatomical frame to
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
