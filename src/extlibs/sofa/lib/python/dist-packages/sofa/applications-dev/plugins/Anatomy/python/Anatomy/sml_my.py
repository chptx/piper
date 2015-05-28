import os
import os.path

from SofaPython import units
from SofaPython.Tools import listToStr as concat
import BranchingImage.API

import SofaPython.sml
import Compliant.sml
import ContactMapping.sml
import Flexible.API

import Tools

def insertBiFromSolid(parentNode, solid, entitiesProp, voxelSize, material):
    """ build a branchingimage from sml solid, and add values in entity properties.
        all vertex groups are handled in different rois.
        inside value = surface value.
        meshes are supposed to be closed.
     """
    bi = BranchingImage.API.Image(parentNode, solid.name)

    # add prop
    prop = entitiesProp.addEntity(solid.name, density=material.density(solid.material), youngModulus=material.youngModulus(solid.material))

    for mesh in solid.mesh:
        # parse rois:
        roiIndices=list()
        roiValue = list()
        for name,item in mesh.group.iteritems():
            roiIndices.append(item.index)
            roiValue.append(entitiesProp.addROI(solid.name, name))
        # add mesh
        bi.addMeshLoader(mesh.source, value=prop.roi["surface"], roiValue=roiValue, roiIndices=roiIndices)

    bi.addMeshToImage(units.length_from_SI(voxelSize))
    bi.addImageToBranching()
    # bi.addViewer()
    # bi.addMeshVisual()
    return bi

def insertBiFromModel(scene):
    """ insert branchingimages for each solid and merge them into a label image, compute young and density images also
    """
    # images
    scene.createChild(scene.node, "image")
    # bones
    if "bone" in scene.model.solidsByTag:
        for solid in scene.model.solidsByTag["bone"]:
            scene.biBones[solid.id] = insertBiFromSolid(scene.nodes["image"], solid, scene.entitiesProp, scene.param.voxelSize, scene.material)

    # ligaments
    if "ligament" in scene.model.solidsByTag:
        for solid in scene.model.solidsByTag["ligament"]:
            scene.biLigaments[solid.id] = insertBiFromSolid(scene.nodes["image"], solid, scene.entitiesProp, scene.param.voxelSize, scene.material)

    # muscles
    if "muscle" in scene.model.solidsByTag:
        for solid in scene.model.solidsByTag["muscle"]:
            scene.biMuscles[solid.id] = insertBiFromSolid(scene.nodes["image"], solid, scene.entitiesProp, scene.param.voxelSize, scene.material)

    # flesh
    """ no vertex group  handling.
        inside value != surface value.
        meshes can be opened.
        all meshes from other solids are painted black
    """
    if "skin" in scene.model.solidsByTag:
        scene.biFlesh = BranchingImage.API.Image(scene.nodes["image"], "Flesh")
        Prop = scene.entitiesProp.addEntity("Flesh", density=scene.material.density("flesh"), youngModulus=scene.material.youngModulus("flesh"))
        for solid in scene.model.solidsByTag["skin"]:
            for mesh in solid.mesh:
                scene.biFlesh.addMeshLoader(mesh.source, value=Prop.roi["surface"], insideValue=Prop.roi["inside"], closingValue=Prop.roi["closing"])
        for bi in scene.biBones.values() + scene.biLigaments.values() + scene.biMuscles.values():
            for m in bi.meshes.values():
                scene.biFlesh.addExternMesh(m.mesh, 0)
        scene.biFlesh.addMeshToImage(units.length_from_SI(scene.param.voxelSize))
        scene.biFlesh.addImageToBranching()
        # scene.biFlesh.addViewer()
        # scene.biFlesh.addAllMeshVisual(color=[1.,0.75,0.75,0.5])

    # connections
    # attached contact
    for c in scene.model.attachedContacts.values():
        roi1 = c.surfaces[0].group
        if roi1 is None :
            roi1="surface"
        roi2 = c.surfaces[1].group
        if roi2 is None :
            roi2="surface"
#            print c.surfaces[0].solid.name +" "+ c.surfaces[1].solid.name+" "+ roi1 +" "+roi2
        scene.entitiesProp.connect( entity1 = c.surfaces[0].solid.name, entity2 = c.surfaces[1].solid.name, roi1 = roi1 , roi2 = roi2 )

    # flesh connected to everything else
    if "Flesh" in scene.entitiesProp.entities.keys():
        for n in scene.entitiesProp.entities.keys():
            if n is not "Flesh":
                scene.entitiesProp.connectAll("Flesh", n)

    print "getConnectionString:", scene.entitiesProp.getConnectionString()
    # print "getYoungMap():", scene.entitiesProp.getYoungMap()
    scene.entitiesProp.write(scene.dataDir)

    mergeNode = scene.createChild(scene.nodes["image"], "merge")
    # label
    images = [scene.biFlesh] if scene.biFlesh is not None else list()
    images += scene.biBones.values() + scene.biLigaments.values() + scene.biMuscles.values()
    scene.labelImage = BranchingImage.API.Image.createMergeBranchingImages(mergeNode, "label", images, scene.entitiesProp.getConnectionString())
    scene.labelImage.addExporter(directory=scene.dataDir)
    scene.labelImage.addViewer()
    # young
    scene.youngImage = BranchingImage.API.Image.createTransferFunction(mergeNode, "young", scene.labelImage, scene.entitiesProp.getYoungMap())
    scene.youngImage.addExporter(directory=scene.dataDir)
    # density
    scene.densityImage = BranchingImage.API.Image.createTransferFunction(scene.nodes["merge"], "density", scene.labelImage, scene.entitiesProp.getDensityMap())
    scene.densityImage.addExporter(directory=scene.dataDir)

def insertBehaviorHooke(solid, parentNode, scene):
    """ insert Hooke behavior for this solid
        @todo: do not put scene as parameter to make it reusable if necessary
    """
    # TODO: use precomputed gauss points, saved into a file
    behavior = Flexible.API.Behavior(parentNode, 'behavior_'+solid.name, type="331", labelImage=scene.labelImage, labels=scene.entitiesProp.entities[solid.name].allLabels())
    behavior.addGaussPointSampler(scene.shapeFunction, 10)
    behavior.addMechanicalObject(scene.nodes["dofRigid"], scene.nodes["dofAffine"])
    behavior.addHooke(youngModulus=scene.material.youngModulus(solid.material), 
                      poissonRatio=scene.material.poissonRatio(solid.material) )

def insertDeformable(solid, parentNode, dofRigidNode=None, dofAffineNode=None, labelImage=None, labels=None, color=[1,1,1,1]):
    """ insert a deformable + visual for this solid
    """
    deformables=dict()
    for mesh in solid.mesh:
        deformable = Flexible.API.Deformable(parentNode,'collision_'+mesh.name)
        # @todo: apply solid position
        deformable.addMesh(mesh.source)
        deformable.addMapping(dofRigidNode,dofAffineNode, labelImage=labelImage, labels=labels)
        deformable.addVisual(color)
    return deformable

class ScenePrepare(Compliant.sml.SceneArticulatedRigid):
    """ Builds a (sub)scene from an anatomy model 
    pre compute shapeFunction
    # @todo write affine samples
    # @todo write gauss point in flesh
    """
    def __init__(self, parentNode, model, dataDir):
        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))

        self.param.voxelSize = 5E-3 # mm
        self.param.nbAffineFrames = 10
        self.param.nbGaussPoints = 30
        
        self.param.showAffine = False
        self.param.showAffineScale = 10E-3

        self.dataDir=dataDir
        if not os.path.exists(dataDir):
            os.mkdir(dataDir)

        self.entitiesProp = Tools.EntityProperties()

        # add rigid tag to bones
        if "bone" in self.model.solidsByTag:
            for bone in self.model.solidsByTag["bone"]:
                bone.tags.add("rigid")
        model.updateTag()

        self.biBones=dict()
        self.biLigaments=dict()
        self.biMuscles=dict()
        self.biFlesh=None
        self.labelImage=None
        self.youngImage=None
        self.densityImage=None
        self.shapeFunction=None
        self.AffineMass=None

    def createScene(self):

        Compliant.sml.SceneArticulatedRigid.createScene(self)

        self.node.createObject("RequiredPlugin", pluginName="Image")
        self.node.createObject("RequiredPlugin", pluginName="BranchingImage")
        self.node.createObject("RequiredPlugin", pluginName="Flexible")

        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')
        self.node.createObject('BackgroundSetting',color='1 1 1')

        if self.rigids :
            self.createChild(self.node, "dofRigid")
            bonesId = self.insertMergeRigid(self.nodes["dofRigid"], "bone")
        else :
            self.nodes["dofRigid"] = None
        
        insertBiFromModel(self)

        # get a point on each bone
        bonesVertex=list()
        if "bone" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["bone"]:
                bonesVertex.append(Tools.getFirstVertex(solid.mesh[0].source))

        # dof affine
        dofAffine = BranchingImage.API.Sampler(self.node, "dofAffine")
        self.nodes["dofAffine"] = dofAffine.node
        dofAffine.addImageSampler(self.youngImage, self.param.nbAffineFrames, fixedPosition=bonesVertex)
        dofAffine.addMechanicalObject(showObject=self.param.showAffine, showObjectScale=units.length_from_SI(self.param.showAffineScale))
        # @todo export the samples

        # "all" dof
        dofNode = self.createChild(self.node, "dof")
        if not self.nodes["dofRigid"] is None:
            self.nodes["dofRigid"].addChild(dofNode)
        self.nodes["dofAffine"].addChild(dofNode)
        mergedSamples = dofNode.createObject("MergeMeshes", name="mergedSamples", nbMeshes="2", position1=SofaPython.Tools.listListToStr(bonesVertex),  position2="@"+ SofaPython.Tools.getObjectPath(dofAffine.sampler)+".position")

        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(dofNode, mergedSamples)
        self.shapeFunction.addVoronoi(self.youngImage)
        self.shapeFunction.addExporter(directory=self.dataDir)

class SceneSimu(Compliant.sml.SceneArticulatedRigid):
    """ Builds a (sub)scene from an anatomy model 
    [tag]bone are simulated as RigidBody
    Compliant joints are setup between the rigids 
    # @todo read affine samples """
    
    def __init__(self, parentNode, model, dataDir):
        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)
        
        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))

        self.param.contactCompliance = 1e-2 # s^2/kg
        self.slidingContacts = dict()
        self.registrations = dict()

        self.param.nbAffineFrames = 10
        self.param.nbGaussPoints = 30

        self.param.showAffine = False
        self.param.showAffineScale = 0.01
        self.param.color = {"skin":[1.,0.75,0.75,0.5], "ligament":[.2,.2,1,1], "muscle":[1,.2,.2,1], "target":[.2,.2,1,1]}
        
        # registration params
        self.param.blendingFactor=0
        self.param.normalThreshold=0
        self.param.outlierThreshold=0
        self.param.ICPstiffness=1

        self.dataDir = dataDir
        self.entitiesProp=None
        self.deformables=dict()

        # add rigid tag to bones
        if "bone" in self.model.solidsByTag:
            for bone in self.model.solidsByTag["bone"]:
                bone.tags.add("rigid")
        model.updateTag()

        self.labelImage=None
        self.shapeFunction=None
        self.AffineMass=None
        self.deformables=dict()

    def createScene(self):

        Compliant.sml.SceneArticulatedRigid.createScene(self)

        self.entitiesProp = Tools.EntityProperties.read(self.dataDir)
        
        self.node.createObject("RequiredPlugin", pluginName="Image")
        self.node.createObject("RequiredPlugin", pluginName="BranchingImage")
        self.node.createObject("RequiredPlugin", pluginName="Flexible")
        if len(self.model.slidingContacts) !=0 :
            self.node.createObject("RequiredPlugin", pluginName="ContactMapping")
        if len(self.model.registrations) !=0 :
            self.node.createObject("RequiredPlugin", pluginName="Registration")

        self.node.createObject('VisualStyle', displayFlags="showBehaviorModels showVisual" )
        self.node.createObject('BackgroundSetting',color='1 1 1')

        if self.rigids :
            self.createChild(self.node, "dofRigid")
            bonesId = self.insertMergeRigid(self.nodes["dofRigid"], "bone")
        else:
            self.nodes["dofRigid"] = None

        # images
        imageNode = self.createChild(self.node, "image")
        self.labelImage = BranchingImage.API.Image(imageNode, "label")
        self.labelImage.addContainer(directory=self.dataDir)

        youngImage = BranchingImage.API.Image(imageNode, "young", "ImageD")
        youngImage.addContainer(directory=self.dataDir)
        
        # get a point on each bone
        bonesVertex=list()
        if "bone" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["bone"]:
                bonesVertex.append(Tools.getFirstVertex(solid.mesh[0].source))
            
        dofAffine = BranchingImage.API.Sampler(self.node, "dofAffine")
        self.nodes["dofAffine"] = dofAffine.node
        dofAffine.addImageSampler(youngImage, self.param.nbAffineFrames, fixedPosition=bonesVertex) # @todo load it from a file too
        dofAffine.addMechanicalObject(showObject=self.param.showAffine, showObjectScale=units.length_from_SI(self.param.showAffineScale))
        
        # "all" dof
        dofNode = self.createChild(self.node, "dof")
        if not self.nodes["dofRigid"] is None:
            self.nodes["dofRigid"].addChild(dofNode)
        self.nodes["dofAffine"].addChild(dofNode)
        mergedSamples = dofNode.createObject("MergeMeshes", name="mergedSamples", nbMeshes="2", position1=SofaPython.Tools.listListToStr(bonesVertex),  position2="@"+ SofaPython.Tools.getObjectPath(dofAffine.sampler)+".position")

        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(dofNode, mergedSamples)
        self.shapeFunction.addContainer(directory=self.dataDir)

        # sliding contacts
        for c in self.model.slidingContacts.values():
            print "add sliding contact:", c.name
            contact = ContactMapping.sml.insertContact(c, self.rigids, self.param)
            contact.compliance.isCompliance='0'
#            contact.mapping.restLength = str(SofaPython.units.length_from_SI(0.005))
            self.slidingContacts[c.name] = contact

        #Ligament
        if "ligament" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["ligament"]:
                insertBehaviorHooke(solid, self.nodes["dof"], self)
                self.deformables[solid.id] = insertDeformable(solid, self.nodes["dof"], self.nodes["dofRigid"], self.nodes["dofAffine"],labelImage=self.labelImage,labels=self.entitiesProp.entities[solid.name].allLabels(), color=self.param.color["ligament"])

        #Muscle
        if "muscle" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["muscle"]:
                insertBehaviorHooke(solid, self.nodes["dof"], self)
                self.deformables[solid.id] = insertDeformable(solid, self.nodes["dof"], self.nodes["dofRigid"], self.nodes["dofAffine"],labelImage=self.labelImage,labels=self.entitiesProp.entities[solid.name].allLabels(), color=self.param.color["muscle"])

        #Flesh
        if "Flesh" in self.entitiesProp.entities:
            ## Behavior
            # @todo: use precomputed gauss points, saved into a file
            behavior = Flexible.API.Behavior(self.nodes["dof"], 'behavior_Flesh', type="331", labelImage=self.labelImage, labels=self.entitiesProp.entities['Flesh'].allLabels())
            behavior.addGaussPointSampler(self.shapeFunction, self.param.nbGaussPoints)
            behavior.addMechanicalObject(self.nodes["dofRigid"], self.nodes["dofAffine"])
            behavior.addHooke(youngModulus=self.material.youngModulus("flesh"),
                              poissonRatio=self.material.poissonRatio("flesh") )

            for solid in self.model.solidsByTag["skin"]:
                self.deformables[solid.id] = insertDeformable(solid, self.nodes["dof"], self.nodes["dofRigid"], self.nodes["dofAffine"],labelImage=self.labelImage,labels=self.entitiesProp.entities['Flesh'].allLabels(), color=self.param.color["skin"])

        # Mass
        self.densityImage = BranchingImage.API.Image(imageNode, "density", imageType="ImageD")
        self.densityImage.addContainer(directory=self.dataDir)
        self.AffineMass = Flexible.API.AffineMass(self.nodes["dof"], self.nodes["dofAffine"])
        self.AffineMass.massFromDensityImage(self.nodes["dofRigid"], self.densityImage)


        # Registration
        # @todo: move some of these to Registration.API ?
        # @todo: handle targets shared among different sources (load target only once, and indentitymultimap the sources)
        # @todo: detect if target model is simulated

        # load targets
        if self.model.registrations:
            self.createChild(self.node, "Targets")
            for r in self.model.registrations.values():
                mesh = r.surfaces[1].mesh

                target = Flexible.API.Deformable(self.nodes["Targets"],mesh.name)
                target.addMesh(mesh.source, offset = r.surfaces[1].solid.position)
                target.addVisual(self.param.color["target"])

                if r.surfaces[1].group:
                    target.addSubset(r.surfaces[1].mesh.group[r.surfaces[1].group].index)
                    target.subset.addNormals()
                    target = target.subset
                else:
                    target.addNormals()

                source = self.deformables[r.surfaces[0].solid.id][r.surfaces[0].mesh.id]
                if r.surfaces[0].group:
                    source.addSubset(r.surfaces[0].mesh.group[r.surfaces[0].group].index)
                    source.subset.addNormals()
                    source = source.subset
                else:
                    source.addNormals()

                source.node.createObject('ClosestPointRegistrationForceField', name='ICP', template='Vec3d',
                                    sourceTriangles='@'+source.topology.name+'.triangles' , sourceNormals='@'+source.normals.name+'.normals',
                                    position='@'+SofaPython.Tools.getObjectPath(target.topology)+'.position' ,  triangles='@'+SofaPython.Tools.getObjectPath(target.topology)+'.triangles', normals='@'+SofaPython.Tools.getObjectPath(target.normals)+'.normals',
                                    stiffness=self.param.ICPstiffness, blendingFactor=self.param.blendingFactor, normalThreshold=self.param.normalThreshold, outlierThreshold=self.param.outlierThreshold,
                                    rejectOutsideBbox='0', rejectBorders='0',
                                    cacheSize='4',  damping='0', drawColorMap='0')


class SceneScalePrepare(SofaPython.sml.BaseScene):

    def __init__(self, parentNode, model, dataDir):
        SofaPython.sml.BaseScene.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))
        # the youngModulus is a regularization factor
        # we want the bones to resize, let's tune their youngModulus
        self.material.data["bone"]["youngModulus"] = 5*self.material.data["flesh"]["youngModulus"]
        
        self.param.voxelSize = 5E-3 # mm
        self.param.nbAffineFrames = 10
        self.param.showAffine = False
        self.param.showAffineScale = 0.01
        self.dataDir=dataDir
        if not os.path.exists(dataDir):
            os.mkdir(dataDir)
        self.entitiesProp = Tools.EntityProperties()

        self.biBones=dict()
        self.biLigaments=dict()
        self.biMuscles=dict()
        self.biFlesh=None
        self.labelImage=None
        self.youngImage=None
        self.densityImage=None
        self.shapeFunction=None
        self.AffineMass=None

    def createScene(self):
        self.node.createObject("RequiredPlugin", pluginName="Image")
        self.node.createObject("RequiredPlugin", pluginName="BranchingImage")
        self.node.createObject("RequiredPlugin", pluginName="Flexible")
        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')

        insertBiFromModel(self)

        # dof affine
        dofAffine = BranchingImage.API.Sampler(self.node, "dofAffine")
        self.nodes["dofAffine"] = dofAffine.node
        dofAffine.addImageSampler(self.youngImage, self.param.nbAffineFrames)
        dofAffine.addMechanicalObject(showObject=self.param.showAffine, showObjectScale=units.length_from_SI(self.param.showAffineScale))
        # @todo export the samples
        
        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(self.nodes["dofAffine"], dofAffine.sampler)
        self.shapeFunction.addVoronoi(self.youngImage)
        self.shapeFunction.addExporter(directory=self.dataDir)


class SceneScale(SofaPython.sml.BaseScene):

    def __init__(self, parentNode, model, dataDir):
        SofaPython.sml.BaseScene.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))
        # the youngModulus is a regularization factor
        # we want the bones to resize, let's tune their youngModulus
        self.material.data["bone"]["youngModulus"] = 5*self.material.data["flesh"]["youngModulus"]    
        
        self.param.nbAffineFrames = 10
        self.param.nbGaussPoints = 30

        self.param.showAffine = True
        self.param.showAffineScale = 0.01
        self.param.color = {"skin":[1.,0.75,0.75,0.5],"bone":[.8,.8,.8,1], "ligament":[.2,.2,1,1], "muscle":[1,.2,.2,1]}
        
        self.dataDir = dataDir
        self.entitiesProp=None
        
        self.deformables = dict()

        self.labelImage=None
        self.shapeFunction=None
        self.AffineMass=None

    def createScene(self):

        self.entitiesProp = Tools.EntityProperties.read(self.dataDir)
        
        self.node.createObject("RequiredPlugin", pluginName="Image")
        self.node.createObject("RequiredPlugin", pluginName="BranchingImage")
        self.node.createObject("RequiredPlugin", pluginName="Flexible")
        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')

        # images
        imageNode = self.createChild(self.node, "image")
        self.labelImage = BranchingImage.API.Image(imageNode, "label")
        self.labelImage.addContainer(directory=self.dataDir)
        youngImage = BranchingImage.API.Image(imageNode, "young", "ImageD")
        youngImage.addContainer(directory=self.dataDir)
        
        self.nodes["dofRigid"] = None
        dofAffine = BranchingImage.API.Sampler(self.node, "dofAffine")
        self.nodes["dofAffine"] = dofAffine.node
        dofAffine.addImageSampler(youngImage, self.param.nbAffineFrames) # TODO load it from a file too
        dofAffine.addMechanicalObject(showObject=self.param.showAffine, showObjectScale=units.length_from_SI(self.param.showAffineScale))
        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(self.nodes["dofAffine"], dofAffine.sampler)
        self.shapeFunction.addContainer(directory=self.dataDir)
        
        # Bones
        if "bone" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["bone"]:
                insertBehaviorHooke(solid, self.nodes["dofAffine"], self)
                self.deformables[solid.id] = insertDeformable(solid, self.nodes["dofAffine"], None, self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.name].allLabels(), color=self.param.color["bone"])
        
        #Flesh
        if "Flesh" in self.entitiesProp.entities:
            ## Behavior
            # TODO: use precomputed gauss points, saved into a file
            behavior = Flexible.API.Behavior(self.nodes["dofAffine"], 'behavior_Flesh', type="331", labelImage=self.labelImage, labels=self.entitiesProp.entities['Flesh'].allLabels())
            behavior.addGaussPointSampler(self.shapeFunction, self.param.nbGaussPoints)
            behavior.addMechanicalObject(self.nodes["dofRigid"], self.nodes["dofAffine"])
            behavior.addHooke(youngModulus=self.material.youngModulus("flesh"),
                              poissonRatio=self.material.poissonRatio("flesh") )

            for solid in self.model.solidsByTag["skin"]:
                for mesh in solid.mesh:
                    deformable = Flexible.API.Deformable(self.nodes["dofAffine"],'collision_'+mesh.name)
                    deformable.addMesh(mesh.source)
                    deformable.addMapping(self.nodes["dofRigid"], self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities['Flesh'].allLabels())
                    deformable.addVisual(self.param.color["skin"])

        # Mass
        self.densityImage = BranchingImage.API.Image(imageNode, "density", imageType="ImageD")
        self.densityImage.addContainer(directory=self.dataDir)
        self.AffineMass = Flexible.API.AffineMass(self.nodes["dofAffine"], self.nodes["dofAffine"])
        self.AffineMass.massFromDensityImage(self.nodes["dofRigid"], self.densityImage)
        
