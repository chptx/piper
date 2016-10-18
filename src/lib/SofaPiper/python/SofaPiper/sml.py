import Sofa

import piper.app
import piper.hbm
import piper.sofa

import piper.anatomyDB

import SofaPython.units
import SofaPython.sml

class Model(SofaPython.sml.Model):

    def __init__(self):
        SofaPython.sml.Model.__init__(self)
        self.name="piper"
        hbmModel = piper.sofa.project().model()
        self.units["length"] = piper.hbm.unitToStr(hbmModel.metadata().lengthUnit())
        # create solids from piper entities
        isSkinMultiEntities = False
        # if skin is defined in multiple entities, group them in body, left/right arms and left/right legs
        skinEntitiesByRegion = {"Skin_of_head":[], "Skin_of_body_proper":[], "Skin_of_left_free_upper_limb": [], "Skin_of_right_free_upper_limb": [], "Skin_of_left_free_lower_limb": [], "Skin_of_right_free_lower_limb": [] }
        for entityName in hbmModel.metadata().entities().keys():
            if piper.anatomyDB.isEntitySubClassOf(entityName,"Skin") and not piper.anatomyDB.isSynonymOf("Skin", entityName):
                isSkinMultiEntities = True
                for region in skinEntitiesByRegion.keys():
                    if piper.anatomyDB.isSynonymOf(entityName, region) or piper.anatomyDB.isEntityPartOf(entityName, region, True):
                        skinEntitiesByRegion[region].append(entityName)
                continue
            if not piper.anatomyDB.exists(entityName):
                piper.app.logDebug("Unknown entity {0} - ignored".format(entityName))
                continue
            entity = hbmModel.metadata().entity(entityName)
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
            if piper.anatomyDB.isEntitySubClassOf(entity.name(),"Bone"):
                if not len(entity.get_groupElement2D())+len(entity.get_groupElement3D())>0 :
                    piper.app.logWarning("no 2D or 3D element in bone "+entity.name()+" - ignored")
                else:
                    solid.tags.add("bone")
                    rigidInfo = piper.sofa.generateRigid(hbmModel, entity.name(), SofaPython.units.density_from_SI(1000.))
                    solid.mass = rigidInfo[0]
                    solid.com = rigidInfo[1:4]
                    solid.inertia = rigidInfo[11:18]
            elif piper.anatomyDB.isEntitySubClassOf(entity.name(),"Articular_capsule"):
                if not len(entity.get_groupElement2D())+len(entity.get_groupElement3D())>0 :
                    piper.app.logWarning("no 2D or 3D element in articular capsule "+entity.name()+" - ignored")
                else:
                    solid.tags.add("ligament")
            elif piper.anatomyDB.isSynonymOf("Skin", entity.name()):
                solid.tags.add("skin")
                # solid.meshAttributes[mesh.id].collision = False # TODO optimization | modify oglmodel create so that it loads mesh using meshLoader...
            else:
                piper.app.logWarning("Unknownn entity: "+entity.name()+" - ignored")
            self.solids[solid.id] = solid

        if isSkinMultiEntities:
            for region, piperEntities in skinEntitiesByRegion.iteritems():
                solid = SofaPython.sml.Model.Solid()
                solid.id = piper.anatomyDB.getReferenceName(region)
                solid.name = piper.anatomyDB.getReferenceName(region)
                solid.position = [0,0,0,0,0,0,1]
                solid.tags.add("skin")
                for meshName in piperEntities:
                    # sml.Mesh
                    mesh = SofaPython.sml.Model.Mesh()
                    mesh.format = "piper"
                    mesh.id = meshName+"_mesh"
                    mesh.name = meshName
                    mesh.source = meshName
                    self.meshes[mesh.id] = mesh
                    solid.addMesh(mesh)
                self.solids[solid.id] = solid
            piper.app.logDebug("Simulated skin defined in body parts: {0}".format(skinEntitiesByRegion))
        else:
            piper.app.logDebug("Simulated skin defined in a single Skin entity")

        # create joints from piper entities joints
        for entityJoint in hbmModel.metadata().joints().values():
            print "Joint: ", entityJoint.name()
            joint = SofaPython.sml.Model.JointGeneric()
            joint.id = entityJoint.name()
            joint.name = entityJoint.name()
            # more precise warning message
            if not piper.anatomyDB.exists(entityJoint.getEntity1()) or not piper.anatomyDB.isBone(entityJoint.getEntity1()):
                piper.app.logWarning("unknown bone entity {0} in joint {1} - ignored".format(entityJoint.getEntity1(), entityJoint.name()))
                continue
            if not piper.anatomyDB.exists(entityJoint.getEntity2()) or not piper.anatomyDB.isBone(entityJoint.getEntity2()):
                piper.app.logWarning("unknown bone entity {0} in joint {1} - ignored".format(entityJoint.getEntity2(), entityJoint.name()))
                continue
            if not (piper.anatomyDB.getReferenceName(entityJoint.getEntity1()) in self.solids and piper.anatomyDB.getReferenceName(entityJoint.getEntity2()) in self.solids):
                piper.app.logWarning("missing entity in joint {0} - ignored".format(entityJoint.name()))
                continue
            joint.solids[0] = self.solids[piper.anatomyDB.getReferenceName(entityJoint.getEntity1())]
            joint.solids[1] = self.solids[piper.anatomyDB.getReferenceName(entityJoint.getEntity2())]

            joint.offsets[0] = SofaPython.sml.Model.Offset()
            joint.offsets[0].name = entityJoint.name()+"_"+entityJoint.getEntity1()
            joint.offsets[0].value = list(hbmModel.fem().getFrameOriginVec(entityJoint.getEntity1FrameId()) + hbmModel.fem().getFrameOrientationVec(entityJoint.getEntity1FrameId()))
            joint.offsets[1] = SofaPython.sml.Model.Offset()
            joint.offsets[1].name = entityJoint.name()+"_"+entityJoint.getEntity2()
            joint.offsets[1].value = list(hbmModel.fem().getFrameOriginVec(entityJoint.getEntity2FrameId()) + hbmModel.fem().getFrameOrientationVec(entityJoint.getEntity2FrameId()))
            for index,isDof in enumerate(entityJoint.getDofVec()):
                if isDof:
                    dof = SofaPython.sml.Model.Dof()
                    dof.index = index
                    joint.dofs.append(dof)
            if entityJoint.getConstrainedDofType() == piper.hbm.EntityJoint.ConstrainedDofType_SOFT:
                joint.tags.add("soft")
            self.genericJoints[joint.id]=joint

        # create contacts from piper entities contact
        for entityContact in hbmModel.metadata().contacts().values():
            print "Contact: ", entityContact.name(), entityContact.typeStr()
            if not ( piper.anatomyDB.getReferenceName(entityContact.entity1()) in self.solids and piper.anatomyDB.getReferenceName(entityContact.entity2()) in self.solids ):
                piper.app.logWarning("missing entity in contact " + entityContact.name() + " - ignored")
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
                piper.app.logWarning("unknown contact type "+ entityContact.typeStr() + " in contact " + entityContact.name() + " - ignored")
                continue
            # contact with entity1
            contact.surfaces[0] = SofaPython.sml.Model.Surface()
            contact.surfaces[0].solid = self.solids[piper.anatomyDB.getReferenceName(entityContact.entity1())]
            contact.surfaces[0].mesh = contact.surfaces[0].solid.mesh[0]
            if entityContact.group1() != piper.hbm.ID_UNDEFINED:
                groupName = "contact_"+entityContact.name()+"_"+entityContact.entity1()
                contact.surfaces[0].group = groupName
                # create a group in the entity mesh to represent the contact surface
                meshGroup = SofaPython.sml.Model.Mesh.Group()
                meshGroup.index = piper.sofa.getEntityNodesIndex(entityContact.entity1(), entityContact.group1())
                contact.surfaces[0].mesh.group[groupName] = meshGroup
            # contact with entity2
            contact.surfaces[1] = SofaPython.sml.Model.Surface()
            contact.surfaces[1].solid = self.solids[piper.anatomyDB.getReferenceName(entityContact.entity2())]
            contact.surfaces[1].mesh = contact.surfaces[1].solid.mesh[0]
            if entityContact.group2() != piper.hbm.ID_UNDEFINED:
                groupName = "contact_"+entityContact.name()+"_"+entityContact.entity2()
                contact.surfaces[1].group = groupName
                # create a group in the entity mesh to represent the contact surface
                meshGroup = SofaPython.sml.Model.Mesh.Group()
                meshGroup.index = piper.sofa.getEntityNodesIndex(entityContact.entity2(), entityContact.group2())
                contact.surfaces[1].mesh.group[groupName] = meshGroup

            self.surfaceLinks[contact.id]=contact

        # create collision between bones for bones anatomically involved in the same joint
        if piper.sofa.project().moduleParameter().getBool("PhysPosi","boneCollision"):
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
                piper.app.logInfo("{0} bone collisions".format(len(boneCollisions)))
                piper.app.logDebug(', '.join(boneCollisions))
            else :
                piper.app.logInfo("No bone collision")

#        if not "skin" in self.solidsByTag:
#            piper.app.logWarning("The model does not have a skin")

