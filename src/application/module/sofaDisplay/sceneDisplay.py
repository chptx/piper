import os
import sys
sys.path.append(os.path.dirname( os.path.abspath( __file__ ) )+"/../lib/python/dist-packages")

import Sofa
import piper.common

def createScene(rootNode):
    print "sofaDisplay: create scene"
    test = rootNode.createChild("test")
    test.createObject('MechanicalObject')
    return rootNode
