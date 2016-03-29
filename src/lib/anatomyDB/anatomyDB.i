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
%template(Vecstr) std::vector<std::string>;
%template(Array3d) std::array<double,3>;
}


namespace anatomydb {

typedef Eigen::Vector3d Vector3;
%eigen_typemaps(anatomydb::Vector3);

void init(std::string const& databaseFile="");

std::string getReferenceName(std::string const& name);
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

class LandmarkCont {
public:
    LandmarkCont();
//    void add(std::string const& name, anatomydb::Vector3 const& coord); // TODO: s.t. wrong with eigen swig typemaps ?
    anatomydb::Vector3 const& get(std::string const& name) const;
    void setUseNameAsKey(bool useNameAsKey);

};
%extend LandmarkCont {
    void add(std::string const& name, Array3d const& coord)
    {
        self->add(name, anatomydb::Vector3(coord.data()));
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
};

%extend FrameFactory {
//    void addLandmark(std::string const& name, Array3d const& coord)
//    {
//        self->addLandmark(name, anatomydb::Vector3(coord.data()));
//    }

    /// returns a stacked vector with translation and quaternion [x, y, z, qx, qy, qz, qw]
    anatomydb::Vector7 computeFrame(std::string const& name)
    {
        anatomydb::Frame frame;
        self->computeFrame(name, frame);
        anatomydb::Vector7 rigid;
        rigid.head<3>() = frame.translation();
        rigid.tail<4>() = anatomydb::Quaternion(frame.rotation()).coeffs().cast<double>();
        return rigid;
    }
}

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
