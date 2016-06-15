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
#include <algorithm>

#include <octave/oct-obj.h>
#include <octave/dColVector.h>

#include "anatomyDB/types.h"
#include "anatomyDB/query.h"
#include "anatomyDB/FrameFactory.h"
%}

%typemap(in) anatomydb::Vector3, anatomydb::Vector3 const& (anatomydb::Vector3 vec)
{
    if (!$input.is_matrix_type()) {
        octave_stdout << "Vector of size 3 is expected\n";
        SWIG_fail;
    }

    const Matrix matrix=$input.matrix_value();

    if (!matrix.dims().is_vector() || !(matrix.dims().numel()==3)) {
        octave_stdout << "Vector of size 3 is expected\n";
        SWIG_fail;
    }

    for (std::size_t i=0; i<3; ++i)
        vec[i] = matrix.elem(i);

    $1 = &vec;
}

%typemap(out) anatomydb::Vector3, anatomydb::Vector3 const&
{
    ColumnVector vec(3);
    for (std::size_t i=0; i<3; ++i)
        vec.elem(i) = (*$1)[i];
    $result = vec;
}

// TODO: write a generic typemap for eigen
%typemap(out) anatomydb::Frame, anatomydb::Frame const&
{
    ColumnVector vec(7);
    for (std::size_t i=0; i<3; ++i)
        vec.elem(i) = $1.translation()[i];
    anatomydb::Quaternion q($1.rotation());
    for (std::size_t i=0; i<4; ++i)
        vec.elem(i+3) = q.coeffs()[i];
    $result = vec;
}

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
std::string getSynonymFromBibliography(std::string const& name, std::string const& fromBibliography);
std::vector<std::string> getEntityBibliographyList(std::string const& name);
std::vector<std::string> getLandmarkBoneList(std::string const& name);
std::vector<std::string> getSubClassOfFromBibliographyList(std::string const& className, std::string const& bibliography);

%nodefaultctor LandmarkCont;
%nodefaultdtor LandmarkCont;
class LandmarkCont {
public:
    void clear();
    void add(std::string const& name, anatomydb::Vector3 const& coord);
    anatomydb::Vector3 const& get(std::string const& name) const;
};

%nodefaultctor FrameFactory;
%nodefaultdtor FrameFactory;
class FrameFactory {
public:
    static FrameFactory &instance();

    LandmarkCont const& landmark() const;
    LandmarkCont & landmark();

    bool isFrameRegistered(std::string const& name);
    // std::list<std::string> registeredFrameList() const; // bad default swig binding for list !?
};
%extend FrameFactory {
    anatomydb::Frame computeFrame(std::string const& name)
    {
        anatomydb::Frame frame;
        self->computeFrame(name, frame);
        return frame;
    }

    std::vector<std::string> registeredFrameList() const
    {
        std::list<std::string> list = self->registeredFrameList();
        std::vector<std::string> vec;
        std::copy(list.begin(), list.end(),  std::back_inserter(vec));
        return vec;
    }
}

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

