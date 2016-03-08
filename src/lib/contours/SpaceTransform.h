#ifndef PIPER_CONTOURS_SPACETRANSFORM_H
#define PIPER_CONTOURS_SPACETRANSFORM_H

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
#define PI 3.1415926535897932384626433832795

namespace piper {
	namespace contours {

		/**
		* @brief A class which involves functions of 3d space transformations.
		* It is intended to work as an api for spatial transformatial functionalities
		* it covers only the necessarry functionalities involved in the current algorithm of repositioning module of contours lib.
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class CONTOURS_EXPORT SpaceTransform {
		public:

			SpaceTransform();
			~SpaceTransform();

			Eigen::Vector3d ApplyRotation3d(Eigen::Vector3d, double, Eigen::MatrixXd);





		};
	}
}
#endif

