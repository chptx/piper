import shutil

import Sofa
import SofaPython.units
import SofaPython.mass
import SofaPython.Tools
import SofaPiper.sml
import SofaPiper.tools
import Compliant.sml
import Anatomy.sml.rigidAffine

import piper.app
import piper.hbm
import piper.sofa

import sceneCommon

Compliant.StructuralAPI.geometric_stiffness = 2
Compliant.sml.printLog = False
Anatomy.sml.rigidAffine.printLog = False

def createSceneAndController(rootNode):
    piper.app.logStart("Loading physics based deformation...")
    
    sceneCommon.init("PhysPosiDefo")
    
    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    tmpDir = piper.app.tempDirectoryPath(sceneCommon.currentModule)
    shutil.rmtree(tmpDir, ignore_errors=True)
    
    sceneCommon.scene = Anatomy.sml.rigidAffine.ScenePrepare(rootNode, sceneCommon.model, tmpDir) # the prepare scene is just a local variable

    sceneCommon.scene.param.voxelSize=piper.sofa.project().moduleParameter().getDouble("PhysPosiDefo","voxelSize") # m
    sceneCommon.scene.param.coarseningFactor = 1
    sceneCommon.scene.param.nodeDensity = piper.sofa.project().moduleParameter().getUInt("PhysPosiDefo","affineDensity") # m^-3

    sceneCommon.scene.param.autoConnectSkin = not sceneCommon.model.isSkinMultiEntities # specific connections are set in the model

    # get SamplingAdditionalPosition from metadata
    sceneCommon.setSamplingAdditionalPosition()

#    affineNodeIds = piper.sofa.project().moduleParameter().getListUInt("PhysPosi","customAffineAtNodes")
#    piper.app.logDebug("affineNodeIds: {0}".format(affineNodeIds))
#    fem = piper.app.Context.instance().project().model().fem()
#    for nodeId in affineNodeIds:
#        coord = fem.getNode(nodeId).get().flatten()
#        sceneCommon.scene.param.samplingAdditionalPosition.append(coord)

    sceneCommon.scene.param.GPDensity = 1
    sceneCommon.scene.param.GPType = "332"

    sceneCommon.scene.param.samplingMethod='local'

    sceneCommon.scene.param.exportShapeFunction = True

    sceneCommon.scene.param.showRigid=True
    sceneCommon.scene.param.showRigidScale=0.05

    sceneCommon.scene.param.showAffine=True
    sceneCommon.scene.param.showAffineScale=0.02

    sceneCommon.scene.param.showRigidVertex = True

    sceneCommon.scene.createScene()

    return rootNode
    
def bwdInitGraph(node):
    sceneCommon.scene.export()
    return node
