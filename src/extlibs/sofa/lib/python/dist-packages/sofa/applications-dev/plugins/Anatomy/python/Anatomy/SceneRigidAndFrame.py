import os

import SofaPython.Tools
import SofaPython.units
import Compliant.StructuralAPI
import Compliant.Rigid

import Anatomy.AnatomyScene
import Anatomy.SceneTools as SceneTools
import Anatomy.Joints
import testQualityMetric

#def insertVisualFromFile(visuNode, file, color, labels, param):
#    visuNode.createObject('VisualModel', name="visual", fileMesh=file, color=SofaPython.Tools.listToStr(color))
#    visuNode.createObject('BranchingCellOffsetsFromPositions', name="cell", template="BranchingImageUC", position ="@visual.position", src="@/images/merge/label", labels=labels)
#    visuNode.createObject('LinearMultiMapping', template="Rigid,Affine,ExtVec3f", cell="@cell.cell", input1="@/dofRigid", input2="@/dofAffine", output="@.", assemble=scene.param.assemble)

def insertVisualFromMesh(visuNode, scene, mesh, color, labels):
    visuNode.createObject('VisualModel', name="visual", position="@"+mesh+".position", triangles="@"+mesh+".triangles", color=SofaPython.Tools.listToStr(color))
    SceneTools.insertLinearMapping(visuNode, scene, "@visual.position", labels, "ExtVec3f")

def createScene(rootNode, scene, landmarks):
    """ Create a simulation scene based on frames and articulated rigids
    """

    if not os.path.exists(scene.param.cachePath):
        os.makedirs(scene.param.cachePath)

    rootNode.createObject('RequiredPlugin', pluginName="Compliant")
    rootNode.createObject('RequiredPlugin', pluginName="Flexible")
    rootNode.createObject('RequiredPlugin', pluginName="image")
    rootNode.createObject('RequiredPlugin', pluginName="BranchingImage")
    rootNode.createObject('RequiredPlugin', pluginName="Anatomy")
    #rootNode.createObject('VisualStyle', displayFlags='hideCollisionModels hideMappings hideForceFields')
    rootNode.createObject('CompliantAttachButtonSetting', compliance="0.001")
    rootNode.findData('dt').value=0.01

    rootNode.findData('gravity').value='0 0 0'

    Anatomy.SceneTools.insertSolver(rootNode, scene.param)

    rootNode.createObject('VisualStyle', displayFlags="showBehaviorModels" )

    ## create bones rigid bodies
    bonesNode = rootNode.createChild('bones')
    for name,bone in scene.bones.iteritems():
#        print "bone", name, bone
        r = Compliant.StructuralAPI.RigidBody(bonesNode, name)
        boneRigidFile = os.path.join(scene.param.cachePath,name+".rigid")
        if not os.path.exists(boneRigidFile):
            Compliant.Rigid.generate_rigid(bone["mesh"], SofaPython.units.massDensity_from_SI(scene.param.density_bone), rigidFilename=boneRigidFile)
            print "Rigid file generated:", boneRigidFile
        r.setFromRigidFile(boneRigidFile)
        r.addVisualModel(bone["mesh"])
        r.dofs.showObject=True
        r.dofs.showObjectScale=SofaPython.units.length_from_SI(scene.param.showRigidScale)
        bone["sofaObject"] = r
        if bone["isFixed"]:
            bone["sofaObject"].node.createObject('FixedConstraint')

    ## create joints

    for jointName,joint in scene.joints.iteritems():
#        print "joint:", jointName
        offset1 = scene.bones[joint.bone1]["sofaObject"].addOffset("offset-"+jointName, joint.offset1)
        offset1.dofs.showObject=True
        offset1.dofs.showObjectScale=SofaPython.units.length_from_SI(0.04)

        offset2 = scene.bones[joint.bone2]["sofaObject"].addOffset("offset-"+jointName, joint.offset2)
        offset2.dofs.showObject=True
        offset2.dofs.showObjectScale=SofaPython.units.length_from_SI(0.04)
        j=joint.type(name=jointName, node1=offset1.node, node2=offset2.node, compliance=scene.param.joint_compliance)
        joint.sofaObject=j

    # dof Rigid
    scene.addNode(rootNode.createChild('dofRigid'))
    scene.nodes["dofRigid"].createObject('MechanicalObject', template="Rigid", name="dof", showObject="false", showObjectScale=SofaPython.units.length_from_SI(0.05))
    input = ""
    indexPairs = ""
    for i,b in enumerate(scene.bones.values()):
        input = input + '@'+bonesNode.name+'/'+b["sofaObject"].node.name+"/ "
        indexPairs += str(i) + " 0 "
    scene.nodes["dofRigid"].createObject('SubsetMultiMapping', template = 'Rigid,Rigid', input = input , output = '@./', indexPairs=indexPairs, applyRestPosition=True )

    if len(scene.skin)==0:
        return rootNode

    ## images
    imagesNode = rootNode.createChild('images')
    images = []
    meshesNotFat = []
    ## images bone
    imagesBoneNode = imagesNode.createChild('bones')
    for name,bone in scene.bones.iteritems():
#        print "image bone", name, bone
        [meshNode, biNode] = Anatomy.SceneTools.insertBranchingImage(imagesBoneNode, scene.param, name, bone)
        meshLoader = imagesBoneNode.getPathName() + "/" + meshNode.name
        meshesNotFat.append(meshLoader)
        bone["meshLoader"] = meshLoader
        images.append(imagesBoneNode.getPathName() + "/" + biNode.name)

    ## images skin (fat)
    imagesFatNode = imagesNode.createChild('fat')
    imagesFatNode.createObject('VisualStyle', displayFlags="hideWireframe")

    [meshSkinNode, biNode] = Anatomy.SceneTools.insertBranchingImageFat(imagesFatNode, scene.param, scene.skin, meshesNotFat)
    images.append(imagesFatNode.getPathName() + "/" + biNode.name)
    meshSkinPath = imagesFatNode.getPathName() + "/" + meshSkinNode.name

    ## Merge
    imageMergeNode = imagesNode.createChild('merge')

#    labelImage = Anatomy.SceneTools.insertLabelImage(imageMergeNode, param, images, scene.computeConnectionLabels())
#    youngImage = Anatomy.SceneTools.insertYoungImage(imageMergeNode, param, labelImage.name, scene.computeYoungMap(param))

    labelImage = Anatomy.SceneTools.insertCachedLabelImage(imageMergeNode, scene.param, images, scene.computeConnectionLabels())
    youngImage = Anatomy.SceneTools.insertCachedYoungImage(imageMergeNode, scene.param, labelImage.name, scene.computeYoungMap(scene.param))

    rigid_pos=""
    SFindex=0
    for name,bone in scene.bones.iteritems():
        # hack to have a point belonging to each bone
        rigid_pos += " " + SofaPython.Tools.listToStr(bone["fixedPosition"])
        SFindex+=1
        scene.bones[name]["SFindex"]=SFindex
#        print "fixedPosition:", name, bone["fixedPosition"]

    scene.addNode(rootNode.createChild('dofAffine'))
    scene.nodes["dofAffine"].createObject('ImageSampler', template="BranchingImageD", name="sampler", src="@"+imageMergeNode.getPathName()+"/"+youngImage.name, method="1", param=str(scene.param.numSoftFrames)+" 1", fixedPosition=rigid_pos)
    scene.nodes["dofAffine"].createObject('MechanicalObject', template="Affine", name="dof", showObject="true", showObjectScale=SofaPython.units.length_from_SI(0.01), position="@sampler.position" )

    ## simulation DOFs

    scene.addNode(rootNode.createChild("dof"))
    scene.nodes["dof"].createObject('MergeMeshes', name="mergedSamples", nbMeshes="2", position1=rigid_pos,  position2="@/dofAffine/sampler.position" )

    Anatomy.SceneTools.insertCachedShapeFunction(scene.nodes["dof"], scene.param, "mergedSamples.position", imageMergeNode.getPathName()+"/"+youngImage.name)

    scene.nodes["dofAffine"].addChild(scene.nodes["dof"])
    scene.nodes["dofRigid"].addChild(scene.nodes["dof"])

    ## Simu
    scene.simuNode = scene.nodes["dof"].createChild('simu')

    ##  FAT
    behaviorFatNode= scene.simuNode.createChild("behaviorFat")
    behaviorFatNode.createObject('ImageGaussPointSampler', name="sampler", template="BranchingImageD,BranchingImageUC",  indices="@../../SF.indices", weights="@../../SF.weights", transform="@../../SF.transform", method="2", order="1", targetNumber=scene.param.numGaussPoints, mask="@"+imageMergeNode.getPathName()+"/label.branchingImage", maskLabels=scene.skin["label"]+" "+scene.skin["attachLabel"],  clearData="true", showSamplesScale=scene.param.showSamplesScale)
    behaviorFatNode.createObject('MechanicalObject', template="F331")
    behaviorFatNode.createObject('BranchingCellOffsetsFromPositions', name="cell", template="BranchingImageUC", position ="@sampler.position", src="@/images/merge/label", labels=scene.skin["label"]+" "+scene.skin["attachLabel"])
    behaviorFatNode.createObject('LinearMultiMapping', template="Rigid,Affine,F331", cell="@cell.cell", input1="@/dofRigid", input2="@/dofAffine", output="@.", assemble=scene.param.assemble)
    ENode = behaviorFatNode.createChild("E")
    ENode.createObject('MechanicalObject',  template="E331", name="E")
    ENode.createObject('CorotationalStrainMapping', template="F331,E331", assemble=scene.param.assemble)
    ENode.createObject('HookeForceField',  template="E331", youngModulus= SofaPython.units.elasticity_from_SI(scene.param.young_fat), poissonRatio="0.4", viscosity="0", assemble=scene.param.assemble, isCompliance=False)

    ## Skin simu
    skinNode = scene.simuNode.createChild("behaviorSkin")
    skinNode.createObject('Mesh', name="mesh", position="@"+meshSkinPath+".position", triangles="@"+meshSkinPath+".triangles")
    skinNode.createObject('MechanicalObject')
    skinNode.createObject('UniformMass', totalMass=scene.param.weight_skin)
    skinNode.createObject('BranchingCellOffsetsFromPositions', name="cell", template="BranchingImageUC", position ="@mesh.position", src="@/images/merge/label", labels=scene.skin["label"]+" "+scene.skin["attachLabel"])
    skinNode.createObject('LinearMultiMapping', template="Rigid,Affine,Vec3d",  cell="@cell.cell", input1="@/dofRigid", input2="@/dofAffine", output="@.", assemble=scene.param.assemble)

    ## Visu
    visuNode = scene.nodes["dof"].createChild('visu')

    ## Skin visu
    visuSkin = visuNode.createChild('skin')
    insertVisualFromMesh(visuSkin, scene, meshSkinPath, scene.param.color["skin"], scene.skin["label"]+" "+scene.skin["attachLabel"])
	
    testQualityMetric.insertMeshQualityVisu(scene.nodes["dof"], meshSkinPath, scene.skin["attachLabel"],scene.param)
	
#    ## Bone visu
#    for name,bone in scene.bones.iteritems():
#        print "visu bone", name, bone["label"]
#        visuBone = visuNode.createChild(name)
#        insertVisualFromMesh(visuBone, bone["meshLoader"], scene.param.color["bone"], bone["label"], param)

    ## Bone SF visu
    for name,bone in scene.bones.iteritems():
        if "showShapeFunction" in bone and bone["showShapeFunction"] is True:
            visuBone = visuNode.createChild(name+"SF")
            visuBone.createObject('BranchingImageToImageConverter', template="BranchingImageUI,ImageUI", name="indices", inputBranchingImage="@/dof/SF.indices", conversionType=0)
            visuBone.createObject('BranchingImageToImageConverter', template="BranchingImageD,ImageD", name="weights", inputBranchingImage="@/dof/SF.weights", conversionType=0)

            visuBone.createObject('ImageShapeFunctionSelectNode', template="ImageD", name="selectNode", shapeFunctionWeights="@weights.image", shapeFunctionIndices="@indices.image", nodeIndex=bone["SFindex"])
            visuBone.createObject('ImageViewer', template="ImageD", name="viewerImage", image="@selectNode.nodeWeights", transform="@/dof/SF.transform")



    ## Mapped entities
    mappedNode=scene.nodes["dof"].createChild("mappedEntities")
    for name,entity in scene.mappedEntity.iteritems():
        entityNode=mappedNode.createChild(name)
        meshLoader = SofaPython.Tools.meshLoader(entityNode, entity["mesh"], name="loader")
        entityNode.createObject('MechanicalObject', name="mo", position="@loader.position")
        entityNode.createObject('BranchingCellOffsetsFromPositions', name="cell", template="BranchingImageUC", position ="@loader.position", src="@/images/merge/label", labels=str(scene.skin["label"]))
        entityNode.createObject('LinearMultiMapping', template="Rigid,Affine,Vec3d", cell="@cell.cell", input1="@/dofRigid", input2="@/dofAffine", output="@.", assemble=scene.param.assemble)
        entityVisuNode=entityNode.createChild('visu')
        entityVisuNode.createObject('OglModel', fileMesh=entity["mesh"])
#        entityNode.createObject('OglModel', position="@../loader.position", triangles="@../loader.triangles")
        entityVisuNode.createObject('IdentityMapping', template="Vec3d,ExtVec3f", assemble=scene.param.assemble)

    return rootNode
