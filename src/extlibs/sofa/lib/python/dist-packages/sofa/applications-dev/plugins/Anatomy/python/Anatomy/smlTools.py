import os
import math

import SofaPython.sml

import BranchingImage.API
import Flexible.API



def nbFromDensity(solid,density):
    """ compute floating number of samples in a solid given a density
    """
    massInfo = SofaPython.sml.getSolidRigidMassInfo(solid, density)
    return massInfo.mass

def sampleFromSolid_Image(parentNode, solid, density, image, fixedPosition=list()):
    """ sample a solid given a density and the branching image associated with the solid
    """
    nb = int(math.ceil(nbFromDensity(solid,density)))
    print 'sampling '+str(nb)+' nodes in '+solid.name+' volume'
    sampler = BranchingImage.API.Sampler(parentNode)
    sampler.addImageSampler(image,nb, fixedPosition=fixedPosition)
    return sampler if nb != 0 else None


def sampleFromSolid_Mesh(parentNode, solid, density, image):
    """ sample a solid given a density and the meshes associated with the solid
        use image where meshes have been already loaded
        @todo: use geodesic distances by providing edges to MeshSampler ?
    """
    nb = int(math.ceil(nbFromDensity(solid,density)))
    print 'sampling '+str(nb)+' nodes on '+solid.name+' surface'

    # merge meshes
    args=dict()
    i=1
    for mesh in solid.mesh:
        if solid.meshAttributes[mesh.id].simulation is True:
            if mesh.name in image.meshes:
                m = image.meshes[mesh.name]
                args["position"+str(i)]="@"+SofaPython.Tools.getObjectPath(m.mesh)+".position"
#                args["triangles"+str(i)]="@"+SofaPython.Tools.getObjectPath(m.mesh)+".triangles"
#                args["quads"+str(i)]="@"+SofaPython.Tools.getObjectPath(m.mesh)+".quads"
                i+=1
    if i==1:
        return None

#    sample merged mesh
    if i==2:
        sampler = parentNode.createObject('MeshSampler', number=nb, position=args['position1'])
    else :
        merge =  parentNode.createObject('MergeMeshes', name='MergedMesh', nbMeshes=len(args), **args )
        sampler = parentNode.createObject('MeshSampler', number=nb, position="@"+SofaPython.Tools.getObjectPath(merge)+".position")
    return sampler


def insertBiFromSolid(parentNode, solid, entitiesProp, voxelSize, density, youngModulus, voidMeshes=list()):
    """ build a branchingimage from sml solid, and add values in entity properties.
        all vertex groups are handled in different rois. Meshes without vertex group are closed with value "closing".
        inside value != surface value        @todo: add different youngModulus in surface layer
        all meshes in voidMeshes are painted black
     """
    bi = BranchingImage.API.Image(parentNode, solid.name, imageType="ImageUC")

    # add prop
    prop = entitiesProp.addEntity(solid.name, density=density, youngModulus=youngModulus)

    for mesh in solid.mesh:
        if solid.meshAttributes[mesh.id].simulation is True:
            # parse rois:
            roiIndices=list()
            roiValue = list()
            for name,item in mesh.group.iteritems():
                roiIndices.append(item.index)
                roiValue.append(entitiesProp.addROI(solid.name, name))
            # add mesh
            if len(roiValue)!=0:
                bi.addMeshLoader(mesh.source, value=prop.roi["surface"], insideValue=prop.roi["inside"], roiValue=roiValue, roiIndices=roiIndices, offset=solid.position, name=mesh.name)
            else:
                bi.addMeshLoader(mesh.source, value=prop.roi["surface"], insideValue=prop.roi["inside"], closingValue=prop.roi["closing"], offset=solid.position, name=mesh.name)

    for m in voidMeshes:
        bi.addExternMesh(m, 0)

    bi.addMeshToImage(voxelSize)
    bi.addImageToBranching()
    # bi.addViewer()
    # bi.addMeshVisual()
    return bi

def insertBehavior(solid, parentNode, density, type="331", shapeFunction=None, dofRigidNode=None, dofAffineNode=None, labelImage=None, labels=None, **kwargs):
    """ insert behavior model and sample Gauss points
    """
    nb = int(math.ceil(nbFromDensity(solid,density)))
    print 'sampling '+str(nb)+' Gauss Points in '+solid.name
    behavior = Flexible.API.Behavior(parentNode, 'behavior_'+solid.name, type=type, labelImage=labelImage, labels=labels)
    behavior.addGaussPointSampler(shapeFunction, nb, **kwargs)
    behavior.addMechanicalObject(dofRigidNode, dofAffineNode)
    return behavior

def loadBehavior(solid, parentNode, directory, type="331", dofRigidNode=None, dofAffineNode=None, labelImage=None, labels=None):
    """ insert behavior model and load Gauss points
    """
    behavior = Flexible.API.Behavior(parentNode, 'behavior_'+solid.name, type=type, labelImage=labelImage, labels=labels)
    behavior.read(directory=directory)
    behavior.addMechanicalObject(dofRigidNode, dofAffineNode)
    return behavior



def insertDeformable(solid, parentNode, dofRigidNode=None, dofAffineNode=None, labelImage=None, labels=None, color=[1,1,1,1]):
    """ insert deformables + visual for each mesh of this solid
    """
    deformables=dict()
    for mesh in solid.mesh:
        if solid.meshAttributes[mesh.id].collision is True:
            deformable = Flexible.API.Deformable(parentNode,'collision_'+mesh.name)
            deformable.addMesh(mesh.source, offset = solid.position, triangulate=True)
            deformable.addMapping(dofRigidNode,dofAffineNode, labelImage=labelImage, labels=labels)
            deformable.addVisual(color)
            deformables[mesh.id] = deformable
    return deformables
