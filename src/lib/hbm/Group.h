#ifndef GROUP_H
#define GROUP_H

#include "IdGenerator.h"
#include "MeshComponentIdName.h"
#include "MeshComponentContainer.h"
#include "xmlTools.h"

#include <sstream>

#include <set>
#include <string>

namespace piper {
	namespace hbm {

		
		class FEModel;
		class IReader;
		class Node;
		class Element1D;
		class Element2D;
		class Element3D;

		
		template<typename T>
		class Group: public MeshComponentIdName<SId> {
		public:
			Group() {}
			Group( const Id id): MeshComponentIdName< SId>( id) {};
			// ------------- Utilities -------------
			//void setContent( const SId def) {
			//	MeshComponent<VId>::set( def);
			//}
			void addInGroup( const Id& id) {
				m_def.insert( id);
			}
			void serializeXml(tinyxml2::XMLElement* element) const {
				tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
				xmlName->SetText(m_name.c_str());
				element->InsertEndChild(xmlName);
				tinyxml2::XMLElement* xmlGroupId;
				xmlGroupId = element->GetDocument()->NewElement("Id");
				xmlGroupId->SetText( m_id);
				element->InsertEndChild(xmlGroupId);
				tinyxml2::XMLElement* xmlIds;
				xmlIds = element->GetDocument()->NewElement("Content");
				serializeIds(xmlIds, m_def);
				element->InsertEndChild(xmlIds);
			}

			virtual void parseXml(tinyxml2::XMLElement* element) {
				parseIds(m_def, element->FirstChildElement("Content"));				
				std::stringstream ids(element->FirstChildElement("Id")->GetText());
				ids >> m_id;
				m_name = element->FirstChildElement("name")->GetText();
			}

		};

		class GroupId {};

		class GroupNode: public Group<Node>, public IdGenerator<GroupId> {
		public:
			GroupNode() {}
			GroupNode( const Id id): Group<Node>( id) {}
			// ------------- interface --------------
			//virtual void print() const;
			virtual void add(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};

		class GroupElements1D: public Group<Element1D>, public IdGenerator<GroupId> {
		public:
			GroupElements1D() {}
			GroupElements1D( const Id& id): Group<Element1D>( id) {}
			// ------------- interface --------------
			//virtual void print() const;
			virtual void add(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};


		class GroupElements2D: public Group<Element2D>, public IdGenerator<GroupId> {
		public:
			GroupElements2D() {}
			GroupElements2D( const Id& id): Group<Element2D>( id) {}
			// ------------- interface --------------
			//virtual void print() const;
			virtual void add(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};


		
		class GroupElements3D: public Group<Element3D>, public IdGenerator<GroupId> {
		public:
			GroupElements3D() {}
			GroupElements3D( const Id& id): Group<Element3D>( id) {}
			// ------------- interface --------------
			//virtual void print() const;
			virtual void add(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh);
		};


		class GroupGroups: public MeshComponentIdName<SId> , public IdGenerator<GroupId> {
		public:
			GroupGroups() {}
			GroupGroups( const Id& id): MeshComponentIdName<SId>( id) {}
			// ------------- Utilities -------------
			//VId& get() {
			//	return MeshComponent<VId>::get();
			//}
			//const VId& get() const {
			//	return MeshComponent<VId>::get();
			//}
			//void setContent( const VId def) {
			//	MeshComponent<VId>::set( def);
			//}
			void addInGroup( const Id& id) {
				m_def.insert( id);
			}
			void serializeXml(tinyxml2::XMLElement* element) const; 
			virtual void parseXml(tinyxml2::XMLElement* element);

			// ------------- interface --------------
			//virtual void print() const;
			virtual void add(FEModel* mesh);
			virtual void read(IReader * reader, FEModel* mesh); //TO REMOVE when universal parser is available
		};



		class ContGroupNodes: public MeshComponentContainer<GroupNode> {
		public:
			ContGroupNodes(): MeshComponentContainer< GroupNode>( "GroupesNodes")  {}
		};


		class ContGroupElements1D : public MeshComponentContainer< GroupElements1D> {

		public:
			ContGroupElements1D(): MeshComponentContainer< GroupElements1D>( "GroupElements1D")  {};
		};

		class ContGroupElements2D : public MeshComponentContainer< GroupElements2D> {

		public:
			ContGroupElements2D(): MeshComponentContainer< GroupElements2D>( "GroupElements2D")  {};
		};

		class ContGroupElements3D : public MeshComponentContainer< GroupElements3D> {

		public:
			ContGroupElements3D(): MeshComponentContainer< GroupElements3D>( "GroupElements3D")  {};
		};


		class ContGroupGroups : public MeshComponentContainer< GroupGroups> {

		public:
			ContGroupGroups(): MeshComponentContainer< GroupGroups>( "GroupGroups")  {};
		};
	}
}
#endif //GROUP_H
