#include "Joint.h"
#include "FEModel.h"

namespace piper {
	namespace hbm {
		void Joint::setJointType(const char* type){
			if(!type){
				m_type=JOINT_NOTYPE;
				return;
			}
			std::string typeStr(type);
			std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
			if(!typeStr.compare("spherical")){
				m_type=JOINT_SPHERICAL;
				return;}
			if(!typeStr.compare("revolute")){
				m_type=JOINT_REVOLUTE;
				return;}
			m_type=JOINT_NOTYPE;
		}

		Joint::JointType Joint::getJointType( ) const {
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