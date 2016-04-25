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
#include "ContoursHbmInterface.h"
#include "Joint.h"
#include "BodyRegion.h"
#include"Joint.h"
#include <queue>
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

			bool datastruc;
			int noOfChildren;
			Joint* jT;

			Joint * head;  // pointer to joint

			BodyRegion* headd;

			std::vector<Joint*> children;
			BodyRegion* root;
            ContoursHbmInterface conthbm;

			void insertskeleton(std::string jointname);
			void insertjoint(std::string nodename);
			void printSkeleton();
			void insertbodyregion(std::string nodename);
			void insertFirstNode(std::string nodename);
			void printnode();
			void insertHbmSkelHead(std::string jname);
			void printHeadSkele();
			void printwhole(Joint* jnt);
			void printtreeparse(hbm::FEModel& c_fem12, hbm::Metadata& c_meta12);
			void finalprint();
		};



	}
}
#endif

