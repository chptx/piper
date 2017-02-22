#ifndef PIPER_CONTOURS_COMPUTETARGET_H
#define PIPER_CONTOURS_COMPUTETARGET_H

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
#include "hbm/target.h"
#include "ContoursHbmInterface.h"
#include "processing_func.h"
#include "SpaceTransform.h"

namespace piper {
	namespace contours {

		/**
		* @brief A class which compute the target informtion so that it becomes suitable and usable for ContourDeformation Module to do the repositioning.
		* 
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class CONTOURS_EXPORT ComputeTarget {
		public:

			ComputeTarget();
			~ComputeTarget();

			ContoursHbmInterface conthbm;
			ProcessingFunc repo;
			SpaceTransform sptrans;
			std::map<std::string, std::string> targetlandmark_map;
			std::map<hbm::LandmarkTarget, std::string> targetlandmarkconatiner_map;

			// This map hold the values of reposFunc, reposType, reposSide, computedAngle and reposAngle for the landmark target
			std::map<std::string, std::vector<double>> targetlandmark_reposmap;

			hbm::Coord computeJoinntCenter(hbm::Metadata, hbm::FEModel, std::vector<std::string>);
			
			std::vector<double> computeNormalFromLandmarks(hbm::Metadata, hbm::FEModel, std::vector<std::string>);

			std::vector<hbm::Coord> projPointsOnPlane(hbm::Coord jointcenter, std::vector<std::string> flexionaxes, hbm::LandmarkTarget targetlmk, std::string lmkname, hbm::Metadata, hbm::FEModel);
			std::vector<hbm::Coord> projPointsOnPlane1(hbm::Coord jointcenter, std::vector<std::string> flexionaxes, std::string landmark_parent, std::string landmark_child, hbm::Metadata, hbm::FEModel);

			double angleTargetLandmark(std::vector<hbm::Coord>);

			double angleSTargetLandmark(std::vector<hbm::Coord>, std::vector<std::string> lname, hbm::Metadata, hbm::FEModel);

			double computeTargetAngle(hbm::Metadata, hbm::FEModel, std::vector<std::string> landmarkvec, hbm::LandmarkTarget targetlmk, std::string lmkname);

			double computeSignedTargetAngle(hbm::Metadata, hbm::FEModel, std::vector<std::string> landmarkvec, hbm::LandmarkTarget targetlmk, std::string lmkname);

			double computeJointAngle(hbm::Metadata& c_meta, hbm::FEModel& c_fem, std::vector<std::string> landmarkvec, std::string landmark_parent, std::string landmark_child);    

			double computeAbsoluteTwistAngle(hbm::Metadata c_meta, hbm::FEModel c_fem, std::vector<std::string> target_landmarks, std::vector<std::string> reference_landmarks, std::vector<std::string> nomral_vector_landmarks);
		
			double computeTwistAngleForTarget(hbm::Metadata c_meta, hbm::FEModel c_fem, std::vector<double> target1__coords, std::vector<double> target2__coords, std::vector<std::string> reference_landmarks, std::vector<std::string> nomral_vector_landmarks);
		};


	}
}
#endif

