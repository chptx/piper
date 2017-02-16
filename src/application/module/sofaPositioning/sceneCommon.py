import numpy as np

import Sofa
import SofaPython.units
import SofaPython.Tools
import Compliant.StructuralAPI
import ContactMapping.StructuralAPI
import Anatomy.Tools
import Anatomy.Constraint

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

spine = None # to constrain the shape of the spine
spineReferencePoints=dict() # reference point mapped under vertebra
allNodesList = list() # sofa nodes which contains all nodes from model

currentModule = None # PhysPosiInter or PhysPosiDefo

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

def init(moduleName) :
    global currentModule
    currentModule = moduleName
    jointControllers.clear()
    frameControllers.clear()
    controllableFrames.clear()
    SofaPython.units.setLocalUnits(length = piper.hbm.unitToStr(piper.sofa.project().model().metadata().lengthUnit()))
    piper.anatomyDB.FrameFactory.instance().landmark().clear()
    global model
    model = SofaPiper.sml.Model()
    model.addSoftTissueContact({"capsule", "ligament"})
    if piper.sofa.project().moduleParameter().getBool(currentModule, "boneCollisionEnabled"):
        model.addBoneCollision()
    global scene
    scene = None
    global allNodesList
    allNodesList = list()

def findBoneRigid(boneList):
    """ @return the bone rigid which exists in the model
    """
    rigid=None
    for bone in boneList:
        if bone in scene.rigids:
            rigid = scene.rigids[bone]
            break
    return rigid

def findLandmarkRigid(landmark):
    """ @return the bone rigid to which the landmark belongs
    DEPRECATED
    """
    return findBoneRigid(piper.anatomyDB.getLandmarkBoneList(landmark))

def addVisualStyle():
    for bone in scene.rigids.values(): # special case, bones can have several visuals
        for visual in bone.visuals.values():
            visual.node.createObject("VisualStyle", name="visualStyle", displayFlags="hideWireframe")
    for solid in model.getSolidsByTags({"skin", "ligament", "capsule"}):
        for visual in scene.visuals[solid.id].values():
            visual.node.createObject("VisualStyle", name="visualStyle", displayFlags="hideWireframe")

def addLandmarks():
    for (name,landmark) in piper.sofa.project().model().metadata().landmarks().iteritems():
        entity = None
        if piper.anatomyDB.exists(name) and piper.anatomyDB.isLandmark(name):
            entity = findLandmarkRigid(name)
        mappedPoint=None
        if entity is None:
            # default is to attach the landmark to the flesh
            piper.app.logWarning("No anatomical entity found to attach landmark {0} - attached to the flesh".format(name))
            mappedPoint = scene.addMappedPoint(name,
                                 np.array(landmark.position(piper.sofa.project().model().fem())).reshape(3),
                                 map(lambda s: s.id, model.getSolidsByTags({"skin"})) )
        else :
            # attach the landmark to a bone, simple RigidMapping under the bone rigid
            mappedPoint = entity.addAbsoluteMappedPoint(name, np.array(landmark.position(piper.sofa.project().model().fem())).reshape(3))
        mappedPoint.dofs.tags = "landmark" # for landmark picking
        mappedPoint.dofs.drawMode = 1 # to draw a sphere
        mappedPoint.dofs.showColor = SofaPython.Tools.listToStr(scene.param.showLandmarkColor)
        mappedPoint.dofs.showObjectScale = SofaPython.units.length_from_SI(scene.param.showLandmarkScale)
        controllableLandmarks[name] = mappedPoint

def setBoneVisualTag():
    scene.param.color["selected"] = [.8,.0,.0,1]
    for boneSolid in scene.model.getSolidsByTags({"bone"}):
        for visual in scene.rigids[boneSolid.id].visuals.itervalues():
            visual.model.tags = "bone"

def addControllableFrameBones():
    """ add bones inertia frame as controllableFrames """
    for name,rigid in scene.rigids.items():
        frameUIName = "B_"+name
        controllableFrames[frameUIName] = rigid

def addControllableFrameWorld():
    """ add a world reference frame in [0,0,0,0,0,0,1] """
    controllableFrames["W_Origin"] = Compliant.StructuralAPI.RigidBody(scene.node, "Origin")
    controllableFrames["W_Origin"].setManually([0,0,0,0,0,0,1])
    controllableFrames["W_Origin"].dofs.showObjectScale = 2*SofaPython.units.length_from_SI(scene.param.showRigidScale)
    controllableFrames["W_Origin"].setFixed()

def addAnatomicalFrames():
    """add anatomical frames to the scene"""

    # fill landmarks
    ff = piper.anatomyDB.FrameFactory.instance()
    for landmark in piper.sofa.project().model().metadata().landmarks().values():
        try:
            ff.landmark().add(landmark.name(), landmark.position(piper.sofa.project().model().fem()))
        except BaseException, e:
            piper.app.logWarning(str(e)+" - ignored")

    # create anatomical bone frames
    # get ISB Bone Coordinate System frames only
    frameList = piper.anatomyDB.getSubClassOfFromBibliographyList("Frame", "ISB_BCS")
    addedFrames = list()
    for frameName in frameList :
        try:
            framePosition = ff.computeFrame(frameName)
        except Exception as e:
            piper.app.logDebug("Skipped {0} - {1}".format(frameName, str(e)))
            continue
        else:
            # to which bone belongs this frame ?
            partOfList = piper.anatomyDB.getPartOfSubClassList(frameName, "Bone");
            if not len(partOfList):
                piper.app.logWarning("Unknown frame {0} - ignored".format(frameName))
                continue
            rigid = findBoneRigid(partOfList)
            if rigid is None:
                piper.app.logWarning("No entity found for frame {0} - ignored".format(frameName))
                continue
            controllableFrames[frameName] = rigid.addAbsoluteOffset(frameName, framePosition.toVec().flatten().tolist())
            controllableFrames[frameName].dofs.showObjectScale = SofaPython.units.length_from_SI(scene.param.showRigidScale)
            addedFrames.append(frameName)
    piper.app.logInfo("{0} anatomical frames added".format(len(addedFrames)))
    if len(addedFrames): piper.app.logDebug(", ".join(addedFrames))

def addSpineReferencePoints():
    global spine
    spine = None
    spineReferencePoints.clear()
    vertebraList = list() # used for log debug
    allInput=""
    allIndexPairs=""
    i=0
#    for name,joint in scene.model.genericJoints.iteritems():
#        if piper.anatomyDB.isEntityPartOf(joint.solids[0].id, "Vertebral_column", True) and piper.anatomyDB.isEntityPartOf(joint.solids[1].id, "Vertebral_column", True) :
#            vertebraList.append(name)
#            mapping = scene.joints[joint.id].mapping
#            for offsetNode in mapping.input.split(" "):
#                refName = name+"_"+str(i)
#                path = offsetNode[1:]
#                print "DEBUG", path
#                node = mapping.getContext().getChild(path)
#                print "DEBUG", node
#                if spine is None:
#                    spine = ContactMapping.StructuralAPI.ContactObject()
#                    spine.node = node.createChild("spine")
#                else :
#                    node.addChild(spine.node)
#                allInput += offsetNode + " "
#                allIndexPairs += str(i) + " 0 "
#                i+=1

    for name,rigid in scene.rigids.iteritems():
        if piper.anatomyDB.isEntityPartOf(name, "Vertebral_column", True):
            refName = piper.anatomyDB.getReferenceName(name)
            vertebraList.append(name)
            spineReferencePoints[refName] = rigid
            if spine is None:
                spine = ContactMapping.StructuralAPI.ContactObject()
                spine.node = rigid.node.createChild("spine")
            else :
                rigid.node.addChild(spine.node)
            allInput += '@'+rigid.node.getPathName()+" "
            allIndexPairs += str(i) + " 0 "
            i+=1
    if spine is None:
        piper.app.logInfo("No vertebra found")
    else:
        piper.app.logInfo("{0} vertebra found".format(len(spineReferencePoints))) # TODO FIXME
        piper.app.logDebug("Vertebra: {0}".format(vertebraList))
    if not spine is None :
        spine.dofs = spine.node.createObject("MechanicalObject", template="Vec3")
        spine.dofs.showObject = False
        spine.dofs.showObjectScale = SofaPython.units.length_from_SI(0.005)
        spine.dofs.drawMode = 1
        spine.node.createObject('SubsetMultiMapping', template = "Rigid3,Vec3", name="mapping", input = allInput , output = '@./', indexPairs = allIndexPairs, applyRestPosition=True )

def setupCollisions():
    for c in scene.model.getSurfaceLinksByTags({"ignoreInitialPenetration"}):
        scene.collisionContacts[c.id].ignoreInitialPenetratedVertex()

def setSamplingAdditionalPosition():
    hbmModel = piper.sofa.project().model()
    fem = hbmModel.fem()
    entityExtraFrameMetadata = dict() # entity id -> coordinate list
    for name, metadata in hbmModel.metadata().genericmetadatas().iteritems() :
        nameList = name.split("__")
        if len(nameList) == 2 and "extra_frame" == nameList[0]:
            coordList = []
            for nodeId in metadata.getNodeIdVec(fem):
                coordList.append(fem.getNode(nodeId).get().flatten())
            scene.param.samplingAdditionalPosition[piper.anatomyDB.getReferenceName(nameList[1])] = coordList
