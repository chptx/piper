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
        for entity in hbmModel.metadata().entities().values():
            print "Entity:", entity.name()
            # sml.Mesh
            mesh = SofaPython.sml.Model.Mesh()
            mesh.format = "piper"
            mesh.id = entity.name()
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
                solid.tags.add("bone")
                rigidInfo = piper.sofa.generateRigid(hbmModel, entity.name(), SofaPython.units.density_from_SI(1000.))
                print "generateRigid", rigidInfo
                solid.mass = rigidInfo[0]
                solid.com = rigidInfo[1:4]
                solid.inertia = rigidInfo[11:18]

            elif entity.name() == "Skin":
                solid.tags.add("skin")
            self.solids[entity.name()] = solid

        # create joints from piper entities joints
        for entityJoint in hbmModel.metadata().joints().values():
            print "Joint: ", entityJoint.name()
            joint = SofaPython.sml.Model.JointGeneric()
            joint.id = entityJoint.name()
            joint.name = entityJoint.name()
            if not (entityJoint.getEntity1() in self.solids and entityJoint.getEntity2() in self.solids):
                piper.common.logWarning("missing entity in joint " + entityJoint.name() + " - skipped")
                continue
            joint.solids[0] = self.solids[entityJoint.getEntity1()]
            joint.solids[1] = self.solids[entityJoint.getEntity2()]

            joint.offsets[0] = SofaPython.sml.Model.Offset()
            joint.offsets[0].value = hbmModel.fem().getFrameOriginVec(entityJoint.getEntity1FrameId()) + hbmModel.fem().getFrameOrientationVec(entityJoint.getEntity1FrameId())
            joint.offsets[1] = SofaPython.sml.Model.Offset()
            joint.offsets[1].value = hbmModel.fem().getFrameOriginVec(entityJoint.getEntity2FrameId()) + hbmModel.fem().getFrameOrientationVec(entityJoint.getEntity2FrameId())

            print "entity1 frame:", hbmModel.fem().getFrameOriginVec(entityJoint.getEntity1FrameId()), hbmModel.fem().getFrameOrientationVec(entityJoint.getEntity1FrameId())

            print "dof:", entityJoint.getDofVec()
            for index,isDof in enumerate(entityJoint.getDofVec()):
                if isDof:
                    dof = SofaPython.sml.Model.Dof()
                    dof.index = index
                    joint.dofs.append(dof)
            self.genericJoints[joint.id]=joint

        self.updateTag()
