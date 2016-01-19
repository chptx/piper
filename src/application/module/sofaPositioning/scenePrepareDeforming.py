import os.path
import shutil

import Sofa
import SofaPython.units
import SofaPython.mass
import SofaPython.Tools
import SofaPiper.sml
import SofaPiper.tools
import Compliant.sml
import Anatomy.sml.rigidAffine

import piper.common
import piper.hbm

import sceneCommon

def createSceneAndController(rootNode):
    piper.common.logStart("Loading physics based deformation...")
    
    sceneCommon.init()
    sceneCommon.currentModule = "physPosiDeform"
    
    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    tmpDir = piper.common.Context.instance().tempDirectoryPath()
    shutil.rmtree(tmpDir, ignore_errors=True)
    
    sceneCommon.scene = Anatomy.sml.rigidAffine.ScenePrepare(rootNode, sceneCommon.model, tmpDir) # the prepare scene is just a local variable

    sceneCommon.scene.param.voxelSize=piper.common.Context.instance().project().moduleParameter().getFloat("PhysPosiDefo","voxelSize") # m
    sceneCommon.scene.param.coarseningFactor = 1
    sceneCommon.scene.param.nodeDensity = piper.common.Context.instance().project().moduleParameter().getUInt("PhysPosiDefo","affineDensity") # m^-3

    sceneCommon.scene.param.GPDensity = 1
    sceneCommon.scene.param.GPType = "332"

    sceneCommon.scene.param.samplingMethod='global'
#    scene.param.samplingAdditionalPosition = [[115, 69, 220]]
    sceneCommon.scene.param.biasAffineSamplingWithJoints = False # not ready yet...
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
