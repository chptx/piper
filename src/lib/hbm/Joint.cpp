#include "Joint.h"
#include "FEModel.h"

namespace piper {
namespace hbm {

void Joint::setType(const std::string& type){
    std::string typelower( type);
    std::transform(typelower.begin(), typelower.end(), typelower.begin(), ::tolower);
    if(!typelower.compare("spherical")){
        m_type=JointType::SPHERICAL;
    }
    else if(!typelower.compare("revolute")){
        m_type=JointType::REVOLUTE;
    }
    else
        m_type=JointType::NOTYPE;
}

JointType Joint::getJointType( ) const {
    return m_type;
}

void Joint::add(FEModel* mesh) {
    mesh->set( this);
}

void Joint::addNodeDef( const Id nid ) {
    m_def.push_back( nid);
}

}
}
