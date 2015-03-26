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

class ScenePrepare(Compliant.sml.SceneArticulatedRigid):
    """ Builds a (sub)scene from an anatomy model 
    pre compute shapeFunction
    This Scene understand the following tags: bone, ligament, muscle, skin
    # TODO write affine samples
    # TODO write gauss point in flesh
    """
    def __init__(self, parentNode, model, dataDir):
        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)

        # TODO: use external material librairie
        self.param.young_bone = 1E100 # infinite
        self.param.young_fat  = 20E3  # kPa
        self.param.young_skin  = 50E3  # kPa
        self.param.young_muscle  = 50E3  # kPa
        self.param.young_ligament  = 1E6  # kPa

        self.param.density_bone = 1500 # kg/m3
        self.param.density_fat  = 1000 # kg/m3
        self.param.density_skin  = 1000 # kg/m3
        self.param.density_muscle  = 1000 # kg/m3
        self.param.density_ligament  = 1000 # kg/m3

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
        for bone in self.model.solidsByTag["bone"]:
            bone.tags.add("rigid")
            bone.density = self.param.density_bone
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


    def __biFromSolid(self, solid, density=None, youngModulus=None):
        """ build a branchingimage from sml solid, and add values in entity properties.
            all vertex groups are handled in different rois.
            inside value = surface value.
            meshes are supposed to be closed.
         """
        bi = BranchingImage.API.Image(self.nodes["image"], solid.name)

        # add prop
        Prop = self.entitiesProp.addEntity(solid.name, density=density, youngModulus=youngModulus)

        for mesh in solid.mesh:
            # parse rois:
            roiIndices=list()
            roiValue = list()
            for name,item in mesh.group.iteritems():
                roiIndices.append(item.index)
                roiValue.append(self.entitiesProp.addROI(solid.name, name))
            # add mesh
            bi.addMeshLoader(mesh.source, value=Prop.roi["surface"], roiValue=roiValue, roiIndices=roiIndices)

        bi.addMeshToImage(units.length_from_SI(self.param.voxelSize))
        bi.addImageToBranching()
        # bi.addViewer()
        # bi.addMeshVisual()
        return bi

    def createScene(self):

        Compliant.sml.SceneArticulatedRigid.createScene(self)

        self.node.createObject("RequiredPlugin", pluginName="Image")
        self.node.createObject("RequiredPlugin", pluginName="BranchingImage")
        self.node.createObject("RequiredPlugin", pluginName="Flexible")

        self.node.createObject('VisualStyle', displayFlags='showBehaviorModels showVisual')
        self.node.createObject('BackgroundSetting',color='1 1 1')

        self.createChild(self.node, "dofRigid")
        bonesId = self.insertMergeRigid(self.nodes["dofRigid"], "bone")

        # images
        self.createChild(self.node, "image")
            # bones
        if "bone" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["bone"]:
                self.biBones[solid.id] = self.__biFromSolid(solid,density=units.density_from_SI(self.param.density_bone), youngModulus=units.elasticity_from_SI(self.param.young_bone))

            # ligaments
        if "ligament" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["ligament"]:
                self.biLigaments[solid.id] = self.__biFromSolid(solid,density=units.density_from_SI(self.param.density_ligament), youngModulus=units.elasticity_from_SI(self.param.young_ligament))

            # muscles
        if "muscle" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["muscle"]:
                self.biMuscles[solid.id] = self.__biFromSolid(solid,density=units.density_from_SI(self.param.density_muscle), youngModulus=units.elasticity_from_SI(self.param.young_muscle))

            # flesh
            """ no vertex group  handling.
                inside value != surface value.
                meshes can be opened.
                all meshes from other solids are painted black
            """
        if "skin" in self.model.solidsByTag:
            self.biFlesh = BranchingImage.API.Image(self.nodes["image"], "Flesh")
            Prop = self.entitiesProp.addEntity("Flesh",density=units.density_from_SI(self.param.density_fat),youngModulus=units.elasticity_from_SI(self.param.young_fat))
            for solid in self.model.solidsByTag["skin"]:
                for mesh in solid.mesh:
                    self.biFlesh.addMeshLoader(mesh.source, value=Prop.roi["surface"], insideValue=Prop.roi["inside"], closingValue=Prop.roi["closing"])
            for bi in self.biBones.values() + self.biLigaments.values() + self.biMuscles.values():
                for m in bi.meshes.values():
                    self.biFlesh.addExternMesh(m.mesh, 0)
            self.biFlesh.addMeshToImage(units.length_from_SI(self.param.voxelSize))
            self.biFlesh.addImageToBranching()
            # self.biFlesh.addViewer()
            # self.biFlesh.addAllMeshVisual(color=[1.,0.75,0.75,0.5])

        # connections
            # attached contact
        for c in self.model.attachedContacts.values():
            roi1 = c.surfaces[0].group
            if roi1 is None :
                roi1="surface"
            roi2 = c.surfaces[1].group
            if roi2 is None :
                roi2="surface"
#            print c.surfaces[0].solid.name +" "+ c.surfaces[1].solid.name+" "+ roi1 +" "+roi2
            self.entitiesProp.connect( entity1 = c.surfaces[0].solid.name, entity2 = c.surfaces[1].solid.name, roi1 = roi1 , roi2 = roi2 )

            # flesh connected to everything else
        if "Flesh" in self.entitiesProp.entities.keys():
            for n in self.entitiesProp.entities.keys():
                if n is not "Flesh":
                    self.entitiesProp.connectAll("Flesh", n)

        print "getConnectionString:", self.entitiesProp.getConnectionString()
        # print "getYoungMap():", self.entitiesProp.getYoungMap()
        self.entitiesProp.write(self.dataDir)

        mergeNode = self.createChild(self.nodes["image"], "merge")
        images = [self.biFlesh] if self.biFlesh is not None else list()
        images += self.biBones.values() + self.biLigaments.values() + self.biMuscles.values()
        self.labelImage = BranchingImage.API.Image.createMergeBranchingImages(mergeNode, "label", images, self.entitiesProp.getConnectionString())
        self.labelImage.addExporter(directory=self.dataDir)
        self.labelImage.addViewer()

        self.youngImage = BranchingImage.API.Image.createTransferFunction(mergeNode, "young", self.labelImage, self.entitiesProp.getYoungMap())
        self.youngImage.addExporter(directory=self.dataDir)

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
        self.nodes["dofRigid"].addChild(dofNode)
        self.nodes["dofAffine"].addChild(dofNode)
        mergedSamples = dofNode.createObject("MergeMeshes", name="mergedSamples", nbMeshes="2", position1=SofaPython.Tools.listListToStr(bonesVertex),  position2="@"+ SofaPython.Tools.getObjectPath(dofAffine.sampler)+".position")

        # shape function
        self.shapeFunction = Flexible.API.ShapeFunction(dofNode, mergedSamples)
        self.shapeFunction.addVoronoi(self.youngImage)
        self.shapeFunction.addExporter(directory=self.dataDir)

        # mass
#        self.densityImage = BranchingImage.API.Image.createTransferFunction(mergeNode, "density", self.labelImage, self.entitiesProp.getDensityMap())
#        self.AffineMass = Flexible.API.AffineMass(self.nodes["dof"],self.nodes["dofAffine"])
#        self.AffineMass.massFromDensityImage(self.nodes["dofRigid"], self.densityImage, lumping='0')
#        self.AffineMass.write(directory=self.dataDir)

class SceneSimu(Compliant.sml.SceneArticulatedRigid):
    """ Builds a (sub)scene from an anatomy model 
    [tag]bone are simulated as RigidBody
    Compliant joints are setup between the rigids 
    # TODO read affine samples """
    
    def __init__(self, parentNode, model, dataDir):
        Compliant.sml.SceneArticulatedRigid.__init__(self, parentNode, model)
        
        # TODO: use external material librairie
        self.param.young_bone = 1E100 # infinite
        self.param.young_fat  = 20E3  # kPa
        self.param.young_skin  = 50E3  # kPa
        self.param.young_muscle  = 50E3  # kPa
        self.param.young_ligament  = 1E6  # MPa

        self.param.density_bone = 1500 # kg/m3
        self.param.density_fat  = 1000 # kg/m3
        self.param.density_skin  = 1000 # kg/m3
        self.param.density_muscle  = 1000 # kg/m3
        self.param.density_ligament  = 1000 # kg/m3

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
        for bone in self.model.solidsByTag["bone"]:
            bone.tags.add("rigid")
            bone.density = self.param.density_bone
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

        self.createChild(self.node, "dofRigid")
        bonesId = self.insertMergeRigid(self.nodes["dofRigid"], "bone")
        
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
                # TODO: use precomputed gauss points, saved into a file
                behavior = Flexible.API.Behavior(self.nodes["dof"], 'behavior'+solid.name, type="331", labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.name].allLabels())
                behavior.addGaussPointSampler(self.shapeFunction, 10)
                behavior.addMechanicalObject(self.nodes["dofRigid"], self.nodes["dofAffine"])
                behavior.addHooke(youngModulus=units.elasticity_from_SI(self.param.young_ligament))

                for mesh in solid.mesh:
                    deformable = Flexible.API.Deformable(self.nodes["dof"],'collision'+mesh.name)
                    deformable.addMesh(mesh.source)
                    deformable.addMapping(self.nodes["dofRigid"], self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.name].allLabels())
                    deformable.addVisual(self.param.color["ligament"])

        #Muscle
        if "muscle" in self.model.solidsByTag:
            for solid in self.model.solidsByTag["muscle"]:
                # TODO: use precomputed gauss points, saved into a file
                behavior = Flexible.API.Behavior(self.nodes["dof"], 'behavior_'+solid.name, type="331", labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.name].allLabels())
                behavior.addGaussPointSampler(self.shapeFunction, 10)
                behavior.addMechanicalObject(self.nodes["dofRigid"], self.nodes["dofAffine"])
                behavior.addHooke(youngModulus=units.elasticity_from_SI(self.param.young_muscle))

                for mesh in solid.mesh:
                    deformable = Flexible.API.Deformable(self.nodes["dof"],'collision_'+mesh.name)
                    deformable.addMesh(mesh.source)
                    deformable.addMapping(self.nodes["dofRigid"], self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities[solid.name].allLabels())
                    deformable.addVisual(self.param.color["muscle"])

        #Flesh
        if "Flesh" in self.entitiesProp.entities:
               ## Behavior
            # TODO: use precomputed gauss points, saved into a file
            behavior = Flexible.API.Behavior(self.nodes["dof"], 'behavior_Flesh', type="331", labelImage=self.labelImage, labels=self.entitiesProp.entities['Flesh'].allLabels())
            behavior.addGaussPointSampler(self.shapeFunction, self.param.nbGaussPoints)
            behavior.addMechanicalObject(self.nodes["dofRigid"], self.nodes["dofAffine"])
            behavior.addHooke(youngModulus=units.elasticity_from_SI(self.param.young_fat))

            for solid in self.model.solidsByTag["skin"]:
                for mesh in solid.mesh:
                    deformable = Flexible.API.Deformable(self.nodes["dof"],'collision'+mesh.name)
                    deformable.addMesh(mesh.source)
                    deformable.addMapping(self.nodes["dofRigid"], self.nodes["dofAffine"], labelImage=self.labelImage, labels=self.entitiesProp.entities['Flesh'].allLabels())
                    deformable.addVisual(self.param.color["skin"])
                    deformable.addMass(50)

        # Mass
#        self.AffineMass = Flexible.API.AffineMass(self.nodes["dof"],self.nodes["dofAffine"])
#        self.AffineMass.read(directory=self.dataDir)
