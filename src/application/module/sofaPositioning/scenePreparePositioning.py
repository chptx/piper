import tempfile
import os.path
import shutil

import Sofa
import SofaPython.units
import SofaPython.mass
import SofaPython.Tools
import SofaPiper.sml
import SofaPiper.tools
import Compliant.sml
import Anatomy.sml

import piper.common
import piper.hbm

SofaPython.Tools.meshLoader = SofaPiper.tools.meshLoader
Anatomy.Tools.getFirstVertex = SofaPiper.tools.getFirstVertex
SofaPython.mass.RigidMassInfo.setFromMesh = SofaPiper.tools.RigidMassInfo_setFromMesh


def createSceneAndController(rootNode):
    piper.common.logStart("Loading physics based positioning...")
    
    # hbmModel = piper.common.Context.instance().model()
    # print "entities:", hbmModel.metadata().entities().keys()
    # print "*** BUG ***"
    # CHECK = hbmModel.metadata().entities()["Left_femur"]
    # print "CHECK Left_hip_joint", "Left_hip_joint" in hbmModel.metadata().joints(), CHECK.name(), CHECK.getEntity1()
    # print "*** OK ***"
    # CHECK = hbmModel.metadata().entity("Left_femur")
    # print "CHECK Left_femur", "Left_femur" in hbmModel.metadata().entities(), CHECK.name(), len(CHECK.groupElement2D)
    # CHECK.printInfo()
    
    SofaPython.units.setLocalUnits(length=piper.common.Context.instance().model().metadata().lengthUnit())

    global model
    model = SofaPiper.sml.Model()
    
    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    tmpDir = os.path.join(tempfile.gettempdir(),"piper")
    shutil.rmtree(tmpDir, ignore_errors=True)
    
    global scene
    scene = Anatomy.sml.ScenePrepare(rootNode, model, tmpDir)

#   lazy parameters
    scene.param.voxelSize=5E-3
    scene.param.coarseningFactor = 2
#    scene.param.voxelSize=2E-3
#    scene.param.coarseningFactor = 5
    scene.param.nodeDensity = piper.common.Context.instance().moduleParameter().getUInt("PhysPosiInter","affineDensity") # m^-3

    scene.param.GPDensity = 1
    scene.param.GPType = "332"

    scene.param.samplingMethod='global'
#    scene.param.samplingAdditionalPosition = [[115, 69, 220]]
    scene.param.biasAffineSamplingWithJoints = False # not ready yet...
    scene.param.showRigid=True
    scene.param.showRigidScale=0.05

    scene.param.showAffine=True
    scene.param.showAffineScale=0.02

    scene.param.showRigidVertex = True

    scene.createScene()

    return rootNode
    
def bwdInitGraph(node):
    scene.export()
    return node
