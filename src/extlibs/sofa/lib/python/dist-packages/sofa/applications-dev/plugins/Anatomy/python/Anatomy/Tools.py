import os
import pickle
from numpy import *

import xml.etree.ElementTree as etree

import SofaPython.Tools

class EntityProp:
    """ Store the properties for an entity
    """
    def __init__(self, density=None, youngModule=None):
        self.label=None
        self.roi=dict()
        self.density=density
        self.youngModule=youngModule

    def getLabel(self,roi=None):
        return self.label if roi is None else self.roi[roi]

    def allLabels(self):
        return [self.label] + self.roi.values()
    
class Connection:
    def __init__(self):
        self.label1=None
        self.label2=None

class EntityProperties:
    """ This class handles anatomical entities properties, labels and connections, young module, density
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

    def addEntity(self, name, roi=list(), density=None, youngModule=None):
        entity = EntityProp(density, youngModule)
        entity.label = self._generateLabel()
        entity.roi["closing"] = self._generateLabel()
        for r in roi:
            entity.roi[r] = self._generateLabel()
        self.entities[name]=entity
        return entity

    def connect(self, entity1, entity2, roi1=None, roi2=None):
        c=Connection()
        c.label1 = self.entities[entity1].getLabel(roi1)
        c.label2 = self.entities[entity2].getLabel(roi2)
        if c in self.connections:
            print "LabelFactory.connect: connection already exists: entity1:{0} roi1:{1} | entity2:{2} roi2:{3}".format(entity1, roi1, entity2, roi2)
        else:
            self.connections.add(c)

    def connectAll(self, entity1, entity2):
        for roi1 in [None]+self.entities[entity1].roi.keys():
            for roi2 in [None]+self.entities[entity2].roi.keys():
                self.connect(entity1, entity2, roi1, roi2)

    def getConnectionString(self):
        """ Compute the connection string as expected by MergeBranchingImage
        """
        s = ""
        for c in self.connections:
            s+= str(c.label1) + " " + str(c.label2) + " "
        return s

    def getYoungMap(self):
        """ Compute the young module map as expected by TransferFunction
        """
        ym=""
        for entity in self.entities.values():
            for label in entity.allLabels() :
                ym += str(label) + " " + str(entity.youngModule) + " "
        return ym
    
    def write(self, dataDir):
        with open(os.path.join(dataDir,"entitiesProp.pkl"), "w") as f:
            pickle.dump(self, f)

    @staticmethod
    def read(dataDir):
        with open(os.path.join(dataDir,"entitiesProp.pkl"), "r") as f:
            return pickle.load(f)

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
