#ifndef PIPER_CONTOURS_SPLINE_H
#define PIPER_CONTOURS_SPLINE_H

#ifdef WIN32
#	ifdef contours_EXPORTS
#		define CONTOURS_EXPORT __declspec( dllexport )
#	else
#		define CONTOURS_EXPORT __declspec( dllimport )
#	endif
#else
#	define CONTOURS_EXPORT
#endif
#include "hbm/HumanBodyModel.h"
namespace piper {
	namespace contours {

		/**
		* @brief A class which involves the data structure of Spline.
		* It is intended for defining the tangent spline.  
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class CONTOURS_EXPORT Spline {
		public:

			Spline();
			~Spline();


			std::string point0;
			std::string point1;
			std::string tangent1;
			std::string tangent2;
			float u0x;
			double u0y;
			double u0z;
			double u1x;
			double u1y;
			double u1z;
			double t1x;
			double t1y;
			double t1z;
			double t2x;
			double t2y;
			double t2z;
		};



	}
}
#endif

