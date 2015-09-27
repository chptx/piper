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
			explicit Group( const std::string& key, bool registration=true): MeshComponentIdName<SId, Tid>( key,registration) {};
			explicit Group( const std::string& key, const Id& id, const std::string& idstr="none", bool registration=true): MeshComponentIdName<SId, Tid>( key, id, idstr, registration) {};
			explicit Group( const std::string& key, const std::string& idstr, const Id& id=-1, bool registration=true): MeshComponentIdName<SId, Tid>( key, id, idstr,registration) {};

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

		class GroupId: public MeshComponentIdName<SId, GroupId>	{};

		class GroupNode: public Group<Node, GroupId> {
		public:
			GroupNode();
			explicit GroupNode(tinyxml2::XMLElement* element);
			explicit GroupNode( const std::string& key, bool registration=true);;
			explicit GroupNode( const std::string& key, const Id& id, const std::string& idstr="none", bool registration=true);
			explicit GroupNode( const std::string& key, const std::string& idstr, const Id& id=-1, bool registration=true);

		protected:
			explicit GroupNode(const Id& nid);
		};

		class GroupElements1D: public Group<Element1D, GroupId> {
		public:
			GroupElements1D();
			explicit GroupElements1D(tinyxml2::XMLElement* element);
			explicit GroupElements1D( const std::string& key, bool registration=true);
			explicit GroupElements1D( const std::string& key, const Id& id, const std::string& idstr="none", bool registration=true);
			explicit GroupElements1D( const std::string& key, const std::string& idstr, const Id& id=-1,bool registration=true);

		protected:
			explicit GroupElements1D(const Id& nid);
		};


		class GroupElements2D: public Group<Element2D,GroupId> {
		public:
			GroupElements2D();
			explicit GroupElements2D(tinyxml2::XMLElement* element);
			explicit GroupElements2D( const std::string& key, bool registration=true);
			explicit GroupElements2D( const std::string& key, const Id& id, const std::string& idstr="none", bool registration=true);
			explicit GroupElements2D( const std::string& key, const std::string& idstr, const Id& id=-1,bool registration=true);

		protected:
			explicit GroupElements2D(const Id& nid);		};


		
		class GroupElements3D: public Group<Element3D,GroupId> {
		public:
			GroupElements3D();
			explicit GroupElements3D(tinyxml2::XMLElement* element);
			explicit GroupElements3D( const std::string& key, bool registration=true);
			explicit GroupElements3D( const std::string& key, const Id& id, const std::string& idstr="none", bool registration=true);
			explicit GroupElements3D( const std::string& key, const std::string& idstr, const Id& id=-1, bool registration=true);

		protected:
			explicit GroupElements3D(const Id& nid);
		};


		class GroupGroups: public MeshComponentIdName<SId, GroupId> {
		public:
			GroupGroups();
			explicit GroupGroups(tinyxml2::XMLElement* element);
			explicit GroupGroups( const std::string& key, bool registration=true);
			explicit GroupGroups( const std::string& key, const Id& id, const std::string& idstr="none", bool registration=true);
			explicit GroupGroups( const std::string& key, const std::string& idstr, const Id& id=-1, bool registration=true);

			void addInGroup( const Id& id) {
				m_def.insert( id);
			}
			void serializeXml(tinyxml2::XMLElement* element) const; 

		protected:
			explicit GroupGroups(const Id& nid);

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
