import os.path
import shutil

import Sofa
import SofaPython.units
import SofaPython.mass
import SofaPython.Tools
import SofaPiper.sml
import SofaPiper.tools
import Compliant.sml
import Anatomy.sml.rigidAffineFem

import piper.app
import piper.sofa

import sceneCommon

def createSceneAndController(rootNode):
    piper.app.logStart("Loading physics based deformation...")
    
    sceneCommon.init()
    sceneCommon.currentModule = "physPosiDeform"
    
    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    tmpDir = piper.app.tempDirectoryPath(sceneCommon.currentModule)
    shutil.rmtree(tmpDir, ignore_errors=True)
    
    sceneCommon.scene = Anatomy.sml.rigidAffineFem.ScenePrepare(rootNode, sceneCommon.model, tmpDir)

    # images
    sceneCommon.scene.param.voxelSize=piper.sofa.project().moduleParameter().getFloat("PhysPosiDefo","voxelSize") # m
    sceneCommon.scene.param.coarseningFactor = 1

    # affines
    sceneCommon.scene.param.nodeDensity = piper.sofa.project().moduleParameter().getUInt("PhysPosiDefo","affineDensity") # m^-3
    sceneCommon.scene.param.samplingMethod='local'

    # fem
    sceneCommon.scene.param.femCoarseningFactor=6
    sceneCommon.scene.param.gridType = 'branching'
    sceneCommon.scene.param.mapBoundaryFEM=True

    # material
    sceneCommon.scene.param.GPDensity = 1
    sceneCommon.scene.param.GPType = "332"
    sceneCommon.scene.param.GPMinNumber = 1

    sceneCommon.scene.param.exportShapeFunction = True

    sceneCommon.scene.param.showRigid=True
    sceneCommon.scene.param.showRigidScale=0.05

    sceneCommon.scene.param.showAffine=True
    sceneCommon.scene.param.showAffineScale=0.02

    sceneCommon.scene.param.showRigidVertex = True
    sceneCommon.scene.param.showHexa=True
    sceneCommon.scene.param.showGPScale=0

    sceneCommon.scene.createScene()

    return rootNode
    
def bwdInitGraph(node):
    sceneCommon.scene.export()
    piper.app.logDebug("Deformation precomputation finished")
    return node
