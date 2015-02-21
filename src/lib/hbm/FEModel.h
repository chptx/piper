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
#include <set>

#include "MeshDefState.h"
#include "Node.h"
#include "Element.h"
#include "Group.h"
#include "IReader.h"
#include "ParserRules.h"

#include "InitRegistration.h"

namespace piper {
	namespace hbm {
		class ModelWriter;
		class ModelReader;
		class Metadata;
        enum class FE_FORMAT{UNDEFINED=0,LS_DYNA,SIZE}; // SIZE must be the last element

        const std::array<std::string,2> FE_FORMAT_str={"undefined", "lsdyna"};

		//// **********************************************************
		//// MESH CLASS
		//// **********************************************************
		typedef Factory<IReader, FE_FORMAT> FactoryReader;


		class IMesh {
		public:
			virtual void readMesh(FE_FORMAT format, const std::string filename, bool whole)=0;
			//virtual void printSummary() const=0;
		};

        /**
         * @brief The FEmodel class stores a Finite Element
         * It is composed of nodes, elements and groups.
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
			ContGroupNodes m_gnodes;
			ContGroupElements3D m_gelem3d;
			ContGroupElements2D m_gelem2d;
			ContGroupElements1D m_gelem1d;
			ContGroupGroups		m_ggroup;

			// FE model that can be affected by piper process
			Nodes m_nodes;
			Elements3D m_elem3D;
			Elements2D m_elem2D;
			Elements1D m_elem1D;

			// writer, reader
			ModelWriter* modelwriter;
			ModelReader* modelreader;


		protected:
			// ------------- protected member -------------
			template<class T>
			static bool isValidId( const MeshComponentContainer<T>& container, const Id& id);
			template<class contT, class T>
			static void setComponent( contT* container, const T* component);

			void init();

		public:
			// ------------- Typedef --------------
			 typedef std::set<Id> IdCont;

			// ------------- Constructor --------------
            FEModel(): m_meshdefnid(MeshDefNID()), m_meshdefindex(MeshDefINDEX()), m_meshdefstate(&m_meshdefnid) {
				init();
			};
			// ------------- Copy-constructor --------------

			// ------------- Assignment operator --------------

			// ------------- Destructor --------------
			~FEModel();
			// ------------- Get -------------
			//TODO
			template< typename T>
			T* get(const Id& id) {assert(sizeof(T) == 0);};
			template< typename T>
			T* get(const Id& id) const {assert(sizeof(T) == 0);};
			template< typename T>
			GroupGroups getGroups(const IdCont& id) const {assert(sizeof(T) == 0);};
			template< typename T>
			bool idExist(const Id& id) const {assert(sizeof(T) == 0);};

			//template< typename T>
			//T* get() const {assert(sizeof(T) == 0);};
			// ------------- Set -------------
			template< typename T>
			void set(const T* component) {assert(sizeof(T) == 0);};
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
			// ------------- Utilities: Node -------------
			int getNbNode() const {return m_nodes.getSize();}
			const Nodes* getNodes() const {return &m_nodes;}
			Nodes* getNodes() {return &m_nodes;}
			Nodes getNodes( GroupNode* ge) const;
			Nodes getNodes( GroupGroups* ge) const;
			// ------------- Utilities: Elements3D -------------
			int getNbElement3D() const {return m_elem3D.getSize();}
			const Elements3D* getElements3D() const {return &m_elem3D;}
			Elements3D* getElements3D() {return &m_elem3D;}
			Elements3D getElements3D( GroupElements3D* ge) const;
			Elements3D getElements3D( GroupGroups* ge) const;
			// ------------- Utilities: Elements2D -------------
			int getNbElement2D() const {return m_elem2D.getSize();}
			const Elements2D* getElements2D() const {return &m_elem2D;}
			Elements2D* getElements2D() {return &m_elem2D;}
			Elements2D getElements2D( GroupElements2D* ge) const;
			Elements2D getElements2D( GroupGroups* ge) const;
			// ------------- Utilities: Elements1D -------------
			int getNbElement1D() const {return m_elem1D.getSize();}
			const Elements1D* getElements1D() const {return &m_elem1D;}
			Elements1D* getElements1D() {return &m_elem1D;}
			Elements1D getElements1D( GroupElements1D* ge) const ;
			Elements1D getElements1D( GroupGroups* ge) const;
			// ------------- Utilities: GroupElements3D -------------
			int getNbGroupElements3D() const {return m_gelem3d.getSize();}
			const ContGroupElements3D* getGroupElements3D() const {return &m_gelem3d;}
			// ------------- Utilities: GroupElements2D -------------
			int getNbGroupElements2D() const {return m_gelem2d.getSize();}
			const ContGroupElements2D* getGroupElements2D() const {return &m_gelem2d;}
			// ------------- Utilities: GroupElements1D -------------
			int getNbGroupElements1D() const {return m_gelem1d.getSize();}
			const ContGroupElements1D* getGroupElements1D() const {return &m_gelem1d;}
			// ------------- Utilities: GroupGroups -------------
			int getNbGroupGroups() const {return m_ggroup.getSize();}
			const ContGroupGroups* getGroupGroups() const {return &m_ggroup;}
			// ------------- Utilities: GroupNode -------------
			int getNbGroupNode() const {return m_gnodes.getSize();}
			const ContGroupNodes* getGroupNodes() const {return &m_gnodes;}
			// ------------- Utilities: Writer/Reader -------------
			void writeModel(const std::string file);
			void readModel(const std::string file);
			// ------------- Interface -------------
            /// clear the model: nodes, elements,...
            void clear();
			void readMesh(FE_FORMAT format, const std::string filename, bool whole=true);
			void parseMesh( Metadata& metadata);
			void parse( parser::Parser& p, const std::string filename, bool whole=true);
			void fillMetadata( parser::Parser& p, Metadata& metadata);
			//virtual void printSummary() const;
			virtual void convMeshDef( std::map<Id,Id>& map_id);
		};

        template< >	void FEModel::set<Node>(const Node* node);
		template< >	void FEModel::set<GroupNode>( const GroupNode* gnode);
		template< >	void FEModel::set<Element3D>( const Element3D* element);
		template< >	void FEModel::set<Element2D>( const Element2D* element);
		template< >	void FEModel::set<Element1D>( const Element1D* element);
		template< >	void FEModel::set<GroupNode>( const GroupNode* gelem);
		template< >	void FEModel::set<GroupElements1D>( const GroupElements1D* gelem);
		template< >	void FEModel::set<GroupElements2D>( const GroupElements2D* gelem);
		template< >	void FEModel::set<GroupElements3D>( const GroupElements3D* gelem);
		template< >	void FEModel::set<GroupGroups>( const GroupGroups* gelem);


        template< >	Node* FEModel::get<Node>( const Id& id);		
		template< >	Element1D* FEModel::get<Element1D>( const Id& id);
		template< >	Element2D* FEModel::get<Element2D>( const Id& id);
		template< >	Element3D* FEModel::get<Element3D>( const Id& id);
		template< >	GroupNode* FEModel::get<GroupNode>( const Id& id);
		template< >	GroupElements1D* FEModel::get<GroupElements1D>( const Id& id);
		template< >	GroupElements2D* FEModel::get<GroupElements2D>( const Id& id);
		template< >	GroupElements3D* FEModel::get<GroupElements3D>( const Id& id);
		template< >	GroupGroups* FEModel::get<GroupGroups>( const Id& id);

		template< >	Node* FEModel::get<Node>( const Id& id) const;
		template< >	Element1D* FEModel::get<Element1D>( const Id& id) const;;
		template< >	Element2D* FEModel::get<Element2D>( const Id& id) const;
		template< >	Element3D* FEModel::get<Element3D>( const Id& id) const;
		template< >	GroupNode* FEModel::get<GroupNode>( const Id& id) const;
		template< >	GroupElements1D* FEModel::get<GroupElements1D>( const Id& id) const;
		template< >	GroupElements2D* FEModel::get<GroupElements2D>( const Id& id) const;
		template< >	GroupElements3D* FEModel::get<GroupElements3D>( const Id& id) const;
		template< >	GroupGroups* FEModel::get<GroupGroups>( const Id& id) const;

		template< >	bool FEModel::idExist<Node>( const Id& id) const;
		template< >	bool FEModel::idExist<Element1D>( const Id& id) const;
		template< >	bool FEModel::idExist<Element2D>( const Id& id) const;
		template< >	bool FEModel::idExist<Element3D>( const Id& id) const;
		template< >	bool FEModel::idExist<GroupNode>( const Id& id) const;
		template< >	bool FEModel::idExist<GroupElements1D>( const Id& id) const;
		template< >	bool FEModel::idExist<GroupElements2D>( const Id& id) const;
		template< >	bool FEModel::idExist<GroupElements3D>( const Id& id) const;
		template< >	bool FEModel::idExist<GroupGroups>( const Id& id) const;

		template< >	GroupGroups FEModel::getGroups<GroupNode>( const FEModel::IdCont& id) const;
		template< >	GroupGroups FEModel::getGroups<GroupElements1D>( const FEModel::IdCont& id) const;
		template< >	GroupGroups FEModel::getGroups<GroupElements2D>( const FEModel::IdCont& id) const;
		template< >	GroupGroups FEModel::getGroups<GroupElements3D>( const FEModel::IdCont& id) const;
	}
}


#include "FEModel.inl"


//extern "C"  EXPORT_LIB HBM_MODEL::IMesh* createFEmodel();
//

#endif
