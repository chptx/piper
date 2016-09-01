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



#include "MeshComponentContainer.h"
#include "types.h"
#include <memory>

namespace piper {
	namespace hbm {
        
		// **********************************************************
		// Nodes
		// **********************************************************

		
		//class ModelReader;
		class Node : public MeshComponent< Coord, Node> {
			//friend class ModelReader;
            friend class FEModelVTK;
		public:
            HBM_EXPORT Node();
            explicit Node(const Id& nid);
			HBM_EXPORT ~Node(){};


			// ------------- interface --------------
			HBM_EXPORT virtual void convId( std::map<Id,Id>& map_id);
			// ------------- utlities --------------
			HBM_EXPORT double& getCoordX();
			HBM_EXPORT double& getCoordY();
			HBM_EXPORT double& getCoordZ();
			HBM_EXPORT const double& getCoordX() const;
			HBM_EXPORT const double& getCoordY() const;
			HBM_EXPORT const double& getCoordZ() const;
            HBM_EXPORT void setCoord(double& x, double& y, double& z) {
                m_def << x , y , z;
            }
			void setCoord( const Coord& def);

		};

		class Nodes : public MeshComponentContainer< Node> {

		public:
            Nodes(): MeshComponentContainer< Node>( "NODES")  {}
		};


        typedef std::shared_ptr<Node> NodePtr;
	}
}


#endif // NODES__H
