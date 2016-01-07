#ifndef VECTORFUNC_H
#define VECTORFUNC_H


#include <iostream>
#include <unordered_map>
#include <vector>
#include "hbm/Node.h"
#include "hbm/FEModel.h"
#include "hbm/HumanBodyModel.h"



namespace piper {
	namespace contours {

// -------------------------------- contour types --------------------------------

class vectors
{

public:
		
		double a[3];

		vectors::vectors();


		vectors::vectors(piper::hbm::Node s, piper::hbm::Node t);


		vectors::vectors(piper::hbm::Node* s, piper::hbm::Node* t);


		vectors::vectors(piper::hbm::Node* p);


		vectors::vectors(piper::hbm::Node p);


		vectors::vectors(double x, double y, double z);


		vectors vectors::operator *(vectors v);
		vectors vectors::operator +(vectors v);

		vectors vectors::operator -(vectors v);
		vectors vectors::operator ~();

		void vectors::print();

		vectors vectors::unit();


		double vectors::dot(vectors v);

		double vectors::angle(vectors v);

		double rad_to_deg(double x){ return x*57.29578; }

		double vectors::deg_to_rad(double x){ return x / 57.29578; }
		vectors vectors::cross(vectors v);

		vectors vectors::mult(double k);




		double vectors::mod();



};

	
	}

}
#endif

