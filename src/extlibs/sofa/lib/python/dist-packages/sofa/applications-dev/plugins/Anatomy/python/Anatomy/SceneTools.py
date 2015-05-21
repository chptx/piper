import os.path

import Sofa
import SofaPython.Tools
import Compliant.Rigid

def insertSolver(parentNode, param):
    if param.solver is 'CompliantImplicitSolver':
        parentNode.createObject('CompliantImplicitSolver', name='odesolver', propagate_lambdas=False, stabilization=True)
        #parentNode.createObject('MinresSolver', name = 'numsolver', iterations = '250', precision = '1e-14')
        parentNode.createObject('LDLTSolver')
        #parentNode.createObject('SequentialSolver', name = 'numsolver', iterations = '250', precision = '1e-14')
    elif param.solver is 'NewtonSolver':
        parentNode.createObject('NewtonSolver', name='odesolver', stabilization="no stabilization", maxIter=10)
        parentNode.createObject('LDLTSolver')
    else:
        print "ERROR: Anatomy.SceneTools.insertSolver: unknown solver", param.solver

def insertLinearMapping(parentNode, scene, position, labels="", templateOutput="Vec3d"):
    """ According to the scene, insert the correct Linear(Multi)Mapping
    """
    if "dofRigid" in scene.nodes and "dofAffine" in scene.nodes:
        # TODO: fix hard link to label
        parentNode.createObject('BranchingCellOffsetsFromPositions', name="cell", template="BranchingImageUC", position = position, src="@/images/merge/label", labels=labels)
        return parentNode.createObject('LinearMultiMapping', template="Rigid,Affine,"+templateOutput, cell="@cell.cell", input1="@"+scene.nodes["dofRigid"].getPathName(), input2="@"+scene.nodes["dofAffine"].getPathName(), output="@.", assemble=scene.param.assemble)

def insertMixedLabelLinearMapping(parentNode, scene, mixedPosition, mixedNid):
    """ According to the scene, create a subtree so as to linear map positions present in mixedPosition
    """
    joinedLabelNode = parentNode.createChild("joinedLabel")
    partNodes=list()
    if "dofRigid" in scene.nodes and "dofAffine" in scene.nodes:
        for name,bone in scene.bones.iteritems():
            print "insertMixedLabelLinearMapping - bone:", name
            node = parentNode.createChild("bone_"+name)
            partNodes.append(node)
            node.createObject('VTKNidROI', template="Vec3d", name="roi", position="@../"+mixedPosition, nid="@../"+mixedNid, nidROI="@"+bone["meshLoader"]+".nid")
            node.createObject('MechanicalObject', template ="Vec3d", name="dof", position="@roi.pointsInROI")
            insertLinearMapping(node, scene, position="@dof.position", labels=bone["label"])
            node.addChild(joinedLabelNode)

        # find all positions which are not already mapped, map them as flesh
        nodeFlesh = parentNode.createChild("flesh")
        mappingSetIndices=dict()
        for i,node in enumerate(partNodes):
            mappingSetIndices["setIndices"+str(i+1)] = "@"+node.getPathName()+"/roi.indices"
        nodeFlesh.createObject("ComplementaryROI", template="Vec3d", name="roi", position="@../"+mixedPosition, nbSet=len(partNodes), **mappingSetIndices)
        nodeFlesh.createObject('MechanicalObject', template ="Vec3d", name="dof", position="@roi.pointsInROI")
        insertLinearMapping(nodeFlesh, scene, position="@dof.position", labels=scene.skin["label"]+" "+scene.skin["attachLabel"])
        partNodes.append(nodeFlesh)
        nodeFlesh.addChild(joinedLabelNode)

        mappingSetIndices.clear()
        mappingInput=""
        for i,node in enumerate(partNodes):
            mappingInput = mappingInput + "@"+node.getPathName()+"/. "
            mappingSetIndices["setIndices"+str(i+1)] = "@"+node.getPathName()+"/roi.indices"
        print mappingInput
        joinedLabelNode.createObject('MergeParticlePartition', name="mergeIndices", partitionSize=len(partNodes), **mappingSetIndices)
        joinedLabelNode.createObject('MechanicalObject', template ="Vec3d", name="dof")
        joinedLabelNode.createObject('SubsetMultiMapping', template ="Vec3d,Vec3d", name="mapping", input=mappingInput, output="@./",  indexPairs="@mergeIndices.indexPairs")
    return joinedLabelNode

def insertMeshLoader(parentNode, filename, name=None, **args):
    """ Insert the correct MeshLoader based on the filename extension
    """
    print "DEPRECATED: use SofaPython.Tools.meshLoader() instead"
    ext = os.path.splitext(filename)[1]
    if name is None:
        _name="loader_"+os.path.basename(filename)
    else:
        _name=name
    if ext == ".obj":
        return parentNode.createObject('MeshObjLoader', filename=filename, triangulate="1", name=_name, **args)
    elif ext == ".vtu":
        return parentNode.createObject('MeshVTKLoader', filename=filename, triangulate="1", name=_name, **args)
    else:
        print "ERROR Anatomy.SceneTools.insertMeshLoader: unknown mesh extension:", ext
        return None

def addElements(self,elementsFile,labels):
        femNode=self.scene.nodes["dof"].createChild("femElements")
        femNode.createObject('MeshVTKLoader', name="loaderElements", filename=os.path.join(self.dataRoot,elementsFile))
        femNode.createObject('MeshTopology', src="@loaderElements")
        updateNode=femNode.createChild("allNodesUpdate")
        mo = updateNode.createObject('MechanicalObject', name="mo", position="@../loaderElements.position")
        mo.showObject=False
      #  updateNode.createObject('BranchingCellOffsetsFromPositions', name="cell", template="BranchingImageUC", position ="@mo.position", src="@/images/merge/label", labels=labels)
        updateNode.createObject('LinearMultiMapping', template="Rigid,Affine,Vec3d", input1="@dofRigid", input2="@dofAffine", output="@.", assemble=self.scene.param.assemble) #cell=@cell.cell
        #femNode.createObject('VTKExporter', filename=exportFile, fileFormat="true", overwrite="false", listening="true", edges="false", triangles="false", quads="false", tetras="false", position="@mo.position", pointsDataFields="loader.nid")
        updateNode.activated=False

def insertBranchingImage(parentNode, param, name, obj):
    """ branching image from a mesh using labels
    return [meshNode, branchingimageNode]
    """
    meshNode = SofaPython.Tools.meshLoader(parentNode, obj["mesh"], name="loader_"+name)
    meshToImage = parentNode.createObject('MeshToImageEngine', template="ImageUC", name="image_"+name, position="@[-1].position", triangles="@[-1].triangles", voxelSize=SofaPython.units.length_from_SI(param.voxelSize), padSize=param.padSize, fillInside="true", rotateImage="false",  connectivity="6")
    meshToImage.value=obj["label"]
    if "attachLabel" in obj:
        meshToImage.closingValue=obj["attachLabel"]
    else:
        meshToImage.closingValue=obj["label"]
    biNode = parentNode.createObject('ImageToBranchingImageConverter', name ="bi_"+name, inputImage="@[-1].image", inputTransform="@[-1].transform", coarseningLevels="0", superimpositionType="0")
    if param.showAllImage:
        parentNode.createObject('ImageViewer', name="view_"+meshToImage.name, template="ImageUC", image="@"+meshToImage.name+".image", transform="@"+meshToImage.name+".transform")
    return [meshNode, biNode]

def insertBranchingImageFat(parentNode, param, skin, meshesNotFat=None):
    """ branching image of the fat (included in the skin), removing not fat objects
    return [meshNode, branchingimageNode]
    """
    meshList=[]
    fatImageList=[]

    for skinMesh in skin["mesh"]:
        name = os.path.basename(skinMesh)
        skinPartNode = parentNode.createChild(name)
        SofaPython.Tools.meshLoader(skinPartNode, skinMesh, name="loader_fat")
        meshList.append(name+"/loader_fat")
        #fat image, no bones
        if meshesNotFat is None:
            skinPartNode.createObject('MeshToImageEngine', template="ImageUC", name="image_fat", nbMeshes=1, position="@[-1].position", triangles="@[-1].triangles", voxelSize=SofaPython.units.length_from_SI(param.voxelSize), padSize=param.padSize, fillInside="true", rotateImage="false", value=skin["label"], closingValue=skin["attachLabel"])
        else :
            skinPartNode.createObject('MeshToImageEngine', template="ImageUC", name="image_fat", nbMeshes=1+len(meshesNotFat), position="@[-1].position", triangles="@[-1].triangles", voxelSize=SofaPython.units.length_from_SI(param.voxelSize), padSize=param.padSize, fillInside="true", rotateImage="false", value=skin["label"], closingValue=skin["attachLabel"], **dict(dict({ 'position'+str(i+2): "@"+item+".position" for i,item in enumerate(meshesNotFat) },**{ 'triangles'+str(i+2): "@"+item+".triangles" for i,item in enumerate(meshesNotFat) }),**{ 'value'+str(i+2): 0 for i,item in enumerate(meshesNotFat) } ))
        if param.showAllImage:
            skinPartNode.createObject('ImageViewer', name="view_image_fat", template="ImageUC", image="@image_fat.image", transform="@image_fat.transform")
        skinPartNode.createObject('ImageToBranchingImageConverter', name ="bi_fat", inputImage="@image_fat.image", inputTransform="@image_fat.transform")

        fatImageList.append(name+"/bi_fat")

    meshNode = parentNode.createObject('MergeMeshes', name="mesh_fat", nbMeshes=len(meshList), **dict(dict({"position"+str(i+1): "@"+item+".position" for i,item in enumerate(meshList)}), **{"triangles"+str(i+1): "@"+item+".triangles" for i,item in enumerate(meshList) } ))

    connectLabels = skin["attachLabel"] +" "+ skin["attachLabel"]
    biNode = parentNode.createObject('MergeBranchingImages', name="bi_fat", nbImages=len(fatImageList), connectLabels=connectLabels, connectivity="7", **dict({ 'image'+str(i+1): "@"+item+".outputBranchingImage" for i,item in enumerate(fatImageList) },**{ 'transform'+str(i+1): "@"+item+".outputTransform" for i,item in enumerate(fatImageList) }) )
    if param.showAllImage:
        parentNode.createObject('BranchingImageToImageConverter', template="BranchingImageUC,ImageUC", inputBranchingImage="@bi_fat.branchingImage", conversionType="3")
        parentNode.createObject('ImageViewer', name="view_bi_fat", template="ImageUC", image="@[-1].image", transform="@bi_fat.transform")
    
    return [meshNode, biNode]

def insertLabelImage(parentNode, param, images, connectLabels):
    """ Merge branching images into label image
    """
    labelImage = parentNode.createObject('MergeBranchingImages', name="label", nbImages=len(images), connectLabels=connectLabels, connectivity="7", **dict({ 'image'+str(i+1): "@"+item+".branchingImage" for i,item in enumerate(images) },**{ 'transform'+str(i+1): "@"+item+".transform" for i,item in enumerate(images) }) )
    if param.showMergeImage:
        parentNode.createObject('BranchingImageToImageConverter', template="BranchingImageUC,ImageUC", inputBranchingImage="@label.branchingImage", conversionType="3")
        parentNode.createObject('ImageViewer', name="view_label", template="ImageUC", image="@[-1].image", transform="@label.transform")
    return labelImage

def insertCachedLabelImage(parentNode, param, images, connectLabels):
    labelImageCache=os.path.join(param.cachePath, "label.mhd")
    if not param.forceGenerateCache and os.path.exists(labelImageCache):
        labelImage = parentNode.createObject('ImageContainer', template='BranchingImageUC', name="label", filename=labelImageCache, drawBB=False)
    else:
        labelImage = insertLabelImage(parentNode, param, images, connectLabels)
        parentNode.createObject('ImageExporter', template='BranchingImageUC', image="@label.image", transform="@label.transform", filename=labelImageCache, exportAtEnd="1", printLog="1")
    return labelImage

def insertYoungImage(parentNode, param, labelImage, youngMap):
    """ Young image from label
    """
    parentNode.createObject('TransferFunction', template="BranchingImageUC,BranchingImageD", name="youngTF", inputImage="@"+labelImage+".branchingImage", param=youngMap)
    youngImage = parentNode.createObject('ImageContainer', template="BranchingImageD", name="youngImage", branchingImage="@youngTF.outputImage", transform="@"+labelImage+".transform", drawBB="false")
    return youngImage

def insertCachedYoungImage(parentNode, param, labelImage, youngMap):
    """ If exists reads youngImage from file, if not writes it
    """
    youngImageCache = os.path.join(param.cachePath,"youngImage.mhd")
    if not param.forceGenerateCache and os.path.exists(youngImageCache):
        youngImage = parentNode.createObject('ImageContainer',template='BranchingImageD',name="youngImage", filename=youngImageCache, drawBB=False)
    else:
        youngImage = insertYoungImage(parentNode, param, labelImage, youngMap)
        parentNode.createObject('ImageExporter', template="BranchingImageD", image="@youngImage.image", transform="@youngImage.transform", filename=youngImageCache, exportAtEnd="1", printLog="1")
    return youngImage

def insertShapeFunction(parentNode, param, position, youngImage):
    return parentNode.createObject('VoronoiShapeFunction', name="SF", template="ShapeFunctiond,BranchingImageD", position="@"+position, src="@"+youngImage, method="0", nbRef=param.shapeFunctionNbRef, bias="true" )

def insertCachedShapeFunction(parentNode, param, position, youngImage):
    sfIndicesCache = os.path.join(param.cachePath,"SF_indices.mhd")
    sfWeightsCache = os.path.join(param.cachePath,"SF_weights.mhd")
    if not param.forceGenerateCache and os.path.exists(sfIndicesCache) and os.path.exists(sfWeightsCache):
        parentNode.createObject('ImageContainer',template='BranchingImageUI',name='SF_indices',filename=sfIndicesCache,drawBB='0')
        parentNode.createObject('ImageContainer',template='BranchingImageD',name='SF_weights',filename=sfWeightsCache,drawBB='0')
        sf = parentNode.createObject('ImageShapeFunctionContainer', name='SF', template='ShapeFunctiond,BranchingImageUC', position="@"+position, transform='@SF_weights.transform', weights='@SF_weights.image', indices='@SF_indices.image')
    else:
        sf = insertShapeFunction(parentNode, param, position, youngImage)
        parentNode.createObject('ImageExporter', template="BranchingImageUI", image="@SF.indices", transform="@SF.transform", filename=sfIndicesCache, exportAtEnd="1", printLog="1")
        parentNode.createObject('ImageExporter', template="BranchingImageD", image="@SF.weights", transform="@SF.transform", filename=sfWeightsCache, exportAtEnd="1", printLog="1")
    return sf

def insertAttachedFrame(parentNode, attachedToRigid, index, frame, isAbsolute=True):
    """ insert a frame attached to a frame defined by the Rigid3d in attachedToRigid:index
    frame is defined by [x y z q1 q2 q3 q4] (like a Rigid3d) in attachedToRigid frame, or in world frame if isAbsolute is true
    """
    f = Compliant.Rigid.Frame()
    if (isAbsolute):
        refFrame = Sofa.BaseContext.getObject(parentNode, attachedToRigid[1:]).position[index]
        f = Compliant.Rigid.Frame(refFrame).inv()*Compliant.Rigid.Frame(frame)
    else:
        f.setValue(frame)
    dofs = f.insert(parentNode, name="dofs")
    parentNode.createObject('AssembledRigidRigidMapping', name="mapping", input=attachedToRigid, source = str(index) + " " + str(f), output="@dofs")
    return dofs



