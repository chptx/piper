import os
import os.path
import math
import sys
import shutil

from SofaPython import units
import SofaPython.mass
from SofaPython.Tools import listToStr as concat

import BranchingImage.API
import SofaImage.API
import Flexible.API

import SofaPython.sml
import Compliant.sml
import ContactMapping.sml

import Tools
import smlTools


def sampleFromModel_solidPerSolid(scene):
    """ sample each solid according to a density and merge all samples
        compute offsets in label image
    """
    nodeDensity = SofaPython.units.density_from_SI(scene.param.nodeDensity)
    imagePath = SofaPython.Tools.getObjectPath(scene.labelImage.branchingImage)
    samplePaths = dict()
    i=1
    for t in scene.param.softTissueTags:
        if t in scene.model.solidsByTag: # TODO: this kind of test should not be required
            for solid in scene.model.solidsByTag[t]:
                if scene.param.sampleSkinSurfaceRatherThanVolume and t=='skin':
                    s = smlTools.sampleFromSolid_Mesh(scene.Images[solid.id].node, solid, nodeDensity, scene.Images[solid.id])    #  sample surface mesh
                    sPath = '@'+SofaPython.Tools.getObjectPath(s)+'.outputPosition' if s is not None else None
                else:
                    s = smlTools.sampleFromSolid_Image(scene.Images[solid.id].node, solid, nodeDensity, scene.Images[solid.id])   #  sample volume image
                    sPath = '@'+SofaPython.Tools.getObjectPath(s.sampler)+'.position' if s is not None else None
                if s is not None:
                    samplePaths["position"+str(i)] = sPath
                    scene.cells.append(scene.Images[solid.id].node.createObject('BranchingCellOffsetsFromPositions', name='cell', template="Branching"+scene.labelImage.imageType, image="@"+imagePath+".image", transform="@"+imagePath+".transform", position = sPath, labels=concat(scene.entitiesProp.entities[solid.id].allLabels())) )
                    i+=1
                           
    if i == 1: # no mesh to sample
        scene.nodes["dofAffine"] = None
        return

    # create the Affine node, only if there is Affine
    
    # merge nodes
    scene.createChild(scene.node, "dofAffine")
    merge = scene.nodes["dofAffine"].createObject('MergeMeshes', name='mergedSamples', nbMeshes=len(samplePaths), **samplePaths)
    scene.AffineDof = Flexible.API.AffineDof(scene.nodes["dofAffine"])
    scene.AffineDof.addMechanicalObject(src=merge, showObject=scene.param.showAffine, showObjectScale=units.length_from_SI(scene.param.showAffineScale))



def sampleFromModel_global(scene, fixedPosition, additionalPosition):
    """ Sample young modulus image, given fixedPositions (rigid nodes) and additionalPosition.
    The additional positions are appended to the sampled positions.
    TODO: do we substract the number of additional positions to nbNodes ? for now no
    """
    nodeDensity = SofaPython.units.density_from_SI(scene.param.nodeDensity)
    nbNodes = 0
    for t in scene.param.softTissueTags:
        if t in scene.model.solidsByTag:
            for solid in scene.model.solidsByTag[t]:
                nbNodes+=solid.volume*nodeDensity
    nbNodes = int(math.ceil(nbNodes))
    print '[Anatomy.sml] sampling '+str(nbNodes)+' nodes'
    
    if nbNodes == 0:
        scene.nodes["dofAffine"] = None
        return

    # create the Affine node, only if there is Affine

    sampler = BranchingImage.API.Sampler(scene.node, "dofAffine")
    scene.nodes["dofAffine"] = sampler.node
    _fixedPosition = fixedPosition + additionalPosition
    sampler.addImageSampler(scene.youngImage, nbNodes, fixedPosition=_fixedPosition)
    affinePositions = scene.nodes["dofAffine"].createObject("MergeMeshes", name="affinePosition", position1="@"+SofaPython.Tools.getObjectPath(sampler.sampler)+".position", position2=SofaPython.Tools.listListToStr(additionalPosition))
    scene.AffineDof = Flexible.API.AffineDof(scene.nodes["dofAffine"])
    scene.AffineDof.addMechanicalObject(src=affinePositions, showObject=scene.param.showAffine, showObjectScale=units.length_from_SI(scene.param.showAffineScale))


def insertBiFromModel(scene):
    """ insert branchingimages for each solid.
        merge them into a label image.
        map young and density images from labels.
    """
    # images
    scene.createChild(scene.node, "image")

    for t in scene.param.rigidTags + scene.param.softTissueTags:
        if t in scene.model.solidsByTag:
            if t!="skin":
                for solid in scene.model.solidsByTag[t]:
                    scene.Images[solid.id] = smlTools.insertImageFromSolid(scene.nodes["image"], solid, scene.entitiesProp, units.length_from_SI(scene.param.voxelSize), scene.material.density(scene.getMaterial(solid.id)), scene.material.youngModulus(scene.getMaterial(solid.id)) )

    voidMeshes = list()
    for im in scene.Images.values() :
        for m in im.meshes.values():
            voidMeshes.append(m.mesh)

    if "skin" in scene.model.solidsByTag:
        for solid in scene.model.solidsByTag["skin"]:
            scene.Images[solid.id] = smlTools.insertImageFromSolid(scene.nodes["image"], solid, scene.entitiesProp, units.length_from_SI(scene.param.voxelSize), scene.material.density(scene.getMaterial(solid.id)), scene.material.youngModulus(scene.getMaterial(solid.id)), voidMeshes )

    # connections
    # attached contact
    if "attached" in scene.model.surfaceLinksByTag:
        for c in scene.model.surfaceLinksByTag["attached"]:
            roi1 = c.surfaces[0].group
            if roi1 is None :
                roi1="surface"
            roi2 = c.surfaces[1].group
            if roi2 is None :
                roi2="surface"
    #            print c.surfaces[0].solid.id +" "+ c.surfaces[1].solid.id+" "+ roi1 +" "+roi2
            scene.entitiesProp.connect( entity1 = c.surfaces[0].solid.id, entity2 = c.surfaces[1].solid.id, roi1 = roi1 , roi2 = roi2 )

        # Fat connected to everything else
        # warning: skins from different solids are only connected on closings
    if "skin" in scene.model.solidsByTag:
        for solid in scene.model.solidsByTag["skin"]:
            for n in scene.entitiesProp.entities.keys():
                if "skin" not in scene.model.solids[n].tags:
                    scene.entitiesProp.connectAll(solid.id, n)
                else :
                    scene.entitiesProp.connect( entity1 = solid.id, entity2 =n, roi1 = "closing" , roi2 = "closing"  )

                    # connect the internal fat only
#                    for roi2 in scene.entitiesProp.entities[n].roi.keys():
#                        scene.entitiesProp.connect( entity1 = solid.id, entity2 =n, roi1 = "inside" , roi2 = roi2 )

#    print "[Anatomy.sml] getConnectionString:", scene.entitiesProp.getConnectionString()
#    print "[Anatomy.sml] getYoungMap():", scene.entitiesProp.getYoungMap()

    scene.createChild(scene.nodes["image"], "merge")
    # label
    scene.labelImage = BranchingImage.API.Image.createMergeBranchingImages(scene.nodes["merge"], "label", scene.Images.values() , scene.entitiesProp.getConnectionString())
    if scene.param.coarseningFactor>1:
        scene.labelImage.subsampleImage(scene.param.coarseningFactor)
# @todo remove rigid cells to avoid simulating them in FEM
#    ims=list()
#    for t in scene.param.softTissueTags:
#        if t in scene.model.solidsByTag:
#            for solid in scene.model.solidsByTag[t]:
#                ims.append(scene.Images[solid.id])
#    scene.noBoneImage = BranchingImage.API.Image.createMergeBranchingImages(scene.nodes["merge"], "noBoneImage", ims , scene.entitiesProp.getConnectionString())
#    if scene.param.coarseningFactor>1:
#        scene.noBoneImage.subsampleImage(scene.param.coarseningFactor)

    # young
    scene.youngImage = BranchingImage.API.Image.createTransferFunction(scene.nodes["merge"], "young", scene.labelImage, scene.entitiesProp.getYoungMap(), resultTemplateTypeSuffix="D") # TODO should not be necessary to create an ImageD
    # density
    scene.densityImage = BranchingImage.API.Image.createTransferFunction(scene.nodes["merge"], "density", scene.labelImage, scene.entitiesProp.getDensityMap())



def computeVolumes(scene):
    """ compute volumes of each solid in the scene
    volume is stored in mesh units
    """
    volume = 0
    for t in scene.param.rigidTags + scene.param.softTissueTags:
        if t in scene.model.solidsByTag:
            if t!="skin":
                for solid in scene.model.solidsByTag[t]:
                    solid.volume = SofaPython.sml.getSolidRigidMassInfo(solid, 1.).mass
                    volume += solid.volume
    # for the skin we substract the volume of internal structures (divided by the number of skin solids)
    # @todo: fix this as it is not exact (internal structures not in the skin, interior of skull, etc.)
    if "skin" in scene.model.solidsByTag:
        volume/=len(scene.model.solidsByTag["skin"])
        for solid in scene.model.solidsByTag["skin"]:
            solid.volume = SofaPython.sml.getSolidRigidMassInfo(solid, 1.).mass - volume

     # ouput volumes
#    for t in scene.param.rigidTags + scene.param.softTissueTags:
#        if t in scene.model.solidsByTag:
#                for solid in scene.model.solidsByTag[t]:
#                    print solid.name+":"+str(solid.volume)


def addMeshExporters(scene,dir,ExportAtEnd=False):
    """ add obj Exporters for each visual model of the scene
    """
    if not os.path.exists(dir):
        os.mkdir(dir)
    for sid,s in scene.visuals.iteritems():
        for mid,m in s.iteritems():
            # WARNING: meshes shared accross solids will be exported once
            filename = os.path.join(dir, os.path.basename(scene.model.meshes[mid].source))
            m.node.createObject('ObjExporter',filename=filename, printLog=True,ExportAtEnd=ExportAtEnd)



class ScenePrepare(Compliant.sml.SceneArticulatedRigid):
    """ Builds a (sub)scene from an anatomy model 
    precompute shapeFunction, gauss points, nodes, and mass
    """
    def __init__(self, parentNode, model, dataDir):
        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))
        self.setMaterialByTag("ligament", "ligament")
        self.setMaterialByTag("muscle", "muscle")
        self.setMaterialByTag("bone", "bone")
        self.setMaterialByTag("skin", "fat")
        self.setMaterialByTag("flesh", "flesh")

        # create export directory (removing any existing one, to be sure no file are here from a previous export)
        self.dataDir=dataDir
        if os.path.exists(dataDir):
            shutil.rmtree(dataDir)
        os.mkdir(dataDir)

        # variables
        self.entitiesProp = Tools.EntityProperties()

        self.Images=dict()
        self.behaviors=dict()
        self.cells=list()

        self.labelImage=None
        self.youngImage=None
        self.densityImage=None
        self.shapeFunction=None
        self.AffineDof=None
        self.AffineMass=None

        # parameters
        self.param.voxelSize = 5E-3 # m
        self.param.coarseningFactor = 1

        self.param.nodeDensity = 1000 # nb/m^3
        self.param.GPDensity = 2000  # nb/m^3
        self.param.GPType = "331"
        self.param.GPMinNumber = 1  # minimum number of Gauss Points per solid

        self.param.samplingMethod = 'global' # 'local'
        self.param.samplingAdditionalPosition = list() # user defined affines position
        self.param.sampleSkinSurfaceRatherThanVolume = False

        self.param.showAffine = True
        self.param.showAffineScale = 50E-3 # m

        self.param.showRigidVertex = True
        self.param.showRigidVertexScale = 5e-3 # m

        self.param.showGP = True
        self.param.showGPScale = 2E-3 # m

        self.param.softTissueTags=["ligament","muscle","skin","flesh"]
        self.param.rigidTags=["bone"]

    def createScene(self):

        for t in self.param.rigidTags:
            self.model.setTagFromTag(t,"rigid")
        Compliant.sml.SceneArticulatedRigid.createScene(self)

        self.node.createObject("RequiredPlugin", name="Image")
        self.node.createObject("RequiredPlugin", name="BranchingImage")
        self.node.createObject("RequiredPlugin", name="Flexible")

        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')
        self.node.createObject('BackgroundSetting',color='1 1 1')
        
        computeVolumes(self)

        insertBiFromModel(self)
        self.labelImage.addViewer()


        # get a point on each rigid
        # and compute its offset in label image
        imagePath = SofaPython.Tools.getObjectPath(self.labelImage.branchingImage)
        rigidVertex=list()
        for t in self.param.rigidTags:
            if t in self.model.solidsByTag:
                for solid in self.model.solidsByTag[t]:
                    p = Tools.transform(Tools.getFirstVertex(solid.mesh[0].source),solid.position) # TODO: do not call again getFirstVertex (it loads the full mesh)
                    c = self.Images[solid.id].node.createObject('BranchingCellOffsetsFromPositions', name='cell', template="Branching"+self.labelImage.imageType, image="@"+imagePath+".image", transform="@"+imagePath+".transform", position =concat(p), labels=concat(self.entitiesProp.entities[solid.id].allLabels()))
                    rigidVertex.append(p)
                    self.cells.append(c)

        # sample affine dofs
        if self.param.samplingMethod=='global':
            sampleFromModel_global(self, rigidVertex, self.param.samplingAdditionalPosition)
        else:
            sampleFromModel_solidPerSolid(self)

        # merge rigids
        if self.rigids and len(self.param.rigidTags):
            self.nodes["dofRigid"] = self.insertMergeRigid("dofRigid", "rigid")
        else :
            self.nodes["dofRigid"] = None

        # "all" dof
        if not self.nodes["dofAffine"] is None and not self.nodes["dofRigid"] is None:      # there are Affines and rigids in the scene
            self.createChild( [self.nodes["dofRigid"],self.nodes["dofAffine"]], "dof" )
            mergedNodes = self.nodes["dof"].createObject("MergeMeshes", name="mergedNodes", nbMeshes="2", position1=SofaPython.Tools.listListToStr(rigidVertex),  position2=self.AffineDof.src)
            mergedNodesPos = "@"+SofaPython.Tools.getObjectPath(mergedNodes)+".position"
            print "[Anatomy.sml] use Affine and Rigid Dofs"
        elif not self.nodes["dofAffine"] is None:                                           # there are only Affines
            self.nodes["dof"] = self.nodes["dofAffine"]
            mergedNodesPos = self.AffineDof.src
            print "[Anatomy.sml] use Affine Dofs"
        elif not self.nodes["dofRigid"] is None:                                           # there are only Rigids
            self.nodes["dof"] = self.nodes["dofRigid"]
            mergedNodesPos = SofaPython.Tools.listListToStr(rigidVertex)
            print "[Anatomy.sml] use Rigid Dofs"
        else :
            return

        if not self.nodes["dofRigid"] is None and self.param.showRigidVertex:
            self.nodes["rigidVertex"] = self.nodes["dofRigid"].createChild("rigidVertex")
#            self.nodes["rigidVertex"].createObject("VisualModel", name="displayRigidVertex",
#                                                   position=SofaPython.Tools.listListToStr(rigidVertex),
#                                                   pointSize=units.length_from_SI(self.param.showRigidVertexScale),
#                                                   color="1. 0. 0. 1.")
            self.nodes["rigidVertex"].createObject("MechanicalObject", name="displayRigidVertex",
                                                   position=SofaPython.Tools.listListToStr(rigidVertex),
                                                   showObject=True, showObjectScale=units.length_from_SI(self.param.showRigidVertexScale),
                                                   drawMode=1, showColor="1. 0. 0. 1." )

        mergedCells = self.nodes["dof"].createObject('MergeVectors',name='cells',nbInputs=len(self.cells), **dict({ 'input'+str(i+1): '@'+SofaPython.Tools.getObjectPath(c)+'.cell' for i,c in enumerate(self.cells) }) )
        
        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(self.nodes["dof"])
        self.youngImage.node.addChild(self.shapeFunction.node)  # this fixes the scene graph but not very satisfactory..
        self.shapeFunction.addVoronoi(self.youngImage, mergedNodesPos, '@'+SofaPython.Tools.getObjectPath(mergedCells)+'.output')
#        self.shapeFunction.shapeFunction.clearData=False
#        self.shapeFunction.node.createObject("BranchingImageToImageConverter", template="BranchingImageD,ImageD", name="converter", inputBranchingImage="@shapeFunction.distances", conversionType="0")
#        self.shapeFunction.node.createObject('ImageViewer',template="ImageD",image="@converter.image",transform="@shapeFunction.transform")


        #soft tissues
        # @todo: add 'skin' layer
        for t in self.param.softTissueTags:
            if t in self.model.solidsByTag:
                for solid in self.model.solidsByTag[t]:
                    mat = self.getMaterial(solid.id)
                    self.behaviors[solid.id] = smlTools.insertBehavior(solid, self.nodes["dof"], units.density_from_SI(self.param.GPDensity), self.param.GPMinNumber, self.param.GPType,
                                                                            self.shapeFunction, self.nodes["dofRigid"], self.nodes["dofAffine"],
                                                                            self.labelImage, self.entitiesProp.entities[solid.id].allLabels(),
                                                                            showSamples=self.param.showGP, showSamplesScale=units.length_from_SI(self.param.showGPScale), drawMode=1)

        # Mass
        if not self.nodes["dofAffine"] is None:
            self.AffineMass = Flexible.API.AffineMass( self.nodes["dofAffine"])
            self.AffineMass.massFromDensityImage(self.nodes["dof"],self.nodes["dofRigid"], self.densityImage)

        # export components
        self.labelImage.addExporter(directory=self.dataDir)
        #self.youngImage.addExporter(directory=self.dataDir)
        #self.densityImage.addExporter(directory=self.dataDir)
        self.shapeFunction.addExporter(directory=self.dataDir)


    def export(self):
        self.entitiesProp.write(self.dataDir)
        
        if not self.nodes["dofAffine"] is None:
            self.AffineDof.write(directory=self.dataDir)
            self.AffineMass.write(directory=self.dataDir)
            
        for b in self.behaviors.values():
            b.write(directory=self.dataDir)



def getCollisionMeshFromScene(scene,solidId,meshId):
    mesh=None
    if solidId in scene.rigids:
        if meshId in scene.rigids[solidId].collisions:
            mesh = scene.rigids[solidId].collisions[meshId]
    if solidId in scene.collisions:
        if meshId in scene.collisions[solidId]:
            mesh = scene.collisions[solidId][meshId]
    return mesh


def checkSlidingContactsModel(model):
    # check that all sources have collision enabled. Otherwise set it
    if "sliding" in model.surfaceLinksByTag:
        for r in model.surfaceLinksByTag["sliding"]:
            meshid = r.surfaces[0].mesh.id
            if not r.surfaces[0].solid.meshAttributes[meshid].collision :
                r.surfaces[0].solid.meshAttributes[meshid].collision = True
                print "[Anatomy.sml] WARNING: "+meshid+" collision enabled to handle slidingContacts"
            meshid = r.surfaces[1].mesh.id
            if not r.surfaces[1].solid.meshAttributes[meshid].collision :
                r.surfaces[1].solid.meshAttributes[meshid].collision = True
                print "[Anatomy.sml] WARNING: "+meshid+" collision enabled to handle slidingContacts"


def insertSlidingContactsFromModel(scene):
    if "sliding" in scene.model.surfaceLinksByTag:
        for c in scene.model.surfaceLinksByTag["sliding"]:
            print "[Anatomy.sml] add sliding contact:", c.name
            mesh1=getCollisionMeshFromScene(scene,c.surfaces[0].solid.id,c.surfaces[0].mesh.id)
            mesh2=getCollisionMeshFromScene(scene,c.surfaces[1].solid.id,c.surfaces[1].mesh.id)
            if not mesh1:
                print "[Anatomy.sml] ERROR: "+c.surfaces[0].mesh.id+" should be a collision model"
            if not mesh2:
                print "[Anatomy.sml] ERROR: "+c.surfaces[1].mesh.id+" should be a collision model"
            if mesh1 and mesh2:
                contact = ContactMapping.StructuralAPI.Contact( mesh1,c.surfaces[0].mesh.group[c.surfaces[0].group].index,
                                                                mesh2,c.surfaces[1].mesh.group[c.surfaces[1].group].index,
                                                                c.name, scene.param.contactCompliance)
                contact.compliance.isCompliance='0'
                # contact.mapping.restLength = str(SofaPython.units.length_from_SI(0.005))
                scene.slidingContacts[c.id] = contact


class SceneSimu(Compliant.sml.SceneArticulatedRigid):
    """ Builds a (sub)scene from an anatomy model 
    [tag]bone are simulated as RigidBody
    Compliant joints are setup between the rigids 
    """
    
    def __init__(self, parentNode, model, dataDir):
        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))
        self.setMaterialByTag("ligament", "ligament")
        self.setMaterialByTag("muscle", "muscle")
        self.setMaterialByTag("bone", "bone")
        self.setMaterialByTag("skin", "fat")
        self.setMaterialByTag("flesh", "flesh")

        # variables
        self.dataDir = dataDir
        self.entitiesProp=None

        self.slidingContacts = dict()
        checkSlidingContactsModel(self.model)
        self.collisions=dict()
        self.visuals=dict()
        self.behaviors=dict()

        self.labelImage=None
        self.shapeFunction=None
        self.AffineMass=None
        self.AffineDof=None

        self.entitiesProp = None
        self.skinLabels=set() # gather all labels from skin solids

        # parameters
        self.param.contactCompliance = 1e-2 # s^2/kg

        self.param.GPType = "331"

        self.param.behaviorLaw = 'hooke' # 'projective'

        self.param.showAffine = True
        self.param.showAffineScale = 50E-3 # m

        self.param.color = {"default":[.8,.8,.8,1], "bone":[.8,.8,.8,1],  "flesh":[1.,0.5,0.5,0.5], "skin":[1.,0.75,0.75,0.5], "fat":[1.,0.75,0.75,0.5], "ligament":[.2,.2,1,1], "muscle":[1,.2,.2,1] }

        self.param.softTissueTags=["ligament","muscle","skin","flesh"]
        self.param.rigidTags=["bone"]

        self.param.exportDir=''

    def createScene(self):

        for t in self.param.rigidTags:
            self.model.setTagFromTag(t,"rigid")
        Compliant.sml.SceneArticulatedRigid.createScene(self)

        self.node.createObject("RequiredPlugin", name="Image")
        self.node.createObject("RequiredPlugin", name="BranchingImage")
        self.node.createObject("RequiredPlugin", name="Flexible")

        if "sliding" in self.model.surfaceLinksByTag:
            self.node.createObject("RequiredPlugin", name="ContactMapping")

        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')
        self.node.createObject('BackgroundSetting',color='1 1 1')

        # entities
        self.entitiesProp = Tools.EntityProperties.read(self.dataDir)
        for id,entityProp in self.entitiesProp.entities.iteritems():
            if "skin" in self.model.solids[id].tags:
                self.skinLabels.update(entityProp.allLabels())

        # "rigid" dof
        if self.rigids and len(self.param.rigidTags):
            self.nodes["dofRigid"] = self.insertMergeRigid("dofRigid", "rigid")
        else:
            self.nodes["dofRigid"] = None

        # "affine" dof
        self.createChild(self.node, "dofAffine")
        self.AffineDof = Flexible.API.AffineDof(self.nodes["dofAffine"])
        self.AffineDof.read(directory=self.dataDir)

        if not self.AffineDof.dof is None: # there are Affines
            self.AffineDof.dof.showObject=self.param.showAffine
            self.AffineDof.dof.showObjectScale=units.length_from_SI(self.param.showAffineScale)
            # Mass
            self.AffineMass = Flexible.API.AffineMass(self.nodes["dofAffine"])
            self.AffineMass.read(directory=self.dataDir)
        else :
            self.node.removeChild(self.nodes["dofAffine"])
            self.nodes["dofAffine"] = None

        # "all" dof
        if not self.nodes["dofAffine"] is None and not self.nodes["dofRigid"] is None:      # there are Affines and rigids in the scene
            self.createChild( [self.nodes["dofRigid"],self.nodes["dofAffine"]], "dof" )
        elif not self.nodes["dofAffine"] is None:                                           # there are only Affines
            self.nodes["dof"] = self.nodes["dofAffine"]
        elif not self.nodes["dofRigid"] is None:                                            # there are only Rigids
            self.nodes["dof"] = self.nodes["dofRigid"]
        else :
            return

        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(self.nodes["dof"])
        self.shapeFunction.addContainer(directory=self.dataDir)

        # label
        self.labelImage = BranchingImage.API.Image(self.nodes["dof"])
        self.labelImage.addContainer(filename='label.mhd',directory=self.dataDir, name='label')

        #soft tissues
        # @todo: add 'skin' layer
        for t in self.param.softTissueTags:
            if t in self.model.solidsByTag:
                for solid in self.model.solidsByTag[t]:
                    mat = self.getMaterial(solid.id)
                    self.behaviors[solid.id] = smlTools.loadBehavior(solid, self.nodes["dof"], self.dataDir, self.param.GPType,
                                                                     self.nodes["dofRigid"], self.nodes["dofAffine"],
                                                                     self.labelImage, self.entitiesProp.entities[solid.id].allLabels())

                    if self.param.behaviorLaw == 'projective':
                        self.behaviors[solid.id].addProjective( youngModulus=self.material.youngModulus(mat) )
                    else:
                        self.behaviors[solid.id].addHooke( youngModulus=self.material.youngModulus(mat), poissonRatio= self.material.poissonRatio(mat) )
                    (self.collisions[solid.id],self.visuals[solid.id]) = smlTools.insertDeformable(solid, self.nodes["dof"], self.nodes["dofRigid"], self.nodes["dofAffine"],
                                                                                                   labelImage=self.labelImage,labels=self.entitiesProp.entities[solid.id].allLabels(),
                                                                                                   color=self.param.color[t])


        # sliding contacts
        insertSlidingContactsFromModel(self)

        if len(self.param.exportDir):
            addMeshExporters(self,self.param.exportDir,ExportAtEnd=False)

class SceneRegistrationPrepare(ScenePrepare):
    def __init__(self, parentNode, model, dataDir):

        ScenePrepare.__init__(self, parentNode, model, dataDir)

        self.param.softTissueTags.append("bone")
        self.param.rigidTags.remove("bone")

        self.param.samplingMethod = 'global'

        for t in self.param.softTissueTags:
            self.setMaterialByTag(t, "flesh")

    def createScene(self):
        ScenePrepare.createScene(self)

    def export(self):
        ScenePrepare.export(self)




def checkRegistrationModel(model):
    # check that all sources have collision enabled. Otherwise set it
    if "registration" in model.surfaceLinksByTag:
        for r in model.surfaceLinksByTag["registration"]:
            meshid = r.surfaces[0].mesh.id
            if not r.surfaces[0].solid.meshAttributes[meshid].collision :
                r.surfaces[0].solid.meshAttributes[meshid].collision = True
                print "[Anatomy.sml] WARNING: "+meshid+" collision enabled to handle registration"

def insertRegistrationFromModel(scene):
    """ Insert registration components
        Work in progress..
    """

    # collect the different sources of each target
    # @todo: allow a single source to have various targets ?
    # @todo: move some of these to Registration.API ?
    scene.registrations = dict()
    if "registration" in scene.model.surfaceLinksByTag:
        for r in scene.model.surfaceLinksByTag["registration"]:

            source = getCollisionMeshFromScene(scene,r.surfaces[0].solid.id,r.surfaces[0].mesh.id)
            if not source:
                print "[Anatomy.sml] ERROR: "+r.surfaces[0].mesh.id+" should be a collision model"
                continue

            # add source sub mesh if necessary
            if r.surfaces[0].group:
                subset = Flexible.API.Deformable(source.node,'subset_'+r.surfaces[0].group)
                subset.subsetFromDeformable(source,r.surfaces[0].mesh.group[r.surfaces[0].group].index)
                source = subset

            key = (r.surfaces[1].solid.id,r.surfaces[1].mesh.id,r.surfaces[1].group) if r.surfaces[1].group else (r.surfaces[1].solid.id,r.surfaces[1].mesh.id)
            if key in scene.registrations:
                scene.registrations[key]['sources'].append(source)
            else:
                scene.registrations[key] = { 'sources':[source] , 'target':None}
                scene.registrations[key]['target'] = getCollisionMeshFromScene(scene,r.surfaces[1].solid.id,r.surfaces[1].mesh.id)

                # add target mesh if not existing
                if not scene.registrations[key]['target']:
                    if not "Targets" in scene.nodes:
                        scene.createChild(scene.node, "Targets")
                    target = Flexible.API.Deformable(scene.nodes["Targets"],r.surfaces[1].mesh.name)
                    target.loadMesh(r.surfaces[1].mesh.source, offset = r.surfaces[1].solid.position,triangulate=True)
                    target.addVisual(scene.param.color["target"])
                    target.addNormals()
                    scene.registrations[key]['target'] = target

                # @todo: add target sub mesh if necessary

                # add normals
                if not scene.registrations[key]['target'].normals:
                    scene.registrations[key]['target'].addNormals()

    for key,r in scene.registrations.iteritems():

        target = r['target']

        # get single source or merge several sources
        if len(r['sources']) == 1:
            source = r['sources'][0]
            source.addNormals()
        else:
            # merge sources
            source = Flexible.API.Deformable(scene.nodes["dof"],'source')
            source.fromDeformables(r['sources'])
            source.addNormals()
            r['sources'] = [ source ]

#        node = source.node.createChild("registration")
#        target.node.addChild(node)
#        node.createObject('MechanicalObject', template="Vec1d", name="dofs")
#        node.createObject('DistanceToMeshMultiMapping', template="Vec3d,Vec1d", name="mapping", input="@"+source.node.getPathName()+"/. @"+target.node.getPathName()+"/.", output="@.",  normals2="@"+SofaPython.Tools.getObjectPath(target.normals)+".normals",
##                            roi1=concat(object1Roi), roi2=concat(object2Roi),
#                            printLog=False, restLengths='0')
#        node.createObject('UniformCompliance', name='compliance', compliance=1./scene.param.ICPstiffness, isCompliance='0')

#        node = target.node.createChild("registration")
#        source.node.addChild(node)
#        node.createObject('MechanicalObject', template="Vec1d", name="dofs")
#        node.createObject('DistanceToMeshMultiMapping', template="Vec3d,Vec1d", name="mapping", input="@"+target.node.getPathName()+"/. @"+source.node.getPathName()+"/.", output="@.",  normals2="@"+SofaPython.Tools.getObjectPath(source.normals)+".normals",
##                            roi1=concat(object1Roi), roi2=concat(object2Roi),
#                            printLog=False, restLengths='0')
#        node.createObject('UniformCompliance', name='compliance', compliance=1./scene.param.ICPstiffness, isCompliance='0')


        # @todo add forcefield on target side in case of simulated target
        targetPositions = target.dofs if target.dofs else target.topology
        source.node.createObject('ClosestPointRegistrationForceField', name='ICP', template='Vec3d',
                                sourceTriangles='@'+source.topology.name+'.triangles' , sourceNormals='@'+source.normals.name+'.normals',
                                position='@'+SofaPython.Tools.getObjectPath(targetPositions)+'.position' ,  triangles='@'+SofaPython.Tools.getObjectPath(target.topology)+'.triangles', normals='@'+SofaPython.Tools.getObjectPath(target.normals)+'.normals',
                                stiffness=scene.param.ICPstiffness, blendingFactor=scene.param.blendingFactor, normalThreshold=scene.param.normalThreshold, outlierThreshold=scene.param.outlierThreshold,
                                rejectOutsideBbox='0', rejectBorders='1',
                                cacheSize='4',  damping='0', drawColorMap='0')

    if "Targets" in scene.nodes:
        scene.nodes["Targets"].createObject('VisualStyle', displayFlags='showVisual showWireframe')


class SceneRegistration(SceneSimu):
    """ Builds an Frame simulation from anatomy model
    [tag]bone are simulated as soft solids
    Material is homogenous (flesh)
    """

    def __init__(self, parentNode, model, dataDir):

        SceneSimu.__init__(self, parentNode, model, dataDir)

        self.param.softTissueTags.append("bone")
        self.param.rigidTags.remove("bone")

        # variables
        self.registrations = dict()
        checkRegistrationModel(self.model)

        # parameters        
        for m in self.material.data:
            self.material.data[m]['poissonRatio']=0 # clean poisson ratio to enhance scaling
        for t in self.param.softTissueTags:
            self.setMaterialByTag(t, "flesh")
        self.param.behaviorLaw = 'projective' # 'hooke'

        self.param.color["target"]=[.8,.8,1,1]

        self.param.blendingFactor=0
        self.param.normalThreshold=0
        self.param.outlierThreshold=0
        self.param.ICPstiffness=1

    def createScene(self):
        SceneSimu.createScene(self)

        self.node.createObject("RequiredPlugin", name="Registration")
        self.node.createObject("RequiredPlugin", name="ContactMapping")
        self.node.getObject('VisualStyle').displayFlags='showBehaviorModels showVisual showForceFields'

        # Registration
        insertRegistrationFromModel(self)








class SceneFEM(Compliant.sml.SceneArticulatedRigid):
    """ Builds an Hexa FEM simulation from anatomy model
    [tag]bone are simulated as rigids
    Compliant joints are setup between the rigids
    """

    def __init__(self, parentNode, model):

        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))
        self.setMaterialByTag("ligament", "ligament")
        self.setMaterialByTag("muscle", "muscle")
        self.setMaterialByTag("bone", "bone")
        self.setMaterialByTag("skin", "fat")
        self.setMaterialByTag("flesh", "flesh")

        # variables
        self.entitiesProp = Tools.EntityProperties()

        self.Images=dict()
        self.collisions=dict()
        self.visuals=dict()
        self.behaviors=dict()
        self.cells=dict()

        self.slidingContacts = dict()
        checkSlidingContactsModel(self.model)

        self.labelImage=None
        self.youngImage=None
        self.densityImage=None

        # parameters
        self.param.contactCompliance = 1e-2 # s^2/kg
        self.param.voxelSize = 5E-3 # m
        self.param.coarseningFactor = 1

        self.param.gridType = 'branching' # 'regular'

        self.param.color = {"default":[.8,.8,.8,1], "bone":[.8,.8,.8,1],  "flesh":[1.,0.5,0.5,0.5], "skin":[1.,0.75,0.75,0.5], "fat":[1.,0.75,0.75,0.5], "ligament":[.2,.2,1,1], "muscle":[1,.2,.2,1] }

        self.param.softTissueTags=["ligament","muscle","skin","flesh"]
        self.param.rigidTags=["bone"]

        self.param.behaviorLaw = 'hooke'

        self.param.showHexa = False
        self.param.showGPScale = 0 # m

        self.param.exportDir=''

    def createScene(self):

        for t in self.param.rigidTags:
            self.model.setTagFromTag(t,"rigid")
        Compliant.sml.SceneArticulatedRigid.createScene(self)

        self.node.createObject("RequiredPlugin", name="Image")
        self.node.createObject("RequiredPlugin", name="BranchingImage")
        self.node.createObject("RequiredPlugin", name="Flexible")
        if "sliding" in self.model.surfaceLinksByTag:
            self.node.createObject("RequiredPlugin", name="ContactMapping")

        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')
        self.node.createObject('BackgroundSetting',color='1 1 1')

        insertBiFromModel(self)

        # build grid mesh
        if self.param.gridType == 'branching':
            sampler = BranchingImage.API.Sampler(self.labelImage.node)
            sampler.addImageRegularSampler(self.labelImage, showEdges="0", printLog="1")
        else:
            if self.labelImage.converter is None :
                self.labelImage.addBranchingToImage(conversionType=0)
            sampler = SofaImage.API.Sampler(self.labelImage.node)
            sampler.addImageRegularSampler(self.labelImage,showEdges="0", printLog="1")
#        self.labelImage.addViewer()

        sampler.addMesh()
        self.createChild(self.node, "dof")

        # compute the cell indices for all solids
        for t in self.param.rigidTags + self.param.softTissueTags:
            if t in self.model.solidsByTag:
                for solid in self.model.solidsByTag[t]:
                    self.cells[solid.id] = self.labelImage.node.createObject('BranchingCellIndicesFromLabels', name="hexaIndices_"+solid.name, template="Branching"+self.labelImage.imageType, labels = concat(self.entitiesProp.entities[solid.id].allLabels()), image="@"+SofaPython.Tools.getObjectPath(self.labelImage.branchingImage)+".image", transform="@"+SofaPython.Tools.getObjectPath(self.labelImage.branchingImage)+".transform")

        if len(self.rigids):  # partially rigid map FEM nodes
            # get cells that should be rigid mapped
            splitArgs = dict()
            for t in self.param.rigidTags:
                if t in self.model.solidsByTag:
                    for solid in self.model.solidsByTag[t]:
                        splitArgs['hexahedronIndices'+str(len(splitArgs)+1)]="@"+SofaPython.Tools.getObjectPath(self.cells[solid.id])+".cell"

            # segment complete mesh into multiple parts
            split = sampler.node.createObject('MeshSplittingEngine', name="split", src="@"+SofaPython.Tools.getObjectPath(sampler.mesh), nbInputs=len(splitArgs), **splitArgs)

            # map rigid parts
            count=0
            mapinput=' '
            for t in self.param.rigidTags:
                if t in self.model.solidsByTag:
                    for solid in self.model.solidsByTag[t]:
                        node = self.rigids[solid.id].node.createChild( "hexa" )
                        node.createObject('MechanicalObject', name='dofs', template="Vec3d", position="@"+SofaPython.Tools.getObjectPath(split)+".position"+str(count+1) )
                        node.createObject('RigidMapping', name="mapping", globalToLocalCoords="true")
                        sampler.node.addChild(node)
                        mapinput += '@'+node.getPathName()+' '
                        count+=1

            # remaining free nodes
            self.nodes["dof"].createObject('MechanicalObject', name='dofs', template="Vec3d", position="@"+SofaPython.Tools.getObjectPath(split)+".position"+str(count+1) )
            sampler.node.addChild(self.nodes["dof"])
            mapinput += '@'+self.nodes["dof"].getPathName()+' '

            # full nodes
            self.createChild(self.nodes["dof"], "FEM")
            self.nodes["FEM"].createObject('Mesh',name='mesh',src='@'+SofaPython.Tools.getObjectPath(sampler.mesh))
            self.nodes["FEM"].createObject('MechanicalObject', name='dofs', template="Vec3d")
            self.nodes["FEM"].createObject('SubsetMultiMapping', name='mapping', input=mapinput, output = '@./', indexPairs="@"+SofaPython.Tools.getObjectPath(split)+".indexPairs")

        else :  # the FEM grid has only independent nodes

            self.nodes["FEM"] = self.nodes["dof"]
            self.nodes["FEM"].createObject('Mesh',name='mesh',src='@'+SofaPython.Tools.getObjectPath(sampler.mesh))
            self.nodes["FEM"].createObject('MechanicalObject', name='dofs', template="Vec3d")

        # mass
        # @todo: improve this using non uniform mass
        computeVolumes(self)
        totalMass=0
        for t in self.param.softTissueTags:
            if t in self.model.solidsByTag:
                for solid in self.model.solidsByTag[t]:
                    totalMass += solid.volume * self.material.density(self.getMaterial(solid.id))
        self.nodes["FEM"].createObject("UniformMass", template="Vec3d", name="mass", totalMass=totalMass)

        # Hexa visualization
        if self.param.showHexa is True:
            VisuHexa = self.nodes["FEM"].createChild('VisuHexa')
            VisuHexa.createObject('VisualModel', color="0.8 0.8 1 1",edges="@../mesh.edges",position="@../mesh.position",useVBO="0")
            VisuHexa.createObject('IdentityMapping')

        # soft tissues
        self.nodes["FEM"].createObject('BarycentricShapeFunction',name='shapeFunction',nbRef="8")

        #   possibly improves accuracy of integration volume using finer image
        fineVolumes = "@"+SofaPython.Tools.getObjectPath(self.labelImage.branchingImage)+".volumes" if self.param.gridType == 'branching' and self.param.coarseningFactor>1 else ''

        # @todo: add 'skin' layer
        for t in self.param.softTissueTags:
            if t in self.model.solidsByTag:
                for solid in self.model.solidsByTag[t]:
                    mat = self.getMaterial(solid.id)
                    self.behaviors[solid.id] = smlTools.insertFEMBehavior(solid.name, sampler.mesh, self.nodes["FEM"], self.nodes["FEM"],
                                                                          fineVolumes=fineVolumes , indices= "@"+SofaPython.Tools.getObjectPath(self.cells[solid.id])+".cell",
                                                                          showSamplesScale=units.length_from_SI(self.param.showGPScale), drawMode=1)
                    if self.param.behaviorLaw == 'projective':
                        self.behaviors[solid.id].addProjective( youngModulus=self.material.youngModulus(mat) )
                    else:
                        self.behaviors[solid.id].addHooke( youngModulus=self.material.youngModulus(mat), poissonRatio= self.material.poissonRatio(mat) )

                    if self.param.gridType == 'branching':
                        (self.collisions[solid.id],self.visuals[solid.id]) = smlTools.insertDeformable(solid, self.nodes["FEM"], dofAffineNode=self.nodes["FEM"], labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.id].allLabels(), useGlobalIndices=True, color=self.param.color[t])
                    else:
                        (self.collisions[solid.id],self.visuals[solid.id]) = smlTools.insertDeformable(solid, self.nodes["FEM"], dofAffineNode=self.nodes["FEM"], color=self.param.color[t])


        # sliding contacts
        insertSlidingContactsFromModel(self)

        # Export
        if len(self.param.exportDir):
            addMeshExporters(self,self.param.exportDir,ExportAtEnd=False)



class SceneRegistrationFEM(SceneFEM):
    """ Builds an Hexa FEM simulation from anatomy model
    [tag]bone are simulated as soft solids
    Compliant joints are setup between the rigids
    Material is homogenous (flesh)
    """

    def __init__(self, parentNode, model):

        SceneFEM.__init__(self, parentNode, model)

        self.param.softTissueTags.append("bone")
        self.param.rigidTags.remove("bone")

        # variables
        self.registrations = dict()
        checkRegistrationModel(self.model)

        # parameters
        for m in self.material.data:
            self.material.data[m]['poissonRatio']=0 # clean poisson ratio to enhance scaling
        for t in self.param.softTissueTags:
            self.setMaterialByTag(t, "flesh")
        self.param.behaviorLaw = 'projective'  # 'hooke'

        self.param.color["target"]=[.8,.8,1,1]

        self.param.blendingFactor=0
        self.param.normalThreshold=0
        self.param.outlierThreshold=0
        self.param.ICPstiffness=1



    def createScene(self):
        SceneFEM.createScene(self)

        self.node.createObject("RequiredPlugin", name="Registration")
        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual showForceFields')

        # Registration
        insertRegistrationFromModel(self)




class SceneScalePrepare(SofaPython.sml.BaseScene):

    def __init__(self, parentNode, model, dataDir):
        SofaPython.sml.BaseScene.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))
        self.setMaterialByTag("ligament", "ligament")
        self.setMaterialByTag("muscle", "muscle")
        self.setMaterialByTag("bone", "bone")
        self.setMaterialByTag("skin", "fat")
        self.setMaterialByTag("flesh", "flesh")

        # create export directory
        self.dataDir=dataDir
        if not os.path.exists(dataDir):
            os.mkdir(dataDir)

        # variables
        self.entitiesProp = Tools.EntityProperties()

        self.Images=dict()

        self.labelImage=None
        self.youngImage=None
        self.densityImage=None
        self.shapeFunction=None
        self.AffineMass=None

        # parameters
        self.param.voxelSize = 5E-3 # m
        self.param.coarseningFactor = 1
        self.param.nbAffineFrames = 10
        self.param.showAffine = False
        self.param.showAffineScale = 0.01



    def createScene(self):
        self.node.createObject("RequiredPlugin", name="Image")
        self.node.createObject("RequiredPlugin", name="BranchingImage")
        self.node.createObject("RequiredPlugin", name="Flexible")
        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')

        insertBiFromModel(self)

        # affine at bones com
        bonesCom=list()
        if "bone" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["bone"]:
                bonesCom.append(SofaPython.sml.getSolidRigidMassInfo(solid, self.material.density(self.getMaterial(solid.id))).com)


        sampler = BranchingImage.API.Sampler(self.node, "sampler")
        sampler.addImageSampler(self.youngImage, self.param.nbAffineFrames, bonesCom)
        # @todo export the samples
    
        # dof affine
        dofAffine = self.createChild(self.node, "dofAffine")
        mergedSamples = dofAffine.createObject("MergeMeshes", name="mergedSamples", nbMeshes="2", position1=SofaPython.Tools.listListToStr(bonesCom),  position2="@"+ SofaPython.Tools.getObjectPath(sampler.sampler)+".position")
        dofAffine.createObject("MechanicalObject", template="Affine", name="dof", position="@mergedSamples.position", showObject=self.param.showAffine, showObjectScale=units.length_from_SI(self.param.showAffineScale))
        
        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(self.nodes["dofAffine"])
        self.shapeFunction.addVoronoi(self.youngImage, "@"+SofaPython.Tools.getObjectPath(mergedSamples)+".position")
        self.shapeFunction.addExporter(directory=self.dataDir)

        self.entitiesProp.write(self.dataDir)

    def export(self):

        print "[Anatomy.sml] export"

class SceneScale(SofaPython.sml.BaseScene):

    def __init__(self, parentNode, model, dataDir):
        SofaPython.sml.BaseScene.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))
        self.setMaterialByTag("ligament", "ligament")
        self.setMaterialByTag("muscle", "muscle")
        self.setMaterialByTag("bone", "bone")
        self.setMaterialByTag("skin", "fat")
        self.setMaterialByTag("flesh", "flesh")

        # the youngModulus is a regularization factor
        # we want the bones to resize, let's tune their youngModulus
        self.material.data["bone"]["youngModulus"] = 5*self.material.data["flesh"]["youngModulus"]    

        # variables
        self.dataDir = dataDir
        self.entitiesProp=None

        self.collisions = dict()
        self.visuals = dict()
        self.behaviors = dict()

        self.labelImage=None
        self.shapeFunction=None
        self.AffineMass=None

        # parameters
        self.param.nbAffineFrames = 10
        self.param.nbGP = 30
        self.param.GPDensity = 30
        self.param.GPType = "331"

        self.param.showAffine = True
        self.param.showAffineScale = 0.01
        self.param.color = {"skin":[1.,0.75,0.75,0.5],"bone":[.8,.8,.8,1], "ligament":[.2,.2,1,1], "muscle":[1,.2,.2,1]}
        

    def createScene(self):

        self.entitiesProp = Tools.EntityProperties.read(self.dataDir)
        
        self.node.createObject("RequiredPlugin", name="Image")
        self.node.createObject("RequiredPlugin", name="BranchingImage")
        self.node.createObject("RequiredPlugin", name="Flexible")
        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')

        # images
        imageNode = self.createChild(self.node, "image")
        self.labelImage = BranchingImage.API.Image(imageNode, "label")
        self.labelImage.addContainer(directory=self.dataDir)
        self.youngImage = BranchingImage.API.Image(imageNode, "young", "ImageR")
        self.youngImage.addContainer(directory=self.dataDir)
        
        self.nodes["dofRigid"] = None
        
        # affine at bones com
        bonesCom=list()
        if "bone" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["bone"]:
                bonesCom.append(SofaPython.sml.getSolidRigidMassInfo(solid, self.material.density(self.getMaterial(solid.id))).com)

        sampler = BranchingImage.API.Sampler(self.node, "sampler")
        sampler.addImageSampler(self.youngImage, self.param.nbAffineFrames, bonesCom)
        #dofAffine.addMechanicalObject(showObject=self.param.showAffine, showObjectScale=units.length_from_SI(self.param.showAffineScale))
        # @todo export the samples
    
        # dof affine
        dofAffine = self.createChild(self.node, "dofAffine")
        mergedSamples = dofAffine.createObject("MergeMeshes", name="mergedSamples", nbMeshes="2", position1=SofaPython.Tools.listListToStr(bonesCom),  position2="@"+ SofaPython.Tools.getObjectPath(sampler.sampler)+".position")
        dofAffine.createObject("MechanicalObject", template="Affine", name="dof", position="@mergedSamples.position", showObject=self.param.showAffine, showObjectScale=units.length_from_SI(self.param.showAffineScale))
                
        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(self.nodes["dofAffine"])
        self.shapeFunction.addContainer(directory=self.dataDir)
        
        # Bones
        if "bone" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["bone"]:
                mat = self.getMaterial(solid.id)
                self.behaviors[solid.id] = smlTools.insertBehavior_Hooke(solid.name, self.nodes["dofAffine"], self.param.GPDensity, self.param.GPType,
                                    self.shapeFunction, None, self.nodes["dofAffine"],
                                    self.labelImage, self.entitiesProp.entities[solid.id].allLabels(),
                                    self.material.youngModulus(mat), self.material.poissonRatio(mat) )
                (self.collisions[solid.id],self.visuals[solid.id]) = smlTools.insertDeformable(solid, self.nodes["dofAffine"], None, self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.id].allLabels(), color=self.param.color["bone"])
        
        
        if "skin" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["skin"]:
                mat = self.getMaterial(solid.id)
                self.behaviors[solid.id] = smlTools.insertBehavior_Hooke(solid.name, self.nodes["dofAffine"], self.param.GPDensity, self.param.GPType,
                                    self.shapeFunction, None, self.nodes["dofAffine"],
                                    self.labelImage, self.entitiesProp.entities[solid.id].allLabels(),
                                    self.material.youngModulus(mat), self.material.poissonRatio(mat) )
                (self.collisions[solid.id],self.visuals[solid.id]) = smlTools.insertDeformable(solid, self.nodes["dofAffine"], None, self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.id].allLabels(), color=self.param.color["skin"])

        # Mass
        self.densityImage = BranchingImage.API.Image(imageNode, "density", imageType="ImageR")
        self.densityImage.addContainer(directory=self.dataDir)
        self.AffineMass = Flexible.API.AffineMass( self.nodes["dofAffine"])
        self.AffineMass.massFromDensityImage(self.nodes["dofAffine"],self.nodes["dofRigid"], self.densityImage)
        
