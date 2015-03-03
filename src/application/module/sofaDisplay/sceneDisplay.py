import os
import sys
sys.path.append(os.path.dirname( os.path.abspath( __file__ ) )+"/../lib/python/dist-packages")

import Sofa
import piper.common

def createScene(rootNode):
    print "sofaDisplay: create scene"

    model = piper.common.Context.instance().model()
    print model

    rootNode.createObject("RequiredPlugin", name="SofaPiper")
    entity01 = rootNode.createChild("Entity01")
    entity01.createObject("PiperEntityLoader", name="loader_entity01")

    return rootNode
