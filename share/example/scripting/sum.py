import sys

# access PIPER application functions
import piper.app

def printUsage():
    piper.app.logWarning("script expects 2 parameters")

def computeSum(a, b):
    piper.app.logInfo("a+b = {0}".format(a+b))

if (3 != len(sys.argv)):
    printUsage()
else :
    computeSum(float(sys.argv[1]), float(sys.argv[2]))

