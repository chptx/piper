#ifndef PIPER_CONTOURS_JOINT_H
#define PIPER_CONTOURS_JOINT_H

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
		* @brief A class which involves the data structure of Joint.
		* It is intended for defining the joints and edges(bones). Object of HbmSkeleton should be prepopulated from the landmark information provided externally. 
		* it currently contains the datastructure for HingeJoint type which has 1 DOF.
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class CONTOURS_EXPORT Joint {
		public:

			Joint();
			~Joint();

		};


		class CONTOURS_EXPORT Edge {
		public:

			Edge();
			~Edge();
			Eigen::MatrixXd pointe1;
			Eigen::MatrixXd pointe2;
		

		};
	}
}
#endif

