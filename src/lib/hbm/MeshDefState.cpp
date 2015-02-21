#include "MeshDefState.h"


#include "FEModel.h"
#include "Node.h"



#include <iostream>
#include <vector>

using namespace std;
namespace piper { 
	namespace hbm {


		vector<Id> MeshDefNID::getListNid(const FEModel* mesh) {
			return mesh->m_nodes.getListId();
		}

		//void MeshDefNID::printNodes(const FEModel* mesh) const {
		//	cout << "Nodes Defined by NID" << endl;
		//	mesh->m_nodes.print();

		//}

		void MeshDefNID::setNode(FEModel* mesh, const vector<Node>& vnode) {
			for (vector<Node>::const_iterator it=vnode.begin(); it!=vnode.end(); ++it) {
				mesh->m_nodes.setEntity( &(*it));
			}
		}

		void MeshDefNID::delNode(FEModel* mesh, const vector<Id>& vnid) {
			for (vector<Id>::const_iterator it=vnid.begin(); it!=vnid.end(); ++it) {
				mesh->m_nodes.delEntity( *it);
			}
		}

		void MeshDefNID::updateMeshDef(FEModel* mesh) {

		}

		vector<Id> MeshDefINDEX::getListNid(const FEModel* mesh) {
			vector<Id> vnid;
			std::map< Id, Id>::const_iterator it;
			for(it = mesh->m_map_restorenid.begin(); it != mesh->m_map_restorenid.end(); ++it) {
				vnid.push_back(it->second);
			}
			return vnid;
		}

		//void MeshDefINDEX::printNodes(const FEModel* mesh) const {
		//	cout << "Nodes Defined by INDEX" << endl;
		//	std::ostream_iterator<FixedWidthVal<coord , 8> > osi_nid(std::cout, " ");
		//	for (Nodes::const_iterator it = mesh->m_nodes.begin(); it != mesh->m_nodes.end(); ++it) {
		//		osi_nid =  mesh->m_map_restorenid.at( mesh->m_nodes.curId( it));
		//		mesh->m_nodes.curDef( it)->print();
		//	}
		//}

		void MeshDefINDEX::setNode(FEModel* mesh, const vector<Node>& vnode) {
			vector< Id> vnid;
			int count=1;
			Id maxnid=mesh->m_nodes.getMaxId();
			for (vector<Node>::const_iterator it=vnode.begin(); it!=vnode.end(); ++it) {
				Node n( maxnid+count);
				n.setCoord( it->getCoord());
				mesh->m_nodes.setEntity( &n);
				mesh->m_map_restorenid.insert( pair< Id, Id>( maxnid+count, it->getId() ));
				count++;
			}
		}

		void MeshDefINDEX::delNode(FEModel* mesh, const vector<Id>& vnid) {

			for (vector<Id>::const_iterator it=vnid.begin(); it!=vnid.end(); ++it) {
				mesh->m_nodes.delEntity( *it);
				mesh->m_map_restorenid.erase( *it);
			}
			updateMeshDef( mesh);
		}

		void MeshDefINDEX::updateMeshDef(FEModel* mesh) {
			mesh->setMeshDef_NID();
			mesh->setMeshDef_INDEX();
		}


	}
}