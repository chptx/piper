import os
import sys
sys.path.append(os.path.dirname( os.path.abspath( __file__ ) )+"/../lib/python/dist-packages")

import colorsys


import Sofa
import SofaPython.Tools
import piper.common
import piper.hbm
from DisplayTools import (insertTopologyViewer,insertQualityMetric,insertQualityMetricVisu,insertWriteQualityToFile)

class ColorFactory:
    """Simple palette generator using the HSV color space"""

    def __init__(self, nbColors=40, s=1., v=1.):
        self.palette=list()
        for i in range(0, nbColors):
            self.palette.append(colorsys.hsv_to_rgb(float(i)/nbColors, s, v))

    def getColor(self, i):
        return self.palette[i%len(self.palette)]

def createScene(rootNode):
    print "[SOFA] create scene sofaDisplay"

    model = piper.common.Context.instance().model()
    colors = ColorFactory()
    elementKindsList={"triangles","quads","tetrahedra","hexahedra","pentahedra","pyramids","bars"}

    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    rootNode.createObject("RequiredPlugin", name="Anatomy")
    rootNode.createObject('ClipPlane', name="Clip", normal="0 -1 0", position="0 -50 0", active=True)
 
    if not model.empty():

        i=0

        #loading entities to sofa scene
        for entity in model.metadata().entities().values():
            #print "Entity:", entity.name()
            entityNode = rootNode.createChild(entity.name())
            entityNode.createObject("PiperMeshLoader", name="loader", entityName=entity.name(), triangulate=False, createSubelements=False)
            color=SofaPython.Tools.listToStr(colors.getColor(i))

            for elementKind in elementKindsList:
                insertTopologyViewer(entityNode,elementKind,False,True,color)
                insertQualityMetric(entityNode,0,elementKind)
                insertQualityMetricVisu(entityNode,elementKind)
            i=i+1
        
        #loading controlpoints to sofascene
        controlPointsNode = rootNode.createChild("controlPoints")
        for ctrlPt in model.metadata().interactionControlPoints().values():
            if ctrlPt.hasId():
                ctrlPtId = ctrlPt.id()
                ctrlPtNode = controlPointsNode.createChild("ctrlPt"+str(ctrlPtId))
                ctrlPtNode.createObject("PiperMeshLoader", name="loader", controlPointId=ctrlPtId, triangulate=False)
                ctrlPtNode.createObject('MechanicalObject', template='Vec3d', name='ctrlPtPos', showObject='true' , position="@loader.position", showColor=SofaPython.Tools.listToStr(colors.getColor(i)), drawMode='1', showObjectScale='3')
                i=i+1

        #loading landmarks to sofascene
        landmarksNode = rootNode.createChild("landmarks")
        for landMark in model.metadata().landmarks().values():
            lmName = landMark.name()
            lmNode = landmarksNode.createChild(lmName)
            lmNode.createObject("PiperMeshLoader", name="loader", landmarkName=lmName, triangulate=False)
            lmNode.createObject('MechanicalObject', template='Vec3d', name='landMarkPos', showObject='true' , position="@loader.position", showColor=SofaPython.Tools.listToStr(colors.getColor(i)), drawMode='1', showObjectScale='3')
            i=i+1

        #loading fullmodel to sofascene
        fullModel = rootNode.createChild("fullModel")
        fullModel.createObject("PiperMeshLoader", name="loader", loadModel=True, triangulate=False, createSubelements=False)
        insertTopologyViewer(fullModel,"triangles",False,True,SofaPython.Tools.listToStr(colors.getColor(10)))
        insertTopologyViewer(fullModel,"quads",False,True,SofaPython.Tools.listToStr(colors.getColor(20)))
        insertTopologyViewer(fullModel,"tetrahedra",False,True,SofaPython.Tools.listToStr(colors.getColor(30)))
        insertTopologyViewer(fullModel,"hexahedra",False,True,SofaPython.Tools.listToStr(colors.getColor(40)))
        insertTopologyViewer(fullModel,"pentahedra",False,True,SofaPython.Tools.listToStr(colors.getColor(40)))
        insertTopologyViewer(fullModel,"pyramids",False,True,SofaPython.Tools.listToStr(colors.getColor(40)))
        insertTopologyViewer(fullModel,"bars",False,True,SofaPython.Tools.listToStr(colors.getColor(40)))


        for elementKind in elementKindsList:
            insertQualityMetric(fullModel,0,elementKind)
            insertQualityMetricVisu(fullModel,elementKind)
            insertWriteQualityToFile(fullModel,elementKind)


    return rootNode
