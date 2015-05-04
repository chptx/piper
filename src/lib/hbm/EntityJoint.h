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

			void setFrameId( const Id& id);
			void setCenterId( const Id& id);
			void setDof( const std::array<bool,6> dof);
			//void setFEJointId( const Id& id);
			void setEntity1( const std::string& name);
			void setEntity2( const std::string& name);

			//const Id& getFEJointId() const;
			const Id& getFrameId() const;
			const Id& getCenterId() const;
			const std::array<bool,6>& getDof() const;
			const std::string& getEntity1() const {return m_entity_name1;};
			const std::string& getEntity2() const {return m_entity_name2;};

			//bool hasFEjoint() const {return m_hasFEjoint;};
			bool hasFrame() const {return m_hasFrame;};
			bool hasDof() const {return m_hasDof;};

		private:
			std::string m_name;
			//bool m_hasFEjoint; //a FEjoint is defined for this joint
			//Id m_idjoint;
			bool m_hasFrame; // frame  redefine axis if m_hasFEjoint=true
			Id m_frame_id;
			bool m_hasCenter; // frame  redefine axis if m_hasFEjoint=true
			Id m_center_id;
			bool m_hasDof;
			std::array<bool,6> m_dof;
			std::string m_entity_name1;
			std::string m_entity_name2;


			void parseXml(tinyxml2::XMLElement* element);

		};
		}
	}
#endif
