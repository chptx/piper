#ifndef ENTITYJOINT_H
#define ENTITYJOINT_H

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
#include <array>

#include <tinyxml/tinyxml2.h>

#include "types.h"

namespace piper {
	namespace hbm {


		/**
		* @brief metadata for joint.
		*
		* @author Thomas Lemaire @date 2015
		*/
		class HBM_EXPORT EntityJoint {
		public:

			EntityJoint();
			EntityJoint(std::string const& name);
			EntityJoint(tinyxml2::XMLElement* element);

			void serializeXml(tinyxml2::XMLElement* element) const;


			std::string const& name() const ;

			void setIdFrameMaster( const Id& id);
			void setIdFrameSlave( const Id& id);
			void setDof( const std::array<bool,6> dof);
			void setEntityMaster( const std::string& entityname);
			void setEntitySlave( const std::string& entityname);

			const Id& getIdFrameMaster() const;
			const Id& getIdFrameSlave() const;
			/** dof of the joint 
			* (TX, TY, TZ, RX, RY RZ)
			* O: blocked; 1: free
			**/
			const std::array<bool,6>& getDof() const;
			const std::string& getEntityMaster() const {return m_entity_master;};
			const std::string& getEntitySlave() const {return m_entity_slave;};

		private:
			// name of the joint
			std::string m_name;
			// name of the Master Entity
			std::string m_entity_master;
			// name of the Slave Entity
			std::string m_entity_slave;
			// Id of the Master Frame
			Id m_frame_master;
			// Id of the Slave Frame
			Id m_frame_slave;
			std::array<bool,6> m_dof;



			void parseXml(tinyxml2::XMLElement* element);

		};
		}
	}
#endif
