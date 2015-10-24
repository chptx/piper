#include "Plane.h"

namespace piper {
	namespace hbm {

		Plane::Plane()
		{
			m_id = id;
		}

		Plane::Plane(const Id id) : MeshComponentIdName< VId>( id){
			m_id = id;
		};
		
		Plane::Plane(double aa, double bb, double cc, double dd) : a(aa), b(bb), c(cc), d(dd), alpha(0.5)
		{
			m_id = id;
		}
		
		Plane::Plane( Node * pp1, Node * pp2, Node * pp3) : p1(pp1), p2(pp2), p3(pp3), alpha(0.5)
		{
			m_id = id;
			double x1 = p1->getCoordX(); double x2 = p2->getCoordX(); double x3 = p3->getCoordX();
			double y1 = p1->getCoordY(); double y2 = p2->getCoordY(); double y3 = p3->getCoordY();
			double z1 = p1->getCoordZ(); double z2 = p2->getCoordZ(); double z3 = p3->getCoordZ();
		
			a = (y2 * z3 - y3 * z2) - (y1 * z3 - y3 * z1) + (y1 * z2 - y2 * z1);
			b = - ( (x2 * z3 - x3 * z2) - (x1 * z3 - x3 * z1) + (x1 * z2 - x2 * z1) );
			c = (x2 * y3 - x3 * y2) - (x1 * y3 - x3 * y1) + (x1 * y2 - x2 * y1);
			d = - ( x1 * ( y2 * z3 - y3 * z2 ) - x2 * ( y1 * z3 - y3 * z1 ) + x3 * ( y1 * z2 - y2 * z1 ) );
		
		}
		
		double Plane::distance(const Node * p) const
		{
			double distance = ( a*p->getCoordX() + b*p->getCoordY() + c*p->getCoordZ() + d ) / sqrt(a*a + b*b + c*c);
		
			return distance;
			
		}
	

	}
}