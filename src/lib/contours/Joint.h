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
#include "Spline.h"
namespace piper {
	namespace contours {

		/**
		* @brief A class which involves the data structure of Joint.
		* It is intended for defining the joints and edges(bones). Object of HbmSkeleton should be prepopulated from the landmark information provided externally. 
		* it currently contains the datastructure for HingeJoint type which has 1 DOF.
		*
		* @author Aditya Chhabra @date 2016 
		*/


		class CONTOURS_EXPORT Edge {
		public:

			Edge();
			~Edge();
			Eigen::MatrixXd pointe1;
			Eigen::MatrixXd pointe2;


		};

		class CONTOURS_EXPORT Joint {
		public:

			Joint();
			~Joint();

			Spline joint_spline;
			std::vector<Joint*> joint_children;
			Joint* joint_parent;
			Edge incoming_edge;
			Edge outgoing_edge;
			Eigen::MatrixXd global_pos;
			Eigen::MatrixXd local_pos;
			int Depth; /// length of path from root to current Joint.
			int Height; /// Length of path from current Joint to Leaf.
			/// \todo Define a function to compute the initial Joint Angle 
			double joint_angle;
			int dof;
			double max_hinge_joint_flexion;
			double max_hinge_joint_extension;

		};



	}
}
#endif

