import os
import pickle
from numpy import *

import xml.etree.ElementTree as etree

import SofaPython.Tools
from SofaPython import Quaternion

class EntityProp:
    """ Store the properties for an entity
    """
    def __init__(self, density=None, youngModulus=None):
        self.roi=dict()
        self.density=density
        self.youngModulus=youngModulus

    def getLabel(self,roi=None):
        return self.roi[roi]

    def allLabels(self):
        return self.roi.values()
    
class Connection:
    def __init__(self):
        self.label1=None
        self.label2=None

class EntityProperties:
    """ This class handles anatomical entities properties, labels and connections, young module, density
    WARNING: a special "surface" roi is automatically added
    WARNING: a special "inside" roi is automatically added
    WARNING: a special "closing" roi is automatically added
    TODO: add save/load
    TODO: getDensityMap
    """

    def __init__(self):
        self._labelGenerator=0 # last used label, 0 will not be used
        self.entities=dict()
        self.connections=set()

    def _generateLabel(self):
        self._labelGenerator+=1
        return self._labelGenerator

    def addEntity(self, name, density=None, youngModulus=None):
        entity = EntityProp(density, youngModulus)
        entity.roi["surface"] = self._generateLabel()
        entity.roi["closing"] = self._generateLabel()
        entity.roi["inside"] = self._generateLabel()
        self.entities[name]=entity
        return entity

    def addROI(self, name, roi):
        self.entities[name].roi[roi] = self._generateLabel()
        return self.entities[name].roi[roi]

    def connect(self, entity1, entity2, roi1=None, roi2=None):
        c=Connection()
        c.label1 = self.entities[entity1].getLabel(roi1)
        c.label2 = self.entities[entity2].getLabel(roi2)
        if c in self.connections:
            print "LabelFactory.connect: connection already exists: entity1:{0} roi1:{1} | entity2:{2} roi2:{3}".format(entity1, roi1, entity2, roi2)
        else:
            self.connections.add(c)

    def connectAll(self, entity1, entity2):
        for roi1 in self.entities[entity1].roi.keys():
            for roi2 in self.entities[entity2].roi.keys():
                self.connect(entity1, entity2, roi1, roi2)

    def getConnectionString(self):
        """ Compute the connection string as expected by MergeBranchingImage
        """
        s = ""
        for c in self.connections:
            s+= str(c.label1) + " " + str(c.label2) + " "
        return s

    def getYoungMap(self):
        """ Compute label to young modulus map as expected by TransferFunction
        """
        m=""
        for entity in self.entities.values():
            for label in entity.allLabels() : # TODO: differentiate surface and inside young modulus
                m += str(label) + " " + str(entity.youngModulus) + " "
        return m

    def getDensityMap(self):
        """ Compute label to density map as expected by TransferFunction
        """
        m=""
        for entity in self.entities.values():
            for label in entity.allLabels() :
                m += str(label) + " " + str(entity.density) + " "
        return m

    
    def write(self, dataDir):
        with open(os.path.join(dataDir,"entitiesProp.pkl"), "w") as f:
            pickle.dump(self, f)

    @staticmethod
    def read(dataDir):
        with open(os.path.join(dataDir,"entitiesProp.pkl"), "r") as f:
            return pickle.load(f)

def transform(p,offset):
    return array(offset[:3]) + Quaternion.rotate(offset[3:],p)


def getFirstVertex(file):
    ext = os.path.splitext(file)[1][1:]
    if ext=="obj":
        with open(file,'r') as f:
            for line in f:
                if "v " in line:
                    return map(float,line[1:-1].strip().split())[0:3]
    elif ext=="vtu":
        vtu = readVtuIdVertices(file)
        return vtu.values()[0]

def readObjVertices(objFile):
    """ read vertices from an obj file
    """
    assert os.path.exists(objFile)
    pos=[]
    with open(objFile,'r') as f:
        for line in f:
            if "v " in line:
                pos.append(map(float,line[1:-1].strip().split())[0:3])
    return pos

def readVtuIdVertices(vtuFile):
    """ read a vtu file and return a {id:[vertex]} dictionary of the vertices of <Points>
    """
    vertices={}
    with open(vtuFile,'r') as f:
        vtuTree = etree.parse(f)
        nbPoints = int(vtuTree.find("./UnstructuredGrid/Piece").attrib["NumberOfPoints"])
        points = map(float,vtuTree.find("./UnstructuredGrid/Piece/Points/DataArray[@Name='Points']").text.split())
        ids = map(int,vtuTree.find("./UnstructuredGrid/Piece/PointData/DataArray[@Name='nid']").text.split())
        for i in range(nbPoints):
            vertices[ids[i]]=points[3*i:3*i+3]
    return vertices

def readVtmIdVertices(vtmFile):
    """ read a vtm file and return a {id:[vertex]} dictionary of the vertices of all <DataSet>
    """
    vertices={}
    basePath = os.path.dirname(vtmFile)
    with open(vtmFile,'r') as f:
        vtmTree = etree.parse(f)
        for dataSet in vtmTree.findall("./vtkMultiBlockDataSet/DataSet"):
            vertices.update(readVtuIdVertices(os.path.join(basePath,dataSet.attrib["file"])))
    return vertices

def fitSphere(pos, precision = 1E-9, maxIter=1000):
    """ approximate a set of points by a sphere
        output: sphere center and radius
    """
    precision2=precision*precision
    nbinv=1./len(pos)
    #average
    M=array([0,0,0])
    for p in pos:
        M=M+array(p)
    M=M*nbinv
    #newton
    C=M
    for it in xrange(maxIter):
        L=array([0,0,0])
        Lm=0
        for p in pos:
            li=linalg.norm(C-array(p))
            if li !=0 :
                L=L+(C-array(p))/li
                Lm=Lm+li
        R=Lm*nbinv
        dC=M+L*R*nbinv-C
        C=C+dC
        if dot(dC,dC)<R*R*precision2:
            return [C.tolist(),R]
    return [C.tolist(),R]
