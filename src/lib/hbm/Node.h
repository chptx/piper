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

namespace piper {
	namespace hbm {



		// **********************************************************
		// Nodes
		// **********************************************************

		
		//class ModelReader;
		class Node : public MeshComponent< Coord, Node> {
			//friend class ModelReader;
            friend class vtkUnstructuredGridPIPER;
		public:
			HBM_EXPORT Node();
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

		protected:
			explicit Node(const Id& nid);
		};

		class Nodes : public MeshComponentContainer< Node> {

		public:
            Nodes(): MeshComponentContainer< Node>( "NODES")  {}
		};

	}
}


#endif // NODES__H
