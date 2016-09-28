import sys
import math
import numpy as np
import xml.etree.ElementTree as ET

print "Processing",sys.argv[1],"..."

#vertebraName = ["C1", "C2", "C3", "C4", "C5", "C6", "C7", "T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8", "T9", "T10", "T11", "T12", "L1", "L2", "L3", "L4", "L5"]
dofName = ["x", "y", "z", "rx", "ry", "rz"]

rootXml = ET.Element("piper-target")
rootXml.set("version", "0.6")
targetListXml = ET.SubElement(rootXml, "targetList")


with open(sys.argv[1], 'r') as txtFile:
    for lineStr in txtFile:
        if "#" == lineStr[0].strip():
            continue
        line = lineStr.strip().split()
        name = line[0]
        print "Vertebra",name
        origin = np.array(map(float,line[1:4]))
        
        rotMat = np.array(map(float,line[4:13])).reshape(3,3)
        
        theta = math.acos( 0.5*(np.trace(rotMat)-1.) )
        rotVec = np.array([
            (rotMat[2,1]-rotMat[1,2]) / (2*math.sin(theta)) ,
            (rotMat[0,2]-rotMat[2,0]) / (2*math.sin(theta)) ,
            (rotMat[1,0]-rotMat[0,1]) / (2*math.sin(theta)) ,
            ])
        rotVec *= theta
        print origin, rotMat, theta, rotVec
        targetXml = ET.SubElement(targetListXml, "target")
        targetXml.set("type","FrameToFrame")
        nameXml = ET.SubElement(targetXml, "name")
        nameXml.text = "W_Origin_to_"+name+"_frame"
        unitsXml = ET.SubElement(targetXml, "units")
        unitsXml.set("length","mm")
        
        for i in range(0,3):
            dofXml = ET.SubElement(targetXml, "value")
            dofXml.set("dof",dofName[i])
            dofXml.text = str(origin[i])
        for i in range(3,6):
            dofXml = ET.SubElement(targetXml, "value")
            dofXml.set("dof",dofName[i])
            dofXml.text = str(rotVec[i-3])
        
        frameSourceXml = ET.SubElement(targetXml, "frameSource")
        frameSourceXml.text = "W_Origin"
        frameTargetXml = ET.SubElement(targetXml, "frameTarget")
        frameTargetXml.text = name+"_frame"
        
        
ET.ElementTree(rootXml).write("output.ptt")

