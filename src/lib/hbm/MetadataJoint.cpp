#include "MetadataJoint.h"


namespace piper {
	namespace hbm {

		MetadataJoint::MetadataJoint(): m_hasFEjoint(false) 
		{}

		MetadataJoint::MetadataJoint(std::string const& name)
			: m_name(name)
		{}

		std::string const& MetadataJoint::name() const {
			return m_name;
		}

		void MetadataJoint::setFEJointId( const Id& id) {
			m_hasFEjoint=true;
			m_idjoint=id;
		}

		void MetadataJoint::setEntity1( const std::string& name) {
			m_entity_name1=name;
		}

		void MetadataJoint::setEntity2( const std::string& name) {
			m_entity_name2=name;
		}

	}
}