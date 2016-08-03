#include "Node.h"

#include "FEModel.h"
#include <iostream>



using namespace std;
namespace piper { 
	namespace hbm {


		// **********************************************************
		// Nodes
		// **********************************************************
		Node::Node(): MeshComponent< Coord, Node>( ) {};

		Node::Node(const Id& nid): MeshComponent< Coord, Node>( nid) {};


		void Node::convId( std::map<Id,Id>& map_id) {
            if (map_id.size() <= m_id)
            {
                std::cout << "smaller: " << m_id << "x" << map_id.size();
                m_id = map_id.size() - 1;
            }
            if (map_id.find(m_id) == map_id.end())
                std::cout << "no such id " << m_id << std::endl;
            if (m_id < 0)
                std::cout << "less than 0: " << m_id;
			m_id = map_id[m_id];
		}

		double& Node::getCoordX() {
			return m_def(0);
		}

		double& Node::getCoordY() {
			return m_def(1);
		}
		double& Node::getCoordZ() {
			return m_def(2);
		}

		const double& Node::getCoordX() const{
			return m_def(0);
		}

		const double& Node::getCoordY() const{
			return m_def(1);
		}
		const double& Node::getCoordZ() const{
			return m_def(2);
		}

		void Node::setCoord( const Coord& def) {
			MeshComponent<Coord, Node>::set( def);
		}



	}
}