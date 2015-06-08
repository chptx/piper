
def insertTopologyViewer(parentNode, topologyKind, triangulate, createSubelements, color, linkToLoaderName):
    toponode=parentNode.createChild(topologyKind)
    if topologyKind == "bars":
        topologyKind = "edges"
    kwArgsMeshLoader={"name":"submesh","piperMeshLoaderPath":linkToLoaderName,topologyKind:"@../loader."+topologyKind, "triangulate":triangulate, "createSubelements":createSubelements}
    toponode.createObject("PiperMeshLoader", **kwArgsMeshLoader)
    toponode.createObject('MechanicalObject',template="Vec3f",name='meshDof')#empty MO because ScaledJacobianMapping Needs one but is hacked to get position from piperloader #,position="@loader.position")
  #  kwArgs={"name":"subtopo","position":"@submesh.position",topologyKind:"@submesh."+topologyKind}

  #  if topologyKind == "triangles" :
  #      toponode.createObject('TriangleSetTopologyContainer', **kwArgs)
  #  elif topologyKind == "quads":
  ##      toponode.createObject('QuadSetTopologyContainer', **kwArgs)
   # elif topologyKind == "tetrahedra":
   #     toponode.createObject('TetrahedronSetTopologyContainer', **kwArgs)
   # elif topologyKind == "hexahedra":
   #     toponode.createObject('HexahedronSetTopologyContainer', **kwArgs)
   # elif topologyKind == "edges":
   #     toponode.createObject('EdgeSetTopologyContainer', **kwArgs)
   # else:
   #     toponode.createObject('MeshTopology', **kwArgs)
    if topologyKind == "edges":
        displayEdge=toponode.createChild("displayEdge")
        displayElement=toponode.createChild("displayElement")
        displayElement.createObject("PiperOglModel", name="visual", piperMeshLoaderPath=toponode.getPathName()+"/submesh",  lineWidth="1", lineSmooth=False, updateNormals=False, handleDynamicTopology=False, useExtPos=True, useExtEdges=True, useExtNormals=True, color=color)#edges='@../submesh.edges',
        

    else:
        displayEdge=toponode.createChild("displayEdge")
        displayEdge.createObject("PiperOglModel", name="visual", piperMeshLoaderPath=toponode.getPathName()+"/submesh",  lineWidth="1", lineSmooth=False, updateNormals=False, handleDynamicTopology=False, useExtPos=True, useExtEdges=True, useExtNormals=False) #edges='@../submesh.edges',
        displayElement=toponode.createChild("displayElement")
        displayElement.createObject("PiperOglModel", name="visual", piperMeshLoaderPath=toponode.getPathName()+"/submesh", color=color, updateNormals=False, handleDynamicTopology=False, useExtPos=True, useExtTriangles=True, useExtQuads=True, useExtNormals=True) #triangles="@../submesh.triangles", quads="@../submesh.quads", 


    
    return toponode

def insertQualityMetric(parentNode,metric,topologyKind):
    parentTopoNode = parentNode.getChild(topologyKind)
    if parentTopoNode is not None:
        metricNode = parentTopoNode.createChild("QualityMetricCompute")
        metricNode.createObject('MechanicalObject',template="Vec1f",name='quality')
        if  topologyKind is not "pentahedra" and topologyKind is not "pyramids" and  topologyKind is not "bars" :
            metricNode.createObject('ScaledJacobianMapping',template="Vec3f,Vec1f", name="scaledJacobianMapping",  qualityMetric=metric,  elementKindStr=topologyKind,  input="@../meshDof",  output="@./", extPiperMeshLoaderPath=parentNode.getPathName()+"/loader")

    return None

def insertQualityMetricVisu(parentNode,topologyKind):
    parentTopoNode = parentNode.getChild(topologyKind)
    if parentTopoNode is not None:
        displayQuality = parentTopoNode.createChild("displayQuality")
        displayQuality.createObject('ColorMap', name="ColorMap1", paletteSize="256", colorScheme="Green", showLegend="0")
        displayQuality.createObject('ColorMap', name="ColorMap2", paletteSize="256", colorScheme="Red", showLegend="0")
        displayQuality.createObject('ColorMap', name="ColorMap3", paletteSize="256", colorScheme="BlueInv", showLegend="0")     
        displayQuality.createObject('DataDisplayTopo', template="ExtVec3f",name="dataDisplayTopo", maximalRange="0", hasUserRange="1", hasSuppColorMap="1", userRange="-1 0.2 0.5 1", hasAlpha="0", CullBackFace="0", drawWithLight="0", userAlpha="1 1 1" ,cellData='@../QualityMetricCompute/quality.position', colorMapName2="ColorMap2", colorMapName3="ColorMap3", extPiperMeshLoaderPath=parentTopoNode.getPathName()+"/submesh", elementKindStr=topologyKind)
   #     displayQuality.createObject('IdentityMapping',template="Vec3d,ExtVec3f", name="identityMap0",  input="@/fullModel/meshDof", output="@./")

    return None

def insertWriteQualityToFile(parentNode,topologyKind):
    parentTopoNode = parentNode.getChild(topologyKind)
    if parentTopoNode is not None:
        qualityMetricNode = parentTopoNode.getChild("QualityMetricCompute")
        writeToFileNode = qualityMetricNode.createChild("writeToFile")
        writeToFileNode.createObject('WriteState', input="@../",filename="", time="-0.001", period="999999")
        writeToFileNode.activated = True

    return None