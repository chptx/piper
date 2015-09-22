#ifndef GROUP_H
#define GROUP_H


#include "MeshComponentIdName.h"
#include "MeshComponentContainer.h"
#include "xmlTools.h"

#include <sstream>

#include <set>
#include <string>


namespace piper {
	namespace hbm {

		
		class Node;
		class Element1D;
		class Element2D;
		class Element3D;

		
		template<typename T, typename Tid>
		class Group: public MeshComponentIdName<SId, Tid> {
		public:
			Group(): MeshComponentIdName<SId, Tid>() {}
			explicit Group(tinyxml2::XMLElement* element): MeshComponentIdName<SId, Tid>( true) {parseXml( element);}
			Group( const std::string& key, bool registration=true): MeshComponentIdName<SId, Tid>( key,registration) {};
			Group( const std::string& key, const unsigned int& id, bool registration=true): MeshComponentIdName<SId, Tid>( key, id,registration) {};
			Group( const std::string& key, const std::string& idstr, bool registration=true): MeshComponentIdName<SId, Tid>( key, idstr,registration) {};
			Group( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration=true): MeshComponentIdName<SId, Tid>( key, id, idstr,registration) {};
			Group( const std::string& key, const IdVendor& idv, bool registration=true): MeshComponentIdName<SId, Tid>( key, idv,registration) {};
			// ------------- Utilities -------------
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
				int count=0;
				SId cursid;
				for(SId::const_iterator it=m_def.begin(); it!=m_def.end(); ++it) {
					cursid.insert( *it);
					count++;
					if (count==NB_MAX_ELEMENT_PER_LINE) {
						xmlIds = element->GetDocument()->NewElement("Content");
						serializeIds(xmlIds, cursid);
						element->InsertEndChild(xmlIds);
						cursid.clear();
						count=0;	
					}
				}
				if (count!=0) {
					xmlIds = element->GetDocument()->NewElement("Content");
					serializeIds(xmlIds, cursid);
					element->InsertEndChild(xmlIds);
					cursid.clear();
				}
			}

		private:
			void parseXml(tinyxml2::XMLElement* element) {
				//parseIds(m_def, element->FirstChildElement("Content"));				
				std::stringstream ids(element->FirstChildElement("Id")->GetText());
				ids >> m_id;
				m_name = element->FirstChildElement("name")->GetText();
				tinyxml2::XMLElement* elt = element->FirstChildElement("Content");
				while ( elt != nullptr) {
					SId cursid;
					parseIds(cursid, elt);
					m_def.insert(cursid.begin(), cursid.end());
					elt = elt->NextSiblingElement("Content");
				}
			}

		protected:
			explicit Group(const Id& nid): MeshComponentIdName<SId, Tid>( nid) {};

		};

		class GroupId {};

		class GroupNode: public Group<Node, GroupId> {
		public:
			GroupNode(): Group<Node, GroupId>() {}
			explicit GroupNode(tinyxml2::XMLElement* element): Group<Node, GroupId>( element) {}
			GroupNode( const std::string& key, bool registration=true): Group< Node, GroupId>( key, registration) {};
			GroupNode( const std::string& key, const Id& id, bool registration=true): Group< Node, GroupId>( key, id, registration) {};
			GroupNode( const std::string& key, const std::string& idstr, bool registration=true): Group< Node, GroupId>( key, idstr,registration) {};
			GroupNode( const std::string& key, const Id& id, const std::string& idstr, bool registration=true): Group< Node, GroupId>( key, id, idstr, registration) {};
			GroupNode( const std::string& key, const IdVendor& idv, bool registration=true): Group< Node, GroupId>( key, idv, registration) {};
		protected:
			explicit GroupNode(const Id& nid): Group< Node, GroupId>( nid) {};
		};

		class GroupElements1D: public Group<Element1D, GroupId> {
		public:
			GroupElements1D(): Group<Element1D, GroupId>() {}
			explicit GroupElements1D(tinyxml2::XMLElement* element): Group<Element1D, GroupId>( element) {}
			GroupElements1D( const std::string& key, bool registration=true): Group< Element1D, GroupId>( key, registration) {};
			GroupElements1D( const std::string& key, const Id& id, bool registration=true): Group< Element1D, GroupId>( key, id, registration) {};
			GroupElements1D( const std::string& key, const std::string& idstr, bool registration=true): Group< Element1D, GroupId>( key, idstr,registration) {};
			GroupElements1D( const std::string& key, const Id& id, const std::string& idstr, bool registration=true): Group< Element1D, GroupId>( key, id, idstr, registration) {};
			GroupElements1D( const std::string& key, const IdVendor& idv, bool registration=true): Group< Element1D, GroupId>( key, idv, registration) {};
		protected:
			explicit GroupElements1D(const Id& nid): Group< Element1D, GroupId>( nid) {};
		};


		class GroupElements2D: public Group<Element2D,GroupId> {
		public:
			GroupElements2D(): Group<Element2D, GroupId>() {}
			explicit GroupElements2D(tinyxml2::XMLElement* element): Group<Element2D, GroupId>( element) {}
			GroupElements2D( const std::string& key, bool registration=true): Group< Element2D, GroupId>( key, registration) {};
			GroupElements2D( const std::string& key, const Id& id, bool registration=true): Group< Element2D, GroupId>( key, id, registration) {};
			GroupElements2D( const std::string& key, const std::string& idstr, bool registration=true): Group< Element2D, GroupId>( key, idstr,registration) {};
			GroupElements2D( const std::string& key, const Id& id, const std::string& idstr, bool registration=true): Group< Element2D, GroupId>( key, id, idstr, registration) {};
			GroupElements2D( const std::string& key, const IdVendor& idv, bool registration=true): Group< Element2D, GroupId>( key, idv, registration) {};
		protected:
			explicit GroupElements2D(const Id& nid): Group< Element2D, GroupId>( nid) {};
		};


		
		class GroupElements3D: public Group<Element3D,GroupId> {
		public:
			GroupElements3D(): Group<Element3D, GroupId>() {}
			explicit GroupElements3D(tinyxml2::XMLElement* element): Group<Element3D, GroupId>( element) {}
			GroupElements3D( const std::string& key, bool registration=true): Group< Element3D, GroupId>( key, registration) {};
			GroupElements3D( const std::string& key, const Id& id, bool registration=true): Group< Element3D, GroupId>( key, id, registration) {};
			GroupElements3D( const std::string& key, const std::string& idstr, bool registration=true): Group< Element3D, GroupId>( key, idstr,registration) {};
			GroupElements3D( const std::string& key, const Id& id, const std::string& idstr, bool registration=true): Group< Element3D, GroupId>( key, id, idstr, registration) {};
			GroupElements3D( const std::string& key, const IdVendor& idv, bool registration=true): Group< Element3D, GroupId>( key, idv, registration) {};
		protected:
			explicit GroupElements3D(const Id& nid): Group< Element3D, GroupId>( nid) {};
		};


		class GroupGroups: public MeshComponentIdName<SId, GroupId> {
		public:
			GroupGroups(): MeshComponentIdName<SId, GroupId>() {}
			explicit GroupGroups(tinyxml2::XMLElement* element): MeshComponentIdName<SId, GroupId>( true) {parseXml( element);}
			GroupGroups( const std::string& key, bool registration=true): MeshComponentIdName<SId, GroupId>( key,registration) {};
			GroupGroups( const std::string& key, const unsigned int& id, bool registration=true): MeshComponentIdName<SId, GroupId>( key, id,registration) {};
			GroupGroups( const std::string& key, const std::string& idstr, bool registration=true): MeshComponentIdName<SId, GroupId>( key, idstr,registration) {};
			GroupGroups( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration=true): MeshComponentIdName<SId, GroupId>( key, id, idstr,registration) {};
			GroupGroups( const std::string& key, const IdVendor& idv, bool registration=true): MeshComponentIdName<SId, GroupId>( key, idv,registration) {};
			void addInGroup( const Id& id) {
				m_def.insert( id);
			}
			void serializeXml(tinyxml2::XMLElement* element) const; 
		protected:
			explicit GroupGroups(const Id& nid): MeshComponentIdName<SId, GroupId>( nid) {};

		private:
			virtual void parseXml(tinyxml2::XMLElement* element);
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
