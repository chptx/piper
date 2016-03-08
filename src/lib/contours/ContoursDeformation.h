#ifndef PIPER_CONTOURS_CONTOURSDEFORMATION_H
#define PIPER_CONTOURS_CONTOURSDEFORMATION_H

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
		* @brief A class which involves functions of transformation and translation of contours.
		* It is intended for repositioning of contours
		* it currently contains the repositioning of Joints at hip,knee and foot.
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class CONTOURS_EXPORT ContoursDeformation {
		public:

			ContoursDeformation();
			~ContoursDeformation();

			
			void RepositionHingeJointContours(double flexion_angle, hbm::FEModel& c_femodel, hbm::Metadata& c_meta, Eigen::MatrixXd axes, Eigen::MatrixXd spline_matrix);




		};
	}
}
#endif

