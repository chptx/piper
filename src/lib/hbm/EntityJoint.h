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

			void setDof( const std::array<bool,6> dof);
 			void setEntity1( const std::string& name);
			void setEntity2( const std::string& name);
			void setEntity1FrameId(Id const& id) {m_entity1FrameId = id;}
            void setEntity2FrameId(Id const& id) {m_entity2FrameId = id;}

            std::string const& name() const;

			/** (TX, TY, TZ, RX, RY RZ)
			* O: blocked; 1: free
			**/
			const std::array<bool,6>& getDof() const;
            const std::string& getEntity1() const {return m_entity1Name;}
            const std::string& getEntity2() const {return m_entity2Name;}
            Id const& getEntity1FrameId() const {return m_entity1FrameId;}
            Id const& getEntity2FrameId() const {return m_entity2FrameId;}

		private:

			std::string m_name;
            std::string m_entity1Name, m_entity2Name;
            Id m_entity1FrameId, m_entity2FrameId;
			Id m_frame_slave;
			std::array<bool,6> m_dof;

            /// @todo error checking
			void parseXml(tinyxml2::XMLElement* element);

		};
		}
	}
#endif
