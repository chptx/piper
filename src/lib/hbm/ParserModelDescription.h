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



			class ParserModelDescription: public TermDescription {
			public:
				ParserModelDescription() {};
				ParserModelDescription(const std::string& file, ParserContext& context);
                TermDescription* Clone() const {return new ParserModelDescription(*this);}
			};


            class AssociationGenericMetadata : public TermDescription {
            public:
                AssociationGenericMetadata() : m_auto(false) {}
                bool parseXml(tinyxml2::XMLElement* element);
                void fillmetadata(FEModel* femodel, Metadata& metadata);
                TermDescription* Clone() const { return new AssociationGenericMetadata(*this); }
                void setAuto() { m_auto = true; }
                bool isAuto() { return m_auto; }
            protected:
                bool m_auto; //for auto association with a dictionnaire
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
            };

            
            class AssociationEntity : public TermDescription {
			public:
				AssociationEntity(): m_auto(false) {}
				bool parseXml( tinyxml2::XMLElement* element);
				void fillmetadata( FEModel* femodel, Metadata& metadata);
                TermDescription* Clone() const {return new AssociationEntity(*this);}
				void setAuto() {m_auto=true;}
				bool isAuto() {return m_auto;}
			protected:
				bool m_auto; //for auto association with a dictionnaire
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
            };


			class AssociationLandmarks: public TermDescription {
			public:
				AssociationLandmarks(): m_auto(false) {}
				bool parseXml( tinyxml2::XMLElement* element);
				void fillmetadata( FEModel* femodel, Metadata& metadata);
                TermDescription* Clone() const {return new AssociationLandmarks(*this);}
				void setAuto() {m_auto=true;}
				bool isAuto() {return m_auto;}
			protected:
				bool m_auto; //for auto association with a dictionnaire
				Landmark::Type m_typelandmark;
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
            };

			class AssociationControlPoint: public TermDescription {
			public:
				AssociationControlPoint(){}
				bool parseXml( tinyxml2::XMLElement* element);
				void fillmetadata( FEModel* femodel, Metadata& metadata);
                TermDescription* Clone() const {return new AssociationControlPoint(*this);}
			protected:
				std::string _ctrlPtRole;
				hbm::Id _id;
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
                //nugget ? TODO

			};

			class AssociationJoint: public TermDescription {
			public:
				AssociationJoint() {}
				bool parseXml( tinyxml2::XMLElement* element);
				void fillmetadata( FEModel* femodel, Metadata& metadata);
                TermDescription* Clone() const {return new AssociationJoint(*this);}
			protected:
				std::string entityA;
				std::string entityB;
                std::string keyFrameA, keyFrameB;
                IdKey idFrameA, idFrameB;
				std::string typeFrameA;
				std::string typeFrameB;
				std::vector<bool> dof;
			};

			class Associationparameter: public TermDescription {
			public:
				bool parseXml( tinyxml2::XMLElement* element);
                TermDescription* Clone() const {return new Associationparameter(*this);}
				void fillmetadata( FEModel* femodel, Metadata& metadata);
			protected:
				std::string source;
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
            };

			class AssociationContact: public TermDescription {	
			public:
				AssociationContact();
				bool parseXml( tinyxml2::XMLElement* element);
				void fillmetadata( FEModel* femodel, Metadata& metadata);
                TermDescription* Clone() const {return new AssociationContact(*this);}
			protected:
				bool keepthickness;
				double thickness;
				std::string entity1, entity2;
				std::string type;
                std::string key1, key2;
                IdKey id1, id2;
            };
		}
	}
}

#endif
