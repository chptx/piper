import Sofa

import piper.common
import piper.hbm
import piper.sofa

import piper.anatomyDB

import SofaPython.units
import SofaPython.sml

class Model(SofaPython.sml.Model):

    def __init__(self):
        SofaPython.sml.Model.__init__(self)
        self.name="piper"
        hbmModel = piper.common.Context.instance().model()
        self.units["length"] = hbmModel.metadata().lengthUnit()
        # create solids from piper entities
        for entityName in hbmModel.metadata().entities().keys():
            entity = hbmModel.metadata().entity(entityName)
            if not piper.anatomyDB.exists(entity.name()):
                continue
            print "Entity:", entity.name()
            # sml.Mesh
            mesh = SofaPython.sml.Model.Mesh()
            mesh.format = "piper"
            mesh.id = entity.name()+"_mesh"
            mesh.name = entity.name()
            mesh.source = entity.name()
            self.meshes[mesh.id] = mesh
            # sml.Solid
            solid = SofaPython.sml.Model.Solid()
            solid.id = piper.anatomyDB.getReferenceName(entity.name())
            solid.name = entity.name()
            solid.position = [0,0,0,0,0,0,1]
            solid.addMesh(mesh)
            if piper.anatomyDB.isBone(entity.name()):
                if not len(entity.groupElement2D)+len(entity.groupElement3D)>0 :
                    piper.common.logWarning("no 2D or 3D element in bone "+entity.name()+" - ignored")
                else:
                    solid.tags.add("bone")
                    rigidInfo = piper.sofa.generateRigid(hbmModel, entity.name(), SofaPython.units.density_from_SI(1000.))
                    solid.mass = rigidInfo[0]
                    solid.com = rigidInfo[1:4]
                    solid.inertia = rigidInfo[11:18]
            elif "Skin" in entity.name() or "skin" in entity.name() :
                solid.tags.add("skin")
            self.solids[solid.id] = solid

        # create joints from piper entities joints
        for entityJoint in hbmModel.metadata().joints().values():
            print "Joint: ", entityJoint.name()
            joint = SofaPython.sml.Model.JointGeneric()
            joint.id = entityJoint.name()
            joint.name = entityJoint.name()
            # more precise warning message
            if not piper.anatomyDB.exists(entityJoint.getEntity1()) or not piper.anatomyDB.isBone(entityJoint.getEntity1()):
                piper.common.logWarning("unknown bone entity {0} in joint {1} - ignored".format(entityJoint.getEntity1(), entityJoint.name()))
                continue
            if not piper.anatomyDB.exists(entityJoint.getEntity2()) or not piper.anatomyDB.isBone(entityJoint.getEntity2()):
                piper.common.logWarning("unknown bone entity {0} in joint {1} - ignored".format(entityJoint.getEntity2(), entityJoint.name()))
                continue

            if not piper.anatomyDB.getReferenceName(entityJoint.getEntity1()) in self.solids:
                piper.common.logWarning("bone entity {0} is missing from model in joint {1} - ignored".format(entityJoint.getEntity1(), entityJoint.name()))
                continue
            if not piper.anatomyDB.getReferenceName(entityJoint.getEntity2()) in self.solids :
                piper.common.logWarning("bone entity {0} is missing from model in joint {1} - ignored".format(entityJoint.getEntity1(), entityJoint.name()))
                continue
            joint.solids[0] = self.solids[piper.anatomyDB.getReferenceName(entityJoint.getEntity1())]
            joint.solids[1] = self.solids[piper.anatomyDB.getReferenceName(entityJoint.getEntity2())]

            joint.offsets[0] = SofaPython.sml.Model.Offset()
            joint.offsets[0].name = entityJoint.name()+"_"+entityJoint.getEntity1()
            joint.offsets[0].value = hbmModel.fem().getFrameOriginVec(entityJoint.getEntity1FrameId()) + hbmModel.fem().getFrameOrientationVec(entityJoint.getEntity1FrameId())
            joint.offsets[1] = SofaPython.sml.Model.Offset()
            joint.offsets[1].name = entityJoint.name()+"_"+entityJoint.getEntity2()
            joint.offsets[1].value = hbmModel.fem().getFrameOriginVec(entityJoint.getEntity2FrameId()) + hbmModel.fem().getFrameOrientationVec(entityJoint.getEntity2FrameId())
            for index,isDof in enumerate(entityJoint.getDofVec()):
                if isDof:
                    dof = SofaPython.sml.Model.Dof()
                    dof.index = index
                    joint.dofs.append(dof)
            self.genericJoints[joint.id]=joint

        # create contacts from piper entities contact
        for entityContact in hbmModel.metadata().contacts().values():
            print "Contact: ", entityContact.name(), entityContact.typeStr()

            if not ( entityContact.entity1() in self.solids and entityContact.entity2() in self.solids ):
                    piper.common.logWarning("missing entity in contact " + entityContact.name() + " - ignored")
                    continue
            # add a surfaceLink to represent the contact
            contact = SofaPython.sml.Model.SurfaceLink()
            contact.id = entityContact.name()
            contact.name = entityContact.name()
            if (entityContact.typeStr()=="ATTACHED"):
                contact.tags.add("attached")
            elif (entityContact.typeStr()=="SLIDING"):
                contact.tags.add("sliding")
            else:
                piper.common.logWarning("unknown contact type "+ entityContact.typeStr() + " in contact " + entityContact.name() + " - ignored")
                continue
            # contact with entity1
            contact.surfaces[0] = SofaPython.sml.Model.Surface()
            contact.surfaces[0].solid = self.solids[entityContact.entity1()]
            contact.surfaces[0].mesh = self.meshes[entityContact.entity1()]
            groupName = "contact_"+entityContact.name()+"_"+entityContact.entity1()
            contact.surfaces[0].group = groupName
            # create a group in the entity mesh to represent the contact surface
            meshGroup = SofaPython.sml.Model.Mesh.Group()
            meshGroup.index = piper.sofa.getEntityNodesIndex(entityContact.entity1(), entityContact.group1())
            contact.surfaces[0].mesh.group[groupName] = meshGroup
            # contact with entity2
            contact.surfaces[1] = SofaPython.sml.Model.Surface()
            contact.surfaces[1].solid = self.solids[entityContact.entity2()]
            contact.surfaces[1].mesh = self.meshes[entityContact.entity2()]
            groupName = "contact_"+entityContact.name()+"_"+entityContact.entity2()
            contact.surfaces[1].group = groupName
            # create a group in the entity mesh to represent the contact surface
            meshGroup = SofaPython.sml.Model.Mesh.Group()
            meshGroup.index = piper.sofa.getEntityNodesIndex(entityContact.entity2(), entityContact.group2())
            contact.surfaces[1].mesh.group[groupName] = meshGroup

            self.surfaceLinks[contact.id]=contact

        # create collision between bones for bones anatomically involved in the same joint
        if piper.common.Context.instance().moduleParameter().getBool("PhysPosi","boneCollision"):
            boneCollisions = list()
            for joint in piper.anatomyDB.getJointList():
                bones = piper.anatomyDB.getSubPartOfList(joint, "Bone")
                if len(bones) != 2:
                    continue
                # look for bones in the current model, also look for partOf
                boneSolid0=None
                if bones[0] in self.solids:
                    boneSolid0 = self.solids[bones[0]]
                else:
                    for bone in piper.anatomyDB.getPartOfList(bones[0], "Bone"):
                        if bone in self.solids:
                            boneSolid0 = self.solids[bone]
                boneSolid1=None
                if bones[1] in self.solids:
                    boneSolid1 = self.solids[bones[1]]
                else:
                    for bone in piper.anatomyDB.getPartOfList(bones[1], "Bone"):
                        if bone in self.solids:
                            boneSolid1 = self.solids[bone]

                if not boneSolid0 is None and not boneSolid1 is None and not boneSolid0 is boneSolid1:
                    contact = SofaPython.sml.Model.SurfaceLink()
                    contact.id = "collision__{0}__{1}".format(bones[0], bones[1])
                    contact.name = contact.id
                    contact.tags.add("collision")
                    # contact with bone[0]
                    contact.surfaces[0] = SofaPython.sml.Model.Surface()
                    contact.surfaces[0].solid = boneSolid0
                    contact.surfaces[0].mesh = contact.surfaces[0].solid.mesh[0]
                    # contact with bone[1]
                    contact.surfaces[1] = SofaPython.sml.Model.Surface()
                    contact.surfaces[1].solid = boneSolid1
                    contact.surfaces[1].mesh = contact.surfaces[1].solid.mesh[0]
                    self.surfaceLinks[contact.id]=contact
                    boneCollisions.append("{0}/{1} ({2})".format(contact.surfaces[0].solid.name, contact.surfaces[1].solid.name, joint))
            if len(boneCollisions):
                piper.common.logInfo("Bone collisions: "+', '.join(boneCollisions))
            else :
                piper.common.logInfo("No bone collision")

        self.updateTag()
