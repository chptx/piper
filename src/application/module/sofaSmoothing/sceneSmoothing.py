import os
import sys
sys.path.append(os.path.dirname( os.path.abspath( __file__ ) )+"/../lib/python2.7/site-packages")

import colorsys

import Sofa
import SofaPython.Tools
import piper.common
import piper.hbm

def createScene(rootNode):
    piper.common.logStart("Module SOFA smoothing")

    model = piper.common.Context.instance().model()

    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    origin = rootNode.createChild("origin")
    origin.createObject("VisualStyle", displayFlags="showWireframe")
    origin.createObject("PiperMeshLoader", name="loader", loadModel=True, triangulate=True, createSubelements=True)
    origin.createObject("VisualModel", name="visual", src="@loader", color="yellow")

    smoother = rootNode.createChild("smoother")
    smoother.createObject("VisualStyle", displayFlags="hideWireframe")
    smoother.createObject("MeshTopology", src="@/origin/loader")
    smoother.createObject("SmoothMeshEngine", template="Vec3", name="smoother", input_position="@/origin/loader.position", nb_iterations=1, showOutput=True, printLog=True)
    smoother.createObject("PiperExporter", template="Vec3", name="exporter", positions="@smoother.output_position", positionsId="@/origin/loader.positionId")
    return rootNode
