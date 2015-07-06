import Sofa

import piper.common
import piper.hbm
import piper.sofa

import SofaPython.units
import SofaPython.sml
import SofaPiper.catalog

class Model(SofaPython.sml.Model):

    def __init__(self):
        SofaPython.sml.Model.__init__(self)
        self.name="piper"
        hbmModel = piper.common.Context.instance().model()
        # create solids from piper entities
        for entityName in hbmModel.metadata().entities().keys():
            entity = hbmModel.metadata().entity(entityName)
            print "Entity:", entity.name()
            # sml.Mesh
            mesh = SofaPython.sml.Model.Mesh()
            mesh.format = "piper"
            mesh.id = entity.name()+"_mesh"
            mesh.name = entity.name()
            mesh.source = entity.name()
            self.meshes[entity.name()] = mesh
            # sml.Solid
            solid = SofaPython.sml.Model.Solid()
            solid.id = entity.name()
            solid.name = entity.name()
            solid.position = [0,0,0,0,0,0,1]
            solid.addMesh(mesh)
            if entity.name() in SofaPiper.catalog.bones:
                if not len(entity.groupElement2D)>0:
                    piper.common.logWarning("no 2D element in bone "+entity.name()+" - ignored")
                else:
                    solid.tags.add("bone")
                    rigidInfo = piper.sofa.generateRigid(hbmModel, entity.name(), SofaPython.units.density_from_SI(1000.))
                    solid.mass = rigidInfo[0]
                    solid.com = rigidInfo[1:4]
                    solid.inertia = rigidInfo[11:18]
            elif "Skin" in entity.name() or "skin" in entity.name() :
                solid.tags.add("skin")
            self.solids[entity.name()] = solid

        # create joints from piper entities joints
        for entityJoint in hbmModel.metadata().joints().values():
            print "Joint: ", entityJoint.name()
            joint = SofaPython.sml.Model.JointGeneric()
            joint.id = entityJoint.name()
            joint.name = entityJoint.name()
            # more precise warning message
            if not (entityJoint.getEntity1() in self.solids and "bone" in self.solids[entityJoint.getEntity1()].tags
                and entityJoint.getEntity2() in self.solids and "bone" in self.solids[entityJoint.getEntity2()].tags ):
                piper.common.logWarning("missing bone entity in joint " + entityJoint.name() + " - ignored")
                continue
            joint.solids[0] = self.solids[entityJoint.getEntity1()]
            joint.solids[1] = self.solids[entityJoint.getEntity2()]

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

        self.updateTag()
