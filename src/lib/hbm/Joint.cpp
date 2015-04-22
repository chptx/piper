#include "Joint.h"
#include "FEModel.h"

namespace piper {
	namespace hbm {

		FEJoint::FEJoint(): m_type(JointType::NOTYPE) {
			std::array<bool,6> m_dof={false,false,false,false,false,false};
		}

		FEJoint::FEJoint( const Id id): m_type(JointType::NOTYPE), MeshComponentIdName< SId>( id) {
			std::array<bool,6> m_dof={false,false,false,false,false,false};
		}


		void FEJoint::setType(const std::string& type){
			std::string typelower( type);
			std::transform(typelower.begin(), typelower.end(), typelower.begin(), ::tolower);
			if(!typelower.compare("spherical")){
				m_type=JointType::SPHERICAL;
				std::array<bool,6> dof={false,false,false,true,true,true};
				setDoF( dof);
			}
			else if(!typelower.compare("revolute")){
				m_type=JointType::REVOLUTE;
			}
			else if(!typelower.compare("6dof")){
				m_type=JointType::SIXDOF;
				std::array<bool,6> dof={true,true,true,true,true,true};
				setDoF( dof);
			}
			else
				m_type=JointType::NOTYPE;
		}

		JointType FEJoint::getJointType( ) const {
			return m_type;
		}

		void FEJoint::add(FEModel* mesh) {
			mesh->set( this);
		}

		//void FEJoint::addNodeDef( const Id nid ) {
		//	m_def.push_back( nid);
		//}

		void FEJoint::setJointFrameId( const Id& id ) {
			m_def.clear();
			m_def.insert( id);
		}

		FEJoint_Spherical::FEJoint_Spherical( ): FEJoint(JointType::SPHERICAL) {
			std::array<bool,6> dof={false,false,false,true,true,true};
			setDoF( dof);
		}

		FEJoint_6DOF::FEJoint_6DOF( ): FEJoint(JointType::SIXDOF) {
			std::array<bool,6> dof={true,true,true,true,true,true};
			setDoF( dof);
		}

	}
}
