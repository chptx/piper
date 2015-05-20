
def insertTopologyViewer(parentNode, topologyKind, triangulate, createSubelements, color):
    toponode=parentNode.createChild(topologyKind)
    if topologyKind == "bars":
        topologyKind = "edges"
    kwArgsMeshLoader={"name":"submesh","position":"@../loader.position",topologyKind:"@../loader."+topologyKind, "triangulate":triangulate, "createSubelements":createSubelements}
    toponode.createObject("PiperMeshLoader", **kwArgsMeshLoader)
    toponode.createObject('MechanicalObject',template="Vec3d",name='meshDof',position="@submesh.position")
    kwArgs={"name":"subtopo","position":"@meshDof.position",topologyKind:"@submesh."+topologyKind}

    if topologyKind == "triangles" :
        toponode.createObject('TriangleSetTopologyContainer', **kwArgs)
    elif topologyKind == "quads":
        toponode.createObject('QuadSetTopologyContainer', **kwArgs)
    elif topologyKind == "tetrahedra":
        toponode.createObject('TetrahedronSetTopologyContainer', **kwArgs)
    elif topologyKind == "hexahedra":
        toponode.createObject('HexahedronSetTopologyContainer', **kwArgs)
    elif topologyKind == "edges":
        toponode.createObject('EdgeSetTopologyContainer', **kwArgs)
    else:
        toponode.createObject('MeshTopology', **kwArgs)

    if topologyKind == "edges":
        displayEdge=toponode.createChild("displayEdge")
        displayElement=toponode.createChild("displayElement")
        displayElement.createObject("VisualModel", name="visual", position="@../submesh.position", edges='@../submesh.edges', lineWidth="1", lineSmooth=False)
    else:
        displayEdge=toponode.createChild("displayEdge")
        displayEdge.createObject("VisualModel", name="visual", position="@../submesh.position", edges='@../submesh.edges', lineWidth="1", lineSmooth=False)
        displayElement=toponode.createChild("displayElement")
        displayElement.createObject("VisualModel", name="visual", position="@../submesh.position", triangles="@../submesh.triangles", quads="@../submesh.quads", color=color) 

    
    return toponode

def insertQualityMetric(parentNode,metric,topologyKind):
    parentTopoNode = parentNode.getChild(topologyKind)
    if parentTopoNode is not None:
        metricNode = parentTopoNode.createChild("QualityMetricCompute")
        metricNode.createObject('MechanicalObject',template="Vec1d",name='quality')
        metricNode.createObject('ScaleJacobianMapping',template="Vec3d,Vec1d", name="scaleJacobianMapping",  qualityMetric=metric,  elementKindStr=topologyKind,  input="@../",  output="@./")

    return None

def insertQualityMetricVisu(parentNode,topologyKind):
    parentTopoNode = parentNode.getChild(topologyKind)
    if parentTopoNode is not None:
        displayQuality = parentTopoNode.createChild("displayQuality")
        displayQuality.createObject('ColorMap', name="ColorMap1", paletteSize="256", colorScheme="Green", showLegend="0")
        displayQuality.createObject('ColorMap', name="ColorMap2", paletteSize="256", colorScheme="Red", showLegend="0")
        displayQuality.createObject('ColorMap', name="ColorMap3", paletteSize="256", colorScheme="BlueInv", showLegend="0")     
        displayQuality.createObject('DataDisplayTopo', template="ExtVec3f",name="dataDisplayTopo", maximalRange="0", hasUserRange="1", hasSuppColorMap="1", userRange="-1.1547 0.2 0.5 1.1547", hasAlpha="0", CullBackFace="0", drawWithLight="0", userAlpha="1 0.15 0.15" ,cellData='@../QualityMetricCompute/quality.position', colorMapName2="ColorMap2", colorMapName3="ColorMap3")
        displayQuality.createObject('IdentityMapping',template="Vec3d,ExtVec3f", name="identityMap0",  input="@../", output="@./")

    return None

def insertWriteQualityToFile(parentNode,topologyKind):
    parentTopoNode = parentNode.getChild(topologyKind)
    if parentTopoNode is not None:
        qualityMetricNode = parentTopoNode.getChild("QualityMetricCompute")
        writeToFileNode = qualityMetricNode.createChild("writeToFile")
        writeToFileNode.createObject('WriteState', input="@../",filename="c:\\"+topologyKind+".txt", time="-0.001", period="999999")
        writeToFileNode.activated = True

    return None