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
#include "NodeCoord.h"
#include "IdGenerator.h"
#include "MeshComponentContainer.h"

namespace piper {
	namespace hbm {
		class FEModel;

		


		// **********************************************************
		// Nodes
		// **********************************************************



		class Node : public MeshComponent< Nodecoord>, public IdGenerator<Node> {
		public:
			Node(): MeshComponent< Nodecoord>() {};
			Node( const Id& nid): MeshComponent< Nodecoord>( nid) {};
			Node(const Id& nid, double& x, double& y, double& z) {
				Nodecoord nc(x,y,z);
				set( nc);
				m_id = nid;
			};
            Node(const Id& nid, const Nodecoord& nc){
                set(nc);
                m_id = nid;
            }
			// ------------- interface --------------
			virtual void convId( std::map<Id,Id>& map_id);
			virtual void add(FEModel* mesh);
			// ------------- utlities --------------
			HBM_EXPORT double& getCoordX();
			HBM_EXPORT double& getCoordY();
			HBM_EXPORT double& getCoordZ();
			HBM_EXPORT const double& getCoordX() const;
			HBM_EXPORT const double& getCoordY() const;
			HBM_EXPORT const double& getCoordZ() const;
			HBM_EXPORT void setCoord(double& x, double& y, double& z);
			void setCoord( const Nodecoord& def) {MeshComponent<Nodecoord>::set( def);};
		};

		class Nodes : public MeshComponentContainer< Node> {

		public:
			Nodes(): MeshComponentContainer< Node>( "NODES")  {};
		};

	}
}


#endif // NODES__H
