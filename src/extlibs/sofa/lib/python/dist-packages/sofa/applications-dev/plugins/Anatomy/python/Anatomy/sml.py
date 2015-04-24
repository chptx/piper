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
    behavior = Flexible.API.Behavior(parentNode, 'behavior'+solid.name, type="331", labelImage=scene.labelImage, labels=scene.entitiesProp.entities[solid.name].allLabels())
    behavior.addGaussPointSampler(scene.shapeFunction, 10)
    behavior.addMechanicalObject(scene.nodes["dofRigid"], scene.nodes["dofAffine"])
    behavior.addHooke(youngModulus=scene.material.youngModulus(solid.material), 
                      poissonRatio=scene.material.poissonRatio(solid.material) )

def insertDeformable(solid, parentNode, scene, color):
    """ insert a deformable + visual for this solid
        @todo: do not put scene as parameter to make it reusable if necessary
    """
    for mesh in solid.mesh:
        deformable = Flexible.API.Deformable(parentNode,'collision'+mesh.name)
        deformable.addMesh(mesh.source)
        deformable.addMapping(scene.nodes["dofRigid"], scene.nodes["dofAffine"], labelImage=scene.labelImage, labels=scene.entitiesProp.entities[solid.name].allLabels())
        deformable.addVisual(color)

class ScenePrepare(Compliant.sml.SceneArticulatedRigid):
    """ Builds a (sub)scene from an anatomy model 
    pre compute shapeFunction
    # TODO write affine samples
    # TODO write gauss point in flesh
    """
    def __init__(self, parentNode, model, dataDir):
        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))

        self.param.voxelSize = 5E-3 # mm
        self.param.nbAffineFrames = 10
        self.param.nbGaussPoints = 30
        
        self.param.showAffine = True
        self.param.showAffineScale = 10E-3

        self.dataDir=dataDir
        if not os.path.exists(dataDir):
            os.mkdir(dataDir)

        self.entitiesProp = Tools.EntityProperties()

        # add rigid tag to bones and  set densities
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
        # TODO export the samples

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
    # TODO read affine samples """
    
    def __init__(self, parentNode, model, dataDir):
        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)
        
        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))

        self.param.contactCompliance = 1e-2 # s^2/kg
        self.slidingContacts = dict()
        
        self.param.nbAffineFrames = 10
        self.param.nbGaussPoints = 30

        self.param.showAffine = False
        self.param.showAffineScale = 0.01
        self.param.color = {"skin":[1.,0.75,0.75,0.5], "ligament":[.2,.2,1,1], "muscle":[1,.2,.2,1]}
        
        self.dataDir = dataDir
        self.entitiesProp=None
        # add rigid tag to bones and  set densities
        if "bone" in self.model.solidsByTag:
            for bone in self.model.solidsByTag["bone"]:
                bone.tags.add("rigid")
        model.updateTag()

        self.labelImage=None
        self.shapeFunction=None
        self.AffineMass=None

    def createScene(self):

        Compliant.sml.SceneArticulatedRigid.createScene(self)

        self.entitiesProp = Tools.EntityProperties.read(self.dataDir)
        
        self.node.createObject("RequiredPlugin", pluginName="Image")
        self.node.createObject("RequiredPlugin", pluginName="BranchingImage")
        self.node.createObject("RequiredPlugin", pluginName="Flexible")
        if len(self.model.slidingContacts) !=0 :
            self.node.createObject("RequiredPlugin", pluginName="ContactMapping")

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
        dofAffine.addImageSampler(youngImage, self.param.nbAffineFrames, fixedPosition=bonesVertex) # TODO load it from a file too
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
                insertDeformable(solid, self.nodes["dof"], self, self.param.color["ligament"])

        #Muscle
        if "muscle" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["muscle"]:
                insertBehaviorHooke(solid, self.nodes["dof"], self)
                insertDeformable(solid, self.nodes["dof"], self, self.param.color["muscle"])

        #Flesh
        if "Flesh" in self.entitiesProp.entities:
            ## Behavior
            # TODO: use precomputed gauss points, saved into a file
            behavior = Flexible.API.Behavior(self.nodes["dof"], 'behavior_Flesh', type="331", labelImage=self.labelImage, labels=self.entitiesProp.entities['Flesh'].allLabels())
            behavior.addGaussPointSampler(self.shapeFunction, self.param.nbGaussPoints)
            behavior.addMechanicalObject(self.nodes["dofRigid"], self.nodes["dofAffine"])
            behavior.addHooke(youngModulus=self.material.youngModulus("flesh"),
                              poissonRatio=self.material.poissonRatio("flesh") )

            for solid in self.model.solidsByTag["skin"]:
                for mesh in solid.mesh:
                    deformable = Flexible.API.Deformable(self.nodes["dof"],'collision'+mesh.name)
                    deformable.addMesh(mesh.source)
                    deformable.addMapping(self.nodes["dofRigid"], self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities['Flesh'].allLabels())
                    deformable.addVisual(self.param.color["skin"])

        # Mass
        self.densityImage = BranchingImage.API.Image(imageNode, "density", imageType="ImageD")
        self.densityImage.addContainer(directory=self.dataDir)
        self.AffineMass = Flexible.API.AffineMass(self.nodes["dof"], self.nodes["dofAffine"])
        self.AffineMass.massFromDensityImage(self.nodes["dofRigid"], self.densityImage)

class SceneScalePrepare(SofaPython.sml.BaseScene):

    def __init__(self, parentNode, model, dataDir):
        SofaPython.sml.BaseScene.__init__(self, parentNode, model)

        # TODO: use external material librairie        
        self.param.young_bone = 100E3 # kPa
        self.param.young_fat  = 20E3  # kPa
        self.param.young_skin  = 50E3  # kPa
        self.param.young_muscle  = 20E3  # kPa
        self.param.young_ligament  = 20E3  # kPa
        self.param.density_bone = 1500 # kg/m3
        self.param.density_fat  = 1000 # kg/m3
        self.param.density_skin  = 1000 # kg/m3
        self.param.density_muscle  = 1000 # kg/m3
        self.param.density_ligament  = 1000 # kg/m3
        
        self.param.voxelSize = 5E-3 # mm
        self.param.nbAffineFrames = 30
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
        # TODO export the samples
        
        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(self.nodes["dofAffine"], dofAffine.sampler)
        self.shapeFunction.addVoronoi(self.youngImage)
        self.shapeFunction.addExporter(directory=self.dataDir)


class SceneScaleSimu(SofaPython.sml.BaseScene):
    pass
