import math

import Sofa

import SofaPython.Tools
from SofaPython.Tools import listToStr as concat
import SofaPython.units

#def addRigid(parentNode, param, frame1, frame2, angle, axis=0):

class ProgressivePositionController:
    """ Set the joint position to the offset
    WARNING: for angular dof position, the value mus be in ]-pi,pi]
    """
    def __init__(self, node, mask, target, compliance):
        self.node = node.createChild( "controller-mask" )

        self.dofs = self.node.createObject('MechanicalObject', template='Vec1', name='dofs')
        self.node.createObject('MaskMapping', dofs=concat(mask))
        self.progressiveTarget = self.node.createObject('ProgressiveTarget', template='Vec1', name="target", current="@dofs.position", target=concat(target))
        self.progressiveTarget.step = math.radians(1)
        self.progressiveTarget.tolerance = math.radians(1e-1)
        self.nodeTarget = self.node.createChild( "controller-target" )
        self.nodeTarget.createObject('MechanicalObject', template='Vec1', name='dofs')
        self.mapping = self.nodeTarget.createObject('DifferenceFromTargetMapping', targets="@../target.output")
        self.compliance = self.nodeTarget.createObject('UniformCompliance', name='compliance', compliance=compliance, isCompliance=0)
#        self.type = self.nodeTarget.createObject('Stabilization')

    def setTarget( self, target ):
        self.progressiveTarget.target = concat(target)

class RigidTransformation:
    """ Add a generic constraint between two Compliant.RigidBody.Offset (or similar)
    if no target is given, then 0 is set as target
    """

    def __init__(self, name, frame1, frame2, mask, compliance=0, isCompliance=True, target=None):
        transformNode = frame1.node.createChild(name)
        frame2.node.addChild(transformNode)
        self.dofs = transformNode.createObject('MechanicalObject', template = 'Vec6', name = 'dofs')
        transformNode.createObject('RigidJointMultiMapping', template = 'Rigid3,Vec6', name = 'mapping',
                                    input = "@"+frame1.node.getPathName()+" @"+frame2.node.getPathName(),
                                    output = '@dofs', pairs = "0 0")
        maskNode = transformNode.createChild("mask")
        maskDofs = maskNode.createObject('MechanicalObject', template='Vec1', name='dofs')
        maskNode.createObject('MaskMapping', dofs=concat(mask))
        targetNode = maskNode.createChild("target")
        targetNode.createObject('MechanicalObject', template='Vec1', name='dofs')

        if target is None:
            _target=list()
            for m in mask:
                if m==1: _target+=[0]
        else:
            _target=target
        self.progressiveTarget = targetNode.createObject('ProgressiveTarget', template='Vec1', name="target", current="@../dofs.position", target=concat(_target))
        self.progressiveTarget.step = math.radians(1)
        self.progressiveTarget.tolerance = math.radians(1e-1)
        self.mapping = targetNode.createObject('DifferenceFromTargetMapping', targets="@target.output")
        targetNode.createObject('UniformCompliance', name='compliance', compliance=compliance, isCompliance=isCompliance)
        targetNode.createObject('Stabilization')

    def setTarget(self, target):
        self.progressiveTarget.target = concat(target)

def addAngular(parentNode, frame1, frame2, axis_angle):
    """ Add an angular constraint between frame1 and frame2 axis (0:x, 1:y, 2:z)
    angle is in radians
    ex: axis_angle=[[0, pi/4], [2, -pi/2]]
    """
    parentNode.createObject('MechanicalObject', template = 'Vec6', name = 'dofs', position = '0 0 0 0 0 0' )
    parentNode.createObject('RigidJointMultiMapping', template = 'Rigid3,Vec6', name = 'mapping', input = frame1+" "+frame2, output = '@dofs', pairs = "0 0")

    mask = [0] * 6
    for axis in axis_angle:
        mask[3+axis[0]]=1
    maskNode = parentNode.createChild("mask")
    maskNode.createObject('MechanicalObject', template='Vec1', name='dofs')
    maskNode.createObject('MaskMapping', dofs=concat(mask))
    targetNode = maskNode.createChild("target")
    targetNode.createObject('MechanicalObject', template='Vec1', name='dofs')
    angle=[]
    for axis in axis_angle:
        angle.append(axis[1])
    progressiveTarget = targetNode.createObject('ProgressiveTarget', template='Vec1', name="target", current="@../dofs.position", target=concat(angle))
    progressiveTarget.step = math.radians(1)
    progressiveTarget.tolerance = math.radians(1e-1)
    targetNode.createObject('DifferenceFromTargetMapping', targets="@target.output",)
    targetNode.createObject('UniformCompliance', name='compliance', compliance=0)

def addVolume(rootNode, entityNodePath):
    """ Add a constant volume constraint to the entity at entityNodePath
    """
    entityNode = SofaPython.Tools.getNode(rootNode, entityNodePath)
    if entityNode is None:
        print "Anatomy.Constraint.addVolume: entity node not found", entityNodePath
        return

    volumeNode = entityNode.createChild("VolumeConstraint")
    volumeNode.createObject('MeshTopology', name="topology", src="@../loader")
    volumeNode.createObject('MechanicalObject', template="Vec1", name="Volume")
    volumeNode.createObject('VolumeMapping', template="Vec3,Vec1")
    volumeNode.createObject('RestShapeSpringsForceField')

