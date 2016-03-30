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
%include "std_array.i"
%include "eigen.i"

%{
#include "anatomyDB/types.h"
#include "anatomyDB/query.h"
#include "anatomyDB/FrameFactory.h"
%}

%inline {
namespace anatomydb {
    typedef Eigen::Matrix<double,7,1> Vector7;
    typedef std::array<double,3> Array3d;
}
}
%eigen_typemaps(anatomydb::Vector7);

namespace std {
%template(Liststr) std::list<std::string>;
%template(Vecstr) std::vector<std::string>;
%template(Array3d) std::array<double,3>;
}


namespace anatomydb {

typedef Eigen::Vector3d Vector3;
%eigen_typemaps(anatomydb::Vector3);

void init(std::string const& databaseFile="");

std::string getReferenceName(std::string const& name);
std::string getReferenceNameNoThrow(std::string const& name);
std::string getEntityDescription(std::string const& name);

bool exists(std::string const& name);
bool isBone(std::string const& name);
bool isLandmark(std::string const& name);

std::vector<std::string> getSubClassOfList(std::string const& className);
std::vector<std::string> getParentClassList(std::string const& name);
std::vector<std::string> getPartOfList(std::string const& name, std::string const& className);
std::vector<std::string> getSubPartOfList(std::string const& name, std::string const& className);
std::vector<std::string> getSynonymList(std::string const& name);
std::vector<std::string> getEntityBibliographyList(std::string const& name);
std::vector<std::string> getLandmarkBoneList(std::string const& name);
std::list<std::string> getSubClassOfFromBibliographyList(std::string const& className, std::string const& bibliography);

class LandmarkCont {
public:
    LandmarkCont();
//    void add(std::string const& name, anatomydb::Vector3 const& coord); // TODO: s.t. wrong with eigen swig typemaps ?
    anatomydb::Vector3 const& get(std::string const& name) const;
    void clear();
};
%extend LandmarkCont {
    void add(std::string const& name, Array3d const& coord)
    {
        self->add(name, anatomydb::Vector3(coord.data()));
    }
}

class Frame {};

%extend Frame {
    anatomydb::Vector7 toVec() const
    {
        anatomydb::Vector7 vec;
        vec.head<3>() = self->translation();
        vec.tail<4>() = anatomydb::Quaternion(self->rotation()).coeffs();
        return vec;
    }
}

%nodefaultctor FrameFactory;
%nodefaultdtor FrameFactory;
class FrameFactory {
public:
    static FrameFactory &instance();

    LandmarkCont const& landmark() const;
    LandmarkCont & landmark();

    bool isFrameRegistered(std::string const& name);
    std::list<std::string> registeredFrameList() const;
    void computeFrame(std::string const& name, Frame& frame);
    bool computeFrameNoThrow(std::string const& name, Frame& frame);
};

} // anatomydb


%inline %{
std::vector<std::string> getAnatomicalEntityList() {
    std::vector<std::string> entityList;
    anatomydb::getAnatomicalEntityList(entityList);
    return entityList;
}
std::vector<std::string> getLandmarkList() {
    std::vector<std::string> landmarkList;
    anatomydb::getLandmarkList(landmarkList);
    return landmarkList;
}
std::vector<std::string> getJointList() {
    std::vector<std::string> jointList;
    anatomydb::getJointList(jointList);
    return jointList;
}
%}
