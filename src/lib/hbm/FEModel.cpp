#include "FEModel.h"

#include "IReader.h"
#include "ReaderLSDyna.h"
#include "ModelWriter.h"
#include "ModelReader.h"
#include "Metadata.h"
#include "MathHelper.h"
#include "ParserRules.h"
#include "types.h"

#include <stack>
#include <algorithm>

#include <boost/filesystem.hpp>

using namespace std;
namespace piper { 
	namespace hbm {

		//EXPORT_LIB IMesh* createFEmodel() {
		//    return new FEmodel();
		//}

		void FEModel::init() {
			//Register();	
			//// register factorycard
			//FactoryCard::Register(CARD_ENUM::CARD_INC, new CardNoOpt) ;
			//FactoryCard::Register(CARD_ENUM::CARD_NODE, new CardNoOpt) ;
			//FactoryCard::Register(CARD_ENUM::CARD_END, new CardNoOpt) ;
			//FactoryCard::Register(CARD_ENUM::CARD_ELEM3D, new CardNoOpt) ;
			//FactoryCard::Register(CARD_ENUM::CARD_ELEM2D, new CardSingleOpt) ;
			//FactoryCard::Register(CARD_ENUM::CARD_ELEM1D, new CardNoOpt) ;
			//FactoryCard::Register(CARD_ENUM::CARD_GROUPNODES, new CardGroupNode) ;
			//FactoryCard::Register(CARD_ENUM::CARD_GROUPEL3D, new CardNoOpt) ;
			//FactoryCard::Register(CARD_ENUM::CARD_GROUPEL2D, new CardNoOpt) ;
			//FactoryCard::Register(CARD_ENUM::CARD_GROUPEL1D, new CardNoOpt) ;
		}

		FEModel::~FEModel() {
			//FactoryCard::clear( );
			clear();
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

        MeshDefType FEModel::getMeshDefType(){
            return m_meshdefstate->getMeshDefState();
        }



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
			m_frames.clear();
			m_joints.clear();
			m_parameters.clear();
			// 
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
			try {
				parser::Parser* p = new parser::Parser( metadata.rulePath());
				parse( p, metadata.sourcePath(), true);
				// add global frame in the femodel
				Id idframeglobal = Frame::getIdfromIdFormat( IdFormat("CreatedFrame","Global"));
				Frame* frglobal = new Frame( idframeglobal);
				frglobal->setOrigin( 0);
				m_frames.setEntity( frglobal);

				// fill metadata
				std::string format=p->getFormat(); //TODO set in metadata but it is no longer a FE_FORMAT do it when switch to universal parser!!!
				fillMetadata( p, metadata);
				delete p;
			}
			catch(std::exception e) { 
				std::cerr<<e.what();
			}


		}

		void FEModel::parse(parser::Parser* p, const std::string filename, bool whole) {
			//TODO: validity agains DTd of filerules s done in the context
			//TODO: verify if filename if exist is done in context



			// first: try to parse only mesh
			parser::OPTION option=parser::OPTION::MESH_ONLY;
			stack<string> incfile;
			vector<string> incfilecur;
			//this->parse( filename);
			incfilecur = p->parsefile(this, filename, option);
			for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
				incfile.push( *itv);
			while (incfile.size() > 0) {
				std::string curfile=incfile.top();
				incfile.pop();
				incfilecur = p->parsefile(this, curfile, option);
				for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
					incfile.push( *itv);
			}

			if (whole) {
				// first: try to parse only mesh
				option=parser::DECLA_ONLY;
				stack<string> incfile;
				vector<string> incfilecur;
				//this->parse( filename);
				incfilecur = p->parsefile(this, filename, option);
				for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
					incfile.push( *itv);
				while (incfile.size() > 0) {
					std::string curfile=incfile.top();
					incfile.pop();
					incfilecur = p->parsefile(this, curfile, option);
					for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
						incfile.push( *itv);
				}
			}
			// clean empty, some format produces empty with parsing rule (more easier to manage)
			cleanEmptyGroups();
			// keep only parameter required by user in parsing rule file
			p->cleanParameter( this);

		}

		void FEModel::update( const string& sourcefile, const string& rulefile, const std::string& targetdirectory) {
			std::vector<std::string> msg;
			update( sourcefile, rulefile, targetdirectory, msg);
		}

		void FEModel::update( const string& sourcefile, const string& rulefile, const std::string& targetdirectory, vector<string> const& msg) {
			// read rule file to get info for updating model files
			parser::Parser* p = new parser::Parser( rulefile);
			// update model file, only nodes 
			p->setTypeAction( parser::ActionType::UPDATE);
			update( p, sourcefile, targetdirectory, msg);
			delete p;
		}

		void FEModel::update( parser::Parser* p, const std::string& filename, const std::string& targetdirectory) {
			std::vector<std::string> msg;
			update( p, filename, targetdirectory, msg);
		}

		void FEModel::update( parser::Parser* p, const std::string& filename, const std::string& targetdirectory, vector<string> const& msg) {
			namespace fs=boost::filesystem;
			// first: copy model file in target directory
			fs::path sourcefilePath(filename);
			string sourcefile = sourcefilePath.filename().string();

			fs::path targetfilePath(targetdirectory);
			if (!fs::exists( targetfilePath))
				fs::create_directory( targetfilePath);
			fs::path fulltargetfilePath = targetfilePath / sourcefile;

			//prevent to export in the same diretory of the original FE files
			if (sourcefilePath.parent_path() == fulltargetfilePath.parent_path())
				return;
			if(fs::exists(  fulltargetfilePath))
				remove( fulltargetfilePath);
			//try	{
			//	boost::filesystem::copy_file( sourcefilePath, fulltargetfilePath);
			//} catch (const boost::filesystem::filesystem_error& e)
			//{
			//	std::cerr << "Error: " << e.what() << std::endl;
			//}

			stack<string> incfile;
			vector<string> incfilecur;
			//
			incfilecur = p->updatefile(this, sourcefilePath.string(), fulltargetfilePath.string(), msg);
			for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
				incfile.push( *itv);
			while (incfile.size() > 0) {
				std::string curfile=incfile.top();
				incfile.pop();
				// copy current include file
				fs::path fullsourceincfilePath( curfile);
				fs::path fulltargetincfilePath = targetfilePath / fullsourceincfilePath.filename();
				//fs::path fullsourceincfilePath( sourcefilePath.parent_path() / fulltargetincfilePath.filename());

				if(fs::exists(  fulltargetincfilePath))
					remove( fulltargetincfilePath);
				//try	{
				//	boost::filesystem::copy_file( fullsourceincfilePath, fulltargetincfilePath);
				//} catch (const boost::filesystem::filesystem_error& e)
				//{
				//	std::cerr << "Error: " << e.what() << std::endl;
				//}
				incfilecur = p->updatefile(this, curfile, fulltargetincfilePath.string(), msg);
				for (vector<string>::const_iterator itv=incfilecur.begin(); itv!=incfilecur.end(); ++itv) 
					incfile.push( *itv);
			}
		}



		void FEModel::fillMetadata( parser::Parser* p, Metadata& metadata) {
			p->fillMetadata( this, metadata);
		}




		template<>
		void FEModel::set<Node>(Node* node) {
			std::vector<Node*> vnode;
			vnode.push_back( node);
			m_meshdefstate->setNode(this, vnode);
		};

        
		template<>
		void FEModel::set<Node>(std::vector<Node*>& nodeVec) {
			m_meshdefstate->setNode(this, nodeVec);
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
		void FEModel::set<FEJoint>( FEJoint* element) {
			setComponent( &m_joints, element);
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

		template< >
		void FEModel::set<FEModelParameter>( FEModelParameter* param) {
			//if (m_gelem3d.isValidId( gelem->getId())) //if this not already declared
			setComponent( &m_parameters, param);
		}


		template<>
		Node* FEModel::get<Node>( const Id& id) {
			return m_nodes.getEntity( id);
		};

		template<>
		const Node* FEModel::get<Node>( const Id& id) const{
			return m_nodes.getEntity( id);
        }
        Node const& FEModel::getNode(const Id& id) const {
            return *m_nodes.getEntity(id);
        }
        Node& FEModel::getNode(const Id& id){
            return *m_nodes.getEntity(id);
        }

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

		Element2D const& FEModel::getElement2D(const Id& id) const {
			return *m_elem2D.getEntity(id);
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
		FEJoint* FEModel::get<FEJoint>( const Id& id) {
			return m_joints.getEntity( id);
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
		const FEJoint* FEModel::get<FEJoint>( const Id& id) const {
			return m_joints.getEntity( id);
		}

		template< >
		GroupNode* FEModel::get<GroupNode>( const Id& id) {
			return m_gnodes.getEntity( id);
		}
		GroupNode const& FEModel::getGroupNode(const Id& id) const {
			return *m_gnodes.getEntity( id);
		}

        Id FEModel::getMaxNodeId(){
            return m_nodes.getMaxId();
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
		GroupElements2D const& FEModel::getGroupElements2D(const Id& id) const {
			return *m_gelem2d.getEntity(id);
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
		FEModelParameter* FEModel::get<FEModelParameter>( const Id& id) {
			return m_parameters.getEntity( id);
		}

		template< >
		const FEModelParameter* FEModel::get<FEModelParameter>( const Id& id) const {
			return m_parameters.getEntity( id);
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
		bool FEModel::idExist<FEJoint>( const Id& id) const {
			return !m_joints.isValidId( id);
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

		template< >
		bool FEModel::idExist<FEModelParameter>( const Id& id) const {
			return !m_parameters.isValidId( id);
		}

		void FEModel::writeModel(const std::string& filemesh) {
			// write mesh
			setMeshDef_INDEX();
			modelwriter->write( filemesh, this);
			setMeshDef_NID();
		}

		void FEModel::writeModelMetadata(const std::string& filemetadata) {
			tinyxml2::XMLDocument model;
			model.LoadFile(filemetadata.c_str());
			tinyxml2::XMLElement* xmlPiper = model.FirstChildElement("piper");

			tinyxml2::XMLElement* element;
			// group nodes
			for (ContGroupNodes::const_iterator it=m_gnodes.begin(); it!=m_gnodes.end(); ++it) {
				element = model.NewElement("GroupNode");
				m_gnodes.curDef( it)->serializeXml( element);
				xmlPiper->InsertEndChild(element);
			}
			// group e3D
			for (ContGroupElements3D::const_iterator it=m_gelem3d.begin(); it!=m_gelem3d.end(); ++it) {
				element = model.NewElement("GroupElements3D");
				m_gelem3d.curDef( it)->serializeXml( element);
				xmlPiper->InsertEndChild(element);
			}
			// group e2D
			for (ContGroupElements2D::const_iterator it=m_gelem2d.begin(); it!=m_gelem2d.end(); ++it) {
				element = model.NewElement("GroupElements2D");
				m_gelem2d.curDef( it)->serializeXml( element);
				xmlPiper->InsertEndChild(element);
			}
			// group e1D
			for (ContGroupElements1D::const_iterator it=m_gelem1d.begin(); it!=m_gelem1d.end(); ++it) {
				element = model.NewElement("GroupElements1D");
				m_gelem1d.curDef( it)->serializeXml( element);
				xmlPiper->InsertEndChild(element);
			}
			// group groups
			for (ContGroupGroups::const_iterator it=m_ggroup.begin(); it!=m_ggroup.end(); ++it) {
				element = model.NewElement("GroupGroups");
				m_ggroup.curDef( it)->serializeXml( element);
				xmlPiper->InsertEndChild(element);
			}

			// parameters
			for (FEModelParameters::const_iterator it=m_parameters.begin(); it!=m_parameters.end(); ++it) {
				element = model.NewElement("ModelParameters");
				m_parameters.curDef( it)->serializeXml( element);
				xmlPiper->InsertEndChild(element);
			}

			// frames
			for (Frames::const_iterator it=m_frames.begin(); it!=m_frames.end(); ++it) {
				element = model.NewElement("Frames");
				m_frames.curDef( it)->serializeXml( element);
				xmlPiper->InsertEndChild(element);
			}

			// joints
			for (FEJoints::const_iterator it=m_joints.begin(); it!=m_joints.end(); ++it) {
				element = model.NewElement("FEJoints");
				m_joints.curDef( it)->serializeXml( element);
				xmlPiper->InsertEndChild(element);
			}

			// id conversion node
			element = model.NewElement("conversionIdNode");
			Node::serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			// id conversion e3D
			element = model.NewElement("conversionIdElement3D");
			Element3D::serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			// id conversion e2D
			element = model.NewElement("conversionIdElement2D");
			Element2D::serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			// id conversion e1D
			element = model.NewElement("conversionIdElement1D");
			Element1D::serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			// id conversion group
			element = model.NewElement("conversionIdGroup");
			GroupGroups::serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			// id parameters
			element = model.NewElement("conversionIdParameters");
			FEModelParameter::serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			// id frames
			element = model.NewElement("conversionIdFrames");
			Frame::serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			// id joints
			element = model.NewElement("conversionIdJoints");
			FEJoint::serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			//
			model.SaveFile(filemetadata.c_str());

		}

		void FEModel::readModel(const std::string& file) {
			// clear data structure before reading
			clear();
			modelreader->read( file, this);
		}

		void FEModel::readModelMetadata(const std::string& filemetadata) {
			tinyxml2::XMLDocument model;
			model.LoadFile(filemetadata.c_str());
			if (model.Error()) {
				std::cerr << "[FAILED] Load model file: " << filemetadata << std::endl;
				if(model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
				if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
				if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
				return;
			}


			tinyxml2::XMLElement* element;

			//GroupNode
			element = model.FirstChildElement("piper")->FirstChildElement("GroupNode");
			while(element!=nullptr) {
				GroupNode* g = new GroupNode();
				g->parseXml(element);
				m_gnodes.setEntity( g);
				element = element->NextSiblingElement("GroupNode");
			}
			//GroupElements3D
			element = model.FirstChildElement("piper")->FirstChildElement("GroupElements3D");
			while(element!=nullptr) {
				GroupElements3D* g = new GroupElements3D();
				g->parseXml(element);
				m_gelem3d.setEntity( g);
				element = element->NextSiblingElement("GroupElements3D");
			}
			//GroupElements2D
			element = model.FirstChildElement("piper")->FirstChildElement("GroupElements2D");
			while(element!=nullptr) {
				GroupElements2D* g = new GroupElements2D();
				g->parseXml(element);
				m_gelem2d.setEntity( g);
				element = element->NextSiblingElement("GroupElements2D");
			}
			//GroupElements1D
			element = model.FirstChildElement("piper")->FirstChildElement("GroupElements1D");
			while(element!=nullptr) {
				GroupElements1D* g = new GroupElements1D();
				g->parseXml(element);
				m_gelem1d.setEntity( g);
				element = element->NextSiblingElement("GroupElements1D");
			}
			//GroupGroups
			element = model.FirstChildElement("piper")->FirstChildElement("GroupGroups");
			while(element!=nullptr) {
				GroupGroups* g = new GroupGroups();
				g->parseXml(element);
				m_ggroup.setEntity( g);
				element = element->NextSiblingElement("GroupGroups");
			}
			//parameters
			element = model.FirstChildElement("piper")->FirstChildElement("ModelParameters");
			while(element!=nullptr) {
				FEModelParameter* p = new FEModelParameter();
				p->parseXml(element);
				m_parameters.setEntity( p);
				element = element->NextSiblingElement("ModelParameters");
			}

			//frames
			element = model.FirstChildElement("piper")->FirstChildElement("Frames");
			while(element!=nullptr) {
				Frame* p = new Frame();
				p->parseXml(element);
				m_frames.setEntity( p);
				element = element->NextSiblingElement("Frames");
			}

			//joints
			element = model.FirstChildElement("piper")->FirstChildElement("FEJoints");
			while(element!=nullptr) {
				FEJoint* p = new FEJoint();
				p->parseXml(element);
				m_joints.setEntity( p);
				element = element->NextSiblingElement("FEJoints");
			}

			// id conversion node
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdNode");
			if(element!=nullptr)
				Node::parseIdXml( element);

			// id conversion e3D
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdElement3D");
			if(element!=nullptr)
				Element3D::parseIdXml( element);

			// id conversion e2D
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdElement2D");
			if(element!=nullptr)
				Element2D::parseIdXml( element);

			// id conversion e1D
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdElement1D");
			if(element!=nullptr)
				Element1D::parseIdXml( element);

			// id conversion group
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdGroup");
			if(element!=nullptr)
				GroupGroups::parseIdXml( element);

			// id conversion frames
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdFrames");
			if(element!=nullptr)
				Frame::parseIdXml( element);

			// id conversion joints
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdJoints");
			if(element!=nullptr)
				FEJoint::parseIdXml( element);

			// id conversion parameters
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdParameters");
			if(element!=nullptr)
				FEModelParameter::parseIdXml( element);
		}

		template< >
		GroupGroups FEModel::getGroups<GroupNode>( const FEModel::SId& id) const {
			GroupGroups gg;
			for(SId::const_iterator it=id.begin(); it!=id.end(); ++it) {
				gg.addInGroup( *it);
			}
			return gg;
		}

		template< >
		GroupGroups FEModel::getGroups<GroupElements1D>( const FEModel::SId& id) const {
			GroupGroups gg;
			for(SId::const_iterator it=id.begin(); it!=id.end(); ++it) {
				gg.addInGroup( *it);
			}
			return gg;
		}

		template< >
		GroupGroups FEModel::getGroups<GroupElements2D>( const FEModel::SId& id) const {
			GroupGroups gg;
			for(SId::const_iterator it=id.begin(); it!=id.end(); ++it) {
				gg.addInGroup( *it);
			}
			return gg;
		}

		template< >
		GroupGroups FEModel::getGroups<GroupElements3D>( const FEModel::SId& id) const {
			GroupGroups gg;
			for(SId::const_iterator it=id.begin(); it!=id.end(); ++it) {
				gg.addInGroup( *it);
			}
			return gg;
		}


		Quaternion FEModel::getFrameOrientation( const Id& id) const {
			Quaternion q;
			const Frame* fr= get<Frame>( id);
			if (fr->isCompletelyDefined()) {
				Nodecoord o= get<Node>( fr->getOriginId())->get();
				Nodecoord f= get<Node>( fr->getFirstDirectionId())->get();
				Nodecoord p= get<Node>( fr->getPlaneId())->get();
				fr->getQuatOrientation( o, f, p, fr->getFirstDirection(), fr->getSecondDirection(), q);
			}
			return q;
		}

		Nodecoord FEModel::getFrameOrigin( const Id& id) const {
			return get<Node>( get<Frame>( id)->getOriginId())->get();
		}


		void FEModel::cleanEmptyGroups() {
			vector<Id> idgrouptoerase;
			//group Node
			m_gnodes.delEmpty( idgrouptoerase);
			//group E1D
			m_gelem1d.delEmpty( idgrouptoerase);
			//group E2D
			m_gelem2d.delEmpty( idgrouptoerase);
			//group E3D
			m_gelem3d.delEmpty( idgrouptoerase);
			//group of group
			m_ggroup.delEmpty( idgrouptoerase);
			// unregistered id of these group
			GroupGroups::unregisteredId( idgrouptoerase);
			// upadate group of groups
			std::sort (idgrouptoerase.begin(), idgrouptoerase.end());
			ContGroupGroups::iterator itg;
			for(itg=m_ggroup.begin(); itg!=m_ggroup.end(); ++itg) {
				SId sid = m_ggroup.curDef( itg)->get();
				SId newsid;
				set_difference (sid.begin(), sid.end(), idgrouptoerase.begin(), idgrouptoerase.end(), inserter(newsid, newsid.end()));
				m_ggroup.curDef( itg)->set( newsid);
			}
		}
	}
}
