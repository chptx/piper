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

import piper.app
import piper.hbm
import piper.sofa

import sceneCommon

def createSceneAndController(rootNode):
    piper.app.logStart("Loading physics based positioning...")

    # hbmModel = piper.sofa.project().model()
    # print "entities:", hbmModel.metadata().entities().keys()
    # print "*** BUG ***"
    # CHECK = hbmModel.metadata().entities()["Left_femur"]
    # print "CHECK Left_hip_joint", "Left_hip_joint" in hbmModel.metadata().joints(), CHECK.name(), CHECK.getEntity1()
    # print "*** OK ***"
    # CHECK = hbmModel.metadata().entity("Left_femur")
    # print "CHECK Left_femur", "Left_femur" in hbmModel.metadata().entities(), CHECK.name(), len(CHECK.groupElement2D)
    # CHECK.printInfo()

    sceneCommon.init()
    sceneCommon.currentModule = "physPosiInter"

    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    tmpDir = piper.app.tempDirectoryPath(sceneCommon.currentModule)
    shutil.rmtree(tmpDir, ignore_errors=True)

    sceneCommon.scene = Anatomy.sml.rigidAffine.ScenePrepare(rootNode, sceneCommon.model, tmpDir) # the prepare scene is just a local variable

#   lazy parameters
    sceneCommon.scene.param.voxelSize=piper.sofa.project().moduleParameter().getFloat("PhysPosiInter","voxelSize") # m
    sceneCommon.scene.param.coarseningFactor = piper.sofa.project().moduleParameter().getUInt("PhysPosiInter","voxelCoarsening")
    sceneCommon.scene.param.nodeDensity = piper.sofa.project().moduleParameter().getUInt("PhysPosiInter","affineDensity") # m^-3

    sceneCommon.scene.param.GPDensity = 50000
    sceneCommon.scene.param.GPType = "331"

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
