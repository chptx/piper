import os
import os.path

from SofaPython import units
from SofaPython.Tools import listToStr as concat
import BranchingImage.API

import SofaPython.sml
import Compliant.sml
import Flexible.API

import Tools

class ScenePrepare(SofaPython.sml.BaseScene):
    """ Builds a (sub)scene from an anatomy model 
    pre compute shapeFunction
    # TODO write affine samples
    # TODO write gauss point in flesh
    """
    def __init__(self, parentNode, model, dataDir):
        SofaPython.sml.BaseScene.__init__(self, parentNode, model)
        
        self.param.young_bone = 1E100 # kPa
        self.param.young_fat  = 20E3  # kPa
        self.param.density_bone = 1 # kg/m3
        self.param.density_fat  = 1 # kg/m3
                          
        self.param.voxelSize = 0.005 # m
        self.param.nbAffineFrames = 10
        self.param.nbGaussPoints = 30
        
        self.dataDir=dataDir
        if not os.path.exists(dataDir):
            os.mkdir(dataDir)


        self.entitiesProp = Tools.EntityProperties()

        self.biBones=dict()
        self.biFlesh=None
        self.labelImage=None
        self.youngImage=None
        self.dofAffine=None # the sampler
        self.shapeFunction=None
    
    def createScene(self):
        self.node.createObject("RequiredPlugin", pluginName="Image")
        self.node.createObject("RequiredPlugin", pluginName="BranchingImage")
        self.node.createObject("RequiredPlugin", pluginName="Flexible")

        # bone images
        for bone in self.model.solidsByTag["bone"]:
            biBone = BranchingImage.API.Image(self.node, bone.name)
            boneProp = self.entitiesProp.addEntity(bone.id, youngModule=units.elasticity_from_SI(self.param.young_bone))
            biBone.addMeshLoader(bone.mesh.source, boneProp.label)
            biBone.addMeshToImage(units.length_from_SI(self.param.voxelSize))
            biBone.addImageToBranching()
            self.biBones[bone.id] = biBone

        # flesh image
        self.biFlesh = BranchingImage.API.Image(self.node, "Flesh")
        fleshProp = self.entitiesProp.addEntity("Flesh", youngModule=units.elasticity_from_SI(self.param.young_fat))
        for skin in self.model.solidsByTag["skin"]:
            self.biFlesh.addMeshLoader(skin.mesh.source, fleshProp.label, fleshProp.roi["closing"])
        for bone in self.model.solidsByTag["bone"]:
            self.biFlesh.addMeshLoader(bone.mesh.source, 0)
        self.biFlesh.addAllMeshVisual(color=[1.,0.75,0.75,0.5])
        self.biFlesh.addMeshToImage(units.length_from_SI(self.param.voxelSize))
        self.biFlesh.addImageToBranching()

        for bone in self.model.solidsByTag["bone"]:
            self.entitiesProp.connectAll("Flesh", bone.id)
        print "getConnectionString:", self.entitiesProp.getConnectionString()
        print "getYoungMap():", self.entitiesProp.getYoungMap()
        self.entitiesProp.write(self.dataDir)

        mergeNode = self.createChild(self.node, "merge")

        self.labelImage = BranchingImage.API.Image.createMergeBranchingImages(mergeNode, "label", [self.biFlesh]+self.biBones.values(), self.entitiesProp.getConnectionString())
        self.labelImage.addExporter(directory=self.dataDir)
        self.labelImage.addViewer()

        self.youngImage = BranchingImage.API.Image.createTransferFunction(mergeNode, "young", self.labelImage, self.entitiesProp.getYoungMap())
        self.youngImage.addExporter(directory=self.dataDir)

        # get a point on each bone
        bonesVertex=list()
        for bone in self.model.solidsByTag["bone"]:
            bonesVertex.append(Tools.getFirstVertex(bone.mesh.source))

        # dof affine
        self.dofAffine = BranchingImage.API.Sampler(self.node, "dofAffine")
        self.dofAffine.addImageSampler(self.youngImage, self.param.nbAffineFrames, fixedPosition=bonesVertex, showSamplesScale=0.1) # does not show anything ?
        # TODO export the samples
        self.dofAffine.addMechanicalObject()

        # "all" dof
        dofNode = self.createChild(self.node, "dof")
        mergedSamples = dofNode.createObject("MergeMeshes", name="mergedSamples", nbMeshes="2", position1=SofaPython.Tools.listListToStr(bonesVertex),  position2="@"+ SofaPython.Tools.getObjectPath(self.dofAffine.sampler)+".position")

        self.shapeFunction = Flexible.API.ShapeFunction(dofNode, "SF", mergedSamples)
        self.shapeFunction.addVoronoi(self.youngImage)
        self.shapeFunction.addExporter(directory=self.dataDir)



class SceneSimu(Compliant.sml.SceneArticulatedRigid):
    """ Builds a (sub)scene from an anatomy model 
    [tag]bone are simulated as RigidBody
    Compliant joints are setup between the rigids 
    # TODO read affine samples """
    
    def __init__(self, parentNode, model, dataDir):
        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)
        
        self.param.young_fat  = 20E3  # kPa
        self.param.totalMass    = 1 # kg
        
        self.param.nbAffineFrames = 10
        self.param.nbGaussPoints = 30

        self.param.showAffine = False
        self.param.showAffineScale = 0.01
        self.param.color = {"skin":[1.,0.75,0.75,0.5]}
        
        self.dataDir = dataDir
        self.entitiesProp=None
        # add rigid tag to bones
        for bone in self.model.solidsByTag["bone"]:
            bone.tags.add("rigid")
        model.updateTag()
        
    def createScene(self):
        Compliant.sml.SceneArticulatedRigid.createScene(self)
        
        self.entitiesProp = Tools.EntityProperties.read(self.dataDir)
        
        self.node.createObject("RequiredPlugin", pluginName="Image")
        self.node.createObject("RequiredPlugin", pluginName="BranchingImage")
        self.node.createObject("RequiredPlugin", pluginName="Flexible")
        
        self.node.createObject('VisualStyle', displayFlags="showBehaviorModels" )

        self.createChild(self.node, "dofRigid")
        bonesId = self.insertMergeRigid(self.nodes["dofRigid"], "bone")
        
        imageNode = self.createChild(self.node, "image")
        labelImage = BranchingImage.API.Image(imageNode, "label")
        labelImage.addContainer(directory=self.dataDir)
        youngImage = BranchingImage.API.Image(imageNode, "young", "ImageD")
        youngImage.addContainer(directory=self.dataDir)
        
        # get a point on each bone
        bonesVertex=list()
        for bone in self.model.solidsByTag["bone"]:
            bonesVertex.append(Tools.getFirstVertex(bone.mesh.source))
            
        dofAffine = BranchingImage.API.Sampler(self.node, "dofAffine")
        self.nodes["dofAffine"] = dofAffine.node
        dofAffine.addImageSampler(youngImage, self.param.nbAffineFrames, fixedPosition=bonesVertex) # TODO load it from a file too
        dofAffine.addMechanicalObject(showObject=self.param.showAffine, showObjectScale=units.length_from_SI(self.param.showAffineScale))
        
        # "all" dof
        dofNode = self.createChild(self.node, "dof")
        self.nodes["dofRigid"].addChild(dofNode)
        self.nodes["dofAffine"].addChild(dofNode)
        mergedSamples = dofNode.createObject("MergeMeshes", name="mergedSamples", nbMeshes="2", position1=SofaPython.Tools.listListToStr(bonesVertex),  position2="@"+ SofaPython.Tools.getObjectPath(dofAffine.sampler)+".position")
        shapeFunction = Flexible.API.ShapeFunction(dofNode, "SF", mergedSamples)
        shapeFunction.node=dofNode
        shapeFunction.addContainer(directory=self.dataDir)
        
        # behavior fat
        behavior = Flexible.API.Behavior(dofNode, "behavior", labelImage, self.entitiesProp.entities["Flesh"].allLabels())
        behavior.addGaussPointSampler(shapeFunction, self.param.nbGaussPoints)
        behavior.addMechanicalObject(self.nodes["dofRigid"], self.nodes["dofAffine"])
        behavior.addHooke(units.elasticity_from_SI(self.param.young_fat))
        
        # skin mesh
        meshSkinNode = self.createChild(self.node, "meshSkin")
        meshLoaders=list()
        for skin in self.model.solidsByTag["skin"]:
            meshLoaders.append(SofaPython.Tools.meshLoader(meshSkinNode, skin.mesh.source, name="loader_"+skin.name, triangulate=True))
        args=dict()
        i=1
        for loader in meshLoaders:
            loaderPath = SofaPython.Tools.getObjectPath(loader)
            args["position"+str(i)]="@"+loaderPath+".position"
            args["triangles"+str(i)]="@"+loaderPath+".triangles"
            i+=1
        #TODO: at time of mapping init, engine output is empty
        # workaround : use first part of skin
        #meshSkin = meshSkinNode.createObject("MergeMeshes", name="skin", nbMeshes=len(meshLoaders), **args)
        meshSkin = meshLoaders[0]
        
        # skin behavior
        behaviorSkinNode = self.createChild(self.nodes["dof"], "behaviorSkin")
        behaviorSkinNode.createObject("MechanicalObject", src="@"+SofaPython.Tools.getObjectPath(meshSkin))
        behaviorSkinNode.createObject("UniformMass", totalMass= units.mass_from_SI(self.param.totalMass))
        Flexible.API.insertLinearMapping(behaviorSkinNode, self.nodes["dofRigid"], self.nodes["dofAffine"], meshSkin, labelImage, self.entitiesProp.entities["Flesh"].allLabels())
        visuSkin = self.createChild(behaviorSkinNode, "visuSkin")
        visuSkin.createObject("VisualModel", name="visual", src="@"+SofaPython.Tools.getObjectPath(meshSkin), color=concat(self.param.color["skin"]))
        visuSkin.createObject("IdentityMapping")
        
        
        