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
#include <map>


#include "BaseMetadata.h"

namespace piper {
	namespace hbm {


		/**
		* @brief metadata for joint.
		*
		* @author Thomas Lemaire @date 2015
		*/
		class HBM_EXPORT EntityJoint: public BaseMetadata {
		public:

            enum class ConstrainedDofType {HARD, ///< The constrained dof cannot move appart
                                           SOFT  ///< The constrained dof are authorized to move appart to meet other more important constraints
                                          };
            /// string representation to ConstrainedDofType map
            static std::map<std::string, ConstrainedDofType> strToConstrainedDofType;
            /// ConstrainedDofType to string representation map
            static std::map<ConstrainedDofType, std::string> constrainedDofTypeToStr;

			EntityJoint();
			EntityJoint(std::string const& name);
			EntityJoint(tinyxml2::XMLElement* element);

            void serializeXml(tinyxml2::XMLElement* element) const;

			void setDof( const std::array<bool,6> dof);
            void setConstrainedDofType(ConstrainedDofType type);
 			void setEntity1( const std::string& name);
			void setEntity2( const std::string& name);
			void setEntity1FrameId(Id const& id) {m_entity1FrameId = id;}
            void setEntity2FrameId(Id const& id) {m_entity2FrameId = id;}

			/** (TX, TY, TZ, RX, RY RZ)
			* O: blocked; 1: free
			**/
			const std::array<bool,6>& getDof() const;
            ConstrainedDofType getConstrainedDofType() const {return m_constrainedDofType;}
            const std::string& getEntity1() const {return m_entity1Name;}
            const std::string& getEntity2() const {return m_entity2Name;}
            Id const& getEntity1FrameId() const {return m_entity1FrameId;}
            Id const& getEntity2FrameId() const {return m_entity2FrameId;}

		private:

            std::string m_entity1Name, m_entity2Name;
            Id m_entity1FrameId, m_entity2FrameId;
			std::array<bool,6> m_dof;
            ConstrainedDofType m_constrainedDofType;

            /// @todo error checking
			void parseXml(tinyxml2::XMLElement* element);

		};
		}
	}
#endif
