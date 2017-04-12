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

    param = sceneCommon.scene.param # shortcut
#   lazy parameters
    sceneCommon.scene.param.voxelSize=piper.sofa.project().moduleParameter().getDouble("PhysPosi","voxelSize") # m
    sceneCommon.scene.param.coarseningFactor = piper.sofa.project().moduleParameter().getUInt("PhysPosiInter","voxelCoarsening")
    param.nodeDensity["default"] = piper.sofa.project().moduleParameter().getUInt("PhysPosiInter","affineDensity") # m^-3
    param.numberOfNodes["capsule"] = piper.sofa.project().moduleParameter().getUInt("PhysPosi","nbAffinePerCapsule")

    sceneCommon.scene.param.autoConnectSkin = not sceneCommon.model.isSkinMultiEntities # specific connections are set in the model

    if piper.sofa.project().moduleParameter().getBool(sceneCommon.currentModule, "customAffine"):
        sceneCommon.addCustomAffines()

    param.softTissueTags={"skin"}
    param.mappedObjectTags=set()
    if piper.sofa.project().moduleParameter().getBool(sceneCommon.currentModule, "capsuleEnabled"):
        param.softTissueTags.update({"ligament","capsule"})
    else:
        param.mappedObjectTags.update({"ligament","capsule"})

    sceneCommon.scene.param.GPDensity = 1
    sceneCommon.scene.param.GPType = "332"

    param.sampleSurfaceRatherThanVolume = {"capsule"}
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
