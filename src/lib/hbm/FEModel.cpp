#include "FEModel.h"

#include "IReader.h"
#include "ReaderLSDyna.h"
#include "ModelWriter.h"
#include "ModelReader.h"
#include "Metadata.h"
#include "MathHelper.h"

#include <stack>

using namespace std;
namespace piper { 
	namespace hbm {

		//EXPORT_LIB IMesh* createFEmodel() {
		//    return new FEmodel();
		//}

		void FEModel::init() {
			Register();	
			// register factorycard
			FactoryCard::Register(CARD_ENUM::CARD_INC, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_NODE, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_END, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_ELEM3D, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_ELEM2D, new CardSingleOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_ELEM1D, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_GROUPNODES, new CardGroupNode) ;
			FactoryCard::Register(CARD_ENUM::CARD_GROUPEL3D, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_GROUPEL2D, new CardNoOpt) ;
			FactoryCard::Register(CARD_ENUM::CARD_GROUPEL1D, new CardNoOpt) ;
		}

		FEModel::~FEModel() {
			FactoryCard::clear( );
			m_gnodes.clear();
			m_gelem3d.clear();
			m_gelem2d.clear();
			m_gelem1d.clear();
			m_ggroup.clear();
			m_nodes.clear();
			m_elem3D.clear();
			m_elem2D.clear();
			m_elem1D.clear();
		}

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



		//void FEModel::printSummary() const {
		//	//int total=0, total_solid=0, total_shell=0, total_shell_thick=0;
		//	//int total_hexa=0, total_penta=0, total_tetra=0, total_pyra=0, total_quad=0, total_quad_thick=0, total_tri=0, total_tri_thick=0;
		//	//vector<double> totaltype;
		//	//for (Parts::const_iterator it=m_part.begin(); it!=m_part.end(); ++it) {
		//	//	Part* curpart = it->second;
		//	//	if (curpart->getElements()->size()>0) {
		//	//		total+=curpart->getElements()->size();
		//	//		for (Elements::const_iterator ite=curpart->getElements()->begin(); ite!=curpart->getElements()->end(); ++ite) {
		//	//			ElementType curtype = ite->second->getType();
		//	//			if (curtype == ElementType::ELT_HEXA) {
		//	//				total_solid++;total_hexa++;
		//	//			}
		//	//			else if (curtype == ElementType::ELT_PENTA) {
		//	//				total_solid++;total_penta++;
		//	//			}
		//	//			else if (curtype == ElementType::ELT_TETRA) {
		//	//				total_solid++;total_tetra++;
		//	//			}
		//	//			else if (curtype == ElementType::ELT_PYRA) {
		//	//				total_solid++;total_pyra++;
		//	//			}
		//	//			else if (curtype == ElementType::ELT_QUAD) {
		//	//				total_shell++;total_quad++;
		//	//			}
		//	//			else if (curtype == ElementType::ELT_QUAD_THICK) {
		//	//				total_shell_thick++;total_quad_thick++;
		//	//			}
		//	//			else if (curtype == ElementType::ELT_TRI) {
		//	//				total_shell++;total_tri++;
		//	//			}
		//	//			else if (curtype == ElementType::ELT_TRI_THICK) {
		//	//				total_shell_thick++;total_tri_thick++;
		//	//			}
		//	//		}
		//	//	}
		//	//}

		//	//cout << "---------------------------" << endl;
		//	//cout << "| NODES                    |" << endl;
		//	//cout << "---------------------------" << endl;
		//	//m_nodes.printInfo();
		//	//cout << "---------------------------" << endl;
		//	//cout << "| ELEMENT                 |" << endl;
		//	//cout << "---------------------------" << endl;
		//	//cout << "            Total Number of Elements : " << total << endl;
		//	//cout << "      Total Number of Solid Elements : " << total_solid << endl;
		//	//cout << "          SOLID_HEXA      : " << total_hexa << endl;
		//	//cout << "          SOLID_TETRA     : " << total_tetra << endl;
		//	//cout << "          SOLID_PENTA     : " << total_penta << endl;
		//	//cout << "      Total Number of Shell Elements : " << total_shell << endl;
		//	//cout << "          SHELL_QUAD      : " << total_quad << endl;
		//	//cout << "          SHELL_TRI       : " << total_tri << endl;
		//	//cout << " Total Number of ShellThick Elements : " << total_shell_thick << endl;
		//	//cout << "          SHELL_QUAD      : " << total_quad_thick << endl;
		//	//cout << "          SHELL_TRI       : " << total_tri_thick << endl;
		//	//cout << "---------------------------" << endl;
		//	//cout << "| ELT THICKNESS           |" << endl;
		//	//cout << "---------------------------" << endl;
		//	//m_prop_thick.printInfo();
		//	////cout << "---------------------------" << endl;
		//	////cout << "| PART                    |" << endl;
		//	////cout << "---------------------------" << endl;
		//	////m_part.printInfo();
		//	//cout << "---------------------------" << endl;
		//	//cout << "| GROUP NODES             |" << endl;
		//	//cout << "---------------------------" << endl;
		//	//m_gnodes.printInfo();
		//	////cout << "---------------------------" << endl;
		//	////cout << "| GROUP PARTS             |" << endl;
		//	////cout << "---------------------------" << endl;
		//	////m_gparts.printInfo();
		//	//cout << "---------------------------" << endl;
		//	//cout << "| GROUP SEGMENTS          |" << endl;
		//	//cout << "---------------------------" << endl;
		//	//m_gsegment.printInfo();	
		//}

		void FEModel::convMeshDef( std::map<Id,Id>& map_id) {
			m_gnodes.convId( map_id);
			m_nodes.convId( map_id);
			m_elem1D.convId( map_id);
			m_elem2D.convId( map_id);
			m_elem3D.convId( map_id);
		}

		void FEModel::clear() {
			m_meshdefstate = &m_meshdefnid;
			m_map_restorenid.clear();
			m_gnodes.clear();
			m_gelem3d.clear();
			m_gelem2d.clear();
			m_gelem1d.clear();
			m_ggroup.clear();
			m_nodes.clear();
			m_elem1D.clear();
			m_elem2D.clear();
			m_elem3D.clear();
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

		void FEModel::parseMesh( Metadata& metadata) {
			// parse the mesh with rules
			parser::Parser p( metadata.rulePath());
			parse( p, metadata.sourcePath(), true);
			// fill metadata
			std::string format=p.formatinfo.format; //TODO set in metadata but it is no longer a FE_FORMAT do it when switch to universal parser!!!
			fillMetadata( p, metadata);

		}

		void FEModel::parse(parser::Parser& p, const std::string filename, bool whole) {
			//TODO: validity agains DTd of filerules s done in the context
			//TODO: verify if filename if exist is done in context
					


			// first: try to parse only mesh
			parser::Parser::OPTION option=parser::Parser::OPTION::MESH_ONLY;
			stack<string> incfile;
			vector<string> incfilecur;
			//this->parse( filename);
			incfilecur = p.parsefile(this, filename, option);
			for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
				incfile.push( *itv);
			while (incfile.size() > 0) {
				std::string curfile=incfile.top();
				incfile.pop();
				incfilecur = p.parsefile(this, curfile, option);
				for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
					incfile.push( *itv);
			}
			
			if (whole) {
				// first: try to parse only mesh
				option=parser::Parser::OPTION::DECLA_ONLY;
				stack<string> incfile;
				vector<string> incfilecur;
				//this->parse( filename);
				incfilecur = p.parsefile(this, filename, option);
				for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
					incfile.push( *itv);
				while (incfile.size() > 0) {
					std::string curfile=incfile.top();
					incfile.pop();
					incfilecur = p.parsefile(this, curfile, option);
					for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
						incfile.push( *itv);
				}
			}

		}

		void FEModel::fillMetadata( parser::Parser& p, Metadata& metadata) {
			p.fillMetadata( this, metadata);
		}


		template<>
		void FEModel::set<Node>(Node* node) {
			std::vector<Node*> vnode;
			vnode.push_back( node);
			m_meshdefstate->setNode(this, vnode);
		};


		template< >
		void FEModel::set<Element1D>( Element1D* element) {
			setComponent( &m_elem1D, element);
		}

		template< >
		void FEModel::set<Frame>( Frame* element) {
			setComponent( &m_frames, element);
		}

		template< >
		void FEModel::set<Element2D>( Element2D* element) {
			setComponent( &m_elem2D, element);
		}

		template< >
		void FEModel::set<Element3D>( Element3D* element) {
			setComponent( &m_elem3D, element);
		}


		template< >
		void FEModel::set<GroupNode>( GroupNode* gnode) {
			//if (m_gnodes.isValidId( gnode->getId())) //if this not already declared
				setComponent( &m_gnodes, gnode);
		}

		template< >
		void FEModel::set<GroupElements1D>( GroupElements1D* gelem) {
			//if (m_gelem1d.isValidId( gelem->getId())) //if this not already declared
				setComponent( &m_gelem1d, gelem);
		}

		template< >
		void FEModel::set<GroupElements2D>( GroupElements2D* gelem) {
			//if (m_gelem2d.isValidId( gelem->getId())) //if this not already declared
				setComponent( &m_gelem2d, gelem);
		}

		template< >
		void FEModel::set<GroupElements3D>( GroupElements3D* gelem) {
			//if (m_gelem3d.isValidId( gelem->getId())) //if this not already declared
				setComponent( &m_gelem3d, gelem);
		}

		template< >
		void FEModel::set<GroupGroups>( GroupGroups* ggroup) {
			//if (m_gelem3d.isValidId( gelem->getId())) //if this not already declared
				setComponent( &m_ggroup, ggroup);
		}


		template<>
		Node* FEModel::get<Node>( const Id& id) {
			return m_nodes.getEntity( id);
		};

		template<>
		const Node* FEModel::get<Node>( const Id& id) const{
			return m_nodes.getEntity( id);
		};

		template< >
		Element1D* FEModel::get<Element1D>( const Id& id) {
			return m_elem1D.getEntity( id);
		}

		template< >
		const Element1D* FEModel::get<Element1D>( const Id& id) const {
			return m_elem1D.getEntity( id);
		} 

		template< >
		Element2D* FEModel::get<Element2D>( const Id& id) {
			return m_elem2D.getEntity( id);
		}


		template< >
		const Element2D* FEModel::get<Element2D>( const Id& id) const {
			return m_elem2D.getEntity( id);
		}

		template< >
		Element3D* FEModel::get<Element3D>( const Id& id) {
			return m_elem3D.getEntity( id);
		}

		template< >
		Frame* FEModel::get<Frame>( const Id& id) {
			return m_frames.getEntity( id);
		}

		template< >
		const Element3D* FEModel::get<Element3D>( const Id& id) const {
			return m_elem3D.getEntity( id);
		}

		template< >
		const Frame* FEModel::get<Frame>( const Id& id) const {
			return m_frames.getEntity( id);
		}

		template< >
		GroupNode* FEModel::get<GroupNode>( const Id& id) {
			return m_gnodes.getEntity( id);
		}

		template< >
		const GroupNode* FEModel::get<GroupNode>( const Id& id) const {
			return m_gnodes.getEntity( id);
		}

		template< >
		GroupElements1D* FEModel::get<GroupElements1D>( const Id& id) {
			return m_gelem1d.getEntity( id);
		}

		template< >
		const GroupElements1D* FEModel::get<GroupElements1D>( const Id& id) const {
			return m_gelem1d.getEntity( id);
		}

		template< >
		GroupElements2D* FEModel::get<GroupElements2D>( const Id& id) {
			return m_gelem2d.getEntity( id);
		}

		template< >
		const GroupElements2D* FEModel::get<GroupElements2D>( const Id& id) const {
			return m_gelem2d.getEntity( id);
		}

		template< >
		GroupElements3D* FEModel::get<GroupElements3D>( const Id& id) {
			return m_gelem3d.getEntity( id);
		}

		template< >
		const GroupElements3D* FEModel::get<GroupElements3D>( const Id& id) const {
			return m_gelem3d.getEntity( id);
		}

		template< >
		GroupGroups* FEModel::get<GroupGroups>( const Id& id) {
			return m_ggroup.getEntity( id);
		}

		template< >
		const GroupGroups* FEModel::get<GroupGroups>( const Id& id) const {
			return m_ggroup.getEntity( id);
		}

		template< >
		bool FEModel::idExist<Node>( const Id& id) const {
			return !m_nodes.isValidId( id);
		}

		template< >
		bool FEModel::idExist<Element1D>( const Id& id) const {
			return !m_elem1D.isValidId( id);
		}

		template< >
		bool FEModel::idExist<Element2D>( const Id& id) const {
			return !m_elem2D.isValidId( id);
		}

		template< >
		bool FEModel::idExist<Element3D>( const Id& id) const {
			return !m_elem3D.isValidId( id);
		}

		template< >
		bool FEModel::idExist<Frame>( const Id& id) const {
			return !m_frames.isValidId( id);
		}

		template< >
		bool FEModel::idExist<GroupNode>( const Id& id) const {
			return !m_gnodes.isValidId( id);
		}

		template< >
		bool FEModel::idExist<GroupElements1D>( const Id& id) const {
			return !m_gelem1d.isValidId( id);
		}

		template< >
		bool FEModel::idExist<GroupElements2D>( const Id& id) const {
			return !m_gelem2d.isValidId( id);
		}

		template< >
		bool FEModel::idExist<GroupElements3D>( const Id& id) const {
			return !m_gelem3d.isValidId( id);
		}

		template< >
		bool FEModel::idExist<GroupGroups>( const Id& id) const {
			return !m_ggroup.isValidId( id);
		}

		void FEModel::writeModel(const std::string file) {
			setMeshDef_INDEX();
			modelwriter->write( file, this);
			setMeshDef_NID();
		}

		void FEModel::readModel(const std::string file) {
			// clear data structure before reading
			clear();
			modelreader->read( file, this);
		}

		//const Nodes FEModel::getNodes( const GroupNode* gn) const {
		//	Nodes nodes;
		//	if (gn!=NULL) {	
		//		SId vid=gn->get();
		//		for (SId::const_iterator ite=vid.begin(); ite!=vid.end(); ++ite) {
		//			nodes.setEntity( m_nodes.getEntity( *ite));
		//		}
		//	}
		//	return nodes;
		//}

		//const Nodes FEModel::getNodes( const GroupGroups* gg) const {
		//	SId vgid=gg->get();
		//	Nodes nodes;
		//	for(SId::const_iterator itg=vgid.begin(); itg!=vgid.end(); ++itg) {
		//		if (idExist<GroupNode>( *itg)) {
		//			Nodes curnodes = getNodes( get<GroupNode>( *itg));
		//			nodes.concatenate( curnodes);
		//		}
		//	}
		//	return nodes;
		//}


		//const Elements3D FEModel::getElements3D( const GroupElements3D* ge) const {
		//	Elements3D elem3D;
		//	if (ge!=NULL) {			
		//		SId vid=ge->get();
		//		for (SId::const_iterator ite=vid.begin(); ite!=vid.end(); ++ite) {
		//			elem3D.setEntity( m_elem3D.getEntity( *ite));
		//		}
		//	}
		//	return elem3D;
		//}


		//const Elements3D FEModel::getElements3D( const GroupGroups* gn) const {
		//	SId vgid=gn->get();
		//	Elements3D elem;
		//	for(SId::const_iterator itg=vgid.begin(); itg!=vgid.end(); ++itg) {
		//		if (idExist<GroupElements3D>( *itg)) {
		//			Elements3D curelem = getElements3D( get<GroupElements3D>( *itg));
		//			elem.concatenate( curelem);
		//		}
		//	}
		//	return elem;
		//}

		//const Elements2D FEModel::getElements2D( const GroupElements2D* ge) const {
		//	Elements2D elem2D;
		//	if (ge!=NULL) {	
		//		SId vid=ge->get();
		//		for (SId::const_iterator ite=vid.begin(); ite!=vid.end(); ++ite) {
		//			elem2D.setEntity( m_elem2D.getEntity( *ite));
		//		}
		//	}
		//	return elem2D;
		//}

		//const Elements2D FEModel::getElements2D( const GroupGroups* gn) const {
		//	SId vgid=gn->get();
		//	Elements2D elem;
		//	for(SId::const_iterator itg=vgid.begin(); itg!=vgid.end(); ++itg) {
		//		if (idExist<GroupElements2D>( *itg)) {
		//			Elements2D curelem = getElements2D( get<GroupElements2D>( *itg));
		//			elem.concatenate( curelem);
		//		}
		//	}
		//	return elem;
		//}


		//const Elements1D FEModel::getElements1D( const GroupElements1D* ge) const {
		//	Elements1D elem1D;
		//	if (ge!=NULL) {	
		//		SId vid=ge->get();
		//		for (SId::const_iterator ite=vid.begin(); ite!=vid.end(); ++ite) {
		//			elem1D.setEntity( m_elem1D.getEntity( *ite));
		//		}
		//	}
		//	return elem1D;
		//}

		//const Elements1D FEModel::getElements1D( const GroupGroups* gn) const {
		//	SId vgid=gn->get();
		//	Elements1D elem;
		//	for(SId::const_iterator itg=vgid.begin(); itg!=vgid.end(); ++itg) {
		//		if (idExist<GroupElements1D>( *itg)) {
		//			Elements1D curelem = getElements1D( get<GroupElements1D>( *itg));
		//			elem.concatenate( curelem);
		//		}
		//	}
		//	return elem;
		//}

		template< >
		GroupGroups FEModel::getGroups<GroupNode>( const FEModel::IdCont& id) const {
			GroupGroups gg;
			for(IdCont::const_iterator it=id.begin(); it!=id.end(); ++it) {
				gg.addInGroup( *it);
			}
			return gg;
		}

		template< >
		GroupGroups FEModel::getGroups<GroupElements1D>( const FEModel::IdCont& id) const {
			GroupGroups gg;
			for(IdCont::const_iterator it=id.begin(); it!=id.end(); ++it) {
				gg.addInGroup( *it);
			}
			return gg;
		}

		template< >
		GroupGroups FEModel::getGroups<GroupElements2D>( const FEModel::IdCont& id) const {
			GroupGroups gg;
			for(IdCont::const_iterator it=id.begin(); it!=id.end(); ++it) {
				gg.addInGroup( *it);
			}
			return gg;
		}

		template< >
		GroupGroups FEModel::getGroups<GroupElements3D>( const FEModel::IdCont& id) const {
			GroupGroups gg;
			for(IdCont::const_iterator it=id.begin(); it!=id.end(); ++it) {
				gg.addInGroup( *it);
			}
			return gg;
		}


		Quaternion FEModel::getFrameOrientation( const Id& id) const {
			const Frame* fr= get<Frame>( id);
			Nodecoord o= get<Node>( fr->getOriginId())->get();
			Nodecoord f= get<Node>( fr->getFirstDirectionId())->get();
			Nodecoord p= get<Node>( fr->getPlaneId())->get();
			Quaternion q;
			fr->getQuatOrientation( o, f, p, fr->getFirstDirection(), fr->getSecondDirection(), q);
			return q;
		}

		Nodecoord FEModel::getFrameOrigin( const Id& id) const {
			return get<Node>( get<Frame>( id)->getOriginId())->get();
		}
	}
}
