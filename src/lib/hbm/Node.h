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
			//Node(): MeshComponent< Coord>() {};
			//Node( const Id& nid): MeshComponent< Coord>( nid) {};
			//Node(const Id& nid, double& x, double& y, double& z) {
			//	Coord nc(x, y ,z);
			//	set( nc);
			//	m_id = nid;
			//};
   //         Node(const Id& nid, const Coord& nc){
   //             set(nc);
   //             m_id = nid;
   //         }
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
