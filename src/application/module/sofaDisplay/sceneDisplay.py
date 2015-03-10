import os
import sys
sys.path.append(os.path.dirname( os.path.abspath( __file__ ) )+"/../lib/python/dist-packages")

import Sofa
import piper.common
import piper.hbm



def createScene(rootNode):
    print "sofaDisplay: create scene"

    model = piper.common.Context.instance().model()
    print model

    rootNode.createObject("RequiredPlugin", name="SofaPiper")

    for entity in model.metadata().entities().values():
        print "Entity:", entity.name()
        entityNode = rootNode.createChild(entity.name())
        entityNode.createObject("PiperEntityLoader", name="loader", entityName=entity.name(), triangulate=True)
        entityNode.createObject("VisualModel", name="visual", position="@loader.position", triangles="@loader.triangles")

    return rootNode
