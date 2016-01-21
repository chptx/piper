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
		class Group: public MeshComponentIdName<VId, Tid> {
		public:
            Group() : MeshComponentIdName<VId, Tid>(), m_partflag(false) {}
			explicit Group(tinyxml2::XMLElement* element): MeshComponentIdName<VId, Tid>( ) {parseXml( element);}
			~Group(){};
			// ------------- Utilities -------------
			void addInGroup( const Id& id) {
				this->m_def.push_back(id);
			}
			void addInGroup(VId& vid) {
				this->m_def.insert(this->m_def.end(), vid.begin(), vid.end());
			}
			void serializeXml(tinyxml2::XMLElement* element) const {
				tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("name");
				xmlName->SetText(this->m_name.c_str());
				element->InsertEndChild(xmlName);
				tinyxml2::XMLElement* xmlGroupId;
				xmlGroupId = element->GetDocument()->NewElement("Id");
				xmlGroupId->SetText(this->m_id);
				element->InsertEndChild(xmlGroupId);
                tinyxml2::XMLElement* xmlPartFlag;
                xmlPartFlag = element->GetDocument()->NewElement("PartFlag");
                if (m_partflag)
                    xmlPartFlag->SetText("true");
                else
                    xmlPartFlag->SetText("false");
                element->InsertEndChild(xmlPartFlag);
                tinyxml2::XMLElement* xmlIds;
				int count=0;
				VId cursid;
				for (VId::const_iterator it = this->m_def.begin(); it != this->m_def.end(); ++it) {
					cursid.push_back( *it);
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
            void setPart(bool const& flag) { m_partflag = flag; }
            bool isPart() const { return m_partflag; }
		private:
			void parseXml(tinyxml2::XMLElement* element) {
				//parseIds(m_def, element->FirstChildElement("Content"));				
				std::stringstream ids(element->FirstChildElement("Id")->GetText());
				ids >> this->m_id;
				this->m_name = element->FirstChildElement("name")->GetText();
                if (element->FirstChildElement("PartFlag")) {
                    std::string partflag = element->FirstChildElement("PartFlag")->GetText();
                    if (partflag == "true")
                        m_partflag = true;
                    else
                        m_partflag = false;
                }
				tinyxml2::XMLElement* elt = element->FirstChildElement("Content");
				while ( elt != nullptr) {
					VId cursid;
					parseIds(cursid, elt);
					this->m_def.insert(this->m_def.end(), cursid.begin(), cursid.end());
					elt = elt->NextSiblingElement("Content");
				}
			}

            bool m_partflag;

		protected:
            explicit Group(const Id& nid): MeshComponentIdName<VId, Tid>( nid) {}

		};

		class GroupId: public MeshComponentIdName<VId, GroupId>	{};

		class GroupNode: public Group<Node, GroupId> {
		public:
			GroupNode();
			explicit GroupNode(tinyxml2::XMLElement* element);
			~GroupNode(){};

		protected:
			explicit GroupNode(const Id& nid);
		};

		class GroupElements1D: public Group<Element1D, GroupId> {
		public:
			GroupElements1D();
			explicit GroupElements1D(tinyxml2::XMLElement* element);
			~GroupElements1D(){};

		protected:
			explicit GroupElements1D(const Id& nid);
		};


		class GroupElements2D: public Group<Element2D,GroupId> {
		public:
			GroupElements2D();
			explicit GroupElements2D(tinyxml2::XMLElement* element);
			~GroupElements2D(){};

		protected:
			explicit GroupElements2D(const Id& nid);		};


		
		class GroupElements3D: public Group<Element3D,GroupId> {
		public:
			GroupElements3D();
			explicit GroupElements3D(tinyxml2::XMLElement* element);
			~GroupElements3D(){};

		protected:
			explicit GroupElements3D(const Id& nid);
		};


		class GroupGroups: public MeshComponentIdName<VId, GroupId> {
		public:
			GroupGroups();
			explicit GroupGroups(tinyxml2::XMLElement* element);
			~GroupGroups(){};

			void addInGroup( const Id& id) {
				m_def.push_back( id);
			}
			void addInGroup(VId& vid) {
				m_def.insert(m_def.end(), vid.begin(), vid.end());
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
            ContGroupElements1D(): MeshComponentContainer< GroupElements1D>( "GroupElements1D")  {}
		};

		class ContGroupElements2D : public MeshComponentContainer< GroupElements2D> {

		public:
            ContGroupElements2D(): MeshComponentContainer< GroupElements2D>( "GroupElements2D")  {}
		};

		class ContGroupElements3D : public MeshComponentContainer< GroupElements3D> {

		public:
            ContGroupElements3D(): MeshComponentContainer< GroupElements3D>( "GroupElements3D")  {}
		};


		class ContGroupGroups : public MeshComponentContainer< GroupGroups> {

		public:
            ContGroupGroups(): MeshComponentContainer< GroupGroups>( "GroupGroups")  {}
		};
	}
}
#endif //GROUP_H
