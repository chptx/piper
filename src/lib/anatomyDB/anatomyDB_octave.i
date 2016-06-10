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
%include "std_list.i"

%{
#include "anatomyDB/types.h"
#include "anatomyDB/query.h"
// #include "anatomyDB/FrameFactory.h"
%}

%exception {
  try {
    $action
  } catch (const std::runtime_error& e) {
    SWIG_exception(SWIG_RuntimeError,const_cast<char*>(e.what()));
  }
}

namespace std {
%template(ListStr) std::list<std::string>;
%template(VecStr) std::vector<std::string>;
}

namespace anatomydb {

void init(std::string const& databaseFile="");

std::string getReferenceName(std::string const& name);
std::string getReferenceNameNoThrow(std::string const& name);
std::string getEntityDescription(std::string const& name);

bool exists(std::string const& name);
bool isBone(std::string const& name);
bool isLandmark(std::string const& name);
bool isEntitySubClassOf(std::string const& name, std::string const& className);

std::vector<std::string> getSubClassOfList(std::string const& className);
std::vector<std::string> getParentClassList(std::string const& name);
std::vector<std::string> getPartOfList(std::string const& name, std::string const& className);
std::vector<std::string> getSubPartOfList(std::string const& name, std::string const& className);
std::vector<std::string> getSynonymList(std::string const& name);
std::vector<std::string> getEntityBibliographyList(std::string const& name);
std::vector<std::string> getLandmarkBoneList(std::string const& name);
//std::list<std::string> getSubClassOfFromBibliographyList(std::string const& className, std::string const& bibliography);

} // anatomydb
// 
// 
// %inline %{
// std::vector<std::string> getAnatomicalEntityList() {
//     std::vector<std::string> entityList;
//     anatomydb::getAnatomicalEntityList(entityList);
//     return entityList;
// }
// std::vector<std::string> getLandmarkList() {
//     std::vector<std::string> landmarkList;
//     anatomydb::getLandmarkList(landmarkList);
//     return landmarkList;
// }
// std::vector<std::string> getJointList() {
//     std::vector<std::string> jointList;
//     anatomydb::getJointList(jointList);
//     return jointList;
// }
// %}

