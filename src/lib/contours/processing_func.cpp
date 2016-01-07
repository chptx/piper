#include "processing_func.h"
#include <iostream>

namespace piper {
	namespace contours {



		Node* ProcessingFunc::tpointOnCubicBezier(std::vector<Node*> spline_nodess, float t, int f){


			float   ax, bx, cx;
			float   az, bz, cz;
			float   tSquared, tCubed;
			double x1, y1, z1;
			/* calculate the polynomial coefficients */


			cx = 3.0 * (spline_nodess.at(1)->getCoordX() - spline_nodess.at(0)->getCoordX());
			bx = 3.0 * (spline_nodess.at(2)->getCoordX() - spline_nodess.at(1)->getCoordX()) - cx;
			ax = spline_nodess.at(3)->getCoordX() - spline_nodess.at(0)->getCoordX() - cx - bx;

			cz = 3.0 * (spline_nodess.at(1)->getCoordZ() - spline_nodess.at(0)->getCoordZ());
			bz = 3.0 * (spline_nodess.at(2)->getCoordZ() - spline_nodess.at(1)->getCoordZ()) - cz;
			az = spline_nodess.at(3)->getCoordZ() - spline_nodess.at(0)->getCoordZ() - cz - bz;
			/* calculate the curve point at parameter value t */

			tSquared = t * t;
			tCubed = tSquared * t;
			x1 = (ax * tCubed) + (bx * tSquared) + (cx * t) + spline_nodess.at(0)->getCoordX();
			z1 = (az * tCubed) + (bz * tSquared) + (cz * t) + spline_nodess.at(0)->getCoordZ();
			y1 = 0;

			Node* newnode = new Node();
			Id id = newnode->getId(); //piper id attributed to the new node
			newnode->setCoord(x1, y1, z1);
			Node* result = newnode;



			return result;

		}

		Node* ProcessingFunc::diff_PointOnCubicBezier(std::vector<Node*> spline_nodess, float t, int k){


			float   ax, bx, cx;
			float   az, bz, cz;
			float   tSquared, tCubed;
			double  x1, y1, z1;
			/* calculate the polynomial coefficients */



			Node* n0 = spline_nodess.at(0);
			Node* n1 = spline_nodess.at(1);
			Node* n2 = spline_nodess.at(2);
			Node* n3 = spline_nodess.at(3);


			cx = 3.0 * (spline_nodess.at(1)->getCoordX() - spline_nodess.at(0)->getCoordX());
			bx = 3.0 * (spline_nodess.at(2)->getCoordX() - spline_nodess.at(1)->getCoordX()) - cx;
			ax = spline_nodess.at(3)->getCoordX() - spline_nodess.at(0)->getCoordX() - cx - bx;

			cz = 3.0 * (spline_nodess.at(1)->getCoordZ() - spline_nodess.at(0)->getCoordZ());
			bz = 3.0 * (spline_nodess.at(2)->getCoordZ() - spline_nodess.at(1)->getCoordZ()) - cz;
			az = spline_nodess.at(3)->getCoordZ() - spline_nodess.at(0)->getCoordZ() - cz - bz;

			/* calculate the curve point at parameter value t */

			tSquared = t * t;
			tCubed = tSquared * t;

			x1 = (ax * tSquared) * 3 + (bx * t) * 2 + (cx);
			z1 = (az * tSquared) * 3 + (bz * t) * 2 + (cz);
			y1 = 0;




			Node* newnode = new Node();
			Id id = newnode->getId(); //piper id attributed to the new node
			newnode->setCoord(x1, y1, z1);
			Node* result = newnode;

			return result;


		}


}
}