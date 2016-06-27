#ifndef PIPER_CONTOURS_BODYREGION_H
#define PIPER_CONTOURS_BODYREGION_H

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
		* @brief A class which defines the basic datastructure of Body Region in HumanBody.
		* Each body region is associated with a vector of Children Joints.
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class Joint;

		class CONTOURS_EXPORT BodyRegion {
		public:

			BodyRegion();
			~BodyRegion();

			std::string b_name;
			std::vector<Joint*> joint_children;
			std::vector<Eigen::Vector3d> control_points;
			bool flexible;
			std::string entity_name;
			Joint* child;
			std::vector<hbm::Contour*> brcontours;

//		private:
			//new
			std::string name;
			std::vector<std::string> cplandmarks;
			std::vector<Eigen::Vector3d> ctrlpts;
			std::vector<Joint*> childrenjts;
//		public:
			void setName(std::string name);
			void setBodyRegionLandmarks(std::vector<std::string>);
			void addChildJoint(Joint*);
		};

		class CONTOURS_EXPORT Bone {
		public:

			Bone();
			~Bone();

			std::string bone_name;
			std::string entity_name;
			std::vector<hbm::Landmark*> twist_axis;

		};




	}
}
#endif

