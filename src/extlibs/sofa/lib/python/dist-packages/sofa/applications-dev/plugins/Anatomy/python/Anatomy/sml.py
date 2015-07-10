import os
import os.path
import math

from SofaPython import units
import SofaPython.mass
from SofaPython.Tools import listToStr as concat

import BranchingImage.API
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
        if t in scene.model.solidsByTag:
            for solid in scene.model.solidsByTag[t]:
                if scene.param.sampleSkinSurfaceRatherThanVolume and t=='skin':
                    s = smlTools.sampleFromSolid_Mesh(scene.BIs[solid.id].node, solid, nodeDensity, scene.BIs[solid.id])    #  sample surface mesh
                    sPath = '@'+SofaPython.Tools.getObjectPath(s)+'.outputPosition' if s is not None else None
                else:
                    s = smlTools.sampleFromSolid_Image(scene.BIs[solid.id].node, solid, nodeDensity, scene.BIs[solid.id])   #  sample volume image
                    sPath = '@'+SofaPython.Tools.getObjectPath(s.sampler)+'.position' if s is not None else None
                if s is not None:
                    samplePaths["position"+str(i)] = sPath
                    scene.cells.append(scene.BIs[solid.id].node.createObject('BranchingCellOffsetsFromPositions', name='cell', template="Branching"+scene.labelImage.imageType, image="@"+imagePath+".image", transform="@"+imagePath+".transform", position = sPath, labels=concat(scene.entitiesProp.entities[solid.name].allLabels())) )
                    i+=1
    # merge nodes
    scene.createChild(scene.node, "dofAffine")
    merge = scene.nodes["dofAffine"].createObject('MergeMeshes', name='mergedSamples', nbMeshes=len(samplePaths), **samplePaths)
    scene.AffineDof = Flexible.API.AffineDof(scene.nodes["dofAffine"])
    scene.AffineDof.addMechanicalObject(src=merge, showObject=scene.param.showAffine, showObjectScale=units.length_from_SI(scene.param.showAffineScale))



def sampleFromModel_global(scene, fixedPosition ):
    """ sample young modulus image, given fixedPositions (rigid nodes)
    """
    nodeDensity = SofaPython.units.density_from_SI(scene.param.nodeDensity)
    nbNodes = 0
    for t in scene.param.softTissueTags:
        if t in scene.model.solidsByTag:
            for solid in scene.model.solidsByTag[t]:
                nbNodes+=smlTools.nbFromDensity(solid,nodeDensity)
    nbNodes = int(math.ceil(nbNodes))
    print 'sampling '+str(nbNodes)+' nodes'

    sampler = BranchingImage.API.Sampler(scene.node, "dofAffine")
    scene.nodes["dofAffine"] = sampler.node
    sampler.addImageSampler(scene.youngImage, nbNodes, fixedPosition=fixedPosition)
    scene.AffineDof = Flexible.API.AffineDof(scene.nodes["dofAffine"])
    scene.AffineDof.addMechanicalObject(src=sampler.sampler, showObject=scene.param.showAffine, showObjectScale=units.length_from_SI(scene.param.showAffineScale))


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
                    scene.BIs[solid.id] = smlTools.insertBiFromSolid(scene.nodes["image"], solid, scene.entitiesProp, units.length_from_SI(scene.param.voxelSize), scene.material.density(scene.getMaterial(solid.id)), scene.material.youngModulus(scene.getMaterial(solid.id)) )

    voidMeshes = list()
    for ibi in scene.BIs.values() :
        for m in ibi.meshes.values():
            voidMeshes.append(m.mesh)

    if "skin" in scene.model.solidsByTag:
        for solid in scene.model.solidsByTag["skin"]:
            scene.BIs[solid.id] = smlTools.insertBiFromSolid(scene.nodes["image"], solid, scene.entitiesProp, units.length_from_SI(scene.param.voxelSize), scene.material.density(scene.getMaterial(solid.id)), scene.material.youngModulus(scene.getMaterial(solid.id)), voidMeshes )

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

        # Fat connected to everything else
        # warning: skins from different solids are only connected on closings
    if "skin" in scene.model.solidsByTag:
        for solid in scene.model.solidsByTag["skin"]:
            for n in scene.entitiesProp.entities.keys():
                if "skin" not in scene.model.solids[n].tags:
                    scene.entitiesProp.connectAll(solid.name, n)
                else :
                    scene.entitiesProp.connect( entity1 = solid.name, entity2 =n, roi1 = "closing" , roi2 = "closing"  )

                    # connect the internal fat only
#                    for roi2 in scene.entitiesProp.entities[n].roi.keys():
#                        scene.entitiesProp.connect( entity1 = solid.name, entity2 =n, roi1 = "inside" , roi2 = roi2 )

#    print "getConnectionString:", scene.entitiesProp.getConnectionString()
    # print "getYoungMap():", scene.entitiesProp.getYoungMap()

    mergeNode = scene.createChild(scene.nodes["image"], "merge")
    # label
    scene.labelImage = BranchingImage.API.Image.createMergeBranchingImages(mergeNode, "label", scene.BIs.values(), scene.entitiesProp.getConnectionString())
    scene.labelImage.addViewer()
    # young
    scene.youngImage = BranchingImage.API.Image.createTransferFunction(mergeNode, "young", scene.labelImage, scene.entitiesProp.getYoungMap(), resultTemplateTypeSuffix="D")
    # density
    scene.densityImage = BranchingImage.API.Image.createTransferFunction(scene.nodes["merge"], "density", scene.labelImage, scene.entitiesProp.getDensityMap())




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

        # create export directory
        self.dataDir=dataDir
        if not os.path.exists(dataDir):
            os.mkdir(dataDir)

        # variables
        self.entitiesProp = Tools.EntityProperties()

        self.BIs=dict()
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
        self.param.nodeDensity = 1000 # nb/m^3
        self.param.GPDensity = 2000  # nb/m^3
        self.param.GPType = "331"

        self.param.samplingMethod = 'global' # 'local'
        self.param.sampleSkinSurfaceRatherThanVolume = False

        self.param.showAffine = True
        self.param.showAffineScale = 50E-3 # m

        self.param.showRigidVertex = True
        self.param.showRigidVertexScale = 5e-3 # m

        self.param.showGPScale = 2E-3 # m

        self.param.softTissueTags=["ligament","muscle","skin"]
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
        
        insertBiFromModel(self)

        # merge rigids
        if self.rigids and len(self.param.rigidTags):
            self.createChild(self.node, "dofRigid")
            self.insertMergeRigid(self.nodes["dofRigid"], "rigid")
        else :
            self.nodes["dofRigid"] = None

        # get a point on each rigid
        # and compute its offset in label image
        imagePath = SofaPython.Tools.getObjectPath(self.labelImage.branchingImage)
        rigidVertex=list()
        for t in self.param.rigidTags:
            if t in self.model.solidsByTag:
                for solid in self.model.solidsByTag[t]:
                    p = Tools.transform(Tools.getFirstVertex(solid.mesh[0].source),solid.position)
                    c = self.BIs[solid.id].node.createObject('BranchingCellOffsetsFromPositions', name='cell', template="Branching"+self.labelImage.imageType, image="@"+imagePath+".image", transform="@"+imagePath+".transform", position =concat(p), labels=concat(self.entitiesProp.entities[solid.name].allLabels()))
                    rigidVertex.append(p)
                    self.cells.append(c)

        # sample affine dofs
        if self.param.samplingMethod=='global':
            sampleFromModel_global(self,rigidVertex)
        else:
            sampleFromModel_solidPerSolid(self)

        # "all" dof
        self.createChild(self.node, "dof")
        if not self.nodes["dofRigid"] is None:
            self.nodes["dofRigid"].addChild(self.nodes["dof"])
        self.nodes["dofAffine"].addChild(self.nodes["dof"])

        mergedNodes = self.nodes["dof"].createObject("MergeMeshes", name="mergedNodes", nbMeshes="2", position1=SofaPython.Tools.listListToStr(rigidVertex),  position2=self.AffineDof.src)
        if self.param.showRigidVertex:
            self.nodes["dof"].createObject("MechanicalObject", name="displayRigidVertex", position=SofaPython.Tools.listListToStr(rigidVertex), showObject=True, showObjectScale=units.length_from_SI(self.param.showRigidVertexScale), drawMode=1, showColor="1. 0. 0. 1." )
        mergedCells = self.nodes["dof"].createObject('MergeVectors',name='cells',nbInputs=len(self.cells), **dict({ 'input'+str(i+1): '@'+SofaPython.Tools.getObjectPath(c)+'.cell' for i,c in enumerate(self.cells) }) )

        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(self.nodes["dof"])
        self.shapeFunction.addVoronoi(self.youngImage, mergedNodes, '@'+SofaPython.Tools.getObjectPath(mergedCells)+'.output')

        #soft tissues
        # @todo: add 'skin' layer
        for t in self.param.softTissueTags:
            if t in self.model.solidsByTag:
                for solid in self.model.solidsByTag[t]:
                    mat = self.getMaterial(solid.id)
                    self.behaviors[solid.id] = smlTools.insertBehavior(solid, self.nodes["dof"], units.density_from_SI(self.param.GPDensity), self.param.GPType,
                                                                             self.shapeFunction, self.nodes["dofRigid"], self.nodes["dofAffine"],
                                                                             self.labelImage, self.entitiesProp.entities[solid.name].allLabels(),
                                                                             showSamplesScale=units.length_from_SI(self.param.showGPScale), drawMode=1)

        # Mass
        self.AffineMass = Flexible.API.AffineMass(self.nodes["dof"], self.nodes["dofAffine"])
        self.AffineMass.massFromDensityImage(self.nodes["dofRigid"], self.densityImage)

        # export components
        self.labelImage.addExporter(directory=self.dataDir)
#        self.youngImage.addExporter(directory=self.dataDir)
#        self.densityImage.addExporter(directory=self.dataDir)
        self.shapeFunction.addExporter(directory=self.dataDir)

    def export(self):
        self.entitiesProp.write(self.dataDir)
        self.AffineDof.write(directory=self.dataDir)
        self.AffineMass.write(directory=self.dataDir)
        for b in self.behaviors.values():
            b.write(directory=self.dataDir)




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

        # variables
        self.dataDir = dataDir
        self.entitiesProp=None

        self.slidingContacts = dict()
        self.deformables=dict()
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

        self.param.color = {"default":[.8,.8,.8,1], "bone":[.8,.8,.8,1],  "flesh":[.8,.8,.8,1], "skin":[1.,0.75,0.75,0.5], "fat":[1.,0.75,0.75,0.5], "ligament":[.2,.2,1,1], "muscle":[1,.2,.2,1] }

        self.param.softTissueTags=["ligament","muscle","skin"]
        self.param.rigidTags=["bone"]

    def createScene(self):

        for t in self.param.rigidTags:
            self.model.setTagFromTag(t,"rigid")
        Compliant.sml.SceneArticulatedRigid.createScene(self)

        self.node.createObject("RequiredPlugin", name="Image")
        self.node.createObject("RequiredPlugin", name="BranchingImage")
        self.node.createObject("RequiredPlugin", name="Flexible")
        if len(self.model.slidingContacts) !=0 :
            self.node.createObject("RequiredPlugin", name="ContactMapping")

        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')
        self.node.createObject('BackgroundSetting',color='1 1 1')

        # entities
        self.entitiesProp = Tools.EntityProperties.read(self.dataDir)
        for id,entityProp in self.entitiesProp.entities.iteritems():
            if "skin" in self.model.solids[id].tags:
                self.skinLabels.update(entityProp.allLabels())

        # images
        imageNode = self.createChild(self.node, "image")
        self.labelImage = BranchingImage.API.Image(imageNode, "label")
        self.labelImage.addContainer(directory=self.dataDir)

        # "rigid" dof
        if self.rigids and len(self.param.rigidTags):
            self.createChild(self.node, "dofRigid")
            self.insertMergeRigid(self.nodes["dofRigid"], "rigid")
        else:
            self.nodes["dofRigid"] = None

        # "affine" dof
        self.createChild(self.node, "dofAffine")
        self.AffineDof = Flexible.API.AffineDof(self.nodes["dofAffine"])
        self.AffineDof.read(directory=self.dataDir)
        self.AffineDof.dof.showObject=self.param.showAffine
        self.AffineDof.dof.showObjectScale=units.length_from_SI(self.param.showAffineScale)

        # "all" dof
        dofNode = self.createChild(self.node, "dof")
        if not self.nodes["dofRigid"] is None:
            self.nodes["dofRigid"].addChild(dofNode)
        self.nodes["dofAffine"].addChild(dofNode)

        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(dofNode)
        self.shapeFunction.addContainer(directory=self.dataDir)

        #soft tissues
        # @todo: add 'skin' layer
        for t in self.param.softTissueTags:
            if t in self.model.solidsByTag:
                for solid in self.model.solidsByTag[t]:
                    mat = self.getMaterial(solid.id)
                    self.behaviors[solid.id] = smlTools.loadBehavior(solid, self.nodes["dof"], self.dataDir, self.param.GPType,
                                                                     self.nodes["dofRigid"], self.nodes["dofAffine"],
                                                                     self.labelImage, self.entitiesProp.entities[solid.name].allLabels())
                    if self.param.behaviorLaw == 'projective':
                        self.behaviors[solid.id].addProjective( youngModulus=self.material.youngModulus(mat) )
                    else:
                        self.behaviors[solid.id].addHooke( youngModulus=self.material.youngModulus(mat), poissonRatio= self.material.poissonRatio(mat) )
                    self.deformables[solid.id] = smlTools.insertDeformable(solid, self.nodes["dof"], self.nodes["dofRigid"], self.nodes["dofAffine"],
                                                                           labelImage=self.labelImage,labels=self.entitiesProp.entities[solid.name].allLabels(),
                                                                           color=self.param.color[t])

        # Mass
        self.AffineMass = Flexible.API.AffineMass(self.nodes["dof"], self.nodes["dofAffine"])
        self.AffineMass.read(directory=self.dataDir)

        # sliding contacts
        for c in self.model.slidingContacts.values():
            print "add sliding contact:", c.name
            mesh1 = self.rigids[c.surfaces[0].solid.id].collisions[c.surfaces[0].mesh.id] if c.surfaces[0].solid.id in self.rigids else self.deformables[c.surfaces[0].solid.id][c.surfaces[0].mesh.id]
            mesh2 = self.rigids[c.surfaces[1].solid.id].collisions[c.surfaces[1].mesh.id] if c.surfaces[1].solid.id in self.rigids else self.deformables[c.surfaces[1].solid.id][c.surfaces[1].mesh.id]

            contact = ContactMapping.StructuralAPI.Contact( mesh1,c.surfaces[0].mesh.group[c.surfaces[0].group].index,
                                                            mesh2,c.surfaces[1].mesh.group[c.surfaces[1].group].index,
                                                            c.name, self.param.contactCompliance)
            contact.compliance.isCompliance='0'
#            contact.mapping.restLength = str(SofaPython.units.length_from_SI(0.005))
            self.slidingContacts[c.name] = contact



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



class SceneRegistration(SceneSimu):
    def __init__(self, parentNode, model, dataDir):

        SceneSimu.__init__(self, parentNode, model, dataDir)

        self.param.softTissueTags.append("bone")
        self.param.rigidTags.remove("bone")

        # variables
        self.registrations = dict()

        # parameters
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

        # collect the different sources of each target
        # @todo: allow a single source to have various targets ?
        # @todo: move some of these to Registration.API ?
        self.registrations = dict()
        if self.model.registrations:
            for r in self.model.registrations.values():

                source = self.deformables[r.surfaces[0].solid.id][r.surfaces[0].mesh.id]
                # add source sub mesh if necessary
                if r.surfaces[0].group:
                    source.addSubset(r.surfaces[0].mesh.group[r.surfaces[0].group].index)
                    source = source.subset

                key = (r.surfaces[1].solid.id,r.surfaces[1].mesh.id,r.surfaces[1].group) if r.surfaces[1].group else (r.surfaces[1].solid.id,r.surfaces[1].mesh.id)
                if key in self.registrations:
                    self.registrations[key]['sources'].append(source)
                else:
                    self.registrations[key] = { 'sources':[source] , 'target':None}

                    if key[0] in self.rigids :
                        if key[1] in self.rigids[key[0]].collisions :
                            self.registrations[key]['target'] = self.rigids[key[0]].collisions[key[1]]
                    elif key[0] in self.deformables:
                        if key[1] in self.deformables[key[0]] :
                            self.registrations[key]['target'] = self.deformables[key[0]][key[1]]

                    # add target mesh if not existing
                    # @todo: use static object (no dof)
                    if not self.registrations[key]['target']:
                        if not "Targets" in self.nodes:
                            self.createChild(self.node, "Targets")
                        target = Flexible.API.Deformable(self.nodes["Targets"],r.surfaces[1].mesh.name)
                        target.addMesh(r.surfaces[1].mesh.source, offset = r.surfaces[1].solid.position,triangulate=True)
                        target.addVisual(self.param.color["target"])
                        self.registrations[key]['target'] = target

                    # @todo: add target sub mesh if necessary

                    # add normals
                    if not self.registrations[key]['target'].normals:
                        self.registrations[key]['target'].addNormals()

        for key,r in self.registrations.iteritems():

            target = r['target']

            # get single source or merge several sources
            if len(r['sources']) == 1:
                source = r['sources'][0]
                source.addNormals()
            else:
                # merge sources
                source = Flexible.API.Deformable(self.nodes["dof"],'source')
                source.addFromDeformables(r['sources'])
                source.addNormals()
                r['sources'] = [ source ]

#            node = source.node.createChild("registration")
#            target.node.addChild(node)
#            node.createObject('MechanicalObject', template="Vec1", name="dofs")
#            node.createObject('DistanceToMeshMultiMapping', template="Vec3,Vec1", name="mapping", input="@"+source.node.getPathName()+"/. @"+target.node.getPathName()+"/.", output="@.",  normals2="@"+SofaPython.Tools.getObjectPath(target.normals)+".normals",
##                                roi1=concat(object1Roi), roi2=concat(object2Roi),
#                                printLog=False, restLengths='0')
#            node.createObject('UniformCompliance', name='compliance', compliance=1./self.param.ICPstiffness, isCompliance='0')

#            node = target.node.createChild("registration")
#            source.node.addChild(node)
#            node.createObject('MechanicalObject', template="Vec1", name="dofs")
#            node.createObject('DistanceToMeshMultiMapping', template="Vec3,Vec1", name="mapping", input="@"+target.node.getPathName()+"/. @"+source.node.getPathName()+"/.", output="@.",  normals2="@"+SofaPython.Tools.getObjectPath(source.normals)+".normals",
##                                roi1=concat(object1Roi), roi2=concat(object2Roi),
#                                printLog=False, restLengths='0')
#            node.createObject('UniformCompliance', name='compliance', compliance=1./self.param.ICPstiffness, isCompliance='0')


            # @todo add forcefield on target side in case of simulated target
            source.node.createObject('ClosestPointRegistrationForceField', name='ICP', template='Vec3',
                                    sourceTriangles='@'+source.topology.name+'.triangles' , sourceNormals='@'+source.normals.name+'.normals',
                                    position='@'+SofaPython.Tools.getObjectPath(target.dofs)+'.position' ,  triangles='@'+SofaPython.Tools.getObjectPath(target.topology)+'.triangles', normals='@'+SofaPython.Tools.getObjectPath(target.normals)+'.normals',
                                    stiffness=self.param.ICPstiffness, blendingFactor=self.param.blendingFactor, normalThreshold=self.param.normalThreshold, outlierThreshold=self.param.outlierThreshold,
                                    rejectOutsideBbox='0', rejectBorders='1',
                                    cacheSize='4',  damping='0', drawColorMap='0')

        if "Targets" in self.nodes:
            self.nodes["Targets"].createObject('VisualStyle', displayFlags='showVisual showWireframe')




class SceneScalePrepare(SofaPython.sml.BaseScene):

    def __init__(self, parentNode, model, dataDir):
        SofaPython.sml.BaseScene.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))
        self.setMaterialByTag("ligament", "ligament")
        self.setMaterialByTag("muscle", "muscle")
        self.setMaterialByTag("bone", "bone")
        self.setMaterialByTag("skin", "fat")

        # create export directory
        self.dataDir=dataDir
        if not os.path.exists(dataDir):
            os.mkdir(dataDir)

        # variables
        self.entitiesProp = Tools.EntityProperties()

        self.BIs=dict()

        self.labelImage=None
        self.youngImage=None
        self.densityImage=None
        self.shapeFunction=None
        self.AffineMass=None

        # parameters
        self.param.voxelSize = 5E-3 # m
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
        self.shapeFunction.addVoronoi(self.youngImage, mergedSamples)
        self.shapeFunction.addExporter(directory=self.dataDir)

        self.entitiesProp.write(self.dataDir)

    def export(self):

        print "export"

class SceneScale(SofaPython.sml.BaseScene):

    def __init__(self, parentNode, model, dataDir):
        SofaPython.sml.BaseScene.__init__(self, parentNode, model)

        # load default anatomy material
        self.material.load(os.path.join(os.path.dirname(__file__), "material.json"))
        self.setMaterialByTag("ligament", "ligament")
        self.setMaterialByTag("muscle", "muscle")
        self.setMaterialByTag("bone", "bone")
        self.setMaterialByTag("skin", "fat")

        # the youngModulus is a regularization factor
        # we want the bones to resize, let's tune their youngModulus
        self.material.data["bone"]["youngModulus"] = 5*self.material.data["flesh"]["youngModulus"]    

        # variables
        self.dataDir = dataDir
        self.entitiesProp=None

        self.deformables = dict()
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
                                    self.labelImage, self.entitiesProp.entities[solid.name].allLabels(),
                                    self.material.youngModulus(mat), self.material.poissonRatio(mat) )
                self.deformables[solid.id] = smlTools.insertDeformable(solid, self.nodes["dofAffine"], None, self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.name].allLabels(), color=self.param.color["bone"])
        
        
        if "skin" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["skin"]:
                mat = self.getMaterial(solid.id)
                self.behaviors[solid.id] = smlTools.insertBehavior_Hooke(solid.name, self.nodes["dofAffine"], self.param.GPDensity, self.param.GPType,
                                    self.shapeFunction, None, self.nodes["dofAffine"],
                                    self.labelImage, self.entitiesProp.entities[solid.name].allLabels(),
                                    self.material.youngModulus(mat), self.material.poissonRatio(mat) )
                self.deformables[solid.id] = smlTools.insertDeformable(solid, self.nodes["dofAffine"], None, self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.name].allLabels(), color=self.param.color["skin"])

        # Mass
        self.densityImage = BranchingImage.API.Image(imageNode, "density", imageType="ImageR")
        self.densityImage.addContainer(directory=self.dataDir)
        self.AffineMass = Flexible.API.AffineMass(self.nodes["dofAffine"], self.nodes["dofAffine"])
        self.AffineMass.massFromDensityImage(self.nodes["dofRigid"], self.densityImage)
        
