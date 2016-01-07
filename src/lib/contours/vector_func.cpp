#include "vector_func.h"
#include <iostream>

namespace piper {
	namespace contours {


		vectors vectors::operator *(vectors v)
		{

			return vectors(a[1] * v.a[2] - a[2] * v.a[1], a[2] * v.a[0] - a[0] * v.a[2], a[0] * v.a[1] - a[1] * v.a[0]);

		}


		vectors::vectors(Node* p){

			a[0] = p->getCoordX();
			a[1] = p->getCoordY();
			a[2] = p->getCoordZ();

		}



		vectors::vectors(Node s, Node t){

			a[0] = s.getCoordX() - t.getCoordX();
			a[1] = s.getCoordY() - t.getCoordY();
			a[2] = s.getCoordZ() - t.getCoordZ();

		}


		vectors::vectors(Node* s, Node* t){
			a[0] = s->getCoordX() - t->getCoordX();
			a[1] = s->getCoordY() - t->getCoordY();
			a[2] = s->getCoordZ() - t->getCoordZ();
		}

		vectors::vectors(Node p){

			a[0] = p.getCoordX();
			a[1] = p.getCoordY();
			a[2] = p.getCoordZ();

		}

		vectors::vectors(double x, double y, double z){

			a[0] = x;
			a[1] = y;
			a[2] = z;

		}


	}
}
	