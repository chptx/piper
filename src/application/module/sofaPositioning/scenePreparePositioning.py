import tempfile
import os.path
import shutil

import Sofa

import SofaPython.units
import SofaPython.Tools
import SofaPython.sml
import SofaPiper.sml
import Compliant.sml
import Anatomy.sml

import piper.common
import piper.hbm

def meshLoader(parentNode, filename, name=None, **args):
    if name is None:
        _name="loader_"+filename
    else:
        _name=name
    return parentNode.createObject('PiperMeshLoader', entityName=filename, name=_name, **args)

SofaPython.Tools.meshLoader = meshLoader

def getFirstVertex(mesh):
    hbmModel = piper.common.Context.instance().model()
    entity = hbmModel.metadata().entities()[mesh]
    if len(entity.groupElement2D) > 0:
        vertex = entity.getOneVertex(hbmModel.fem())
        return vertex
    else:
        print "[getFirstVertex] ERROR: no groupElement2D in entity", mesh
    return

Anatomy.Tools.getFirstVertex = getFirstVertex

def createScene(rootNode):
    print "createScene - prepare"
    model = piper.common.Context.instance().model()
    #for entity in model.metadata().entities().values():
        #print "Entity:", entity.name()
        #getFirstVertex(entity.name())    
    #return
    
    SofaPython.units.local_length = SofaPython.units.length_mm
    model = SofaPiper.sml.Model()
    
    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    #rootNode.createObject("RequiredPlugin", name="image")
    
    #scene = Compliant.sml.SceneArticulatedRigid(rootNode, model)
    #scene = SofaPython.sml.SceneDisplay(rootNode, model)
    tmpDir = os.path.join(tempfile.gettempdir(),"piper")
    shutil.rmtree(tmpDir)
    
    scene = Anatomy.sml.ScenePrepare(rootNode, model, tmpDir)
    scene.param.voxelSize = 0.003
    scene.createScene()
    
    return rootNode
    
