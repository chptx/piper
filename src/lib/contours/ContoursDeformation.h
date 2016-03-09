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

			
			/// <summary>
			/// Reposition the contours at a Hinge Joint.
			/// </summary>
			/// <param name="flexion_angle">Angle by which the repositiong of contours will occur</param>
			/// <param name="c_femodel">The femodel - an object of current FEModel instance</param>
			/// <param name="c_meta">an object of Metadata. To use the metadata of the current context instance.</param>
			/// <param name="axes">The first two rows of the matrix contain the flexion axis a and flexion axis b</param>
			/// <param name="spline_matrix">The spline matrix</param>
			void RepositionHingeJointContours(double flexion_angle, hbm::FEModel& c_femodel, hbm::Metadata& c_meta, Eigen::MatrixXd axes, Eigen::MatrixXd spline_matrix);




		};
	}
}
#endif

