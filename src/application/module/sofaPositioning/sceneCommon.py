import Sofa
import SofaPython.units
import Compliant.StructuralAPI
import Anatomy.Constraint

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

def init() :
    jointControllers.clear()
    frameControllers.clear()
    landmarks.clear()
    controllableFrames.clear()
    global model
    model = SofaPiper.sml.Model()
    global scene
    scene = None
    SofaPython.units.setLocalUnits(length=piper.common.Context.instance().model().metadata().lengthUnit())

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
