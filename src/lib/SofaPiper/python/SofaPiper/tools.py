import piper.app
import piper.hbm
import piper.sofa

def meshLoader(parentNode, filename, name=None, **args):
    """ designed to replace SofaPython.Tools.meshLoader
    """
    entityNames = filename
    if name is None:
        _name="loader_"+entityNames.replace(" ", "_")
    else:
        _name=name
    if len(_name)>30:
        _name = _name[:30]
    return parentNode.createObject('PiperMeshLoader', entityNames=entityNames, name=_name, envelopOnly=True, **args) # no where else to put the envelopOnly=True option

def getFirstVertex(mesh):
    """ designed to replace Anatomy.Tools.getFirstVertex
    """
    hbmModel = piper.sofa.project().model()
    entity = hbmModel.metadata().entity(mesh)
    if len(entity.get_groupElement2D()) > 0 or len(entity.get_groupElement3D()) > 0:
        vertex = entity.getOneVertex(hbmModel.fem())
        return vertex
    else:
        print "[getFirstVertex] ERROR: no groupElement2D or groupElement3D in entity", mesh
        print "DEBUG:", entity.groupElement2D, entity.groupElement3D
    return

def RigidMassInfo_setFromMesh(self, entityName, density = 1000, scale3d=[1,1,1], rotation=[0,0,0]):
    """ designed to replace SofaPython.mass.RigidMassInfo.setFromMesh
    """
    self.density = density
    hbmModel = piper.sofa.project().model()
    rigidInfo = piper.sofa.generateRigid(hbmModel, entityName, density)
    self.mass = rigidInfo[0]
    self.com = rigidInfo[1:4]
    self.diagonal_inertia = rigidInfo[4:7]
    self.inertia_rotation = rigidInfo[7:11]
