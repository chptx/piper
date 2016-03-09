import math
import sys

import Sofa
import SofaPython.units
import Anatomy.Constraint

import piper.app
import piper.sofa

import sceneCommon

class SimulationControlInteractor(Sofa.PythonScriptController) :

    def setBoneCollision(self, activated):
        for contact in sceneCommon.scene.collisionContacts.values():
            contact.node.activated = activated

    def setAllNodesActivated(self,activated):
        sceneCommon.allNodes.activated = activated

    def setAutoStop(self, autoStop):
        self.autoStop = autoStop

    def getNbIteration(self):
        return self.autoStopLastNbIteration

    def getMaxCartesianVelocity(self):
        return SofaPython.units.velocity_to_SI(math.sqrt(self._getMaxCartesianVelocity()))

    def _getMaxCartesianVelocity(self):
        getMaxCartesianVelocity2Args=dict()
        if "dofRigid" in sceneCommon.scene.nodes and not sceneCommon.scene.nodes["dofRigid"] is None:
            getMaxCartesianVelocity2Args["rigidDof"] = sceneCommon.scene.nodes["dofRigid"].getObject("dofs")
        if "dofAffine" in sceneCommon.scene.nodes and not sceneCommon.scene.nodes["dofAffine"] is None:
            getMaxCartesianVelocity2Args["affineDof"] = sceneCommon.scene.nodes["dofAffine"].getObject("dofs")
        return Anatomy.Tools.getMaxCartesianVelocity2(**getMaxCartesianVelocity2Args)

    def setAutoStopMaxCartesianVelocity(self, velocity):
        self.autoStopMaxCartesianVelocity2 = math.pow(SofaPython.units.velocity_from_SI(velocity), 2)

    def _stopSimulation(self):
        self.autoStopNbIteration = 0
        self.rootNode.animate = False

    def onLoaded(self,node):
        self.rootNode = node
        self.autoStop = False
        self.autoStopNbIteration = 0
        self.autoStopLastNbIteration = 0
        self.autoStopNbIterationMax = piper.sofa.project().moduleParameter().getUInt("PhysPosi","autoStopNbIterationMax")
        self.setAutoStopMaxCartesianVelocity(piper.sofa.project().moduleParameter().getFloat("PhysPosi","autoStopVelocity"))

    def onEndAnimationStep(self,dt):
        if not self.autoStop:
            return
        self.autoStopNbIteration += 1
        self.autoStopLastNbIteration = self.autoStopNbIteration
        if not self.autoStopNbIteration > 1: # at least one iteration
            return
        if self.autoStopNbIteration >= self.autoStopNbIterationMax:
            self._stopSimulation()
            return
        if  self._getMaxCartesianVelocity() < self.autoStopMaxCartesianVelocity2:
            self._stopSimulation()
            return

class FixedBonesQmlInteractor(Sofa.PythonScriptController) :

    def getBoneIds(self):
        bones=[]
        for solid in sceneCommon.model.solidsByTag["bone"]:
            bones.append(solid.id)
        return sorted(bones)

    def setBoneFixed(self, boneId, isFixed):
        if not boneId in sceneCommon.scene.rigids:
            piper.app.logWarning("Bone {0} does not exists - ignored".format(boneId))
            return False
        sceneCommon.scene.rigids[boneId].setFixed(isFixed)
        return True

class JointControllersQmlInteractor(Sofa.PythonScriptController) :

    def getJointIds(self):
        return sorted(sceneCommon.model.genericJoints.keys())

    def getMask(self, jointName):
        """ @return the controler mask, 1 for controlled dof, which is the negation of the joint mask
        """
        return [int(not m) for m in sceneCommon.scene.joints[jointName].mask]

    def getCurrentPosition(self, jointName):
        return sceneCommon.scene.joints[jointName].dofs.position[0]

    def addJointController(self, jointName):
        if jointName in sceneCommon.jointControllers:
            piper.app.logWarning("Joint {0} already controlled - ignored".format(jointName))
            return False
        if not jointName in sceneCommon.scene.joints:
            piper.app.logWarning("Joint {0} does not exist - ignored".format(jointName))
            return False
        sceneCommon.jointControllers[jointName]=sceneCommon.scene.joints[jointName].addGenericPositionController(compliance=1e-10, isCompliance=True)
        sceneCommon.jointControllers[jointName].progressiveTarget.step = math.radians(1) # TODO these are value for controlled angles
        sceneCommon.jointControllers[jointName].progressiveTarget.tolerance = math.radians(5)
        return True

    def removeController(self, jointName):
        if not jointName in sceneCommon.jointControllers:
            piper.app.logWarning("Joint {0} not controlled - ignored".format(jointName))
            return False
        sceneCommon.jointControllers[jointName].node.detachFromGraph()
        del sceneCommon.jointControllers[jointName]

    def setTarget(self, jointName, dofIndex, value):
        if not jointName in sceneCommon.jointControllers:
            return False
        targetOrig=sceneCommon.jointControllers[jointName].progressiveTarget.target
        target=list()
        for t in targetOrig:
            target+=t
        target[sceneCommon.dofToTargetIndex(int(dofIndex), self.getMask(jointName))]=value # int(dofIndex) workaround for dofIndex beeing a float
        sceneCommon.jointControllers[jointName].setTarget(target)
        return True

class FrameControllersQmlInteractor(Sofa.PythonScriptController) :

    def getFrameNames(self):
        return sorted(sceneCommon.controllableFrames.keys())

    def addController(self, name, frame1, frame2, mask):
        # TODO check if the requested controller already exists !
        if 1 in mask[0:3] and not 1 in mask[3:6]: # translation
            sceneCommon.frameControllers[name] = Anatomy.Constraint.RigidTransformation(name, sceneCommon.controllableFrames[frame1], sceneCommon.controllableFrames[frame2], mask, compliance=1e-10, isCompliance=True, progressive=True)
            sceneCommon.frameControllers[name].progressiveTarget.step = SofaPython.units.length_from_SI(0.01)
            sceneCommon.frameControllers[name].progressiveTarget.tolerance = SofaPython.units.length_from_SI(0.001)
        elif 1 in mask[3:6] and not 1 in mask[0:3]: # rotation
            sceneCommon.frameControllers[name] = Anatomy.Constraint.RigidRigidRelativeRotation(name, sceneCommon.controllableFrames[frame1], sceneCommon.controllableFrames[frame2], mask, compliance=1e-10, isCompliance=True, progressive=True)
            sceneCommon.frameControllers[name].progressiveTarget.step = math.radians(1)
            sceneCommon.frameControllers[name].progressiveTarget.tolerance = math.radians(5)
        else:
            piper.app.logWarning("controller: {0} - trying to control both translation and rotation, mask: {1} - ignored".format(name, mask))
            return False
        sceneCommon.frameControllers[name].frame1Name = frame1
        sceneCommon.frameControllers[name].frame2Name = frame2
        return True

    def removeController(self, name):
        if not name in sceneCommon.frameControllers:
            piper.app.logWarning("Frame {0} not controlled - not removed".format(name))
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

class DisplayQmlInteractor(Sofa.PythonScriptController) :

    def setShowBonesRigids(self, show):
        for bone in sceneCommon.scene.rigids.values():
            bone.dofs.showObject = show

    def setShowSofTissueAffines(self, show):
        if "dofAffine" in sceneCommon.scene.nodes and not sceneCommon.scene.nodes["dofAffine"] is None:
            sceneCommon.scene.nodes["dofAffine"].getObject("dofs").showObject = show

    def setShowEmbeddingHexa(self, show):
        if "VisuHexa" in sceneCommon.scene.nodes:
            sceneCommon.scene.nodes["VisuHexa"].activated = show

    def setShowAnatomicalFrames(self, show):
        for name,frame in sceneCommon.controllableFrames.items():
            if "A_" in name:
                frame.dofs.showObject = show

    def setShowWorldFrames(self, show):
        for name,frame in sceneCommon.controllableFrames.items():
            if "W_" in name:
                frame.dofs.showObject = show

    def setShowJointsOffset(self, show):
        for joint in sceneCommon.scene.joints.values():
            joint.node.getParents()[0].getObject("dofs").showObject = show
            joint.node.getParents()[1].getObject("dofs").showObject = show


    def setShowGaussPoint(self, show):
        for behavior in sceneCommon.scene.behaviors.values():
            behavior.sampler.showSamples = show

    def setShowBones(self, show):
        for bone in sceneCommon.scene.rigids.values():
            for visual in bone.visuals.values():
                visual.node.activated = show

    def setShowSkin(self, show):
        for solid in sceneCommon.model.solidsByTag["skin"]:
            for visual in sceneCommon.scene.visuals[solid.id].values():
                visual.node.activated = show

    def setShowSlidingContact(self, show):
        for slidingContact in sceneCommon.scene.slidingContacts.values():
            slidingContact.node.getObject("visualStyle").displayFlags="showMapping" if show else "hideMapping"

class TargetQmlInteractor(Sofa.PythonScriptController) :
    def save(self, targetJointsAll=False, targetUserDefined=False):
        piper.sofa.project().target().clear()
        nbSavedTargets = 0

        if targetUserDefined:
            # fixed bones
            piper.sofa.project().target().clear()
            for boneName, bone in sceneCommon.scene.rigids.iteritems():
                if not bone.fixedConstraint is None:
                    print "fixed bone",boneName
                    target = piper.hbm.FixedBoneTarget()
                    target.setName("fixed_"+boneName)
                    target.bone = boneName
                    piper.sofa.project().target().fixedBone.append(target)
                    nbSavedTargets += 1
            # joints
            piper.sofa.project().target().joint.clear()
            for jointName,controller in sceneCommon.jointControllers.iteritems():
                print "joint",jointName
                target = piper.hbm.JointTarget()
                target.lengthUnit = piper.sofa.project().model().metadata().lengthUnit()
                target.setName(jointName)
                target.joint=jointName
                dofValue = dict()
                targetIndex=0
                for dofIndex,dof in enumerate(sceneCommon.scene.joints[jointName].mask):
                    if not dof:
                        dofValue[dofIndex]=controller.progressiveTarget.target[targetIndex][0]
                        targetIndex+=1
                target.setValue(piper.hbm.RigidTransformationTargetValueCont(dofValue))
                piper.sofa.project().target().joint.append(target)
                nbSavedTargets += 1
            # frames
            piper.sofa.project().target().frameToFrame.clear()
            for frameToFrameName,controller in sceneCommon.frameControllers.iteritems():
                print "frameToFrame", frameToFrameName
                target = piper.hbm.FrameToFrameTarget()
                target.lengthUnit = piper.sofa.project().model().metadata().lengthUnit()
                target.setName(frameToFrameName)
                target.frameSource = controller.frame1Name
                target.frameTarget = controller.frame2Name
                dofValue = dict()
                targetIndex=0
                for dofIndex,dof in enumerate(controller.mask):
                    if dof:
                        dofValue[dofIndex]=controller.progressiveTarget.target[targetIndex][0]
                        targetIndex+=1
                target.setValue(piper.hbm.RigidTransformationTargetValueCont(dofValue))
                piper.sofa.project().target().frameToFrame.append(target)
                nbSavedTargets += 1
        if targetJointsAll:
            for name, joint in sceneCommon.scene.joints.iteritems():
                target = piper.hbm.JointTarget()
                target.lengthUnit = piper.sofa.project().model().metadata().lengthUnit()
                target.setName(name)
                target.joint=name
                dofValue = dict()
                for index,dof in enumerate(joint.mask):
                    if not dof:
                        dofValue[index]=joint.dofs.position[0][index]
                target.setValue(piper.hbm.RigidTransformationTargetValueCont(dofValue))
                piper.sofa.project().target().joint.append(target)
                nbSavedTargets += 1
        piper.app.logInfo("Saved {0} targets".format(nbSavedTargets))


