#include "EntityJoint.h"


namespace piper {
	namespace hbm {

		EntityJoint::EntityJoint(): m_hasFEjoint(false) 
		{}

		EntityJoint::EntityJoint(std::string const& name)
			: m_name(name)
		{}

		std::string const& EntityJoint::name() const {
			return m_name;
		}

		void EntityJoint::setFEJointId( const Id& id) {
			m_hasFEjoint=true;
			m_idjoint=id;
		}

		void EntityJoint::setEntity1( const std::string& name) {
			m_entity_name1=name;
		}

		void EntityJoint::setEntity2( const std::string& name) {
			m_entity_name2=name;
		}

	}
}