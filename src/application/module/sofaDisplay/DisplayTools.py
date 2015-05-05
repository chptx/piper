
def insertTopologyViewer(parentNode, topologyKind, triangulate, createSubelements, color):
    toponode=parentNode.createChild(topologyKind)
    kwArgsMeshLoader={"name":"submesh","position":"@../loader.position",topologyKind:"@../loader."+topologyKind, "triangulate":triangulate, "createSubelements":createSubelements}
    toponode.createObject("PiperMeshLoader", **kwArgsMeshLoader)
    kwArgs={"name":"subtopo","position":"@submesh.position",topologyKind:"@submesh."+topologyKind}
    toponode.createObject("MeshTopology", **kwArgs)
    toponode.createObject("VisualModel", name="visual", position="@subtopo.position", triangles="@subtopo.triangles", quads="@subtopo.quads", color=color) 
    displayEdge=toponode.createChild("displayEdge")
    displayEdge.createObject("VisualModel", name="visual", position="@../subtopo.position", edges='@../subtopo.edges', lineWidth="1.2", lineSmooth=True)
    
    return toponode
