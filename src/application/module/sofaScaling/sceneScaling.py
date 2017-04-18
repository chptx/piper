import Sofa
import SofaPython.Tools
import SofaPython.units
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
    rootNode.createObject("RequiredPlugin", name="Flexible")
    rootNode.createObject("RequiredPlugin", name="Compliant")
    rootNode.createObject("RequiredPlugin", name="LinearSubspace")
    rootNode.createObject("RequiredPlugin", name="SofaTetGen")
    rootNode.gravity= [0, 0, 0]

    rootNode.createObject('PythonScriptController', name="skinNodeController", filename=__file__, classname="SkinNodeController")

    rootNode.createObject("EulerImplicitSolver")
    rootNode.createObject("CGLinearSolver", iterations="25", tolerance="1e-05", threshold="1e-05")

#    rootNode.createObject('CompliantPseudoStaticSolver', name='odesolver', iterations=1, stabilization="pre-stabilization", neglecting_compliance_forces_in_geometric_stiffness=False)
#    rootNode.createObject('SequentialSolver', name='numsolver', iterations=250, precision=1e-14, iterateOnBilaterals=True)
#    rootNode.createObject('LDLTResponse', name='response')

    dataNode = rootNode.createChild("data")
    lsNode = rootNode.createChild("ls")

    sfMesh = LinearSubspace.API.ShapeFunctionMesh(lsNode)

    skinEntities = []
    for solid in model.getSolidsByTags({"skin"}):
        for mesh in solid.mesh:
            skinEntities.append(mesh.name)
    skinMeshLoader = SofaPython.Tools.meshLoader(dataNode, SofaPython.Tools.listToStr(skinEntities))
    sfMesh.addEnvelop(solid.id, skinMeshLoader)
    for solid in model.getSolidsByTags({"bone"}):
        for mesh in solid.mesh:
            sfMesh.addInnerPoints(solid.id, SofaPython.Tools.meshLoader(dataNode, mesh.name))

    sfMesh.addTetGenTetrahedrization()
    sfMesh.showTetra()
#    sfMesh.showEnvelop()

    lsDof = LinearSubspace.API.LSDof(sfMesh)
    lsDof.addPointFromSampler(100)
    lsDof.addMechanicalObjects()
    pointDof = lsDof.pointNode.getObject("dof")
    pointDof.showObject = True
    pointDof.showObjectScale = SofaPython.units.length_from_SI(0.01)
    pointDof.showColor="1 0 0 1"
    pointDof.drawMode = 1

    sf = LinearSubspace.API.ShapeFunction(sfMesh, lsDof)
    sf.addJaconsonShapeFunction()

    global skinCollisionNode
    skinCollisionNode = lsDof.createChild("skinCollision")
    skinCollisionNode.createObject("MeshTopology", name="topology", src="@"+skinMeshLoader.getPathName())
    skinCollisionNode.createObject("MechanicalObject", template="Vec3", tags="skin", position="@"+skinMeshLoader.getPathName()+".position")
    skinCollisionNode.createObject("UniformMass", name="mass", totalmass=10)
    skinCollisionNode.createObject("TriangleFEMForceField", name="ff", youngModulus=50)
    lsDof.insertLSMapping(skinCollisionNode, isMechanical=True)

    skinVisualNode = skinCollisionNode.createChild("skinVisual")
    skinVisualNode.createObject("VisualModel", name="skinVisual", src=sfMesh.getEnvelopPath())
    skinVisualNode.createObject("IdentityMapping")

    nodeTarget = skinCollisionNode.createChild("node_123")
    nodeTarget.createObject("MechanicalObject", template="Vec3", name="dof")
    nodeTarget.createObject('DifferenceFromTargetMapping', name="mapping", indices="123", targets="0 0 0")
    nodeTarget.createObject('UniformCompliance', name='compliance', compliance=1e-5, isCompliance=False)


def bwdInitGraph(node):
    piper.app.logInfo("Size of the system - rigids: {0} | points: {1}".format("N/A", "N/A"))
    piper.app.logDone("")
    return node

class SkinNodeController(Sofa.PythonScriptController) :
    def initGraph(self,node):
#        self.skinNode = node.getChild("/ls/dofPoint/skinCollision")
        self.skinNode = skinCollisionNode
        self.skinNodeControllers = dict()

    def addController(self, index):
        piper.app.logDebug("Add controller on node {0}".format(index))
        node = self.skinNode.createChild("node_{0}".format(index))
        node.createObject("MechanicalObject", template="Vec3", name="dof")
        node.createObject('DifferenceFromTargetMapping', name="mapping", indices=str(index), targets="0 0 0")
        node.createObject('UniformCompliance', name='compliance', compliance=1e-5, isCompliance=False)
        node.init()
        self.skinNodeControllers[index] = node

    def setTarget(self, index, value):
        self.skinNodeControllers[index].getObject("mapping").targets = SofaPython.Tools.listToStr(value)

    def setShowTarget(self, show):
        pass

