
def insertTopologyViewer(parentNode, topologyKind, triangulate, createSubelements, color):
    toponode=parentNode.createChild(topologyKind)
    kwArgsMeshLoader={"name":"submesh","position":"@../loader.position",topologyKind:"@../loader."+topologyKind, "triangulate":triangulate, "createSubelements":createSubelements}
    toponode.createObject("PiperMeshLoader", **kwArgsMeshLoader)
    kwArgs={"name":"subtopo","position":"@submesh.position",topologyKind:"@submesh."+topologyKind} #'src':'@submesh'
    toponode.createObject("MeshTopology", **kwArgs)
    toponode.createObject("VisualModel", name="visual", position="@submesh.position", triangles="@submesh.triangles", color=color) #@subtopo plutot que @submesh
    return toponode
