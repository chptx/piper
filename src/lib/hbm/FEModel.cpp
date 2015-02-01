#include "FEModel.h"

#include "IReader.h"
#include "ReaderLSDyna.h"
#include "ModelWriter.h"
#include "ModelReader.h"


using namespace std;
namespace piper { 
	namespace hbm {

		//EXPORT_LIB IMesh* createFEmodel() {
		//    return new FEmodel();
		//}

		vector< Id> FEModel::getListNid() const {
			return m_meshdefstate->getListNid(this);
		}

		void FEModel::delNode(Id nid) {
			vector<Id> vnid;
			vnid.push_back( nid);
			delNode( vnid);
		}

		void FEModel::delNode(const vector<Id>& vnid) {
			m_meshdefstate->delNode(this, vnid);
		}

		//void FEModel::setPartName(const Id pid, const string name) {
		//	if (isValidId( m_part, pid)) {
		//		m_part.getEntity( pid)->setName( name);
		//	}
		//}

		//bool FEModel::isValidPartId(const Id id) const {
		//	return isValidId( m_part, id);
		//}




		void FEModel::setMeshDef_NID() {
			if (!m_meshdefstate->getMeshDefState()==MeshDefType::NID) {
				convMeshDef( m_map_restorenid);
				m_meshdefstate=&m_meshdefnid;
				m_map_restorenid.clear();

			}
		}
		void FEModel::setMeshDef_INDEX() {
			if (!m_meshdefstate->getMeshDefState()==MeshDefType::INDEX) {
				vector< Id> vnid=getListNid();
				// define map old value->new value
				map< Id, Id> vmapnid;
				// define map new value->old value
				m_map_restorenid.clear();
				int count=1;
				vector< Id>::const_iterator it;
				for (it=vnid.begin(); it!=vnid.end(); ++it) {
					vmapnid.insert( pair<Id, Id>(*it, count) );
					m_map_restorenid.insert( pair<Id, Id>(count, *it) );
					count++;
				}
				convMeshDef( vmapnid);
				m_meshdefstate=&m_meshdefindex;

			}
		}

		void FEModel::setMeshDef_type(const MeshDefType meshdeftype) {
			if (!m_meshdefstate->getMeshDefState()==meshdeftype) {
				if (m_meshdefindex.getMeshDefState()==meshdeftype)
					setMeshDef_INDEX();
				else
					setMeshDef_NID();
			}
		}



		void FEModel::printSummary() const {
			//int total=0, total_solid=0, total_shell=0, total_shell_thick=0;
			//int total_hexa=0, total_penta=0, total_tetra=0, total_pyra=0, total_quad=0, total_quad_thick=0, total_tri=0, total_tri_thick=0;
			//vector<double> totaltype;
			//for (Parts::const_iterator it=m_part.begin(); it!=m_part.end(); ++it) {
			//	Part* curpart = it->second;
			//	if (curpart->getElements()->getSize()>0) {
			//		total+=curpart->getElements()->getSize();
			//		for (Elements::const_iterator ite=curpart->getElements()->begin(); ite!=curpart->getElements()->end(); ++ite) {
			//			ElementType curtype = ite->second->getType();
			//			if (curtype == ElementType::ELT_HEXA) {
			//				total_solid++;total_hexa++;
			//			}
			//			else if (curtype == ElementType::ELT_PENTA) {
			//				total_solid++;total_penta++;
			//			}
			//			else if (curtype == ElementType::ELT_TETRA) {
			//				total_solid++;total_tetra++;
			//			}
			//			else if (curtype == ElementType::ELT_PYRA) {
			//				total_solid++;total_pyra++;
			//			}
			//			else if (curtype == ElementType::ELT_QUAD) {
			//				total_shell++;total_quad++;
			//			}
			//			else if (curtype == ElementType::ELT_QUAD_THICK) {
			//				total_shell_thick++;total_quad_thick++;
			//			}
			//			else if (curtype == ElementType::ELT_TRI) {
			//				total_shell++;total_tri++;
			//			}
			//			else if (curtype == ElementType::ELT_TRI_THICK) {
			//				total_shell_thick++;total_tri_thick++;
			//			}
			//		}
			//	}
			//}

			//cout << "---------------------------" << endl;
			//cout << "| NODES                    |" << endl;
			//cout << "---------------------------" << endl;
			//m_nodes.printInfo();
			//cout << "---------------------------" << endl;
			//cout << "| ELEMENT                 |" << endl;
			//cout << "---------------------------" << endl;
			//cout << "            Total Number of Elements : " << total << endl;
			//cout << "      Total Number of Solid Elements : " << total_solid << endl;
			//cout << "          SOLID_HEXA      : " << total_hexa << endl;
			//cout << "          SOLID_TETRA     : " << total_tetra << endl;
			//cout << "          SOLID_PENTA     : " << total_penta << endl;
			//cout << "      Total Number of Shell Elements : " << total_shell << endl;
			//cout << "          SHELL_QUAD      : " << total_quad << endl;
			//cout << "          SHELL_TRI       : " << total_tri << endl;
			//cout << " Total Number of ShellThick Elements : " << total_shell_thick << endl;
			//cout << "          SHELL_QUAD      : " << total_quad_thick << endl;
			//cout << "          SHELL_TRI       : " << total_tri_thick << endl;
			//cout << "---------------------------" << endl;
			//cout << "| ELT THICKNESS           |" << endl;
			//cout << "---------------------------" << endl;
			//m_prop_thick.printInfo();
			////cout << "---------------------------" << endl;
			////cout << "| PART                    |" << endl;
			////cout << "---------------------------" << endl;
			////m_part.printInfo();
			//cout << "---------------------------" << endl;
			//cout << "| GROUP NODES             |" << endl;
			//cout << "---------------------------" << endl;
			//m_gnodes.printInfo();
			////cout << "---------------------------" << endl;
			////cout << "| GROUP PARTS             |" << endl;
			////cout << "---------------------------" << endl;
			////m_gparts.printInfo();
			//cout << "---------------------------" << endl;
			//cout << "| GROUP SEGMENTS          |" << endl;
			//cout << "---------------------------" << endl;
			//m_gsegment.printInfo();	
		}

		void FEModel::convMeshDef( std::map<Id,Id>& map_id) {
			m_gnodes.convId( map_id);
			m_nodes.convId( map_id);
			m_elem2D.convId( map_id);
			m_elem3D.convId( map_id);
		}

		void FEModel::clear() {
			m_meshdefstate = &m_meshdefnid;
			m_map_restorenid.clear();
			m_gnodes.clear();
			m_pgroup.clear();
			m_gelem3d.clear();
			m_gelem2d.clear();
			m_nodes.clear();
			m_prop_thick.clear();
        }

		void FEModel::readMesh(FE_FORMAT format, const string filename, bool whole) {
			// read a FE model file, only LSDyna for  now
			// whole == true: read all card related to piper process
			// whole == false: read only node, element and part card for an evnirronement model
			IReader* reader = FactoryReader::CreateInstance(format);
			FileParts filenameparts=fileparts(filename);
			reader->readMesh(this, filenameparts, whole);
			delete reader;
		}




		template<>
		void FEModel::set<Node>(const Node& node) {
			std::vector<Node> vnode;
			vnode.push_back( node);
			m_meshdefstate->setNode(this, vnode);
		};

		//template< >
		//void FEModel::set<Part>(const Part& part) {
		//	setComponent( &m_part, &part);
		//};

		template< >
		void FEModel::set<Element3D>( const Element3D& element) {
			setComponent( &m_elem3D, &element);
		}

		template< >
		void FEModel::set<Element2D>( const Element2D& element) {
			setComponent( &m_elem2D, &element);
		}

		template< >
		void FEModel::set<GroupElements3D>( const GroupElements3D& gelem) {
			if (m_gelem3d.isValidId( gelem.getId())) //if this not already declared
				setComponent( &m_gelem3d, &gelem);
		}

		template< >
		void FEModel::set<GroupElements2D>( const GroupElements2D& gelem) {
			if (m_gelem2d.isValidId( gelem.getId())) //if this not already declared
				setComponent( &m_gelem2d, &gelem);
		}

		template< >
		void FEModel::set<pGroup>( const pGroup& pgroup) {
			if (m_pgroup.isValidId( pgroup.getId())) //if this not already declared
				setComponent( &m_pgroup, &pgroup);
		}

		//template< >
		//void FEModel::set<Element>( const Element& element) {
			//if (m_part.isValidId( element.getPid())) { // part not exist in mesh
			//	Part newpart( element.getPid());
			//	setComponent( &m_part, &newpart);
			//	//setPart( Part( element.getPid()));
			//}
			//// add element in the part pid
			//m_part.getEntity( element.getPid())->getElements()->setEntity( &element);
		//}

		// Thick Prop
		template< >
		void FEModel::set<ThickPropertie>( const ThickPropertie& thick) {
			setComponent( &m_prop_thick, &thick);
		}

		// group nodes
		template< >
		void FEModel::set<GroupNode>( const GroupNode& gnode) {
			setComponent( &m_gnodes, &gnode);
		}

		//// group parts
		//template< >
		//void FEModel::set<GroupPart>( const GroupPart& gpart) {
		//	setComponent( &m_gparts, &gpart);
		//}

		//// group segments
		//template< >
		//void FEModel::set<GroupSegment>( const GroupSegment& gsegment) {
		//	setComponent( &m_gsegment, &gsegment);
		//}


		template<>
		Node* FEModel::get<Node>( const Id& id) {
			return m_nodes.getEntity( id);
		};

		template<>
		Node* FEModel::get<Node>( const Id& id) const{
			return m_nodes.getEntity( id);
		};

		//template< >
		//Part* FEModel::get<Part>( const Id& id) {
		//	return m_part.getEntity( id);
		//};

		template< >
		Element3D* FEModel::get<Element3D>( const Id& id) {
			return m_elem3D.getEntity( id);
		}

		template< >
		Element2D* FEModel::get<Element2D>( const Id& id) {
			return m_elem2D.getEntity( id);
		}



		// Thick Prop
		template< >
		ThickPropertie* FEModel::get<ThickPropertie>( const Id& id) {
			return m_prop_thick.getEntity( id);
		}


		template< >
		GroupElements3D* FEModel::get<GroupElements3D>( const Id& id) {
			return m_gelem3d.getEntity( id);
		}

		template< >
		GroupElements2D* FEModel::get<GroupElements2D>( const Id& id) {
			return m_gelem2d.getEntity( id);
		}

		template< >	pGroup* FEModel::get<pGroup>( const Id& id) {
			return m_pgroup.getEntity( id);
		}



		void FEModel::writeModel(const std::string file) {
			setMeshDef_INDEX();
			modelwriter->write( file, this);
			setMeshDef_NID();
		}

		void FEModel::readModel(const std::string file) {
			modelreader->read( file, this);
		}
	}
}
