import shutil

import Sofa
import Anatomy.sml.rigidAffineFem

import piper.app
import piper.hbm
import piper.sofa

import sceneCommon

def createSceneAndController(rootNode):
    piper.app.logStart("Loading physics based FEM deformation...")

    sceneCommon.init("PhysPosiDefoFEM")

    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    tmpDir = piper.app.tempDirectoryPath(sceneCommon.currentModule)
    shutil.rmtree(tmpDir, ignore_errors=True)

    sceneCommon.scene = Anatomy.sml.rigidAffineFem.ScenePrepare(rootNode, sceneCommon.model, tmpDir) # the prepare scene is just a local variable

    param = sceneCommon.scene.param # shortcut
    moduleParam = piper.sofa.project().moduleParameter()

    param.voxelSize = moduleParam.getDouble("PhysPosiDefo","voxelSize") # m
    param.coarseningFactor = 1
    param.autoConnectSkin = False
    param.sampleSkinSurfaceRatherThanVolume = False

    # fem
    param.femCoarseningFactor=2
    param.mapBoundaryFEM=True
    param.gridType = 'branching'

    # material
    param.GPDensity = 1
    param.GPType = "332"
    param.GPMinNumber = 1

    param.exportShapeFunction=True

    # display
    rootNode.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')
    rootNode.createObject('BackgroundSetting',color='1 1 1')
    param.showRigid=True
    param.showRigidScale=0.05
    param.showHexa=True
    param.showRigidVertex=True
    param.showRigidVertexScale=5e-3
    param.showGPScale=0

    sceneCommon.scene.createScene()

    return rootNode

def bwdInitGraph(node):
    sceneCommon.scene.export()
    piper.app.logDebug("Prepare done")
    return node
