#ifndef PIPER_HBM_Plane_H
#define PIPER_HBM_Plane_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "hbm/MeshComponentIdName.h"
#include "hbm/MeshComponentContainer.h"
#include "hbm/Node.h"
#include "hbm/Frame.h"
#include <vector>

namespace piper {
	namespace hbm {

		class Plane : public MeshComponentIdName< VId>, public IdGenerator<Plane> {
		
		public:

			static int max_id;

			mutable int id;

			friend class CPlaneInfoDialog;

			double a, b, c, d;		// coefficients of Plane equation "ax + by + cz + d = 0"
			Node* p1, *p2, *p3, *p4;
			Node* disp_p1, *disp_p2, *disp_p3, *disp_p4;

			//coord_system_t cs_base;

			double alpha;

		public :
			
			HBM_EXPORT Plane();
			Plane( const Id id);
			
			Plane(double a, double b, double c, double d);		// construct Plane_t with specified coefficients

			Plane(double x1, double y1, double z1,
					double x2, double y2, double z2,
					double x3, double y3, double z3);						// construct Plane_t passing through specified 3 Node*s

			Plane(Node* p1, Node* p2, Node* p3);		// construct Plane_t passing through specified 3 Node*s
			

			Plane(double px, double py, double pz,				// construct Plane_t passing through specified Node* p
					double nx, double ny, double nz);				// and with specified normal vector n

			static int get_next_id();

			void set_id(int) const;

			void set_max_id(int id){ if(max_id<id){ max_id = id;}; };

			//void set_base_cs(const coord_system_t&);

			void translate(double, double, double);

			void translate(double, double, double, const Frame*);

			void rotateX(double);
			void rotateY(double);
			void rotateZ(double);

			void rotateX(double, const Frame*);
			void rotateY(double, const Frame*);
			void rotateZ(double, const Frame*);

			void transform(const double*);		// apply to this Plane_t the 3D transformation
												// specified by 4x4 (homogenous) matrix in argument buffer (row-major)
			
			double distance(const Node*) const;
			Node* projection(const Node*) const;
			bool on_positive_side(double, double, double) const;

			Node* ray_intersection(const Node* P1, const Node* P2) const;		// compute point of intersection of ray (P2 - P1)
																						// and Plane and return
			
			
		};

		class Planes : public MeshComponentContainer< Plane> {

		public:
			Planes(): MeshComponentContainer< Plane>( "Planes")  {};
		};
	}
}
#endif