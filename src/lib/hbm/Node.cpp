#include "Node.h"

#include "FEModel.h"
#include <iostream>



using namespace std;
namespace piper { 
	namespace hbm {


		// **********************************************************
		// Nodes
		// **********************************************************
		//Node::Node(): MeshComponent< Coord, Node>( ) {};

		Node::Node( const std::string& key, bool registration):
			MeshComponent< Coord, Node>( key,registration) {};

		Node::Node( const std::string& key, const Id& id, const std::string& idstr, bool registration): 
			MeshComponent< Coord, Node>( key, id, idstr, registration) {};

		Node::Node( const std::string& key, const std::string& idstr, const Id& id, bool registration): 
			MeshComponent< Coord, Node>( key, id, idstr,registration) {};

		Node::Node(const Id& nid): MeshComponent< Coord, Node>( nid) {};


		void Node::convId( std::map<Id,Id>& map_id) {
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
		void Node::setCoord(double& x, double& y, double& z) {
			set( Coord(x,y,z));
		}

	}
}