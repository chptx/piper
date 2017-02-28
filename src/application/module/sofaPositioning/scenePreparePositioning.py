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
    piper.app.logStart("Loading physics based Pre-Position...")

    sceneCommon.init("PhysPosiInter")

    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    tmpDir = piper.app.tempDirectoryPath(sceneCommon.currentModule)
    shutil.rmtree(tmpDir, ignore_errors=True)

    sceneCommon.scene = Anatomy.sml.rigidAffine.ScenePrepare(rootNode, sceneCommon.model, tmpDir) # the prepare scene is just a local variable

#   lazy parameters
    sceneCommon.scene.param.voxelSize=piper.sofa.project().moduleParameter().getDouble("PhysPosiInter","voxelSize") # m
    sceneCommon.scene.param.coarseningFactor = piper.sofa.project().moduleParameter().getUInt("PhysPosiInter","voxelCoarsening")
    sceneCommon.scene.param.nodeDensity = piper.sofa.project().moduleParameter().getUInt("PhysPosiInter","affineDensity") # m^-3

    sceneCommon.scene.param.autoConnectSkin = not sceneCommon.model.isSkinMultiEntities # specific connections are set in the model

    # TODO get customAffineAtNodes on a per entity basis
#    affineNodeIds = piper.sofa.project().moduleParameter().getListUInt("PhysPosi","customAffineAtNodes")
#    piper.app.logDebug("affineNodeIds: {0}".format(affineNodeIds))
#    fem = piper.app.Context.instance().project().model().fem()
#    coordList = []
#    for nodeId in affineNodeIds:
#        coord = fem.getNode(nodeId).get().flatten()
#        coordList.append(coord)
#    sceneCommon.scene.param.samplingAdditionalPosition["Articular_capsule_of_right_knee_joint"] = coordList
#    sceneCommon.scene.param.samplingAdditionalPosition["Articular_capsule_of_left_knee_joint"] = coordList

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
    if piper.app.Context.instance().busyTaskCancelRequested():
        return node
    sceneCommon.scene.export()
    return node
