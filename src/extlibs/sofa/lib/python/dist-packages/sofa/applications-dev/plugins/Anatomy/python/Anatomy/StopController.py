import Sofa

class StopController(Sofa.PythonScriptController):
    
    def onLoaded(self,node):
        print "StopController loaded from node {0}".format(node.name)
        return 0