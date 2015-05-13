%module hbm

%include "std_string.i"
%include "std_map.i"

%{
#include "HumanBodyModel.h"
#include "Metadata.h"
#include "Entity.h"
#include "Landmark.h"
%}

namespace std {
%template(EntityCont) std::map<std::string, piper::hbm::Entity>;
%template(InteractionControlPointCont) std::map<unsigned int, piper::hbm::InteractionControlPoint>;
%template(InteractionControlPointCont) std::map<piper::hbm::Id, piper::hbm::InteractionControlPoint>;
%template(LandmarkCont) std::map<std::string,  piper::hbm::Landmark>;

}

namespace piper {
namespace hbm {


typedef unsigned int Id;

%nodefaultctor HumanBodyModel;
%nodefaultdtor HumanBodyModel;



class HumanBodyModel {
public:

    piper::hbm::Metadata& metadata();
    piper::hbm::FEModel& fem();
	bool empty();

};

class Entity {
public:

std::string const& name() const;

};

class InteractionControlPoint {
public: 

 bool hasId();
 piper::hbm::Id id();
};

class Landmark {
public: 

 std::string name();
};

%nodefaultctor Metadata;
%nodefaultdtor Metadata;

class Metadata {
public:

typedef std::map<std::string, piper::hbm::Entity> EntityCont;
EntityCont const& entities();

typedef std::map<piper::hbm::Id, piper::hbm::InteractionControlPoint> InteractionControlPointCont; 
InteractionControlPointCont & interactionControlPoints();

typedef std::map<std::string, piper::hbm::Landmark> LandmarkCont;
LandmarkCont & landmarks();

};

}
}
