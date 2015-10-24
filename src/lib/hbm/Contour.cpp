#include <sstream>
#include <fstream>
#include <string>
#include "Contour.h"

namespace piper {
	namespace hbm {

		
       			/**********************        Aditya         ******************/

	Contour::Contour(int containerid, int seq, int region, int pid , int lcs , std::vector<Node*> *poly     )
		{

			contid = containerid;
			sequence_no = seq;
			body_region = region;
			planeid = pid;
			lcsid = lcs;
			contour_points = *poly;
            contour_type = POLYLINE_CONTOUR;
		}	

	Contour::Contour(int containerid, int seq, int region, int pid , int lcs , std::vector<Node*> *spline , std::vector<double>* u_vec , int no  )
		{

			contid = containerid;
			sequence_no = seq;
			body_region = region;
			planeid = pid;
			lcsid = lcs;
			spline_points = *spline;
			spline_u = *u_vec;
			no_of_desired_points = no;
            contour_type = CUBIC_INTERP_SPLINE_CONTOUR;
		}	
		Contour::Contour(int containerid, int seq, int region, Node* cent , int pid , double r1 , double r2 , int no  )
		{

			contid = containerid;
			sequence_no = seq;
			body_region = region;
			centre = cent;
			planeid = pid;
			raduis1 =  r1;
			radius2 = r2;
			no_of_desired_points = no;
            contour_type = CIRCLE_CONTOUR;
		}	

		

}

}