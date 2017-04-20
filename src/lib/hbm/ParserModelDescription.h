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

#include <string>

namespace piper {
	namespace hbm {
        class FEModel;
        class Metadata;
        namespace parser {


            class TermDescription : public Prototype<TermDescription> {
            public:
                TermDescription() {}
                virtual ~TermDescription();
                virtual void addTerm(TermDescription* t);
                virtual bool parseXml(tinyxml2::XMLElement* element);
                virtual TermDescription* Clone() const { return new TermDescription(*this); }
                virtual void fillmetadata(FEModel* femodel, Metadata& metadata) const;
            protected:
                std::string name;
                Factory<TermDescription> facTermDescription;
                std::vector<TermDescription*> children;
            };


			class ParserModelDescription: public TermDescription {
			public:
				ParserModelDescription() {};
				ParserModelDescription(const std::string& file);
                void setFile(const std::string& file, bool anthropometry = true, bool entity = true, bool landmark = true, bool genericmetadata = true, bool contact = true, bool joint = true, bool anatomicalJoint = true,  bool controlpoint = true, bool HbmParameter = true);

                TermDescription* Clone() const {return new ParserModelDescription(*this);}
            private:
                void initFactory(bool anthropometry = true, bool entity = true, bool landmark = true, bool genericmetadata = true, bool contact = true, bool joint = true, bool anatomicalJoint = true, bool controlpoint = true, bool HbmParameter = true);
            };

            class AssociationAnthropometry : public TermDescription {
            public:
                AssociationAnthropometry() {}
                bool parseXml(tinyxml2::XMLElement* element);
                void fillmetadata(FEModel* femodel, Metadata& metadata) const;
                TermDescription* Clone() const { return new AssociationAnthropometry(*this); }
            private:
                double m_value;
                std::string m_unit_type, m_unit;
            };


            class AssociationGenericMetadata : public TermDescription {
            public:
                AssociationGenericMetadata() : m_auto(false) {}
                bool parseXml(tinyxml2::XMLElement* element);
                void fillmetadata(FEModel* femodel, Metadata& metadata) const;
                TermDescription* Clone() const { return new AssociationGenericMetadata(*this); }
                void setAuto() { m_auto = true; }
                bool isAuto() const { return m_auto; }
            protected:
                bool m_auto; //for auto association with a dictionnaire
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
            };

            
            class AssociationEntity : public TermDescription {
			public:
                AssociationEntity() : m_auto(false), m_innernormal(false) {}
				bool parseXml( tinyxml2::XMLElement* element);
                void fillmetadata(FEModel* femodel, Metadata& metadata) const;
                TermDescription* Clone() const {return new AssociationEntity(*this);}
				void setAuto() {m_auto=true;}
				bool isAuto() const {return m_auto;}
			protected:
                bool m_innernormal;
				bool m_auto; //for auto association with a dictionnaire
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
            };


			class AssociationLandmarks: public TermDescription {
			public:
				AssociationLandmarks(): m_auto(false) {}
				bool parseXml( tinyxml2::XMLElement* element);
                void fillmetadata(FEModel* femodel, Metadata& metadata) const;
                TermDescription* Clone() const {return new AssociationLandmarks(*this);}
				void setAuto() {m_auto=true;}
				bool isAuto() const {return m_auto;}
			protected:
				bool m_auto; //for auto association with a dictionnaire
				Landmark::Type m_typelandmark;
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
                VCoord vcoord;

            };

			class AssociationControlPoint: public TermDescription {
			public:
				AssociationControlPoint(){
                    weight = NAN;// set weight as NAN - a flag that will be interpreted as "no weight specified, using the default weight"
                }                

                bool parseXml(tinyxml2::XMLElement* element);
                void fillmetadata(FEModel* femodel, Metadata& metadata) const;
                TermDescription* Clone() const {return new AssociationControlPoint(*this);}
			protected:

				std::string _ctrlPtRole;
				std::string _name;
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
                VCoord vcoord;
                double weight;
                std::vector<double> weightsCont, as_bone, as_skin;
			};

            /// \todo test it in FEModel_test
            class AssociationJoint: public TermDescription {
			public:
				AssociationJoint() {}
				bool parseXml( tinyxml2::XMLElement* element);
                void fillmetadata(FEModel* femodel, Metadata& metadata) const;
                TermDescription* Clone() const {return new AssociationJoint(*this);}
			protected:
				std::string entityA;
				std::string entityB;
                std::string keyFrameA, keyFrameB;
                IdKey idFrameA, idFrameB;
				std::string typeFrameA;
				std::string typeFrameB;
				std::vector<bool> dof;
                std::string constrainedDofType;
			};

            class AssociationAnatomicalJoint: public TermDescription {
            public:
                AssociationAnatomicalJoint() {}
                bool parseXml( tinyxml2::XMLElement* element);
                void fillmetadata(FEModel* femodel, Metadata& metadata) const;
                TermDescription* Clone() const {return new AssociationAnatomicalJoint(*this);}
            protected:
                std::vector<bool> dof;
                std::string constrainedDofType;
            };

			class Associationparameter: public TermDescription {
			public:
				bool parseXml( tinyxml2::XMLElement* element);
                TermDescription* Clone() const {return new Associationparameter(*this);}
                void fillmetadata(FEModel* femodel, Metadata& metadata) const;
			protected:
				std::string source;
                std::vector<std::string> key;
                std::vector<std::vector<IdKey>> vidkey;
            };

			class AssociationContact: public TermDescription {	
			public:
				AssociationContact();
				bool parseXml( tinyxml2::XMLElement* element);
                void fillmetadata(FEModel* femodel, Metadata& metadata) const;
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
