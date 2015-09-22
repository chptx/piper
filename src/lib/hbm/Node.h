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

		
		class ModelReader;
		class Node : public MeshComponent< Coord, Node> {
			friend class ModelReader;
		public:
			Node(): MeshComponent< Coord, Node>( ) {};
			Node( const std::string& key, bool registration=true): MeshComponent< Coord, Node>( key,registration) {};
			Node( const std::string& key, const unsigned int& id, bool registration=true): MeshComponent< Coord, Node>( key, id,registration) {};
			Node( const std::string& key, const std::string& idstr, bool registration=true): MeshComponent< Coord, Node>( key, idstr,registration) {};
			Node( const std::string& key, const unsigned int& id, const std::string& idstr, bool registration=true): MeshComponent< Coord, Node>( key, id, idstr,registration) {};
			Node( const std::string& key, const IdVendor& idv, bool registration=true): MeshComponent< Coord, Node>( key, idv,registration) {};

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

		protected:
			explicit Node(const Id& nid): MeshComponent< Coord, Node>( nid) {};
		};

		class Nodes : public MeshComponentContainer< Node> {

		public:
			Nodes(): MeshComponentContainer< Node>( "NODES")  {};
		};

	}
}


#endif // NODES__H
