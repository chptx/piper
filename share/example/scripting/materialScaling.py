import sys

# access PIPER application functions
import piper.app

def printUsage():
    piper.app.logWarning("script expects 2 parameters")

def computeSum(modelAge, targetAge):
    piper.app.logInfo("Model age= {0} years".format(modelAge/12))
    piper.app.logInfo("Target age= {0} years".format(targetAge/12))

if (3 != len(sys.argv)):
    printUsage()
else :
    computeSum(float(sys.argv[1]), float(sys.argv[2]))

