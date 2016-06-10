#ifndef PIPER_CONTOURS_PARSELINESKELETON_H
#define PIPER_CONTOURS_PARSELINESKELETON_H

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
#include "Joint.h"
#include "LineSkeleton.h" 
#include <queue>
namespace piper {
	namespace contours {

		/**
		*
		* @author Aditya Chhabra @date 2016 
		*/


		
                class CONTOURS_EXPORT ParseLineSkeleton {
		public:

                        ParseLineSkeleton();
                        ~ParseLineSkeleton();

						bool readSkeletonXml(hbm::FEModel& c_fem, hbm::Metadata& c_meta);

						bool skeleParse(tinyxml2::XMLElement*, Joint*);
						LineSkeleton skele;

						BodyRegion* parseSkeleInfo(tinyxml2::XMLElement*);

						

		};



	}
}
#endif

