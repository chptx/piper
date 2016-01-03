#ifndef HELLO_H
#define HELLO_H




#include <iostream>

#include <vector>
#include "hbm/HumanBodyModel.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {
	
		
		
		//!  Contour Class. 
		/*!
		Contours : set of points
		can vbe made through :
		1) Polyline : contours made up of a set of points so here the points are already known and we don't have to compute them
		2) Splinec : points on a spline , the u ratio and the no of desired points
		3) Circle : points on a circle , just need to know the radius1 , radius 2 and no of desired points and you can generate the contour points.		
		*/

	
	class Hello  {	

			public:

				//! A constructor.
				Hello(){};
				void disp_hello();

			

		};





	}
	
	
}

#endif
