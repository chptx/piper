#include "FEModel.h"


//#include "ModelWriter.h"
//#include "ModelReader.h"
#include "Metadata.h"
#include "ParserModelFile.h"
#include "types.h"
#include "MeshLoaderVTK.h"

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
				int count=0;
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
			m_registorGroupNode.clear();
			m_registorGroupE1D.clear();
			m_registorGroupE2D.clear();
			m_registorGroupE3D.clear();
			m_registorGroupGroup.clear();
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

		void FEModel::parse(parser::ParserModelFile* p, const std::string filename, bool whole) {
			p->doParsing( this, filename, whole);
		}

		void FEModel::update(const Metadata& metadata, const std::string& targetdirectory) {
			std::vector<std::string> msg;
			update( metadata, targetdirectory, msg);
		}

		void FEModel::update(const Metadata& metadata, const std::string& targetdirectory, vector<string> const& msg) {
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
				if ((*it)->isCompletelyDefined()) {
					Id id = (*it)->getFirstDirectionId();
					//Id curid=it->first;
					//IdFormat idf=Frame::getIdFormat( curid);
					//std::cout << "Frame  : " << curid << " - " << idf.m_id().m_id() << std::endl;
					if ( std::find(freenodevid.begin(), freenodevid.end(), id)!=freenodevid.end() ) {
						Coord org = m_nodes.getEntity((*it)->getOriginId())->get();
						Coord coord = m_nodes.getEntity( id)->get();
						Coord newcoord = m_frames.curDef( it)->normFirstDirection( org, coord, norm);
						m_nodes.getEntity( id)->setCoord( newcoord);
						//debug cout
						//std::cout << " free node : " << Node::getIdFormat( id).m_id().m_id() << " in 1 direction" <<std::endl;
						//coord[0] << "," << coord[1] << "," <<coord[2] << " - " << newcoord[0] << "," << newcoord[1] << "," <<newcoord[2] <<std::endl;
					}
					id = (*it)->getPlaneId();
					if ( std::find(freenodevid.begin(), freenodevid.end(), id)!=freenodevid.end() ) {
						Coord org = m_nodes.getEntity((*it)->getOriginId())->get();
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
				if ((*it)->isNormalizedFirstDirection()) {
					Coord org = m_nodes.getEntity((*it)->getOriginId())->get();
					Coord coord = m_nodes.getEntity((*it)->getFirstDirectionId())->get();
					double normd = (*it)->getNormFirstDirection();
					Eigen::Vector3d v1= coord - org;
					v1.normalize();
					Coord newcoord = org + v1*normd;
					m_nodes.getEntity((*it)->getFirstDirectionId())->setCoord(newcoord);
				}
				if ((*it)->isNormalizedSecondDirection()) {
					Coord org = m_nodes.getEntity((*it)->getOriginId())->get();
					Coord coord = m_nodes.getEntity((*it)->getPlaneId())->get();
					double normd = (*it)->getNormSecondDirection();
					Eigen::Vector3d v1= coord - org;
					v1.normalize();
					Coord newcoord = org + v1*normd;
					m_nodes.getEntity((*it)->getPlaneId())->setCoord(newcoord);
				}
			}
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
			setComponent( &m_gnodes, gnode);
		}

		template< >
		void FEModel::set<GroupElements1D>( GroupElements1D* gelem) {
			setComponent( &m_gelem1d, gelem);
		}

		template< >
		void FEModel::set<GroupElements2D>( GroupElements2D* gelem) {
			setComponent( &m_gelem2d, gelem);
		}

		template< >
		void FEModel::set<GroupElements3D>( GroupElements3D* gelem) {
			setComponent( &m_gelem3d, gelem);
		}

		template< >
		void FEModel::set<GroupGroups>( GroupGroups* ggroup) {
			setComponent( &m_ggroup, ggroup);
		}

		template< >
		void FEModel::set<FEModelParameter>( FEModelParameter* param) {
			setComponent( &m_parameters, param);
		}


		template<>
		void FEModel::registerComponent<Node>(Node* node, const std::string& key, const int& id, const std::string& idstr) {
			m_registorNode.registerId(node, key, id, idstr);
			set(node);
		};

		template<>
		void FEModel::registerComponent<Element3D>(Element3D* elem3D, const std::string& key, const int& id, const std::string& idstr) {
			m_registorElement3D.registerId(elem3D, key, id, idstr);
			set(elem3D);
		};

		template<>
		void FEModel::registerComponent<Element2D>(Element2D* elem2D, const std::string& key, const int& id, const std::string& idstr) {
			m_registorElement2D.registerId(elem2D, key, id, idstr);
			set(elem2D);
		};

		template<>
		void FEModel::registerComponent<Element1D>(Element1D* elem1D, const std::string& key, const int& id, const std::string& idstr) {
			m_registorElement1D.registerId(elem1D, key, id, idstr);
			set(elem1D);
		};

		template<>
		void FEModel::registerComponent<Frame>(Frame* frame, const std::string& key, const int& id, const std::string& idstr) {
			m_registorFrame.registerId(frame, key, id, idstr);
			set(frame);
		}

		template<>
		void FEModel::registerComponent<GroupNode>(GroupNode* gnode, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroupNode.registerId(gnode, key, id, idstr);
			set(gnode);
		}

		template<>
		void FEModel::registerComponent<GroupElements1D>(GroupElements1D* gelem, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroupE1D.registerId(gelem, key, id, idstr);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupElements2D>(GroupElements2D* gelem, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroupE2D.registerId(gelem, key, id, idstr);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupElements3D>(GroupElements3D* gelem, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroupE3D.registerId(gelem, key, id, idstr);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupGroups>(GroupGroups* gelem, const std::string& key, const int& id, const std::string& idstr) {
			m_registorGroupGroup.registerId(gelem, key, id, idstr);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<FEModelParameter>(FEModelParameter* param, const std::string& key, const int& id, const std::string& idstr) {
			m_registorModelparameter.registerId(param, key, id, idstr);
			set(param);
		}

		template<>
		void FEModel::registerComponent<Node>(Node* node, const std::string& key) {
			m_registorNode.registerId(node, key);
			set(node);
		};

		template<>
		void FEModel::registerComponent<Element3D>(Element3D* elem3D, const std::string& key) {
			m_registorElement3D.registerId(elem3D, key);
			set(elem3D);
		};

		template<>
		void FEModel::registerComponent<Element2D>(Element2D* elem2D, const std::string& key) {
			m_registorElement2D.registerId(elem2D, key);
			set(elem2D);
		};

		template<>
		void FEModel::registerComponent<Element1D>(Element1D* elem1D, const std::string& key) {
			m_registorElement1D.registerId(elem1D, key);
			set(elem1D);
		};

		template<>
		void FEModel::registerComponent<Frame>(Frame* frame, const std::string& key) {
			m_registorFrame.registerId(frame, key);
			set(frame);
		}

		template<>
		void FEModel::registerComponent<GroupNode>(GroupNode* gnode, const std::string& key) {
			m_registorGroupNode.registerId(gnode, key);
			set(gnode);
		}

		template<>
		void FEModel::registerComponent<GroupElements1D>(GroupElements1D* gelem, const std::string& key) {
			m_registorGroupE1D.registerId(gelem, key);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupElements2D>(GroupElements2D* gelem, const std::string& key) {
			m_registorGroupE2D.registerId(gelem, key);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupElements3D>(GroupElements3D* gelem, const std::string& key) {
			m_registorGroupE3D.registerId(gelem, key);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<GroupGroups>(GroupGroups* gelem, const std::string& key) {
			m_registorGroupGroup.registerId(gelem, key);
			set(gelem);
		}

		template<>
		void FEModel::registerComponent<FEModelParameter>(FEModelParameter* param, const std::string& key) {
			m_registorModelparameter.registerId(param, key);
			set(param);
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
			return m_registorGroupNode.infoId(id);
		}

		template< >
		std::string FEModel::infoId<GroupElements1D>(const Id& id) const{
			return m_registorGroupE1D.infoId(id);
		}

		template< >
		std::string FEModel::infoId<GroupElements2D>(const Id& id) const{
			return m_registorGroupE2D.infoId(id);
		}

		template< >
		std::string FEModel::infoId<GroupElements3D>(const Id& id) const{
			return m_registorGroupE3D.infoId(id);
		}

		template< >
		std::string FEModel::infoId<GroupGroups>(const Id& id) const{
			return m_registorGroupGroup.infoId(id);
		}

		template< >
		std::string FEModel::infoId<FEModelParameter>(const Id& id) const{
			return m_registorModelparameter.infoId(id);
		}

        template<>
        void FEModel::getInfoId<Node>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            m_registorNode.getId_FE(idpiper, key, id, idstr);
        };

        template< >
        void FEModel::getInfoId<Element1D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            return m_registorElement1D.getId_FE(idpiper, key, id, idstr);
        }

        template< >
        void FEModel::getInfoId<Element2D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            return m_registorElement2D.getId_FE(idpiper, key, id, idstr);
        }

        template< >
        void FEModel::getInfoId<Element3D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            return m_registorElement3D.getId_FE(idpiper, key, id, idstr);
        }

        template< >
        void FEModel::getInfoId<Frame>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            m_registorFrame.getId_FE(idpiper, key, id, idstr);
        }


        template< >
        void FEModel::getInfoId<GroupNode>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            m_registorGroupNode.getId_FE(idpiper, key, id, idstr);
        }

        template< >
        void FEModel::getInfoId<GroupElements1D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            m_registorGroupE1D.getId_FE(idpiper, key, id, idstr);
        }

        template< >
        void FEModel::getInfoId<GroupElements2D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            m_registorGroupE2D.getId_FE(idpiper, key, id, idstr);
        }

        template< >
        void FEModel::getInfoId<GroupElements3D>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            m_registorGroupE3D.getId_FE(idpiper, key, id, idstr);
        }

        template< >
        void FEModel::getInfoId<GroupGroups>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            m_registorGroupGroup.getId_FE(idpiper, key, id, idstr);
        }

        template< >
        void FEModel::getInfoId<FEModelParameter>(const Id& idpiper, std::string& key, Id& id, std::string& idstr) const{
            m_registorModelparameter.getId_FE(idpiper, key, id, idstr);
        }
        
        
        template<>
		void FEModel::deleteComponent<Node>(const Id& id) {
			delNode(id);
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
			m_registorGroupNode.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<GroupElements1D>(const Id& id) {
			m_gelem1d.delEntity(id);
			m_registorGroupE1D.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<GroupElements2D>(const Id& id) {
			m_gelem2d.delEntity(id);
			m_registorGroupE2D.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<GroupElements3D>(const Id& id) {
			m_gelem3d.delEntity(id);
			m_registorGroupE3D.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<GroupGroups>(const Id& id) {
			m_ggroup.delEntity(id);
			m_registorGroupGroup.unregisteredId(id);
		}

		template< >
		void FEModel::deleteComponent<FEModelParameter>(const Id& id) {
			m_parameters.delEntity(id);
			m_registorModelparameter.unregisteredId(id);
		}

		template<>
		bool FEModel::getCorrespondingId<Node>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorNode.getIdfromIdFormat(idcomp, key, id, idstr);
		}

		template< >
		bool FEModel::getCorrespondingId<Element1D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorElement1D.getIdfromIdFormat(idcomp, key, id, idstr);
		}

		template< >
		bool FEModel::getCorrespondingId<Element2D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorElement2D.getIdfromIdFormat(idcomp, key, id, idstr);

		}

		template< >
		bool FEModel::getCorrespondingId<Element3D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorElement3D.getIdfromIdFormat(idcomp, key, id, idstr);

		}

		template< >
		bool FEModel::getCorrespondingId<Frame>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorFrame.getIdfromIdFormat(idcomp, key, id, idstr);
		}


		template< >
		bool FEModel::getCorrespondingId<GroupNode>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorGroupNode.getIdfromIdFormat(idcomp, key, id, idstr);
		}

		template< >
		bool FEModel::getCorrespondingId<GroupElements1D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorGroupE1D.getIdfromIdFormat(idcomp, key, id, idstr);
		}

		template< >
		bool FEModel::getCorrespondingId<GroupElements2D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorGroupE2D.getIdfromIdFormat(idcomp, key, id, idstr);
		}

		template< >
		bool FEModel::getCorrespondingId<GroupElements3D>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorGroupE3D.getIdfromIdFormat(idcomp, key, id, idstr);
		}

		template< >
		bool FEModel::getCorrespondingId<GroupGroups>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorGroupGroup.getIdfromIdFormat(idcomp, key, id, idstr);
		}

		template< >
		bool FEModel::getCorrespondingId<Group>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			if (m_registorGroupNode.getIdfromIdFormat(idcomp, key, id, idstr))
				return true;
			else if (m_registorGroupE1D.getIdfromIdFormat(idcomp, key, id, idstr))
				return true;
			else if (m_registorGroupE2D.getIdfromIdFormat(idcomp, key, id, idstr))
				return true;
			else if (m_registorGroupE3D.getIdfromIdFormat(idcomp, key, id, idstr))
				return true;
			else if (m_registorGroupGroup.getIdfromIdFormat(idcomp, key, id, idstr))
				return true;
			return false;
		}

		template< >
		bool FEModel::getCorrespondingId<FEModelParameter>(Id& idcomp, const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorModelparameter.getIdfromIdFormat(idcomp, key, id, idstr);
		}


		Frame const& FEModel::getFrame(const Id& id) const {
			return *m_frames.getEntity(id);
		}

		GroupNode const& FEModel::getGroupNode(const Id& id) const {
			return *m_gnodes.getEntity(id);
		}

		GroupElements1D const& FEModel::getGroupElements1D(const Id& id) const {
			return *m_gelem1d.getEntity(id);
		}

		GroupElements2D const& FEModel::getGroupElements2D(const Id& id) const {
			return *m_gelem2d.getEntity(id);
		}

		GroupElements2D& FEModel::getGroupElements2D(const Id& id) {
			return *m_gelem2d.getEntity(id);
		}

		GroupElements3D const& FEModel::getGroupElements3D(const Id& id) const {
			return *m_gelem3d.getEntity(id);
		}

		GroupGroups const& FEModel::getGroupGroups(const Id& id) const {
			return *m_ggroup.getEntity(id);
		}

		void FEModel::setParametersValue(const Id& id, std::string const& name, std::vector<double>const& value) {
			m_parameters.setValue(id, name, value);
		}
		
		
		FEModelParameter const& FEModel::getFEModelParameter(const Id& id) const {
			return *m_parameters.getEntity(id);
		}

		Node const& FEModel::getNode(const Id& id) const {
			return *m_nodes.getEntity(id);
		}
		Node& FEModel::getNode(const Id& id){
			return *m_nodes.getEntity(id);
		}

        bool FEModel::hasNode(const Id& id) const{
            return (m_nodes.getEntity(id) != NULL);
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

		void FEModel::writeModel(const std::string& filemesh) {
			// write mesh
			//setMeshDef_INDEX();
			//modelwriter->write( filemesh, this);
			//setMeshDef_NID();
            vtkUnstructuredGridPIPER vtkMesh(*this);
            vtkMesh.write(filemesh);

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

			// id conversion node
			element = model.NewElement("conversionIdNode");
			m_registorNode.serializeIdXml( element);
			xmlPiper->InsertEndChild(element);
			// id conversion e3D
	    	element = model.NewElement("conversionIdElement3D");
			m_registorElement3D.serializeIdXml(element);
			xmlPiper->InsertEndChild(element);
			// id conversion e2D
			element = model.NewElement("conversionIdElement2D");
			m_registorElement2D.serializeIdXml(element);
			xmlPiper->InsertEndChild(element);
			// id conversion e1D
			element = model.NewElement("conversionIdElement1D");
			m_registorElement1D.serializeIdXml(element);
			xmlPiper->InsertEndChild(element);
			// id conversion group
			element = model.NewElement("conversionIdGroupNode");
			m_registorGroupNode.serializeIdXml(element);
			xmlPiper->InsertEndChild(element);
			// id conversion group
			element = model.NewElement("conversionIdGroupE1D");
			m_registorGroupE1D.serializeIdXml(element);
			xmlPiper->InsertEndChild(element);
			// id conversion group
			element = model.NewElement("conversionIdGroupE2D");
			m_registorGroupE2D.serializeIdXml(element);
			xmlPiper->InsertEndChild(element);
			// id conversion group
			element = model.NewElement("conversionIdGroupE3D");
			m_registorGroupE3D.serializeIdXml(element);
			xmlPiper->InsertEndChild(element);
			// id conversion group
			element = model.NewElement("conversionIdGroupGroup");
			m_registorGroupGroup.serializeIdXml(element);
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
			//modelreader->read( file, this);
            vtkUnstructuredGridPIPER vtkMesh(*this);
            vtkMesh.read(file);
            vtkMesh.updateFEmodelNode(*this);
            vtkMesh.updateFEmodelElement(*this);
		}

		void FEModel::readModelMetadata(const std::string& filemetadata) {
            m_isFEmodel = true;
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

			VId vid;
			std::vector<detail::IdFormat> vidf;
			std::vector<detail::IdFormat>::const_iterator itvidf;

			// id conversion node
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdNode");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorNode.parseIdXml(element, vid, vidf);	
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorNode.registerIdf(*itvidf, this->get<Node>(*itv));
					itvidf++;
				}
			}

			// id conversion e3D
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdElement3D");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorElement3D.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorElement3D.registerIdf(*itvidf, this->get<Element3D>(*itv));
					itvidf++;
				}
			}

			// id conversion e2D
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdElement2D");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorElement2D.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorElement2D.registerIdf(*itvidf, this->get<Element2D>(*itv));
					itvidf++;
				}
			}

			// id conversion e1D
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdElement1D");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorElement1D.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorElement1D.registerIdf(*itvidf, this->get<Element1D>(*itv));
					itvidf++;
				}
			}

			// id conversion group
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdGroupNode");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorGroupNode.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorGroupNode.registerIdf(*itvidf, this->get<GroupNode>(*itv));
					itvidf++;
				}
			}

			// id conversion group
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdGroupE1D");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorGroupE1D.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorGroupE1D.registerIdf(*itvidf, this->get<GroupElements1D>(*itv));
					itvidf++;
				}
			}

			// id conversion group
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdGroupE2D");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorGroupE2D.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorGroupE2D.registerIdf(*itvidf, this->get<GroupElements2D>(*itv));
					itvidf++;
				}
			}

			// id conversion group
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdGroupE3D");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorGroupE3D.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorGroupE3D.registerIdf(*itvidf, this->get<GroupElements3D>(*itv));
					itvidf++;
				}
			}

			// id conversion group
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdGroupGroup");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorGroupGroup.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorGroupGroup.registerIdf(*itvidf, this->get<GroupGroups>(*itv));
					itvidf++;
				}
			}

			// id conversion frames
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdFrames");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorFrame.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorFrame.registerIdf(*itvidf, this->get<Frame>(*itv));
					itvidf++;
				}
			}

			// id conversion parameters
			element = model.FirstChildElement("piper")->FirstChildElement("conversionIdParameters");
			if (element != nullptr) {
				vid.clear();
				vidf.clear();
				m_registorModelparameter.parseIdXml(element, vid, vidf);
				itvidf = vidf.begin();
				for (auto itv = vid.begin(); itv != vid.end(); ++itv) {
					m_registorModelparameter.registerIdf(*itvidf, this->get<FEModelParameter>(*itv));
					itvidf++;
				}
			}

		}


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
			vector<Id> idgrouptoerase, totalidgroup;
			//group Node
			for (auto itg = m_gnodes.begin(); itg != m_gnodes.end(); ++itg) {
				VId& vid = m_gnodes.curDef(itg)->get();
				std::sort(vid.begin(), vid.end());
				VId::iterator it = std::unique(vid.begin(), vid.end());
				vid.resize(std::distance(vid.begin(), it));
			}
			m_gnodes.delEmpty(idgrouptoerase);
			m_registorGroupNode.unregisteredId(idgrouptoerase);
			totalidgroup.insert(totalidgroup.end(), idgrouptoerase.begin(), idgrouptoerase.end());
			idgrouptoerase.clear();
			//group E1D
			for (auto itg = m_gelem1d.begin(); itg != m_gelem1d.end(); ++itg) {
				VId& vid = m_gelem1d.curDef(itg)->get();
				std::sort(vid.begin(), vid.end());
				VId::iterator it = std::unique(vid.begin(), vid.end());
				vid.resize(std::distance(vid.begin(), it));
			}
			m_gelem1d.delEmpty(idgrouptoerase);
			m_registorGroupE1D.unregisteredId(idgrouptoerase);
			totalidgroup.insert(totalidgroup.end(), idgrouptoerase.begin(), idgrouptoerase.end());
			idgrouptoerase.clear();
			//group E2D
			for (auto itg = m_gelem2d.begin(); itg != m_gelem2d.end(); ++itg) {
				VId& vid = m_gelem2d.curDef(itg)->get();
				std::sort(vid.begin(), vid.end());
				VId::iterator it = std::unique(vid.begin(), vid.end());
				vid.resize(std::distance(vid.begin(), it));
			}
			m_gelem2d.delEmpty(idgrouptoerase);
			m_registorGroupE2D.unregisteredId(idgrouptoerase);
			totalidgroup.insert(totalidgroup.end(), idgrouptoerase.begin(), idgrouptoerase.end());
			idgrouptoerase.clear();
			//group E3D
			for (auto itg = m_gelem3d.begin(); itg != m_gelem3d.end(); ++itg) {
				VId& vid = m_gelem3d.curDef(itg)->get();
				std::sort(vid.begin(), vid.end());
				VId::iterator it = std::unique(vid.begin(), vid.end());
				vid.resize(std::distance(vid.begin(), it));
			}
			m_gelem3d.delEmpty(idgrouptoerase);
			m_registorGroupE3D.unregisteredId(idgrouptoerase);
			totalidgroup.insert(totalidgroup.end(), idgrouptoerase.begin(), idgrouptoerase.end());
			idgrouptoerase.clear();
			// upadate group of groups
			std::sort(totalidgroup.begin(), totalidgroup.end());
			ContGroupGroups::iterator itg;
			for(itg=m_ggroup.begin(); itg!=m_ggroup.end(); ++itg) {
				VId& vid = m_ggroup.curDef( itg)->get();
				VId newvid;
				std::sort(vid.begin(), vid.end());
				VId::iterator it=std::unique(vid.begin(), vid.end());
				vid.resize(std::distance(vid.begin(), it));
				set_difference(vid.begin(), vid.end(), totalidgroup.begin(), totalidgroup.end(), std::back_inserter(newvid));
				m_ggroup.curDef( itg)->set( newvid);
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

		void FEModel::updateFEModelParameters(Metadata::HbmParameterCont const& hbmparameter) {
            for (Metadata::HbmParameterCont::const_iterator it = hbmparameter.begin(); it != hbmparameter.end(); ++it) {
                if (it->second.scaleFactor() != 1.0) {
					std::string cursource = it->second.source();
                    VId curFEparam = it->second.FEparameters;
					for (VId::const_iterator itt = curFEparam.begin(); itt != curFEparam.end(); ++itt) {
						std::vector<double> values = m_parameters.getEntity(*itt)->get(cursource);
						for (std::vector<double>::iterator itv = values.begin(); itv != values.end(); ++itv) {
                            *itv *= it->second.scaleFactor();
						}
						m_parameters.getEntity(*itt)->setValue(cursource, values);
					}
				}
			}
		}

		void FEModel::restoreFEModelParameters(Metadata::HbmParameterCont const& hbmparameter) {
            for (Metadata::HbmParameterCont::const_iterator it = hbmparameter.begin(); it != hbmparameter.end(); ++it) {
                if (it->second.scaleFactor() != 1.0) {
                    std::string cursource = it->second.source();
                    VId curFEparam = it->second.FEparameters;
                    for (VId::const_iterator itt = curFEparam.begin(); itt != curFEparam.end(); ++itt) {
                        std::vector<double> values = m_parameters.getEntity(*itt)->get(cursource);
                        for (std::vector<double>::iterator itv = values.begin(); itv != values.end(); ++itv) {
                            *itv /= it->second.scaleFactor();
                        }
                        m_parameters.getEntity(*itt)->setValue(cursource, values);
                    }
                }
            }
        }



		template<>
		Node* FEModel::get<Node>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorNode.get(key, id, idstr);
		};

		template<>
		const Node* FEModel::get<Node>(const std::string& key, const Id& id, const std::string& idstr) const{
			return m_registorNode.get(key, id, idstr);
		}

		template< >
		Element1D* FEModel::get<Element1D>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorElement1D.get(key, id, idstr);
		}

		template< >
		const Element1D* FEModel::get<Element1D>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorElement1D.get(key, id, idstr);
		}

		template< >
		Element2D* FEModel::get<Element2D>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorElement2D.get(key, id, idstr);
		}


		template< >
		const Element2D* FEModel::get<Element2D>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorElement2D.get(key, id, idstr);
		}

		template< >
		Element3D* FEModel::get<Element3D>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorElement3D.get(key, id, idstr);
		}

		template< >
		const Element3D* FEModel::get<Element3D>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorElement3D.get(key, id, idstr);
		}



		template< >
		Frame* FEModel::get<Frame>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorFrame.get(key, id, idstr);
		}


		template< >
		const Frame* FEModel::get<Frame>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorFrame.get(key, id, idstr);
		}


        template< >
        Group* FEModel::get<Group>(const std::string& key, const Id& id, const std::string& idstr) {
            Group* cur=m_registorGroupNode.get(key, id, idstr); 
            if (cur == nullptr)
                cur = m_registorGroupE1D.get(key, id, idstr);
            if (cur == nullptr)
                cur = m_registorGroupE2D.get(key, id, idstr);
            if (cur == nullptr)
                cur = m_registorGroupE3D.get(key, id, idstr);
            if (cur == nullptr)
                cur = m_registorGroupGroup.get(key, id, idstr);
            return cur;
        }
        

        template< >
        const Group* FEModel::get<Group>(const std::string& key, const Id& id, const std::string& idstr) const {
            const Group* cur = m_registorGroupNode.get(key, id, idstr);
            if (cur == nullptr)
                cur = m_registorGroupE1D.get(key, id, idstr);
            if (cur == nullptr)
                cur = m_registorGroupE2D.get(key, id, idstr);
            if (cur == nullptr)
                cur = m_registorGroupE3D.get(key, id, idstr);
            if (cur == nullptr)
                cur = m_registorGroupGroup.get(key, id, idstr);
            return cur;
        }


        template< >
		GroupNode* FEModel::get<GroupNode>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorGroupNode.get(key, id, idstr);
		}

        
        template< >
		const GroupNode* FEModel::get<GroupNode>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorGroupNode.get(key, id, idstr);
		}


		template< >
		GroupElements1D* FEModel::get<GroupElements1D>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorGroupE1D.get(key, id, idstr);
		}

		template< >
		const GroupElements1D* FEModel::get<GroupElements1D>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorGroupE1D.get(key, id, idstr);
		}

		template< >
		GroupElements2D* FEModel::get<GroupElements2D>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorGroupE2D.get(key, id, idstr);
		}

		template< >
		const GroupElements2D* FEModel::get<GroupElements2D>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorGroupE2D.get(key, id, idstr);
		}


		template< >
		GroupElements3D* FEModel::get<GroupElements3D>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorGroupE3D.get(key, id, idstr);
		}

		template< >
		const GroupElements3D* FEModel::get<GroupElements3D>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorGroupE3D.get(key, id, idstr);
		}

		template< >
		GroupGroups* FEModel::get<GroupGroups>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorGroupGroup.get(key, id, idstr);
		}


		template< >
		const GroupGroups* FEModel::get<GroupGroups>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorGroupGroup.get(key, id, idstr);
		}

		template< >
		FEModelParameter* FEModel::get<FEModelParameter>(const std::string& key, const Id& id, const std::string& idstr) {
			return m_registorModelparameter.get(key, id, idstr);
		}

		template< >
		const FEModelParameter* FEModel::get<FEModelParameter>(const std::string& key, const Id& id, const std::string& idstr) const {
			return m_registorModelparameter.get(key, id, idstr);
		}

	}
}
