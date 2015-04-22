#ifndef METADATAJOINT_H
#define METADATAJOINT_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <string>

#include "types.h"

namespace piper {
	namespace hbm {


		/**
		* @brief metadata for joint.
		*
		* @author Thomas Lemaire @date 2015
		*/
		class HBM_EXPORT MetadataJoint {
		public:

			MetadataJoint();
			MetadataJoint(std::string const& name);

			std::string const& name() const ;

			void setFEJointId( const Id& id);
			void setEntity1( const std::string& name);
			void setEntity2( const std::string& name);

			const Id& getFEJointId() const {return m_idjoint;};
			const std::string& getEntity1() const {return m_entity_name1;};
			const std::string& getEntity2() const {return m_entity_name2;};

			bool hasFEjoint() const {return m_hasFEjoint;};

		private:
			std::string m_name;
			bool m_hasFEjoint; //a FEjoint is defined for this joint
			Id m_idjoint;
			bool m_hasContact; //a set of contact is defined
			VId m_contacts_entity1;
			VId m_contacts_entity2;

			std::string m_entity_name1;
			std::string m_entity_name2;


		};
		}
	}
#endif
