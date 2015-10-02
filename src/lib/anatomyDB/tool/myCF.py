import sys
import urllib, urllib2
from urlparse import urlparse
import json


headers = {}
headers_json = {'Accept': 'application/rdf+json'}
headers_sparql_xml = {'Accept': 'application/sparql-results+xml'}
headers_sparql_json = {'Accept': 'application/sparql-results+json'}

base_url = "https://mybody.inrialpes.fr/openrdf-sesame/"
repository = "mycf"

query_prefix = """PREFIX owl:<http://www.w3.org/2002/07/owl#>
PREFIX rdfs:<http://www.w3.org/2000/01/rdf-schema#>
PREFIX rdf:<http://www.w3.org/1999/02/22-rdf-syntax-ns#>
PREFIX mcf:<http://www.mycorporisfabrica.org/ontology/mcf.owl#>
"""

def printAnswer(answer, varNames=["s"]):
    for i in answer["results"]["bindings"]:
        for v in varNames:
            print urlparse(i[v]["value"]).fragment

def answerToList(answer, varNames=["s"]):
    l=list()
    for i in answer["results"]["bindings"]:
        for v in varNames:
            l.append(urlparse(i[v]["value"]).fragment)
    return l

def processQuery(query):
    #print query_prefix+query
    url = base_url + "/repositories/mycf?query=" + urllib.quote(query_prefix+query)
    request = urllib2.Request(url, None, headers_sparql_json)
    answer = json.loads(urllib2.urlopen(request).read())
    return answerToList(answer)

def searchAnatomicalEntity(arg):
    return processQuery(
    """
    select distinct ?s ?o
    where {{
    ?s rdfs:subClassOf mcf:Anatomical_entity .
    FILTER (contains(str(?s), '{0}')) }}""".format(arg) )
    
def searchBoneEntity(arg):
    return processQuery(
    """
    select distinct ?s ?o
    where {{
    {{
        ?s rdfs:subClassOf mcf:Bone .
        FILTER (contains(str(?s), '{0}')) 
    }}
    UNION {{
        ?s rdfs:subClassOf mcf:Set_of_bone_organ .
        FILTER (contains(str(?s), '{0}'))
    }}
    }}
    """.format(arg) )

def listBone():
    return processQuery(
    """
    select distinct ?s ?o
    where {{
    ?s rdfs:subClassOf mcf:Bone}}
    """)

def listSetOfBone():
    return processQuery(
    """
    select distinct ?s ?o
    where {{
    ?s rdfs:subClassOf mcf:Set_of_bone_organ}}
    """)
    
def listPartOf(entity):
    return processQuery(
    """
    select distinct ?s ?o
    where {{
    ?s mcf:PartOf mcf:{0} }}
    """.format(entity))

def listSubClassOf(entity):
    return processQuery(
    """
    select distinct ?s ?o
    where {{
    ?s rdfs:subClassOf mcf:{0} }}
    """.format(entity))
    
def listBonePartOf(entity):
    return processQuery(
    """
    select distinct ?s ?o
    where {{
    ?s mcf:PartOf mcf:{0} .
    ?s rdfs:subClassOf mcf:Bone
    }}
    """.format(entity))
    
    