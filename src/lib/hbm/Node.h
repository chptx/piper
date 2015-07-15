#ifndef NODE__H
#define NODE__H
#include <iostream>

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif


#include "MeshComponent.h"
#include "IdGenerator.h"
#include "MeshComponentContainer.h"

namespace piper {
	namespace hbm {



		// **********************************************************
		// Nodes
		// **********************************************************

		

		class Node : public MeshComponent< Coord, Node> {
		public:
			//Node(const Id& nid, double& x, double& y, double& z) {
			//	Coord nc(x, y ,z);
			//	set( nc);
			//	m_id = nid;
			//};
   //         Node(const Id& nid, const Coord& nc){
   //             set(nc);
   //             m_id = nid;
			//}
			Node(const Id& nid): MeshComponent< Coord, Node>( nid) {};
			Node( const std::string& key): MeshComponent< Coord, Node>( key) {};
			Node( const std::string& key, const unsigned int& id): MeshComponent< Coord, Node>( key, id) {};
			Node( const std::string& key, const std::string& idstr): MeshComponent< Coord, Node>( key, idstr) {};
			Node( const std::string& key, const unsigned int& id, const std::string& idstr): MeshComponent< Coord, Node>( key, id, idstr) {};
			Node( const std::string& key, const IdVendor& idv): MeshComponent< Coord, Node>( key, idv) {};

			// ------------- interface --------------
			HBM_EXPORT virtual void convId( std::map<Id,Id>& map_id);
			// ------------- utlities --------------
			HBM_EXPORT double& getCoordX();
			HBM_EXPORT double& getCoordY();
			HBM_EXPORT double& getCoordZ();
			HBM_EXPORT const double& getCoordX() const;
			HBM_EXPORT const double& getCoordY() const;
			HBM_EXPORT const double& getCoordZ() const;
			HBM_EXPORT void setCoord(double& x, double& y, double& z);
			void setCoord( const Coord& def);
		};

		class Nodes : public MeshComponentContainer< Node> {

		public:
			Nodes(): MeshComponentContainer< Node>( "NODES")  {};
		};

	}
}


#endif // NODES__H
