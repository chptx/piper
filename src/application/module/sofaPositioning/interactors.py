import math

import Sofa
import Anatomy.Constraint

import sceneCommon

class FixedBonesQmlInteractor(Sofa.PythonScriptController) :

    def getBoneIds(self):
        bones=[]
        for solid in sceneCommon.model.solidsByTag["bone"]:
            bones.append(solid.id)
        return sorted(bones)

    def setBoneFixed(self, boneId, isFixed):
        sceneCommon.scene.rigids[boneId].setFixed(isFixed)

class JointControllersQmlInteractor(Sofa.PythonScriptController) :

    def getJointIds(self):
        return sorted(sceneCommon.model.genericJoints.keys())

    def getJointMask(self, jointName):
        return sceneCommon.scene.joints[jointName].mask

    def getJointCurrentPosition(self, jointName):
        return sceneCommon.scene.joints[jointName].dofs.position[0]

    def addJointController(self, jointName):
        if jointName in sceneCommon.jointControllers:
            print "Joint {0} already controlled".format(jointName)
            return False
        sceneCommon.jointControllers[jointName]=sceneCommon.scene.joints[jointName].addGenericPositionController()
        return True

    def removeJointController(self, jointName):
        if not jointName in sceneCommon.jointControllers:
            print "Joint {0} not controlled".format(jointName)
            return False
        sceneCommon.jointControllers[jointName].node.detachFromGraph()
        del sceneCommon.jointControllers[jointName]

    def setJointTarget(self, jointName, dofIndex, value):
        targetOrig=sceneCommon.jointControllers[jointName].progressiveTarget.target
        target=list()
        for t in targetOrig:
            target+=t
        target[sceneCommon.dofToTargetIndex(int(dofIndex), self.getJointMask(jointName), doInvertMask=True)]=value # int(dofIndex) workaround for dofIndew beeing a float
        sceneCommon.jointControllers[jointName].setTarget(target)

class FrameControllersQmlInteractor(Sofa.PythonScriptController) :

    def getFrameNames(self):
        print "getFrameNames:", sorted(sceneCommon.controllableFrames.keys())
        return sorted(sceneCommon.controllableFrames.keys())

    def addController(self, name, frame1, frame2, mask):
        # translation, a Constraint.RigidTransformation is used
        if 1 in mask[0:3]:
            sceneCommon.frameControllers[name] = Anatomy.Constraint.RigidTransformation(name, sceneCommon.controllableFrames[frame1], sceneCommon.controllableFrames[frame2], mask, compliance=1e-6, isCompliance=True)  # TODO compliance should be s.t. like 1e-6
            sceneCommon.frameControllers[name].progressiveTarget.step = SofaPython.units.length_from_SI(0.01)
            sceneCommon.frameControllers[name].progressiveTarget.tolerance = SofaPython.units.length_from_SI(0.001)
        elif 1 in mask[3:6]:
            sceneCommon.frameControllers[name] = Anatomy.Constraint.RigidRigidRelativeRotation(name, sceneCommon.controllableFrames[frame1], sceneCommon.controllableFrames[frame2], mask, compliance=0, isCompliance=True) # TODO compliance should be s.t. like 1e-6
            sceneCommon.frameControllers[name].progressiveTarget.step = math.radians(1)
            sceneCommon.frameControllers[name].progressiveTarget.tolerance = math.radians(5)
        else:
            print "ERROR: controller: {0} - trying to control both translation and rotation in the same , mask: {1}".format(name, mask)
        sceneCommon.frameControllers[name].frame1Name = frame1
        sceneCommon.frameControllers[name].frame2Name = frame2
        sys.stdout.flush()

    def removeController(self, name):
        if not name in sceneCommon.frameControllers:
            print "Frame {0} not controlled".format(name)
            return False
        sceneCommon.frameControllers[name].detachFromGraph() # TODO should be doable in the __del__ of Constraint.RigidTransformation
        del sceneCommon.frameControllers[name]

    def getCurrentPosition(self, name):
        return sceneCommon.frameControllers[name].dofs.position[0]

    def setTarget(self, name, dofIndex, value):
        targetOrig=sceneCommon.frameControllers[name].progressiveTarget.target
        target=list()
        for t in targetOrig:
            target+=t
        target[sceneCommon.dofToTargetIndex(int(dofIndex), sceneCommon.frameControllers[name].mask)]=value # int(dofIndex) workaround for dofIndew beeing a float
        sceneCommon.frameControllers[name].setTarget(target)
