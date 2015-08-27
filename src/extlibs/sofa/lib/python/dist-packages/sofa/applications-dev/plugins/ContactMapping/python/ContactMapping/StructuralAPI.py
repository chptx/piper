from SofaPython.Tools import listToStr as concat

class Contact:
    
    def __init__(self, object1, object1Roi, object2, object2Roi, name, compliance):
        self.node = object1.node.createChild(name)
        self.dofs = self.node.createObject('MechanicalObject', template="Vec1", name="dofs")
        # find object2 normals
        self.object2Normals = None
        for obj in object2.node.getObjects():
            if obj.name == 'NormalsFromPoints':
                self.object2Normals = obj
        if self.object2Normals is None:
            self.object2Normals = object2.node.createObject('NormalsFromPoints', name="NormalsFromPoints", template="Vec3", position="@dofs.position", triangles="@topology.triangles", quads="@topology.quads")
        
        self.mapping = self.node.createObject('DistanceToMeshMultiMapping', template="Vec3,Vec1", name="mapping", input="@"+object1.node.getPathName()+"/. @"+object2.node.getPathName()+"/.", output="@.",  normals2="@"+object2.node.getPathName()+"/NormalsFromPoints.normals", roi1=concat(object1Roi), roi2=concat(object2Roi), printLog=True, restLengths='')
        self.compliance = self.node.createObject('UniformCompliance', name='compliance', compliance=compliance)
        # self.node.createObject('Stabilization') # you do not want to add Stabilization is compliance > 0, this constraint type is handled automatically by the solver depending on the compliance value

        object2.node.addChild(self.node)
