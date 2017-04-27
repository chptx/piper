#ifndef PIPER_VECTORFUNC_H
#define PIPER_VECTORFUNC_H

//#define CONTOURS_EXPORT __declspec( dllexport )
#ifdef WIN32
#	ifdef contours_EXPORTS
#		define CONTOURS_EXPORT __declspec( dllexport )
#	else
#		define CONTOURS_EXPORT __declspec( dllimport )
#	endif
#else
#	define CONTOURS_EXPORT
#endif

#include <iostream>
#include <unordered_map>
#include <vector>
#include "hbm/Node.h"


namespace piper {
	namespace contours {

// -------------------------------- contour types --------------------------------

		class CONTOURS_EXPORT vectors
{

public:
		
		double a[3];

		vectors();


		vectors(piper::hbm::Node s, piper::hbm::Node t);


		vectors(piper::hbm::NodePtr s, piper::hbm::NodePtr t);


        vectors(piper::hbm::NodePtr p);

//        vectors(piper::hbm::NodePtr p) { vectors(p.get()); }

		vectors(piper::hbm::Node* p);

		vectors(piper::hbm::Node p);


		vectors(double x, double y, double z);


		vectors operator *(vectors v);
		vectors operator +(vectors v);

		vectors operator -(vectors v);
		vectors operator ~();

		void print();

		vectors unit();


		double dot(vectors v);

		double angle(vectors v);

		double rad_to_deg(double x){ return x*57.29578; }

		double deg_to_rad(double x){ return x / 57.29578; }
		vectors cross(vectors v);

		vectors mult(double k);




		double mod();



};

	
	}

}
#endif

