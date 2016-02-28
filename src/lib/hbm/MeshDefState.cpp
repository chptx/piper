#include "MeshDefState.h"


#include "FEModel.h"
#include "Node.h"
#include "vtkPointData.h"
#include "vtkIntArray.h"

#include <iostream>
#include <vector>

using namespace std;
namespace piper { 
	namespace hbm {


		VId MeshDefNID::getListNid(const FEModel* mesh) {
            return mesh->getNodes().listId();
		}

		//void MeshDefNID::printNodes(const FEModel* mesh) const {
		//	cout << "Nodes Defined by NID" << endl;
		//	mesh->m_nodes.print();

		//}

		void MeshDefNID::setNode(FEModel* mesh, vector<Node*>& vnode) {
			for (vector<Node*>::iterator it=vnode.begin(); it!=vnode.end(); ++it) {
                mesh->getNodes().setEntity((*it));
			}
		}

		void MeshDefNID::delNode(FEModel* mesh, const vector<Id>& vnid) {
			FEModelVTK *vtkRep = mesh->getFEModelVTK();
			vtkIntArray *nid = vtkIntArray::SafeDownCast(vtkRep->getVTKMesh()->GetPointData()->GetArray("nid"));
			for (vector<Id>::const_iterator it=vnid.begin(); it!=vnid.end(); ++it) {
                mesh->getNodes().delEntity(*it);
				// points in the vtkRep are always arranged by MeshDefINDEX - so we need to use the nid array to map to the correct point - is that right Erwan?
				vtkRep->getVTKMesh()->GetPoints()->GetData()->RemoveTuple(nid->GetValue(*it));
				// should we also delete the entry from nid array?
			}
		}

		void MeshDefNID::updateMeshDef(FEModel* mesh) {

		}

        bool MeshDefNID::resetActiveTo(FEModel* mesh, std::string const& stringID) {
            return mesh->m_nodes.resetHistoryTo(stringID);
        }

        bool MeshDefNID::setActive(FEModel* mesh, std::string const& stringID) {
            return mesh->m_nodes.setActive(stringID);
        }


		VId MeshDefINDEX::getListNid(const FEModel* mesh) {
			VId vnid;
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

		void MeshDefINDEX::setNode(FEModel* mesh, vector<Node*>& vnode) {
			vector< Id> vnid;
            int count = mesh->getNodes().size()>0 ? 1 : 0;
            Id maxnid = mesh->getNodes().getMaxId();
            Id oldId=0;
			for (vector<Node*>::iterator it=vnode.begin(); it!=vnode.end(); ++it) {
                oldId=(*it)->getId();
				(*it)->setId( maxnid+count);
				//Node n( maxnid+count);
				//n.setCoord( it->get());
                mesh->getNodes().setEntity((*it));
				mesh->m_map_restorenid.insert( pair< Id, Id>( maxnid+count, oldId ));
				count++;
			}
		}

		void MeshDefINDEX::delNode(FEModel* mesh, const vector<Id>& vnid) {
			FEModelVTK *vtkRep = mesh->getFEModelVTK();
			for (vector<Id>::const_iterator it=vnid.begin(); it!=vnid.end(); ++it) {
                mesh->getNodes().delEntity(*it);
				mesh->m_map_restorenid.erase( *it);
				vtkRep->getVTKMesh()->GetPoints()->GetData()->RemoveTuple(*it); // remove the point also from the vtk_representation
			}
			updateMeshDef( mesh);
		}

		void MeshDefINDEX::updateMeshDef(FEModel* mesh) {
			mesh->setMeshDef_NID();
			mesh->setMeshDef_INDEX();
		}

        bool MeshDefINDEX::resetActiveTo(FEModel* mesh, std::string const& stringID) {
            if (mesh->m_nodes.resetHistoryTo(stringID)) {
                for (auto it = mesh->m_map_restorenid.begin(); it != mesh->m_map_restorenid.end(); it++) {
                    mesh->m_nodes.getActive()->getEntity(it->second)->setId(it->first);
                }
                return true;
            }
            else return false;
        }

        bool MeshDefINDEX::setActive(FEModel* mesh, std::string const& stringID) {
            Nodes* oldactive = mesh->m_nodes.getActive();
            if (mesh->m_nodes.setActive(stringID)) {
                for (auto it = mesh->m_map_restorenid.begin(); it != mesh->m_map_restorenid.end(); it++) {
                    mesh->m_nodes.getActive()->getEntity(it->second)->setId(it->first);
                    oldactive->getEntity(it->first)->setId(it->second);
                }
                return true;
            }
            else return false;
        }
	}
}