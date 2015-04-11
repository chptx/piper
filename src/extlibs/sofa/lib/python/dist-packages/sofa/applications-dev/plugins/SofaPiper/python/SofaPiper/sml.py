import Sofa

import piper.common
import piper.hbm
import piper.sofa

import SofaPython.sml
import SofaPiper.catalog

class Model(SofaPython.sml.Model):

    def __init__(self):
        SofaPython.sml.Model.__init__(self)
        self.name="piper"
        hbmModel = piper.common.Context.instance().model()
        for entity in hbmModel.metadata().entities().values():
            print "Entity:", entity.name()
            # sml.Mesh
            mesh = SofaPython.sml.Model.Mesh()
            mesh.format = "piper"
            mesh.name = entity.name()
            mesh.source = entity.name()
            self.meshes[entity.name()] = mesh
            # sml.Solid
            solid = SofaPython.sml.Model.Solid()
            solid.id = entity.name()
            solid.name = entity.name()
            solid.position = [0,0,0,0,0,0,1]
            solid.mesh.append(mesh)
            if entity.name() in SofaPiper.catalog.bones:
                solid.tags.add("rigid")
                solid.tags.add("bone")
                print "generateRigid", piper.sofa.generateRigid(hbmModel, entity.name(), 1000.)
            elif entity.name() == "Skin":
                solid.tags.add("skin")
            self.solids[entity.name()] = solid
        self.updateTag()
