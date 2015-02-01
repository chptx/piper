#ifndef MESH__H
#define MESH__H


//#if defined(_WIN32) || defined(__WIN32__)
//#if defined hbm_EXPORTS
//#define  EXPORT_LIB __declspec(dllexport)
//#else
//#define  EXPORT_LIB __declspec(dllimport)
//#endif
//#elif defined(linux) || defined(__linux)
//#define EXPORT_LIB
//#endif

#include <iostream>
#include <map>
#include <array>
#include <string>

#include "MeshDefState.h"
#include "Node.h"
#include "Element.h"
#include "Group.h"
#include "IReader.h"
//#include "ModelWriter.h"

#include "InitRegistration.h"

namespace piper {
	namespace hbm {
		class ModelWriter;
		class ModelReader;
        enum class FE_FORMAT{UNDEFINED=0,LS_DYNA,SIZE}; // SIZE must be the last element

        const std::array<std::string,2> FE_FORMAT_str={"undefined", "lsdyna"};

		//// **********************************************************
		//// MESH CLASS
		//// **********************************************************
		typedef Factory<IReader, FE_FORMAT> FactoryReader;


		class IMesh {
		public:
			virtual void readMesh(FE_FORMAT format, const std::string filename, bool whole)=0;
			virtual void printSummary() const=0;
			virtual void release()=0;
		};

        /**
         * @brief The FEmodel class stores a Finite Element
         * It is composed of nodes, elements and parts.
         *
         * @author Erwan Jolivet @date 2015
         */
        class FEModel: public IMesh {

			friend class MeshDefNID;
			friend class MeshDefINDEX;

			//typedef std::map< PartNameType, Id> Map_PartName_Pid;

		private:
			// ------------- private member --------------
			MeshDefNID m_meshdefnid;
			MeshDefINDEX m_meshdefindex;
			MeshDefState* m_meshdefstate;



			std::map< Id, Id> m_map_restorenid;

			// READ ONLY DATA
			GroupNodes m_gnodes;
			ContpGroup m_pgroup;
			ContGroupElements3D m_gelem3d;
			ContGroupElements2D m_gelem2d;

			// FE model that can be affected by piper process
			Nodes m_nodes;
			Elements3D m_elem3D;
			Elements2D m_elem2D;
			ThickProperties m_prop_thick;

			// writer, reader
			ModelWriter* modelwriter;
			ModelReader* modelreader;


		protected:
			// ------------- protected member -------------
			template<class T>
			static bool isValidId( const MeshComponentContainer<T>& container, const Id& id);
			template<class contT, class T>
			static void setComponent( contT* container, const T* component);

		public:
			// ------------- Typedef --------------

			// ------------- Constructor --------------
            FEModel(): m_meshdefnid(MeshDefNID()), m_meshdefindex(MeshDefINDEX()), m_meshdefstate(&m_meshdefnid) {
				Register();
			}
			// ------------- Copy-constructor --------------

			// ------------- Assignment operator --------------

			// ------------- Destructor --------------

			// ------------- Get -------------
			//TODO
			template< typename T>
			T* get(const Id& id) {assert(sizeof(T) == 0);};
			template< typename T>
			T* get(const Id& id) const {assert(sizeof(T) == 0);};
			//template< typename T>
			//T* get() const {assert(sizeof(T) == 0);};
			// ------------- Set -------------
			template< typename T>
			void set(const T& component) {assert(sizeof(T) == 0);};
			// ------------- Set -------------
			//TODO
			//template< typename T>
			//void del(const T& component, const Id id) {};
			// ------------- Utilities: Mesh Def Type -------------
			void setMeshDef_NID();
			void setMeshDef_INDEX();
			void setMeshDef_type(const MeshDefType meshdeftype);
			// ------------- Utilities: Nodes -------------
			std::vector< Id> getListNid() const;
			void delNode(const std::vector<Id>& vnid);
			void delNode(const Id nid);
			// ------------- Utilities: Elements3D -------------
			int getNbNode() const {return m_nodes.getSize();}
			// ------------- Utilities: Elements3D -------------
			int getNbElement3D() const {return m_elem3D.getSize();}
			// ------------- Utilities: Elements2D -------------
			const Elements2D* FEModel::getElements2D() const {return &m_elem2D;};
			int getNbElement2D() const {return m_elem2D.getSize();}
			// ------------- Utilities: GroupElements3D -------------
			int getNbGroupElements3D() const {return m_gelem3d.getSize();}
			const Elements3D* FEModel::getElements3D() const {return &m_elem3D;};
			// ------------- Utilities: GroupElements2D -------------
			int getNbGroupElements2D() const {return m_gelem2d.getSize();}
			// ------------- Utilities: Writer/Reader -------------
			void writeModel(const std::string file);
			void readModel(const std::string file);
			// ------------- Interface -------------
            /// clear the model: nodes, parts, elements,...
            void clear();
			void readMesh(FE_FORMAT format, const std::string filename, bool whole=true);
			virtual void printSummary() const;
			virtual void convMeshDef( std::map<Id,Id>& map_id);
			virtual void release() {delete this;}

		};

        template< >	void FEModel::set<Node>(const Node& node);
        //template< >	void FEModel::set<Part>(const Part& part);
		template< >	void FEModel::set<Element3D>( const Element3D& element);
		template< >	void FEModel::set<Element2D>( const Element2D& element);
		template< >	void FEModel::set<GroupElements3D>( const GroupElements3D& gelem);
		template< >	void FEModel::set<GroupElements2D>( const GroupElements2D& gelem);
		template< >	void FEModel::set<pGroup>( const pGroup& pgroup);


        //template< >	void FEModel::set<Element>( const Element& element);
        template< >	void FEModel::set<ThickPropertie>( const ThickPropertie& thick);
        template< >	void FEModel::set<GroupNode>( const GroupNode& gnode);
        //template< > void FEModel::set<GroupPart>( const GroupPart& gpart);
        //template< > void FEModel::set<GroupSegment>( const GroupSegment& gsegment);



        template< >	Node* FEModel::get<Node>( const Id& id);
		template< >	Node* FEModel::get<Node>( const Id& id) const;
        //template< >	Part* FEModel::get<Part>( const Id& id);
        template< >	Element3D* FEModel::get<Element3D>( const Id& id);
		template< >	Element2D* FEModel::get<Element2D>( const Id& id);

        template< >	ThickPropertie* FEModel::get<ThickPropertie>( const Id& id);

		template< >	GroupElements3D* FEModel::get<GroupElements3D>( const Id& id);
		template< >	GroupElements2D* FEModel::get<GroupElements2D>( const Id& id);
		template< >	pGroup* FEModel::get<pGroup>( const Id& id);


	}
}


#include "FEModel.inl"


//extern "C"  EXPORT_LIB HBM_MODEL::IMesh* createFEmodel();
//

#endif
