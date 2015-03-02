import Sofa

def createScene(rootNode):
    print "sofaDisplay: create scene"
    test = rootNode.createChild("test")
    test.createObject('MechanicalObject')
    return rootNode
