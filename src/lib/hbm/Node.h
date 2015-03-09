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
#include "MeshComponentContainer.h"

namespace piper {
	namespace hbm {
		class IReader;
		class FEModel;

		typedef double coord;


		// **********************************************************
		// Nodes
		// **********************************************************

		class Nodecoord {
		public:
			Nodecoord(): m_x(0), m_y(0), m_z(0) {};
			Nodecoord(double x, double y, double z): m_x(x), m_y(y), m_z(z) {}; 
			double& getX() {return m_x;};
			double& getY() {return m_y;};
			double& getZ() {return m_z;};
			const double& getX() const {return m_x;};
			const double& getY() const {return m_y;};
			const double& getZ() const {return m_z;};
		private:
			double m_x;
			double m_y;
			double m_z;
		};
        inline std::ostream& operator << (std::ostream& ostr, Nodecoord const& node) {return ostr<<node.getX()<<" "<<node.getY()<<" "<<node.getZ();}

		//typedef std::vector< double > Nodecoord;


		class Node : public MeshComponent< Nodecoord>, public IdGenerator<Node> {
		public:
			Node(): MeshComponent< Nodecoord>() {};
			Node( const Id& nid): MeshComponent< Nodecoord>( nid) {};
			Node(const Id& nid, double& x, double& y, double& z) {
				Nodecoord nc(x,y,z);
				set( nc);
				m_id = nid;
			};
			//template<typename T>
			//Node( const std::string key, const T id): IdGenerator< Node>( key, id) {m_id=count();};
			// ------------- interface --------------
			//virtual void print() const;
			virtual void convId( std::map<Id,Id>& map_id);
			void read(IReader* reader, FEModel* mesh);
			virtual void add(FEModel* mesh);
			// ------------- utlities --------------
			HBM_EXPORT double& getCoordX();
			HBM_EXPORT double& getCoordY();
			HBM_EXPORT double& getCoordZ();
			HBM_EXPORT const double& getCoordX() const;
			HBM_EXPORT const double& getCoordY() const;
			HBM_EXPORT const double& getCoordZ() const;
			HBM_EXPORT void setCoord(double& x, double& y, double& z);
			//Nodecoord& getCoord() {return MeshComponent<Nodecoord>::get();};
			//const Nodecoord& getCoord() const {return MeshComponent<Nodecoord>::get();};
			void setCoord( const Nodecoord& def) {MeshComponent<Nodecoord>::set( def);};
		};

		class Nodes : public MeshComponentContainer< Node> {

		public:
			Nodes(): MeshComponentContainer< Node>( "NODES")  {};
		};

	}
}


#endif // NODES__H
