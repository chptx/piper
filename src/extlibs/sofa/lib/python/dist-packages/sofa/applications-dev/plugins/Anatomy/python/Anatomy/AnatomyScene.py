import os.path
import inspect

import numpy

from SofaPython import Quaternion
import SofaPython.units

import Compliant.StructuralAPI
import Anatomy.Tools
import Anatomy.Joints
import Anatomy.CS_Bones
import Anatomy.AnatomyModelReader
import Anatomy.Landmark


class Param :
    """ Store parameters for Anatomy simulation scene.
    TODO : derive this class to put simulation method specific parameters in separate classes.
    """

    cachePath = "/tmp"
    forceGenerateCache = False

    # physics
    young_bone=1E100
#    density_bone = 3e3 # kg/m3
#    density_fat = 1e3
    density_bone = 1 # kg/m3
    density_fat = 1
    weight_skin = 70 #kg
    young_connective=50E5 # 50 kPa
    young_muscle=20E5 # 20 kPa
    young_fat=20E3 # 20 kPa
    viscosity_fat=0 #1e6

    # simu
    solver="CompliantImplicitSolver"
    solverIt=50
    solverTol=1e-8
    voxelSize=0.01
    padSize=0
    numSoftFrames=10
    numGaussPoints=100
    assemble=True
    shapeFunctionNbRef=8
    gravity=[0,-9.81,0]

    ## joints
    joint_damping=5
    joint_compliance=0

    # targets
    target_damping=1e3
    target_compliance=0

    # display
    showSamplesScale = 0
    showRigidScale = 0
    color = {"skin":[1.,0.75,0.75,0.5],"bone":[1.,1.,1.],"flesh":[0.,0.75,0.,1e-6]}
    showAllImage = False
    showMergeImage = False

class Joint:

    def __init__(self, name, type, bone1, offset1, bone2, offset2):
        self.name=name
        self.type=type
        self.bone1=bone1
        self.offset1=offset1
        self.bone2=bone2
        self.offset2=offset2

def computeJointOffset(func, landmarks):
    args={}
    for a in inspect.getargspec(func).args:
        landmarkName = a.replace("_", " ")
        if not landmarks.hasLandmark(landmarkName):
           print "SceneRigidAndFrame.computeJointOffset - missing landmark:", a
        args[a] = landmarks[landmarkName].position
    return func(**args)

#
# TODO
# support for group of bones
# define an euristic to determine the number of frames :
# - 1 frame / bone
# - 1 frame / 50cm of muscle
# - ...
#
class AbstractScene:
    """ Describes an anatomy scene, including bone, skin, muscles, ligaments, joints
    """

    def __init__(self):

        # to label objects
        self.currentLab=1

        # skin : {"name":
        #  {"mesh":{"/path/to/mesh_1.obj", "/path/to/mesh_2.obj"},
        #   "texture":"/path/to/texture.png" }
        self.skin = {}

        # bones : {"name":
        #  {"mesh":"/path/to/mesh.obj",
        #   "texture":"/path/to/texture.png",
        #   "fixedPosition":[x,y,z]},
        #    isFixed:True/False}
        self.bones = {}

        # connectives : {name:
        #  {mesh:/path/to/mesh.obj,
        #   texture:/path/to/texture.png,
        #   connectedTo:[Entity1, Entity2]
        #   attachRoi:"2 3 4 56 57 58"
        #    }
        self.connectives = {}

        # joints : {name: joint}
        #
        self.joints = {}

        self.muscles = {}

        # mappedEntity: {name:
        #  {mesh:/path/to/mesh.obj,
        #   texture:/path/to/texture.png }
        self.mappedEntity = {}

        # special simulation nodes
        self.nodes = {}

    def checkConnections(self):
        for name,connective in self.connectives.iteritems():
            for ct in connective["connectedTo"]:
                if not ct in self.bones and not ct in self.connectives:
                    print name,"connected to undefined structure",ct
                    return False
        return True

    def fillLabels(self,obj, hasAttachedLabel=False):
        """ Add to obj a unique label and attachLabel.
        obj must be a dictionnary
        """
        obj["label"] = str(self.currentLab)
#        print "label:", obj["label"]
        self.currentLab+=1
        if hasAttachedLabel:
            obj["attachLabel"] = str(self.currentLab)
#            print "attachLabel:", obj["attachLabel"]
            self.currentLab+=1

    def computeConnectionLabels(self):
        """ return a string with the juxtaposed connected labels
        this is the string expected by MergeBranchingImages
        """
        connectLab=""

        if not len(self.skin) == 0 :
            # attach bones to skin
            for b in self.bones.values():
                connectLab+= b["label"]+" "+self.skin["label"]+" "+b["label"]+" "+self.skin["attachLabel"]+" "

        # attach connective tissues
        # TODO: FIXME with label
#        for c in self.connectives:
#            for e in c["connectedTo"]:
#                connectLab+= c["name"]["label"] + " " + e + " "
        print "computeConnectionLabels:", connectLab
        return connectLab

    def computeYoungMap(self, param):
        """ return a string with juxtaposed label and young module
        this is the string expected by TransferFunction
        """
        youngMap="0 0 "
        # bones
        for b in self.bones.values():
            youngMap+= b["label"]+" "+str(SofaPython.units.elasticity_from_SI(param.young_bone))+" "
        # connectives
        for c in self.connectives.values():
            youngMap+= c["label"]+" "+str(SofaPython.units.elasticity_from_SI(param.young_connective))+" "
        # muscles
        for m in self.muscles.values():
            youngMap+= m["label"]+" "+str(SofaPython.units.elasticity_from_SI(param.young_muscle))+" "
        if not len(self.skin) == 0:
            youngMap+= " "+str(self.skin["label"])+" "+str(SofaPython.units.elasticity_from_SI(param.young_fat))+" "+str(self.skin["attachLabel"])+" "+str(SofaPython.units.elasticity_from_SI(param.young_fat))
        return youngMap

    def setBoneIsFixed(self, bone, isFixed):
        if not bone in self.bones:
            print "AnatomyScene::setBoneIsFixed unknown bone", bone
            return
        self.bones[bone]["isFixed"] = isFixed

    def setBoneShowShapeFunction(self, bone, showShapeFunction):
        if not bone in self.bones:
            print "AnatomyScene::addFMAJoint unknown bone", bone
            return
        self.bones[bone]["showShapeFunction"] = showShapeFunction

    def addJoint(self, joint):
        self.joints[joint.name]=joint

    def addFMAJoint(self, name, landmarks):
        """ Add a joint as specified in Anatomy.Joints.DB
        """
        if not name in Anatomy.Joints.DB:
            print "AnatomyScene::addFMAJoint unknown joint", name
            return
        jDB=Anatomy.Joints.DB[name]
        # find bone1
        bone1=None
        for b in jDB["bone1"]:
            if b in self.bones:
                bone1=b
        if bone1 is None:
            print "AnatomyScene::addFMAJoint joint:", name, "missing bone:", jDB["bone1"]
            return
        # find bone2
        bone2=None
        for b in jDB["bone2"]:
            if b in self.bones:
                bone2=b
        if bone2 is None:
            print "AnatomyScene::addFMAJoint joint:", name, "missing bone:", jDB["bone2"]
            return

        self.addJoint(Joint(name, type=jDB["type"], bone1=bone1, bone2=bone2, offset1=computeJointOffset(jDB["offset1"], landmarks), offset2=computeJointOffset(jDB["offset2"], landmarks) ))

    def attachTwoBones(self, b1, b2):
        """ Add a fixed rigid joint between b1 and b2
        """
        name="fix_"+b1+"_"+b2
        self.addJoint(Joint(name, Compliant.StructuralAPI.FixedRigidJoint, bone1=b1, bone2=b2, offset1=[0,0,0,0,0,0,1], offset2=[0,0,0,0,0,0,1]))

    def attachSeveralBones(self, bones):
        """ Add a fixed rigid joint between bones
        """
        b1 = bones[0]
        for b in bones[1:]:
            self.attachTwoBones(b1,b)

    def addVertebraJoint(self, v1, v2, landmarks):
        """ define BallAndSocket joint between two vertebra
        """
        name="spine_"+v1+"_"+v2
        L_PUP = landmarks[v1+" posterior upper plate"].position
        L_AUP = landmarks[v1+" anterior upper plate"].position
        U_PLP = landmarks[v2+" posterior lower plate"].position
        U_ALP = landmarks[v2+" anterior lower plate"].position
        self.addJoint(Joint(name, Compliant.StructuralAPI.BallAndSocketRigidJoint, bone1=v1, offset1=Anatomy.CS_Bones.CS_LowerVertebra(L_PUP, L_AUP, U_PLP, U_ALP), bone2=v2, offset2=Anatomy.CS_Bones.CS_UpperVertebra(U_PLP, U_ALP, L_PUP, L_AUP)))

    def addSpineJoints(self, vertebraList, landmarks):
        """ define BallAndSocket joints to chain vertebra
        """
        for (v1,v2) in zip(vertebraList[:-1], vertebraList[1:]):
            addSpineJoint(v1,v2)

    #
    # simulation scene methods
    #

    def addNode(self,node):
        self.nodes[node.name]=node

class Scene(AbstractScene):
    """ Fill a scene from files
    """

    def __init__(self):
        AbstractScene.__init__(self)
        self.modelPath = None

    def setModelPath(self, path):
        self.modelPath = path

    def addSkinPart(self, skin, texture=None):
        print "Add skin: ", skin
        if len(self.skin) == 0:
            self.skin["mesh"]=list()
            self.skin["texture"]=list()
            self.fillLabels(self.skin, hasAttachedLabel=True)
        self.skin["mesh"].append(os.path.join(self.modelPath, skin))
        if texture is not None:
            self.skin["texture"].append(os.path.join(self.modelPath, texture))
        else:
            self.skin["texture"].append(None)

    # keep it for compatibility
    def setSkin(self, skin, texture=None):
        self.skin={}
        self.addSkinPart(skin, texture)

    def addBone(self, mesh, FMAName=None, texture=None, isFixed=False):
        if FMAName is None:
            boneId = os.path.splitext(os.path.basename(mesh))[0]
        else:
            boneId=FMAName
        print "Add bone: ", boneId
        if boneId in self.bones:
            print "WARNING AnatomyScene.Scene.addBone overwriting existing bone", boneId
        self.bones[boneId]={}
        self.bones[boneId]["mesh"]=os.path.join(self.modelPath, mesh)
        if texture is not None:
            self.bones[boneId]["texture"]=os.path.join(self.modelPath, texture)
        else:
            self.bones[boneId]["texture"]=None
        self.fillLabels(self.bones[boneId], hasAttachedLabel=False)
        self.bones[boneId]["isFixed"]=isFixed
        # TODO improve this to be the center of mass of the mesh
        # have a look at generateRigid
        self.bones[boneId]["fixedPosition"]=Anatomy.Tools.getFirstVertex(self.bones[boneId]["mesh"])
#        print "fixedPosition", self.bones[boneId]["fixedPosition"]

    def addMappedEntity(self, mesh, texture=None):
        objId = os.path.splitext(os.path.basename(mesh))[0]
        self.mappedEntity[objId]={}
        self.mappedEntity[objId]["mesh"]=os.path.join(self.modelPath, mesh)
        if texture is not None:
            self.mappedEntity[objId]["texture"]=os.path.join(self.modelPath, texture)
        else:
            self.mappedEntity[objId]["texture"]=None

class SceneFMA(AbstractScene):
    """ Fill a scene from elements stored in an anatomyModel xml file using Foundation Model of Anatomy naming
    """

    def __init__(self):
        AbstractScene.__init__(self)
        self.amr = None

    def setAnatomyModel(self,anatomyModelFile, anatomyModelXsd=None):
        self.amr = Anatomy.AnatomyModelReader.AnatomyModelReader()
        self.amr.setAnatomyModel(anatomyModelFile, anatomyModelXsd)

    def addFMABones(self, bones, isFixed=False):
        for b in bones:
            self.addFMABone(b, isFixed)

    def addFMABone(self, bone, isFixed=False):
        assert self.amr is not None, "setAnatomyModel first"
        assert self.amr.hasEntity(bone), "invalid entity " + bone
        self.bones[bone]={}
        self.bones[bone]["mesh"]=self.amr.getMesh(bone)
        self.bones[bone]["texture"]=self.amr.getTexture(bone)
        self.fillLabels(self.bones[bone], hasAttachedLabel=False)
        self.bones[bone]["isFixed"]=isFixed
        # TODO improve this to be the center of mass of the mesh
        # have a look at generateRigid
        self.bones[bone]["fixedPosition"]=Anatomy.Tools.getFirstVertex(self.bones[bone]["mesh"])

    def addFMAConnective(self, connective, connectedTo=None):
        assert self.amr is not None, "setAnatomyModel first"
        assert self.amr.hasEntity(connective), "invalid entity " + connective
        self.connectives[connective]={}
        self.connectives[connective]["mesh"]=self.amr.getMesh(connective)
        self.connectives[connective]["texture"]=self.amr.getTexture(connective)
        self.fillLabels(self.connectives[connective], hasAttachedLabel=True)
        self.connectives[connective]["connectedTo"]=connectedTo
        self.connectives[connective]["attachRoi"]=self.amr.getRoi(connective,"attach")

#    def addFMAMuscle(self, connective, connectedTo=None):
#        assert self.amr is not None, "setAnatomyModel first"
#        assert self.amr.hasEntity(connective), "invalid entity " + connective

    def setFMASkin(self, skin):
        # TODO : deal with multiple skin parts if needed
        print "Add skin: ", skin
        self.skin={}
        self.skin["mesh"]=list()
        self.skin["mesh"].append(self.amr.getMesh(skin))
        self.skin["texture"]=list()
        if self.amr.getTexture(skin) is not None:
            self.skin["texture"].append(self.amr.getTexture(skin))
        else:
            self.skin["texture"].append(None)
        self.fillLabels(self.skin, hasAttachedLabel=True)

