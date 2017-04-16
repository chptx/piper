import Sofa
import SofaPython.units
import SofaPython.Tools
import LinearSubspace.API

import SofaPiper.sml
import SofaPiper.tools

import piper.app
import piper.hbm
import piper.sofa

SofaPython.Tools.meshLoader = SofaPiper.tools.meshLoader
#SofaPython.mass.RigidMassInfo.setFromMesh = SofaPiper.tools.RigidMassInfo_setFromMesh

def createSceneAndController(rootNode):
    piper.app.logStart("Loading physics Scaling...")

    SofaPython.units.setLocalUnits(length = piper.hbm.unitToStr(piper.sofa.project().model().metadata().lengthUnit()))
    model = SofaPiper.sml.Model()

    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    rootNode.createObject("RequiredPlugin", name="LinearSubspace")

    prepareNode = rootNode.createChild("prepare")

    LinearSubspace.API.ShapeFunctionMesh(prepareNode)

    for solid in model.getSolidsByTags({"skin"}):
        SofaPython.Tools.meshLoader(prepareNode, solid.id)

def bwdInitGraph(node):
    piper.app.logInfo("Size of the system - rigids: {0} | points: {1}".format("N/A", "N/A"))
    piper.app.logDone("")
    return node
