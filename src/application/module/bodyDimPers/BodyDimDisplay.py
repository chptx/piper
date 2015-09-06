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

    def __init__(self, nbColors=10, s=1., v=1.):
        self.palette=list()
        for i in range(0, nbColors):
            self.palette.append(colorsys.hsv_to_rgb(float(i)/nbColors, s, v))

    def getColor(self, i):
        return self.palette[i%len(self.palette)]

def createScene(rootNode):
    print "[SOFA] create scene BodyDimDisplay"

    model = piper.common.Context.instance().model()
    colors = ColorFactory()
    elementKindsList={"triangles","quads","tetrahedra","hexahedra","pentahedra","pyramids","bars"}

    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    rootNode.createObject("RequiredPlugin", name="Anatomy")
 
    if not model.empty():
        #loading fullmodel to sofascene
        fullModel = rootNode.createChild("fullModel")
        fullModel.createObject("PiperMeshLoader", name="loader", loadModel=True, triangulate=False, createSubelements=True)
        displayModel=fullModel.createChild("displayModel")
        displayModel.createObject("VisualModel", name="visual", src="@/fullModel/loader", color="grey", useVBO=False)
        #displayModel.createObject("OglModel", name="visual", color="180.0,180.0,180.0,0.6", updateNormals=False, handleDynamicTopology=False, positions="@fullModel/loader.positions", triangles="@fullModel/loader.triangles", quads="@fullModel/quads")

        #for elementKind in elementKindsList:
        #    color=SofaPython.Tools.listToStr(colors.getColor(10))
        #    insertTopologyViewer(fullModel,elementKind,False,True,color,"fullModel/loader")

        #loading controlpoints to sofascene
        controlPointsNode = rootNode.createChild("controlPoints")
        for ctrlPt in model.metadata().interactionControlPoints().values():
            if ctrlPt.hasId():
                ctrlPtId = ctrlPt.id()
                ctrlPtNode = controlPointsNode.createChild("ctrlPt"+str(ctrlPtId))
                ctrlPtNode.createObject("PiperMeshLoader", name="loader", controlPointId=ctrlPtId, triangulate=False)
                ctrlPtColor=""
                if ctrlPt.getControlPointRole()==0:
                    ctrlPtColor="0.0,0.0,255.0,1.0"
                else:
                    ctrlPtColor="255.0,0.0,0.0,1.0"
                ctrlPtNode.createObject('MechanicalObject', template='Vec3', name='ctrlPtPos', showObject='true' , position="@loader.position", showColor=ctrlPtColor, drawMode='1', showObjectScale='5')

    return rootNode
