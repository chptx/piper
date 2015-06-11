#ifndef PARSERMODELDESCRIPTION__H
#define PARSERMODELDESCRIPTION__H


#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "ParserHelper.h"
#include "ParserContext.h"

#include "Metadata.h"


#include <string>

namespace piper {
	namespace hbm {
		namespace parser {

			class ParserModelDescription: public Term {
			public:
				ParserModelDescription() {};
				ParserModelDescription(const std::string& file, ParserContext& context);

			};

			class Association {

			public:
				enum TYPE {ENTITY, JOINT, LANDMARK, CONTROLPOINT};
				Association(): m_auto(false) {}

				void setAuto() {m_auto=true;}
				bool isAuto() {return m_auto;}
				virtual void parseXml( tinyxml2::XMLElement* element)=0;
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel)=0;

				TYPE type;
				std::string name;
			protected:
				bool m_auto; //for auto association with a dictionnaire
			};

			class AssociationEntity: public Association {
			public:
				AssociationEntity(){}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);
			protected:
				std::vector<IdFormat> entity_idf;


			};


			class AssociationLandmarks: public Association {
			public:

				AssociationLandmarks(){}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);
			protected:
				Landmark::LandmarkType m_typelandmark;
				std::vector<IdFormat> entity_idf;
			};

            class AssociationControlPoint: public Association {
			public:

				AssociationControlPoint(){}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);
			protected:
                std::string _ctrlPtRole;
                hbm::Id _id;
                std::vector<IdFormat> entity_idf;
                //nugget ? TODO

			};

			class AssociationJoint: public Association {
			public:

				AssociationJoint() {}
				virtual void parseXml( tinyxml2::XMLElement* element);
				virtual void fillMetadata( Metadata& metadata, FEModel* femodel);

			protected:
				std::string entityA;
				std::string entityB;
				IdFormat idFrameA;
				IdFormat idFrameB;
				std::string typeFrameA;
				std::string typeFrameB;
				std::vector<bool> dof;
			};

			class parameter: public Term {
			public:
				bool parseXml( tinyxml2::XMLElement* element, ParserContext* p);
				Term* Clone() const {return new parameter(*this);};
			};


		}
	}
}

#endif