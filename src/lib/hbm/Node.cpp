#include "Node.h"

#include "FEModel.h"
#include "IReader.h"

#include <iostream>



using namespace std;
namespace piper { 
	namespace hbm {


		// **********************************************************
		// Nodes
		// **********************************************************


		//void Node::print() const {
		//	cout << "Node ";
		//	MeshComponent< Nodecoord>::print( );
		//	std::ostream_iterator<FixedWidthVal<coord , 8> > osi_coord(std::cout, " ");
		//	osi_coord = m_def.getX();
		//	osi_coord = m_def.getY();
		//	osi_coord = m_def.getZ();
		//	cout<<endl;
		//}

		void Node::convId( std::map<Id,Id>& map_id) {
			m_id = map_id[m_id];
		}

		double& Node::getCoordX() {
			return m_def.getX();
		}

		double& Node::getCoordY() {
			return m_def.getY();
		}
		double& Node::getCoordZ() {
			return m_def.getZ();
		}

		const double& Node::getCoordX() const{
			return m_def.getX();
		}

		const double& Node::getCoordY() const{
			return m_def.getY();
		}
		const double& Node::getCoordZ() const{
			return m_def.getZ();
		}

		void Node::setCoord(double& x, double& y, double& z) {
			Nodecoord nc(x,y,z);
			set( nc);
		}


		void Node::read(IReader* reader, FEModel* mesh) {
			reader->read(this);
			mesh->set( this);
		}

		void Node::add(FEModel* mesh) {
			mesh->set( this);
		}

	}
}