%module hbm

%include "std_string.i"
%include "std_map.i"

%{
#include "HumanBodyModel.h"
#include "Metadata.h"
#include "Entity.h"
%}

namespace std {
%template(EntityCont) std::map<std::string, piper::hbm::Entity>;
}

namespace piper {
namespace hbm {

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

};

%nodefaultctor Metadata;
%nodefaultdtor Metadata;

class Metadata {
public:

typedef std::map<std::string, piper::hbm::Entity> EntityCont;
EntityCont const& entities();

};

}
}
