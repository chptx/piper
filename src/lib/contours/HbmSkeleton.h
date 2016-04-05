#ifndef PIPER_CONTOURS_HBMSKELETON_H
#define PIPER_CONTOURS_HBMSKELETON_H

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
#include "Joint.h"
#include "BodyRegion.h"
namespace piper {
	namespace contours {

		/**
		* @brief A class which defines the full HumanBodySkeleton.
		* It is prepopulated by the landmarks when we load the contour module.
		* It represents the hierarchical structure of Skeleton or Structure of Skeleton in tree format
		*
		/// linear representation of skeleton hierarchy 
		Root
		 Torso
		  Neck
		   Head
		  ShoulderL
		   ElbowL
		    WristL
		  ShoulderR
		    ElbowR
		     WristR
		 Pelvis
		  HipL
		   KneeL
		    AnkleL
		  HipR
		   KneeR
		    AnkleR

		*
		* @author Aditya Chhabra @date 2016 
		*/

		class CONTOURS_EXPORT HbmSkeleton {
		public:

			HbmSkeleton();
			~HbmSkeleton();
			Joint neck, head, shoulder_l, elbow_l, wrist_l, shoulder_r, elbow_r, wrist_r, hip_l, knee_l, ankle_l, hip_r, knee_r, ankle_r;
			BodyRegion pelvis, torso, foot_l, foot_r, ankle_to_calf_l, ankle_to_calf_r, thigh_l, thigh_r, spine, edgeneck, edgehead, upperarm_l, lowerarm_l, forehand_l, upeerarm_r, lowerarm_r, forehand_r;


		};



	}
}
#endif

