#include "FEModel.h"


#include "ModelWriter.h"
#include "ModelReader.h"
#include "Metadata.h"
#include "ParserModelFile.h"
#include "types.h"

#include <stack>
#include <algorithm>



using namespace std;
namespace piper { 
	namespace hbm {


		FEModel::~FEModel() {
			//clear();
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
			m_frames.convId( map_id);
		}

		void FEModel::clear() {
			m_nodes.clear();
			m_elem1D.clear();
			m_elem2D.clear();
			m_elem3D.clear();
			// 
			m_meshdefstate = &m_meshdefnid;
			m_map_restorenid.clear();
			m_gnodes.clear();
			m_gelem3d.clear();
			m_gelem2d.clear();
			m_gelem1d.clear();
			m_ggroup.clear();
			m_frames.clear();
			m_parameters.clear();
			// 
			m_registorNode.clear();
			m_registorElement1D.clear();
			m_registorElement2D.clear();
			m_registorElement3D.clear();
			m_registorFrame.clear();
			m_registorModelparameter.clear();
			m_registorGroup.clear();
		}

		void FEModel::parseMesh( Metadata& metadata) {
			// parse mesh file
            parser::ParserModelFile* p = new parser::ParserModelFile( metadata.sourceFormat(), metadata.rulePath());
            this->parse( p, metadata.sourcePath(), true);
            // fill metadata
            fillMetadata( p, metadata);
            delete p;
		}

		void FEModel::parseMesh( std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, bool whole) {
			// parse mesh file
            parser::ParserModelFile* p = new parser::ParserModelFile( formatrulesFile, modelrulesFile);
            this->parse( p, sourceModelFile, whole);
            delete p;
		}

		void FEModel::parse(parser::ParserModelFile* p, const std::string filename, bool whole, std::string const& name) {
			p->doParsing( this, filename, whole, name);
		}

		void FEModel::update( const Metadata& metadata, const std::string& targetdirectory) {
			std::vector<std::string> msg;
			update( metadata, targetdirectory, msg);
		}

		void FEModel::update( const Metadata& metadata, const std::string& targetdirectory, vector<string> const& msg) {
			// read rule file to get info for updating model files
			parser::ParserModelFile* p = new parser::ParserModelFile( metadata.sourceFormat(), metadata.rulePath());
			// update model files
			update( p, metadata.sourcePath(), targetdirectory, msg);
			delete p;
		}

		void FEModel::update( parser::ParserModelFile* p, const std::string& filename, const std::string& targetdirectory) {
			std::vector<std::string> msg;
			update( p, filename, targetdirectory, msg);
		}

		void FEModel::update( parser::ParserModelFile* p, const std::string& filename, const std::string& targetdirectory, vector<string> const& msg) {
			p->doUpdating( this, filename, targetdirectory, msg);
		}



		void FEModel::fillMetadata( parser::ParserModelFile* p, Metadata& metadata) {
			p->fillMetadata( this, metadata);
		}

		void FEModel::normalizedFrame( std::string const& unit) {
			// look for free node used for frames 
			VId freenodevid = freenodes();
			double norm;
			if (unit=="mm")
				norm=1;
			else if (unit=="cm")
				norm=0.1; 
			else if (unit=="dm")
				norm=0.01; 
			else if (unit=="m")
				norm=0.0001; 
			// find frame defined by freenodes
			for (Frames::const_iterator it=m_frames.begin(); it!=m_frames.end(); ++it) {
				if (it->second->isCompletelyDefined()) {
					Id id=it->second->getFirstDirectionId();
					//Id curid=it->first;
					//IdFormat idf=Frame::getIdFormat( curid);
					//std::cout << "Frame  : " << curid << " - " << idf.m_id().m_id() << std::endl;
					if ( std::find(freenodevid.begin(), freenodevid.end(), id)!=freenodevid.end() ) {
						Coord org = m_nodes.getEntity( it->second->getOriginId())->get();
						Coord coord = m_nodes.getEntity( id)->get();
						Coord newcoord = m_frames.curDef( it)->normFirstDirection( org, coord, norm);
						m_nodes.getEntity( id)->setCoord( newcoord);
						//debug cout
						//std::cout << " free node : " << Node::getIdFormat( id).m_id().m_id() << " in 1 direction" <<std::endl;
						//coord[0] << "," << coord[1] << "," <<coord[2] << " - " << newcoord[0] << "," << newcoord[1] << "," <<newcoord[2] <<std::endl;
					}
					id=it->second->getPlaneId();
					if ( std::find(freenodevid.begin(), freenodevid.end(), id)!=freenodevid.end() ) {
						Coord org = m_nodes.getEntity( it->second->getOriginId())->get();
						Coord coord = m_nodes.getEntity( id)->get();
						Coord newcoord = m_frames.curDef( it)->normSecondDirection( org, coord, norm);
						m_nodes.getEntity( id)->setCoord( newcoord);
						//debug cout
						//std::cout << " free node : " << Node::getIdFormat( id).m_id().m_id() << " in 2 direction" <<std::endl;
						//coord[0] << "," << coord[1] << "," <<coord[2] << " - " << newcoord[0] << "," << newcoord[1] << "," <<newcoord[2] <<std::endl;
					}	
				}
			}
		}

		void FEModel::restoreFrame() {
			for (Frames::const_iterator it=m_frames.begin(); it!=m_frames.end(); ++it) {
				if (it->second->isNormalizedFirstDirection()) {
					Coord org = m_nodes.getEntity( it->second->getOriginId())->get();
					Coord coord = m_nodes.getEntity( it->second->getFirstDirectionId())->get();
					double normd=it->second->getNormFirstDirection();
					Eigen::Vector3d v1= coord - org;
					v1.normalize();
					Coord newcoord = org + v1*normd;
					m_nodes.getEntity( it->second->getFirstDirectionId())->setCoord( newcoord);
					//std::cout << " restore Frame id: " << m_frames.curId( it) << " free node : " << it->second->getFirstDirectionId() << "in 1 direction" <<
					//	coord[0] << "," << coord[1] << "," <<coord[2] << " - " << newcoord[0] << "," << newcoord[1] << "," <<newcoord[2] <<std::endl;
				}
				if (it->second->isNormalizedSecondDirection()) {
					Coord org = m_nodes.getEntity( it->second->getOriginId())->get();
					Coord coord = m_nodes.getEntity( it->second->getPlaneId())->get();
					double normd=it->second->getNormSecondDirection();
					Eigen::Vector3d v1= coord - org;
					v1.normalize();
					Coord newcoord = org + v1*normd;
					m_nodes.getEntity( it->second->getPlaneId())->setCoord( newcoord);
					//std::cout << " restore Frame id: " << m_frames.curId( it) << " free node : " << it->second->getPlaneId() << "in 2 direction" <<
					//	coord[0] << "," << coord[1] << "," <<coord[2] << " - " << newcoord[0] << "," << newcoord[1] << "," <<newcoord[2] <<std::endl;
				}
			}
		}


		template<>
		void FEModel::set<Node>(Node* node) {
			std::vector<Node*> vnode;
			vnode.push_back( node);
			m_meshdefstate->setNode(this, vnode);
		};

		//template<>
		//void FEModel::set<Node>(std::vector<Node*>& nodeVec) {
		//	m_meshdefstate->setNode(this, nodeVec);
		//};

		template< >
		void FEModel::set<Element1D>( Element1D* element) {
			setComponent( &m_elem1D, element);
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
		void FEModel::set<Frame>( Frame* element) {
			setComponent( &m_frames, element);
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
		void FEModel::registerComponent<Node>(Node* node, const std::string& key, const int& id, const std::string& idstr) {
			m_registorNode.registerId(node->getId(), key, id, idstr);
			set(node);
		};

		template<>
		void FEModel::registerComponent<Element3D>(Element3D* elem3D, const std::string& key, const int& id, const std::string& idstr) {
			m_registorElement3D.registerId(elem3D->getId(), key, id, idstr);
			set(elem3D);
		};

		template<>
		void FEModel::registerComponent<Element2D>(Element2D* elem2D, const std::string& key, const int& id, const std::string& idstr) {
			m_registorElement2D.registerId(elem2D->getId(), key, id, idstr);
			set(elem2D);
		};

		template<>
		void FEModel::registerComponent<Element1D>(Element1D* elem1D, const std::string& key, const int& id, const std::string& idstr) {
			m_registorElement1D.registerId(elem1D->getId(), key, id, idstr);
			set(elem1D);
		};

		template<>
		void FEModel::registerComponent<Frame>(Frame* frame, const std::string& key, const int& id, const std::string& idstr) {
			m_registorFrame.registerId(frame->getId(), key, id, idstr);
			set(frame);
		}

		template<>
		void FEModel::registerComponent<GroupNode>(GroupNode* gnode, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroup.registerId(gnode->getId(), key, id, idstr);
			set(gnode);
		}

		template<>
		void FEModel::registerComponent<GroupElements1D>(GroupElements1D* gelem, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroup.registerId(gelem->getId(), key, id, idstr);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupElements2D>(GroupElements2D* gelem, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroup.registerId(gelem->getId(), key, id, idstr);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupElements3D>(GroupElements3D* gelem, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroup.registerId(gelem->getId(), key, id, idstr);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupGroups>(GroupGroups* gelem, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroup.registerId(gelem->getId(), key, id, idstr);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<FEModelParameter>(FEModelParameter* param, const std::string& key, const int& id, const std::string& idstr) {
			m_registorModelparameter.registerId(param->getId(), key, id, idstr);
			set(param);
		}

		template<>
		void FEModel::registerComponent<Node>(Node* node, const std::string& key) {
			m_registorNode.registerId(node->getId(), key);
			set(node);
		};

		template<>
		void FEModel::registerComponent<Element3D>(Element3D* elem3D, const std::string& key) {
			m_registorElement3D.registerId(elem3D->getId(), key);
			set(elem3D);
		};

		template<>
		void FEModel::registerComponent<Element2D>(Element2D* elem2D, const std::string& key) {
			m_registorElement2D.registerId(elem2D->getId(), key);
			set(elem2D);
		};

		template<>
		void FEModel::registerComponent<Element1D>(Element1D* elem1D, const std::string& key) {
			m_registorElement1D.registerId(elem1D->getId(), key);
			set(elem1D);
		};

		template<>
		void FEModel::registerComponent<Frame>(Frame* frame, const std::string& key) {
			m_registorFrame.registerId(frame->getId(), key);
			set(frame);
		}

		template<>
		void FEModel::registerComponent<GroupNode>(GroupNode* gnode, const std::string& key) {
			m_registorGroup.registerId(gnode->getId(), key);
			set(gnode);
		}

		template<>
		void FEModel::registerComponent<GroupElements1D>(GroupElements1D* gelem, const std::string& key) {
			m_registorGroup.registerId(gelem->getId(), key);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupElements2D>(GroupElements2D* gelem, const std::string& key) {
			m_registorGroup.registerId(gelem->getId(), key);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupElements3D>(GroupElements3D* gelem, const std::string& key) {
			m_registorGroup.registerId(gelem->getId(), key);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupGroups>(GroupGroups* gelem, const std::string& key) {
			m_registorGroup.registerId(gelem->getId(), key);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<FEModelParameter>(FEModelParameter* param, const std::string& key) {
			m_registorModelparameter.registerId(param->getId(), key);
			set(param);
		}


		template<>
		bool FEModel::idExist<Node>(const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorNode.isRegisteredIdFormat(key, id, idstr);
		};

		template< >
		bool FEModel::idExist<Element1D>(const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorElement1D.isRegisteredIdFormat(key, id, idstr);
		}

		template< >
		bool FEModel::idExist<Element2D>(const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorElement2D.isRegisteredIdFormat(key, id, idstr);
		}

		template< >
		bool FEModel::idExist<Element3D>(const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorElement3D.isRegisteredIdFormat(key, id, idstr);
		}

		template< >
		bool FEModel::idExist<Frame>(const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorFrame.isRegisteredIdFormat(key, id, idstr);
		}


		template< >
		bool FEModel::idExist<GroupNode>(const std::string& key, const Id& id, const std::string& idstr) const{
			Id idcomp;
			if (getCorrespondingId<GroupNode>(idcomp, key, id, idstr))
				return idExist<GroupNode>(idcomp);
			else return false;
		}

		template< >
		bool FEModel::idExist<GroupElements1D>(const std::string& key, const Id& id, const std::string& idstr) const{
			Id idcomp;
			if (getCorrespondingId<GroupElements1D>(idcomp, key, id, idstr))
				return idExist<GroupElements1D>(idcomp);
			else return false;
		}

		template< >
		bool FEModel::idExist<GroupElements2D>(const std::string& key, const Id& id, const std::string& idstr) const{
			Id idcomp;
			if (getCorrespondingId<GroupElements2D>(idcomp, key, id, idstr))
				return idExist<GroupElements2D>(idcomp);
			else return false;
		}

		template< >
		bool FEModel::idExist<GroupElements3D>(const std::string& key, const Id& id, const std::string& idstr) const{
			Id idcomp;
			if (getCorrespondingId<GroupElements3D>(idcomp, key, id, idstr))
				return idExist<GroupElements3D>(idcomp);
			else return false;
		}

		template< >
		bool FEModel::idExist<GroupGroups>(const std::string& key, const Id& id, const std::string& idstr) const{
			Id idcomp;
			if (getCorrespondingId<GroupGroups>(idcomp, key, id, idstr))
				return idExist<GroupGroups>(idcomp);
			else return false;
		}

		template< >
		bool FEModel::idExist<FEModelParameter>(const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorModelparameter.isRegisteredIdFormat(key, id, idstr);
		}

		template<>
		bool FEModel::idExist<Node>(const Id& id) const{
			return m_registorNode.isRegisteredId(id);
		};

		template< >
		bool FEModel::idExist<Element1D>(const Id& id) const{
			return m_registorElement1D.isRegisteredId(id);
		}

		template< >
		bool FEModel::idExist<Element2D>(const Id& id) const{
			return m_registorElement2D.isRegisteredId(id);
		}

		template< >
		bool FEModel::idExist<Element3D>(const Id& id) const{
			return m_registorElement3D.isRegisteredId(id);
		}

		template< >
		bool FEModel::idExist<Frame>(const Id& id) const{
			return m_registorFrame.isRegisteredId(id);
		}


		template< >
		bool FEModel::idExist<GroupNode>(const Id& id) const{
			return (m_registorGroup.isRegisteredId(id) && m_gnodes.isValidId(id));
		}

		template< >
		bool FEModel::idExist<GroupElements1D>(const Id& id) const{
			return (m_registorGroup.isRegisteredId(id) && m_gelem1d.isValidId(id));
		}

		template< >
		bool FEModel::idExist<GroupElements2D>(const Id& id) const{
			return (m_registorGroup.isRegisteredId(id) && m_gelem2d.isValidId(id));
		}

		template< >
		bool FEModel::idExist<GroupElements3D>(const Id& id) const{
			return (m_registorGroup.isRegisteredId(id) && m_gelem3d.isValidId(id));
		}

		template< >
		bool FEModel::idExist<GroupGroups>(const Id& id) const{
			return (m_registorGroup.isRegisteredId(id) && m_ggroup.isValidId(id));
		}

		template< >
		bool FEModel::idExist<FEModelParameter>(const Id& id) const{
			return m_registorModelparameter.isRegisteredId(id);
		}

		template<>
		std::string FEModel::infoId<Node>(const Id& id) const{
			return m_registorNode.infoId(id);
		};

		template< >
		std::string FEModel::infoId<Element1D>(const Id& id) const{
			return m_registorElement1D.infoId(id);
		}

		template< >
		std::string FEModel::infoId<Element2D>(const Id& id) const{
			return m_registorElement2D.infoId(id);
		}

		template< >
		std::string FEModel::infoId<Element3D>(const Id& id) const{
			return m_registorElement3D.infoId(id);
		}

		template< >
		std::string FEModel::infoId<Frame>(const Id& id) const{
			return m_registorFrame.infoId(id);
		}


		template< >
		std::string FEModel::infoId<GroupNode>(const Id& id) const{
			return m_registorGroup.infoId(id);
		}

		template< >
		std::string FEModel::infoId<GroupElements1D>(const Id& id) const{
			return m_registorGroup.infoId(id);
		}

		template< >
		std::string FEModel::infoId<GroupElements2D>(const Id& id) const{
			return m_registorGroup.infoId(id);
		}

		template< >
		std::string FEModel::infoId<GroupElements3D>(const Id& id) const{
			return m_registorGroup.infoId(id);
		}

		template< >
		std::string FEModel::infoId<GroupGroups>(const Id& id) const{
			return m_registorGroup.infoId(id);
		}

		template< >
		std::string FEModel::infoId<FEModelParameter>(const Id& id) const{
			return m_registorModelparameter.infoId(id);
		}

		template<>
		void FEModel::deleteComponent<Node>(const Id& id) {
			m_nodes.delEntity(id);
			m_registorNode.unregisteredId(id);
		};

		template< >
		void FEModel::deleteComponent<Element1D>(const Id& id) {
			m_elem1D.delEntity(id);
			m_registorElement1D.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<Element2D>(const Id& id) {
			m_elem2D.delEntity(id);
			m_registorElement2D.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<Element3D>(const Id& id) {
			m_elem3D.delEntity(id);
			m_registorElement3D.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<Frame>(const Id& id) {
			m_frames.delEntity(id);
			m_registorFrame.unregisteredId(id);
		}


		template< >
		void FEModel::deleteComponent<GroupNode>(const Id& id) {
			m_gnodes.delEntity(id);
			m_registorGroup.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<GroupElements1D>(const Id& id) {
			m_gelem1d.delEntity(id);
			m_registorGroup.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<GroupElements2D>(const Id& id) {
			m_gelem2d.delEntity(id);
			m_registorGroup.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<GroupElements3D>(const Id& id) {
			m_gelem3d.delEntity(id);
			m_registorGroup.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<GroupGroups>(const Id& id) {
			m_ggroup.delEntity(id);
			m_registorGroup.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<FEModelParameter>(const Id& id) {
			m_parameters.delEntity(id);
			m_registorModelparameter.unregisteredId(id);
		}

		template<>
		bool FEModel::getCorrespondingId<Node>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorNode.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorNode.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		};

		template< >
		bool FEModel::getCorrespondingId<Element1D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorElement1D.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorElement1D.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		template< >
		bool FEModel::getCorrespondingId<Element2D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorElement2D.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorElement2D.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		template< >
		bool FEModel::getCorrespondingId<Element3D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorElement3D.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorElement3D.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		template< >
		bool FEModel::getCorrespondingId<Frame>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorFrame.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorFrame.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}


		template< >
		bool FEModel::getCorrespondingId<GroupNode>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorGroup.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		template< >
		bool FEModel::getCorrespondingId<GroupElements1D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorGroup.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		template< >
		bool FEModel::getCorrespondingId<GroupElements2D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorGroup.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		template< >
		bool FEModel::getCorrespondingId<GroupElements3D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorGroup.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		template< >
		bool FEModel::getCorrespondingId<GroupGroups>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorGroup.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		template< >
		bool FEModel::getCorrespondingId<GroupId>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorGroup.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		template< >
		bool FEModel::getCorrespondingId<FEModelParameter>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorModelparameter.isRegisteredIdFormat(key, id, idstr)) {
				idcomp = m_registorModelparameter.getIdfromIdFormat(key, id, idstr);
				return true;
			}
			else return false;
		}

		Frame const& FEModel::getFrame(const Id& id) const {
			return *m_frames.getEntity(id);
		}

		//Frame& FEModel::getFrame(const Id& id) {
		//	return *m_frames.getEntity(id);
		//}

		GroupNode const& FEModel::getGroupNode(const Id& id) const {
			return *m_gnodes.getEntity(id);
		}

		//GroupNode& FEModel::getGroupNode(const Id& id) {
		//	return *m_gnodes.getEntity(id);
		//}

		GroupElements1D const& FEModel::getGroupElements1D(const Id& id) const {
			return *m_gelem1d.getEntity(id);
		}

		//GroupElements1D& FEModel::getGroupElements1D(const Id& id) {
		//	return *m_gelem1d.getEntity(id);
		//}

		GroupElements2D const& FEModel::getGroupElements2D(const Id& id) const {
			return *m_gelem2d.getEntity(id);
		}

		GroupElements2D& FEModel::getGroupElements2D(const Id& id) {
			return *m_gelem2d.getEntity(id);
		}

		GroupElements3D const& FEModel::getGroupElements3D(const Id& id) const {
			return *m_gelem3d.getEntity(id);
		}

		//GroupElements3D& FEModel::getGroupElements3D(const Id& id) {
		//	return *m_gelem3d.getEntity(id);
		//}

		GroupGroups const& FEModel::getGroupGroups(const Id& id) const {
			return *m_ggroup.getEntity(id);
		}

		//GroupGroups& FEModel::getGroupGroups(const Id& id) {
		//	return *m_ggroup.getEntity(id);
		//}

		void FEModel::setParametersValue(const Id& id, std::string const& name, std::vector<double>const& value) {
			m_parameters.setValue(id, name, value);
		}
		
		
		FEModelParameter const& FEModel::getFEModelParameter(const Id& id) const {
			return *m_parameters.getEntity(id);
		}

		//FEModelParameter& FEModel::getFEModelParameter(const Id& id) {
		//	return *m_parameters.getEntity(id);
		//}


		Node const& FEModel::getNode(const Id& id) const {
			return *m_nodes.getEntity(id);
		}
		Node& FEModel::getNode(const Id& id){
			return *m_nodes.getEntity(id);
		}



		Element1D const& FEModel::getElement1D(const Id& id) const {
			return *m_elem1D.getEntity(id);
		}

		Element2D const& FEModel::getElement2D(const Id& id) const {
			return *m_elem2D.getEntity(id);
		}


		Element3D const& FEModel::getElement3D(const Id& id) const {
			return *m_elem3D.getEntity(id);
		}


		template<>
		Node* FEModel::get<Node>( const Id& id) {
			return m_nodes.getEntity( id);
		};

		template<>
		const Node* FEModel::get<Node>( const Id& id) const{
			return m_nodes.getEntity( id);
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

		template< >
		Element3D* FEModel::get<Element3D>( const Id& id) {
			return m_elem3D.getEntity( id);
		}

		template< >
		const Element3D* FEModel::get<Element3D>( const Id& id) const {
			return m_elem3D.getEntity( id);
		}



		template< >
		Frame* FEModel::get<Frame>( const Id& id) {
			return m_frames.getEntity( id);
		}


		template< >
		const Frame* FEModel::get<Frame>( const Id& id) const {
			return m_frames.getEntity( id);
		}



        Id FEModel::getMaxNodeId(){
            return m_nodes.getMaxId();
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
		FEModelParameter* FEModel::get<FEModelParameter>( const Id& id) {
			return m_parameters.getEntity( id);
		}

		template< >
		const FEModelParameter* FEModel::get<FEModelParameter>( const Id& id) const {
			return m_parameters.getEntity( id);
		}


		//template< >
		//GroupNode* FEModel::get<GroupNode>( const std::string& key, const Id& id, const std::string& idstr) {
		//	if (idExist<GroupNode>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat( key, id, idstr);
		//		return get<GroupNode>( idcur);
		//	}
		//	else return nullptr;	
		//}

		//template< >
		//const GroupNode* FEModel::get<GroupNode>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (idExist<GroupNode>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return get<GroupNode>( idcur);
		//	}
		//	else return nullptr;	
		//}

		//template< >
		//GroupElements1D* FEModel::get<GroupElements1D>( const std::string& key, const Id& id, const std::string& idstr) {
		//	if (idExist<GroupElements1D>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return get<GroupElements1D>( idcur);
		//	}
		//	else return nullptr;	
		//}

		//template< >
		//const GroupElements1D* FEModel::get<GroupElements1D>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (idExist<GroupElements1D>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return get<GroupElements1D>( idcur);
		//	}
		//	else return nullptr;	
		//}

		//template< >
		//GroupElements2D* FEModel::get<GroupElements2D>( const std::string& key, const Id& id, const std::string& idstr) {
		//	if (idExist<GroupElements2D>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return get<GroupElements2D>( idcur);
		//	}
		//	else return nullptr;	
		//}

		//template< >
		//const GroupElements2D* FEModel::get<GroupElements2D>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (idExist<GroupElements2D>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return get<GroupElements2D>( idcur);
		//	}
		//	else return nullptr;	
		//}


		//template< >
		//GroupElements3D* FEModel::get<GroupElements3D>( const std::string& key, const Id& id, const std::string& idstr) {
		//	if (idExist<GroupElements3D>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return get<GroupElements3D>( idcur);
		//	}
		//	else return nullptr;	
		//}

		//template< >
		//const GroupElements3D* FEModel::get<GroupElements3D>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (idExist<GroupElements3D>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return get<GroupElements3D>( idcur);
		//	}
		//	else return nullptr;	
		//}

		//template< >
		//GroupGroups* FEModel::get<GroupGroups>( const std::string& key, const Id& id, const std::string& idstr) {
		//	if (idExist<GroupGroups>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return get<GroupGroups>( idcur);
		//	}
		//	else return nullptr;	
		//}

		//template< >
		//const GroupGroups* FEModel::get<GroupGroups>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (idExist<GroupGroups>( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return get<GroupGroups>( idcur);
		//	}
		//	else return nullptr;	
		//}

		//template< >
		//bool FEModel::idExist<Node>( const Id& id) const {
		//	return !m_nodes.isValidId( id);
		//}

		//template< >
		//bool FEModel::idExist<Element1D>( const Id& id) const {
		//	return !m_elem1D.isValidId( id);
		//}

		//template< >
		//bool FEModel::idExist<Element2D>( const Id& id) const {
		//	return !m_elem2D.isValidId( id);
		//}

		//template< >
		//bool FEModel::idExist<Element3D>( const Id& id) const {
		//	return !m_elem3D.isValidId( id);
		//}

		//template< >
		//bool FEModel::idExist<Frame>( const Id& id) const {
		//	return !m_frames.isValidId( id);
		//}


		//template< >
		//bool FEModel::idExist<GroupNode>( const Id& id) const {
		//	return !m_gnodes.isValidId( id);
		//}

		//template< >
		//bool FEModel::idExist<GroupElements1D>( const Id& id) const {
		//	return !m_gelem1d.isValidId( id);
		//}

		//template< >
		//bool FEModel::idExist<GroupElements2D>( const Id& id) const {
		//	return !m_gelem2d.isValidId( id);
		//}

		//template< >
		//bool FEModel::idExist<GroupElements3D>( const Id& id) const {
		//	return !m_gelem3d.isValidId( id);
		//}

		//template< >
		//bool FEModel::idExist<GroupGroups>( const Id& id) const {
		//	return !m_ggroup.isValidId( id);
		//}

		//template< >
		//bool FEModel::idExist<FEModelParameter>( const Id& id) const {
		//	return !m_parameters.isValidId( id);
		//}


		//template< >
		//bool FEModel::idExist<GroupNode>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (m_registorGroup.isRegisteredIdFormat( key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return idExist<GroupNode>( idcur);
		//	}
		//	else return false;
		//}

		//template< >
		//bool FEModel::idExist<GroupElements1D>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return idExist<GroupElements1D>( idcur);
		//	}
		//	else return false;
		//}

		//template< >
		//bool FEModel::idExist<GroupElements2D>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return idExist<GroupElements2D>( idcur);
		//	}
		//	else return false;
		//}

		//template< >
		//bool FEModel::idExist<GroupElements3D>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return idExist<GroupElements3D>( idcur);
		//	}
		//	else return false;
		//}

		//template< >
		//bool FEModel::idExist<GroupGroups>( const std::string& key, const Id& id, const std::string& idstr) const {
		//	if (m_registorGroup.isRegisteredIdFormat(key, id, idstr)) {
		//		Id idcur = m_registorGroup.getIdfromIdFormat(key, id, idstr);
		//		return idExist<GroupGroups>( idcur);
		//	}
		//	else return false;
		//}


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

			// vector of id without env model
			VId vid=getListNid();
			// id conversion node
			element = model.NewElement("conversionIdNode");
			m_registorNode.serializeIdXml( element, vid);
			xmlPiper->InsertEndChild(element);
			// id conversion e3D
			vid = m_elem3D.listId();
			element = model.NewElement("conversionIdElement3D");
			m_registorElement3D.serializeIdXml(element, vid);
			xmlPiper->InsertEndChild(element);
			// id conversion e2D
			vid = m_elem2D.listId();
			element = model.NewElement("conversionIdElement2D");
			m_registorElement2D.serializeIdXml(element, vid);
			xmlPiper->InsertEndChild(element);
			// id conversion e1D
			vid = m_elem1D.listId();
			element = model.NewElement("conversionIdElement1D");
			m_registorElement1D.serializeIdXml(element, vid);
			xmlPiper->InsertEndChild(element);
			// id conversion group
			element = model.NewElement("conversionIdGroup");
			m_registorGroup.serializeIdXml(element);
			xmlPiper->InsertEndChild(element);
			// id parameters
			element = model.NewElement("conversionIdParameters");
			m_registorModelparameter.serializeIdXml(element);
			xmlPiper->InsertEndChild(element);
			// id frames
			element = model.NewElement("conversionIdFrames");
			m_registorFrame.serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			//
			model.SaveFile(filemetadata.c_str());

		}

		void FEModel::readModel(const std::string& file) {
			// clear data structure before reading
			//clear();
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
				GroupNode* g = new GroupNode(element);
				m_gnodes.setEntity( g);
				element = element->NextSiblingElement("GroupNode");
			}
			//GroupElements3D
			element = model.FirstChildElement("piper")->FirstChildElement("GroupElements3D");
			while(element!=nullptr) {
				GroupElements3D* g = new GroupElements3D(element);
				m_gelem3d.setEntity( g);
				element = element->NextSiblingElement("GroupElements3D");
			}
			//GroupElements2D
			element = model.FirstChildElement("piper")->FirstChildElement("GroupElements2D");
			while(element!=nullptr) {
				GroupElements2D* g = new GroupElements2D(element);
				m_gelem2d.setEntity( g);
				element = element->NextSiblingElement("GroupElements2D");
			}
			//GroupElements1D
			element = model.FirstChildElement("piper")->FirstChildElement("GroupElements1D");
			while(element!=nullptr) {
				GroupElements1D* g = new GroupElements1D(element);
				m_gelem1d.setEntity( g);
				element = element->NextSiblingElement("GroupElements1D");
			}
			//GroupGroups
			element = model.FirstChildElement("piper")->FirstChildElement("GroupGroups");
			while(element!=nullptr) {
				GroupGroups* g = new GroupGroups(element);
				m_ggroup.setEntity( g);
				element = element->NextSiblingElement("GroupGroups");
			}
			//parameters
			element = model.FirstChildElement("piper")->FirstChildElement("ModelParameters");
			while(element!=nullptr) {
				FEModelParameter* p = new FEModelParameter(element);
				m_parameters.setEntity( p);
				element = element->NextSiblingElement("ModelParameters");
			}

			//frames
			element = model.FirstChildElement("piper")->FirstChildElement("Frames");
			while(element!=nullptr) {
				Frame* p = new Frame( element);
				m_frames.setEntity( p);
				element = element->NextSiblingElement("Frames");
			}

			// id conversion node
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdNode");
			if(element!=nullptr)
				m_registorNode.parseIdXml( element);

			// id conversion e3D
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdElement3D");
			if(element!=nullptr)
				m_registorElement3D.parseIdXml(element);

			// id conversion e2D
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdElement2D");
			if(element!=nullptr)
				m_registorElement2D.parseIdXml(element);

			// id conversion e1D
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdElement1D");
			if(element!=nullptr)
				m_registorElement1D.parseIdXml(element);

			// id conversion group
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdGroup");
			if(element!=nullptr)
				m_registorGroup.parseIdXml(element);

			// id conversion frames
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdFrames");
			if(element!=nullptr)
				m_registorFrame.parseIdXml(element);

			// id conversion parameters
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdParameters");
			if(element!=nullptr)
				m_registorModelparameter.parseIdXml(element);
		}

		//template< >
		//GroupGroups FEModel::getGroups<GroupNode>( const FEModel::SId& id) const {
		//	GroupGroups gg;
		//	for(SId::const_iterator it=id.begin(); it!=id.end(); ++it) {
		//		gg.addInGroup( *it);
		//	}
		//	return gg;
		//}

		//template< >
		//GroupGroups FEModel::getGroups<GroupElements1D>( const FEModel::SId& id) const {
		//	GroupGroups gg;
		//	for(SId::const_iterator it=id.begin(); it!=id.end(); ++it) {
		//		gg.addInGroup( *it);
		//	}
		//	return gg;
		//}

		//template< >
		//GroupGroups FEModel::getGroups<GroupElements2D>( const FEModel::SId& id) const {
		//	GroupGroups gg;
		//	for(SId::const_iterator it=id.begin(); it!=id.end(); ++it) {
		//		gg.addInGroup( *it);
		//	}
		//	return gg;
		//}

		//template< >
		//GroupGroups FEModel::getGroups<GroupElements3D>( const FEModel::SId& id) const {
		//	GroupGroups gg;
		//	for(SId::const_iterator it=id.begin(); it!=id.end(); ++it) {
		//		gg.addInGroup( *it);
		//	}
		//	return gg;
		//}


		Eigen::Quaternion<double> FEModel::getFrameOrientation( const Id& id) const {
			Eigen::Quaternion<double> q(1.0, 0.0, 0.0, 0.0);
			const Frame& fr= getFrame( id);
			if (fr.isCompletelyDefined()) {
				Coord o= getNode( fr.getOriginId()).get();
				Coord f= getNode( fr.getFirstDirectionId()).get();
				Coord p= getNode( fr.getPlaneId()).get();
				fr.getQuatOrientation( o, f, p, fr.getFirstDirection(), fr.getSecondDirection(), q);
			}
			return q;
		}

		const Coord& FEModel::getFrameOrigin( const Id& id) const {
			return getNode( getFrame( id).getOriginId()).get();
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
			//unregister groups
			m_registorGroup.unregisteredId(idgrouptoerase);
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

		VId FEModel::freenodes() const {
			VId freenodevid;
			VId nodevid = m_nodes.listId();
			VId elemnodevid;
			for (Elements1D::const_iterator it=m_elem1D.begin(); it!=m_elem1D.end(); ++it) {
				std::copy(m_elem1D.curDef( it)->get().begin(), m_elem1D.curDef( it)->get().end(), std::back_inserter(elemnodevid));
			}
			for (Elements2D::const_iterator it=m_elem2D.begin(); it!=m_elem2D.end(); ++it) {
				std::copy(m_elem2D.curDef( it)->get().begin(), m_elem2D.curDef( it)->get().end(), std::back_inserter(elemnodevid));
			}
			for (Elements3D::const_iterator it=m_elem3D.begin(); it!=m_elem3D.end(); ++it) {
				std::copy(m_elem3D.curDef( it)->get().begin(), m_elem3D.curDef( it)->get().end(), std::back_inserter(elemnodevid));
			}
			VId::iterator it;
			std::sort(nodevid.begin(), nodevid.end());
			it = std::unique(nodevid.begin(), nodevid.end());
			nodevid.resize( std::distance(nodevid.begin(),it) );
			//
			std::sort(elemnodevid.begin(), elemnodevid.end());
			it = std::unique (elemnodevid.begin(), elemnodevid.end());
			elemnodevid.resize( std::distance(elemnodevid.begin(),it) );
			std::set_difference( nodevid.begin(), nodevid.end(), elemnodevid.begin(), elemnodevid.end(), std::back_inserter(freenodevid));
			//
			return freenodevid;
		}

	}
}
