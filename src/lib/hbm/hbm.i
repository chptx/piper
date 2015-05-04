%module hbm

%include "std_string.i"
%include "std_vector.i"
%include "std_set.i"
%include "std_map.i"

%{
#include "types.h"
#include "HumanBodyModel.h"
#include "Metadata.h"
#include "FEModel.h"
#include "Entity.h"
#include "EntityJoint.h"
%}

namespace std {
%template(EntityCont) std::map<std::string, piper::hbm::Entity>;
%template(JointCont)  std::map<std::string, piper::hbm::EntityJoint>;
%template(SId) std::set<unsigned int>;
%template(Vecd) std::vector<double>;
}

namespace piper {
namespace hbm {

typedef unsigned int Id;
typedef std::set<Id> SId;

%nodefaultctor HumanBodyModel;
%nodefaultdtor HumanBodyModel;

class HumanBodyModel {
public:

    piper::hbm::Metadata& metadata();
    piper::hbm::FEModel& fem();

};

class Entity {
public:

    std::string const& name() const;

    std::vector<double> getOneVertex(piper::hbm::FEModel const* fem) const;

    piper::hbm::SId groupNode;
    piper::hbm::SId groupElement1D;
    piper::hbm::SId groupElement2D;
    piper::hbm::SId groupElement3D;
    piper::hbm::SId groupGroup;
};

class EntityJoint {
public:

    std::string const& name() const;

};


class FEModel {
public:

    piper::hbm::Element2D const& getElement2D(const Id& id) const;
    piper::hbm::Element3D const& getElement3D(const Id& id) const;

};

%nodefaultctor Metadata;
%nodefaultdtor Metadata;

class Metadata {
public:

typedef std::map<std::string, piper::hbm::Entity> EntityCont;
typedef std::map<std::string, piper::hbm::EntityJoint> JointCont;

EntityCont const& entities();
JointCont& joints();

};

}
}
