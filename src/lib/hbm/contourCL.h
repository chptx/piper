#ifndef PIPER_HBM_CONTOURCL_H
#define PIPER_HBM_CONTOURCL_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif
#include "contourCLj.h"
#include "contourCLbr.h"
#include <queue>
#include <stack>
namespace piper {
	namespace hbm {

		/**
		* @brief A class which defines the full HumanBody on the basis of bodyregions.
		* It is prepopulated by the landmarks when we load the contour module.
		* It represents the hierarchical structure of Skeleton or Structure of Skeleton in tree format
		*
		/// linear representation of skeleton hierarchy 
        Pelvis
		 Torso
		  Neck
		   Head
		  ShoulderL
		   ElbowL
		    WristL
		  ShoulderR
		    ElbowR
		     WristR
         HipL
		  KneeL
		   AnkleL
         HipR
		  KneeR
		   AnkleR            
		*
		* @author Aditya Chhabra @date 2016 
		*/


		
        class HBM_EXPORT ContourCL {
            public:

                ContourCL();
                ~ContourCL();
				void printSkele();
				
            

                ContourCLbr* root;  //pointer to body region
 //               piper::contours::ContoursHbmInterface conthbm;
				ContourCLj* findparentJoint(std::string);

				ContourCLj* getJoint(std::string);

				ContourCLbr* getBodyRegion(std::string name);

				std::map<std::string, std::vector<std::string>> undefinedCLElements;

				
		};



	}
}
#endif

