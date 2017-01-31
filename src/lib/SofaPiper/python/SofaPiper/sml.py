import Sofa

import piper.app
import piper.hbm
import piper.sofa

import piper.anatomyDB

import SofaPython.units
import SofaPython.sml

class Model(SofaPython.sml.Model):

    # skin solids to be created if possible: head, body, left/right arms and left/right legs
    skinSolids = {"Skin_of_head", "Skin_of_body_proper", "Skin_of_left_free_upper_limb", "Skin_of_right_free_upper_limb", "Skin_of_left_free_lower_limb", "Skin_of_right_free_lower_limb"}

    # entities in these regions are attached to several skin entities
    boundaryRegionToSkinSolids = {
        "Neck":        ["Skin_of_body_proper", "Skin_of_head"],
        "Left_arm":    ["Skin_of_body_proper", "Skin_of_left_free_upper_limb"],
        "Left_pectoral_girdle" : ["Skin_of_body_proper"],
        "Right_arm":   ["Skin_of_body_proper", "Skin_of_right_free_upper_limb"],
        "Right_pectoral_girdle" : ["Skin_of_body_proper"],
        "Left_thigh":  ["Skin_of_body_proper", "Skin_of_left_free_lower_limb"],
        "Right_thigh": ["Skin_of_body_proper", "Skin_of_right_free_lower_limb"] }

    def __init__(self):
        SofaPython.sml.Model.__init__(self)
        self.name="piper"
        hbmModel = piper.sofa.project().model()
        self.units["length"] = piper.hbm.unitToStr(hbmModel.metadata().lengthUnit())
        # Get these metadata from the GenericMetadata, if any
        self.articularCapsuleBoneMetadata = dict()
        for name, metadata in hbmModel.metadata().genericmetadatas().iteritems() :
            if "articular_capsule" in name:
                self.articularCapsuleBoneMetadata[name] = metadata
        # create solids from piper entities
        self.isSkinMultiEntities = False
        # gather model entities into skin solids
        skinSolidToEntities = {}
        for skinSolid in self.skinSolids :
            skinSolidToEntities[skinSolid] = []
        for entityName in hbmModel.metadata().entities().keys():
            if piper.anatomyDB.isEntitySubClassOf(entityName, "Skin") and not piper.anatomyDB.isSynonymOf("Skin", entityName):
                self.isSkinMultiEntities = True
                for skinSolid in skinSolidToEntities.iterkeys() :
                    if piper.anatomyDB.isSynonymOf(entityName, skinSolid) or piper.anatomyDB.isEntityPartOf(entityName, skinSolid, True):
                        skinSolidToEntities[skinSolid].append(entityName)
                continue
            if not piper.anatomyDB.exists(entityName) and not "ligament" in entityName and not "capsule" in entityName:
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
            solid.id = piper.anatomyDB.getReferenceName(entity.name()) if piper.anatomyDB.exists(entityName) else entity.name()
            solid.name = entity.name()
            solid.position = [0,0,0,0,0,0,1]
            solid.addMesh(mesh)
            if piper.anatomyDB.isEntitySubClassOf(entity.name(),"Bone"):
                if not len(entity.get_groupElement2D())+len(entity.get_groupElement3D())>0 :
                    piper.app.logWarning("no 2D or 3D element in bone "+entity.name()+" - ignored")
                else:
                    solid.tags.add("bone")
                    for name,metadata in self.articularCapsuleBoneMetadata.iteritems():
                        if solid.name in name:
                            nodeIds = metadata.getNodeIdVec(hbmModel.fem())
                            nodeIdToIndex = entity.getEnvelopNodesToIndexMap(hbmModel.fem())
                            group = SofaPython.sml.Model.Mesh.Group()
                            for id in nodeIds:
                                if not id in nodeIdToIndex:
                                    piper.app.logWarning("no node {0} in entity {1} as requested by {2} - ignored".format(id, solid.name, name))
                                    continue
                                group.index.append(nodeIdToIndex[id])
                            group.tags.add("capsule")
                            group.tags.add("toBePainted")
                            mesh.group[name] = group

            elif piper.anatomyDB.isEntitySubClassOf(entity.name(),"Articular_capsule"):
                if not len(entity.get_groupElement2D())+len(entity.get_groupElement3D())>0 :
                    piper.app.logWarning("no 2D or 3D element in articular capsule "+entity.name()+" - ignored")
                else:
                    solid.tags.add("ligament")
            elif "ligament" in entityName: # TODO enrich anatomyDB
                if not len(entity.get_groupElement2D())+len(entity.get_groupElement3D())>0 :
                    piper.app.logWarning("no 2D or 3D element in ligament "+entity.name()+" - ignored")
                else:
                    solid.tags.add("ligament")
            elif "capsule" in entityName: # TODO enrich anatomyDB
                if not len(entity.get_groupElement2D())>0:
                    piper.app.logWarning("no 2D element in capsule "+entity.name()+" - ignored")
                else:
                    solid.tags.add("capsule")
            elif piper.anatomyDB.isSynonymOf("Skin", entity.name()):
                solid.tags.add("skin")
                # solid.meshAttributes[mesh.id].collision = False # TODO optimization | modify oglmodel create so that it loads mesh using meshLoader...
            else:
                piper.app.logWarning("Unknownn entity: "+entity.name()+" - ignored")
                continue
            piper.app.logDebug("Add simulated "+solid.name)
            self.solids[solid.id] = solid

        if self.isSkinMultiEntities:
            for region, piperEntities in skinSolidToEntities.iteritems():
                if (not len(piperEntities)):
                    piper.app.logWarning("No skin entity defined for region {0}".format(region))
                    continue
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
            piper.app.logDebug("Simulated skin defined in body parts: {0}".format(skinSolidToEntities))
        else:
            piper.app.logDebug("Simulated skin defined in a single Skin entity")

        if self.isSkinMultiEntities:
            # attach the inner entities (bones...) to the flesh (the inside of the skin)
            # smallest skin region for each skin solid
            regionToSkin = {}
            for skinSolid in self.skinSolids :
                regionToSkin[piper.anatomyDB.getPartOfSubClassList(skinSolid, "Region")[0]] = skinSolid
            # gather solids without region, attach them to all skin solids
            solidsWithoutRegion = []
            # set to compute set intersection
            boundaryRegionToSkinSolidsSet = set(self.boundaryRegionToSkinSolids.keys())
            skinRegionSet = set(regionToSkin.keys())
            for solid in self.solids.itervalues() :
                if "skin" in solid.tags :
                    continue
                # find solid region
                solidRegions = []
                if piper.anatomyDB.exists(solid.id):
                    solidRegions = piper.anatomyDB.getPartOfSubClassList(solid.id, "Region", True)
                solidboundaryRegionToSkinSolids = set(solidRegions) & boundaryRegionToSkinSolidsSet
                if len(solidboundaryRegionToSkinSolids) > 0:
                    for region in solidboundaryRegionToSkinSolids:
                        for skinSolidName in self.boundaryRegionToSkinSolids[region] :
                            if not skinSolidName in self.solids:
                                piper.app.logWarning("Missing skin entity {0} - {1} cannot be attached to it".format(skinSolidName, solid.name))
                                continue
                            skinSolid = self.solids[skinSolidName]
                            contact = SofaPython.sml.Model.SurfaceLink()
                            contact.id = solid.id+"_to_"+skinSolid.id
                            contact.name = contact.id
                            contact.tags.add("attached")
                            contact.surfaces[0] = SofaPython.sml.Model.Surface()
                            contact.surfaces[0].solid = solid
                            contact.surfaces[0].group = "surface"
                            contact.surfaces[1] = SofaPython.sml.Model.Surface()
                            contact.surfaces[1].solid = skinSolid
                            self.surfaceLinks[contact.id]=contact
                else :
                    solidSkinRegion = set(solidRegions) & skinRegionSet
                    if 0 == len(solidSkinRegion) :
                        solidsWithoutRegion.append(solid)
                        continue
                    for region in solidSkinRegion:
                        skinSolidName = regionToSkin[region]
                        if not skinSolidName in self.solids:
                            piper.app.logWarning("Missing skin entity {0} - {1} cannot be attached to it".format(skinSolidName, solid.name))
                            continue
                        skinSolid = self.solids[skinSolidName]
                        contact = SofaPython.sml.Model.SurfaceLink()
                        contact.id = solid.id+"_to_"+skinSolid.id
                        contact.name = contact.id
                        contact.tags.add("attached")
                        contact.surfaces[0] = SofaPython.sml.Model.Surface()
                        contact.surfaces[0].solid = solid
                        contact.surfaces[0].group = "surface"
                        contact.surfaces[1] = SofaPython.sml.Model.Surface()
                        contact.surfaces[1].solid = skinSolid
                        self.surfaceLinks[contact.id]=contact

            for solid in solidsWithoutRegion :
                piper.app.logWarning("Entity {0} attached to all possible flesh".format(solid.name))
                for skinSolidName in self.skinSolids :
                    if not skinSolidName in self.solids:
                        continue
                    skinSolid = self.solids[skinSolidName]
                    contact = SofaPython.sml.Model.SurfaceLink()
                    contact.id = solid.id+"_to_"+skinSolid.id
                    contact.name = contact.id
                    contact.tags.add("attached")
                    contact.surfaces[0] = SofaPython.sml.Model.Surface()
                    contact.surfaces[0].solid = solid
                    contact.surfaces[0].group = "surface"
                    contact.surfaces[1] = SofaPython.sml.Model.Surface()
                    contact.surfaces[1].solid = skinSolid
                    self.surfaceLinks[contact.id]=contact

        # ligament / bone collisions
        for ligament in self.getSolidsByTags({"ligament"}):
            if ligament.name == "Left_lateral_collateral_ligament_femur":
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = "collision__{0}__{1}".format(capsule.id,"Left_femur")
                contact.name = contact.id
                contact.tags.add("collision")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].mesh = contact.surfaces[0].solid.mesh[0]
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Left_femur"]
                contact.surfaces[1].mesh = contact.surfaces[1].solid.mesh[0]
                self.surfaceLinks[contact.id]=contact
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = "collision__{0}__{1}".format(capsule.id,"Left_fibula")
                contact.name = contact.id
                contact.tags.add("collision")
                contact.tags.add("ignoreInitialPenetration")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].mesh = contact.surfaces[0].solid.mesh[0]
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Left_fibula"]
                contact.surfaces[1].mesh = contact.surfaces[1].solid.mesh[0]
                self.surfaceLinks[contact.id]=contact

        # attach articular capsules to their bones on closing + collisions
        for capsule in self.getSolidsByTags({"capsule"}):
            if capsule.name == "Articular_capsule_of_right_knee_joint":
                # capsule attached to bones
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = capsule.id+"_to_Right_femur"
                contact.name = contact.id
                contact.tags.add("attached")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].group = "closing"
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Right_femur"]
                self.surfaceLinks[contact.id]=contact
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = capsule.id+"_to_Right_tibia"
                contact.name = contact.id
                contact.tags.add("attached")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].group = "closing"
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Right_tibia"]
                self.surfaceLinks[contact.id]=contact
                # capsule does not penetrate bones
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = "collision__{0}__{1}".format(capsule.id,"Right_femur")
                contact.name = contact.id
                contact.tags.add("collision")
                contact.tags.add("ignoreInitialPenetration")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].mesh = contact.surfaces[0].solid.mesh[0]
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Right_femur"]
                contact.surfaces[1].mesh = contact.surfaces[1].solid.mesh[0]
                self.surfaceLinks[contact.id]=contact
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = "collision__{0}__{1}".format(capsule.id,"Right_tibia")
                contact.name = contact.id
                contact.tags.add("collision")
                contact.tags.add("ignoreInitialPenetration")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].mesh = contact.surfaces[0].solid.mesh[0]
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Right_tibia"]
                contact.surfaces[1].mesh = contact.surfaces[1].solid.mesh[0]
                self.surfaceLinks[contact.id]=contact
            elif capsule.name == "Articular_capsule_of_left_knee_joint":
                # capsule attached to bones
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = capsule.id+"_to_Left_femur"
                contact.name = contact.id
                contact.tags.add("attached")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].group = "closing"
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Left_femur"]
                self.surfaceLinks[contact.id]=contact
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = capsule.id+"_to_Left_tibia"
                contact.name = contact.id
                contact.tags.add("attached")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].group = "closing"
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Left_tibia"]
                self.surfaceLinks[contact.id]=contact
                # capsule does not penetrate bones
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = "collision__{0}__{1}".format(capsule.id,"Left_femur")
                contact.name = contact.id
                contact.tags.add("collision")
                contact.tags.add("capsule")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].mesh = contact.surfaces[0].solid.mesh[0]
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Left_femur"]
                contact.surfaces[1].mesh = contact.surfaces[1].solid.mesh[0]
                self.surfaceLinks[contact.id]=contact
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = "collision__{0}__{1}".format(capsule.id,"Left_tibia")
                contact.name = contact.id
                contact.tags.add("collision")
                contact.tags.add("capsule")
                contact.surfaces[0] = SofaPython.sml.Model.Surface()
                contact.surfaces[0].solid = capsule
                contact.surfaces[0].mesh = contact.surfaces[0].solid.mesh[0]
                contact.surfaces[1] = SofaPython.sml.Model.Surface()
                contact.surfaces[1].solid = self.solids["Left_tibia"]
                contact.surfaces[1].mesh = contact.surfaces[1].solid.mesh[0]
                self.surfaceLinks[contact.id]=contact

        # create joints from piper entities joints
        for entityJoint in hbmModel.metadata().joints().values():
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
            entity1Name = piper.anatomyDB.getReferenceName(entityContact.entity1()) if piper.anatomyDB.exists(entityContact.entity1()) else entityContact.entity1()
            entity2Name = piper.anatomyDB.getReferenceName(entityContact.entity2()) if piper.anatomyDB.exists(entityContact.entity2()) else entityContact.entity2()
            if not ( entity1Name in self.solids and entity2Name in self.solids ):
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
            contact.surfaces[0].solid = self.solids[entity1Name]
            contact.surfaces[0].mesh = contact.surfaces[0].solid.mesh[0]
            if entityContact.group1() != piper.hbm.ID_UNDEFINED:
                groupName = "contact_"+entityContact.name()+"_"+entityContact.entity1()
                contact.surfaces[0].group = groupName
                # create a group in the entity mesh to represent the contact surface
                meshGroup = SofaPython.sml.Model.Mesh.Group()
                try:
                    meshGroup.index = piper.sofa.getEntityNodesIndex(entityContact.entity1(), entityContact.group1())
                except BaseException, e:
                    piper.app.logWarning(str(e)+" - ignored contact "+entityContact.name())
                    continue
                contact.surfaces[0].mesh.group[groupName] = meshGroup
            # contact with entity2
            contact.surfaces[1] = SofaPython.sml.Model.Surface()
            contact.surfaces[1].solid = self.solids[entity2Name]
            contact.surfaces[1].mesh = contact.surfaces[1].solid.mesh[0]
            if entityContact.group2() != piper.hbm.ID_UNDEFINED:
                groupName = "contact_"+entityContact.name()+"_"+entityContact.entity2()
                contact.surfaces[1].group = groupName
                # create a group in the entity mesh to represent the contact surface
                meshGroup = SofaPython.sml.Model.Mesh.Group()
                try:
                    meshGroup.index = piper.sofa.getEntityNodesIndex(entityContact.entity2(), entityContact.group2())
                except BaseException, e:
                    piper.app.logWarning(str(e)+" - ignored contact "+entityContact.name())
                    continue
                contact.surfaces[1].mesh.group[groupName] = meshGroup

            self.surfaceLinks[contact.id]=contact

    def addBoneCollision(self):
        # create collision between bones for bones anatomically involved in the same joint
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
                for bone in piper.anatomyDB.getPartOfSubClassList(bones[0], "Bone"):
                    if bone in self.solids:
                        boneSolid0 = self.solids[bone]
            boneSolid1=None
            if bones[1] in self.solids:
                boneSolid1 = self.solids[bones[1]]
            else:
                for bone in piper.anatomyDB.getPartOfSubClassList(bones[1], "Bone"):
                    if bone in self.solids:
                        boneSolid1 = self.solids[bone]

            if not boneSolid0 is None and not boneSolid1 is None and not boneSolid0 is boneSolid1:
                contact = SofaPython.sml.Model.SurfaceLink()
                contact.id = "collision__{0}__{1}".format(bones[0], bones[1])
                contact.name = contact.id
                contact.tags.add("collision")
                contact.tags.add("symmetric")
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
