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

    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    rootNode.createObject("RequiredPlugin", name="Anatomy")
    rootNode.createObject('ClipPlane', name="Clip", normal="0 -1 0", position="0 -50 0", active=True)
 
    if not model.empty():

        i=0

        for entity in model.metadata().entities().values():
            #print "Entity:", entity.name()
            entityNode = rootNode.createChild(entity.name())
            entityNode.createObject("PiperMeshLoader", name="loader", entityName=entity.name(), triangulate=False, createSubelements=False)
            color=SofaPython.Tools.listToStr(colors.getColor(i))
            insertTopologyViewer(entityNode,"triangles",False,True,color)
            insertTopologyViewer(entityNode,"quads",False,True,color)
            insertTopologyViewer(entityNode,"tetrahedra",False,True,color)
            insertTopologyViewer(entityNode,"hexahedra",False,True,color)
        
            insertQualityMetric(entityNode,0,"triangles")
            insertQualityMetric(entityNode,0,"quads")
            insertQualityMetric(entityNode,0,"tetrahedra")
            insertQualityMetric(entityNode,0,"hexahedra")

            insertQualityMetricVisu(entityNode,"triangles")
            insertQualityMetricVisu(entityNode,"quads")
            insertQualityMetricVisu(entityNode,"tetrahedra")
            insertQualityMetricVisu(entityNode,"hexahedra")

            i=i+1

        for ctrlPt in model.metadata().interactionControlPoints().values():
            if ctrlPt.hasId():
                ctrlPtId = ctrlPt.id()
                ctrlPtNode = rootNode.createChild("ctrlPt"+str(ctrlPtId))
                ctrlPtNode.createObject("PiperMeshLoader", name="loader", controlPointId=ctrlPtId, triangulate=False)
                ctrlPtNode.createObject('MechanicalObject', template='Vec3d', name='ctrlPtPos', showObject='true' , position="@loader.position", showColor=SofaPython.Tools.listToStr(colors.getColor(i)), drawMode='1', showObjectScale='3')
                i=i+1

        fullModel = rootNode.createChild("fullModel")
        fullModel.createObject("PiperMeshLoader", name="loader", loadModel=True, triangulate=False, createSubelements=False)
        insertTopologyViewer(fullModel,"triangles",False,True,SofaPython.Tools.listToStr(colors.getColor(10)))
        insertTopologyViewer(fullModel,"quads",False,True,SofaPython.Tools.listToStr(colors.getColor(20)))
        insertTopologyViewer(fullModel,"tetrahedra",False,True,SofaPython.Tools.listToStr(colors.getColor(30)))
        insertTopologyViewer(fullModel,"hexahedra",False,True,SofaPython.Tools.listToStr(colors.getColor(40)))

        insertQualityMetric(fullModel,0,"triangles")
        insertQualityMetric(fullModel,0,"quads")
        insertQualityMetric(fullModel,0,"tetrahedra")
        insertQualityMetric(fullModel,0,"hexahedra")

        insertQualityMetricVisu(fullModel,"triangles")
        insertQualityMetricVisu(fullModel,"quads")
        insertQualityMetricVisu(fullModel,"tetrahedra")
        insertQualityMetricVisu(fullModel,"hexahedra")

        insertWriteQualityToFile(fullModel,"triangles")
        insertWriteQualityToFile(fullModel,"quads")
        insertWriteQualityToFile(fullModel,"tetrahedra")
        insertWriteQualityToFile(fullModel,"hexahedra")


    return rootNode
