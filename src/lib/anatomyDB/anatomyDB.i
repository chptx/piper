%module anatomyDB

//%begin %{
//#ifdef _MSC_VER
//#define SWIG_PYTHON_INTERPRETER_NO_DEBUG
//#define _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH
//#define _CRT_SECURE_INVALID_PARAMETER(expr)
//#endif
//%}

%include "std_string.i"
%include "std_vector.i"

%{
#include "query.h"
%}

namespace std {
%template(Vecstr) std::vector<std::string>;
}


namespace piper {
namespace anatomydb {

void init(std::string const& databaseFile="");

std::string getReferenceName(std::string const& name);
std::string getEntityDescription(std::string const& name);

bool exists(std::string const& name);
bool isBone(std::string const& name);
bool isLandmark(std::string const& name);
bool isEntitySubClassOf(std::string const& name, std::string const& className);

std::vector<std::string> getParentClassList(std::string const& name);
std::vector<std::string> getPartOfList(std::string const& name, std::string const& className);
std::vector<std::string> getSubPartOfList(std::string const& name, std::string const& className);
std::vector<std::string> getSynonymList(std::string const& name);
std::vector<std::string> getEntityBibliographyList(std::string const& name);
std::vector<std::string> getLandmarkBoneList(std::string const& name);

} // anatomydb
} // piper

%inline %{
std::vector<std::string> getAnatomicalEntityList() {
    std::vector<std::string> entityList;
    piper::anatomydb::getAnatomicalEntityList(entityList);
    return entityList;
}
std::vector<std::string> getLandmarkList() {
    std::vector<std::string> landmarkList;
    piper::anatomydb::getLandmarkList(landmarkList);
    return landmarkList;
}
std::vector<std::string> getJointList() {
    std::vector<std::string> jointList;
    piper::anatomydb::getJointList(jointList);
    return jointList;
}
%}
