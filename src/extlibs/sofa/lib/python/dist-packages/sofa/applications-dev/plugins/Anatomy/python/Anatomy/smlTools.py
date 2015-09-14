import os
import math

import SofaPython.sml

import SofaImage.API
import Flexible.API




def sampleFromSolid_Image(parentNode, solid, density, image, fixedPosition=list()):
    """ sample a solid given a density and the image associated with the solid
    """
    nb = int(math.ceil(solid.volume*density))
    print '[Anatomy.sml] sampling '+str(nb)+' nodes in '+solid.name+' volume'
    sampler = SofaImage.API.Sampler(parentNode)
    sampler.addImageSampler(image,nb, fixedPosition=fixedPosition)
    return sampler if nb != 0 else None


def sampleFromSolid_Mesh(parentNode, solid, density, image):
    """ sample a solid given a density and the meshes associated with the solid
        use image where meshes have been already loaded
        @todo: use geodesic distances by providing edges to MeshSampler ?
    """
    nb = int(math.ceil(solid.volume*density))
    print '[Anatomy.sml] sampling '+str(nb)+' nodes on '+solid.name+' surface'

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


def insertImageFromSolid(parentNode, solid, entitiesProp, voxelSize, density, youngModulus, voidMeshes=list()):
    """ build a regular image from sml solid, and add values in entity properties.
        all vertex groups are handled in different rois. Meshes without vertex group are closed with value "closing".
        inside value != surface value        @todo: add different youngModulus in surface layer
        all meshes in voidMeshes are painted black
     """
    im = SofaImage.API.Image(parentNode, solid.name, imageType="ImageUC")

    # add prop
    prop = entitiesProp.addEntity(solid.id, density=density, youngModulus=youngModulus)

    for mesh in solid.mesh:
        if solid.meshAttributes[mesh.id].simulation is True:
            # parse rois:
            roiIndices=list()
            roiValue = list()
            for name,item in mesh.group.iteritems():
                roiIndices.append(item.index)
                roiValue.append(entitiesProp.addROI(solid.id, name))
            # add mesh
            if len(roiValue)!=0:
                im.addMeshLoader(mesh.source, value=prop.roi["surface"], insideValue=prop.roi["inside"], roiValue=roiValue, roiIndices=roiIndices, offset=solid.position, name=mesh.id)
            else:
                im.addMeshLoader(mesh.source, value=prop.roi["surface"], insideValue=prop.roi["inside"], closingValue=prop.roi["closing"], offset=solid.position, name=mesh.id)

    for m in voidMeshes:
        im.addExternMesh(m, value=0, insideValue=0)
    if len(voidMeshes):  # add the surface back to prevent from wrong mapping of the original surface mesh
        for mesh in solid.mesh:
            if solid.meshAttributes[mesh.id].simulation is True:
                # parse rois:
                roiIndices=list()
                roiValue = list()
                for name,item in mesh.group.iteritems():
                    roiIndices.append(item.index)
                    roiValue.append(entitiesProp.addROI(solid.id, name))
                # add mesh
                if len(roiValue)!=0:
                    im.addExternMesh(im.meshes[mesh.id].mesh, value=prop.roi["surface"], roiValue=roiValue, roiIndices=roiIndices, name=mesh.id+'_surf')
                else:
                    im.addExternMesh(im.meshes[mesh.id].mesh, value=prop.roi["surface"], closingValue=prop.roi["closing"], name=mesh.id+'_surf')



    im.addMeshToImage(voxelSize)
    # im.addViewer()
    # im.addMeshVisual()
    return im

def insertBehavior(solid, parentNode, density, nbMin=1,  type="331", shapeFunction=None, dofRigidNode=None, dofAffineNode=None, labelImage=None, labels=None, **kwargs):
    """ insert behavior model and sample Gauss points
    density in local model units
    """
    nb = int(math.ceil(solid.volume*density))
    if nb<nbMin:
        nb=nbMin
    print '[Anatomy.sml] sampling '+str(nb)+' Gauss Points in '+solid.name
    behavior = Flexible.API.Behavior(parentNode, 'behavior_'+solid.name, type=type, labelImage=labelImage, labels=labels)
    behavior.addGaussPointSampler(shapeFunction, nb, **kwargs)
    behavior.addMechanicalObject(dofRigidNode, dofAffineNode)
    return behavior

def loadBehavior(solid, parentNode, directory, type="331", dofRigidNode=None, dofAffineNode=None, labelImage=None, labels=None, **kwargs):
    """ insert behavior model and load Gauss points
    """
    behavior = Flexible.API.Behavior(parentNode, 'behavior_'+solid.name, type=type, labelImage=labelImage, labels=labels)
    behavior.read(directory=directory, **kwargs)
    behavior.addMechanicalObject(dofRigidNode, dofAffineNode)
    return behavior

def insertFEMBehavior(name, mesh, parentNode, dofFEMNode=None, **kwargs):
    """ insert behavior model and sample Gauss points
    """
    behavior = Flexible.API.Behavior(parentNode, 'behavior_'+name, type="331")
    behavior.addTopologyGaussPointSampler(mesh, **kwargs)
    behavior.addMechanicalObject(dofAffineNode=dofFEMNode)
    return behavior

def insertDeformable(solid, parentNode, dofRigidNode=None, dofAffineNode=None, labelImage=None, labels=None, useGlobalIndices=False, color=[1,1,1,1]):
    """ insert deformables + visual for each mesh of this solid
    """
    collisions=dict()
    visuals=dict()
    for mesh in solid.mesh:
        if solid.meshAttributes[mesh.id].collision is True:
            deformable = Flexible.API.Deformable(parentNode,'collision_'+mesh.name)
            deformable.loadMesh(mesh.source, offset = solid.position, triangulate=True)
            deformable.addMechanicalObject()
            deformable.addMapping(dofRigidNode,dofAffineNode, labelImage=labelImage, labels=labels, useGlobalIndices=useGlobalIndices)
            if solid.meshAttributes[mesh.id].visual is True:
                visuals[mesh.id] = deformable.addVisual(color)
            collisions[mesh.id] = deformable
        elif solid.meshAttributes[mesh.id].visual is True:
            deformable = Flexible.API.Deformable(parentNode,'visual_'+mesh.name)
            deformable.loadVisual(mesh.source, offset = solid.position, color=color)
            deformable.addMapping(dofRigidNode,dofAffineNode, labelImage=labelImage, labels=labels, useGlobalIndices=useGlobalIndices)
            visuals[mesh.id] = deformable

    return (collisions,visuals)
