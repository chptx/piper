#ifndef PIPER_CONTOURS_PARSECONTOURCL_H
#define PIPER_CONTOURS_PARSECONTOURCL_H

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
#include"processing_func.h"
#include "hbm/contourCLj.h"
#include "hbm/contourCLbr.h"
#include "hbm/contourCL.h" 
#include <queue>
namespace piper {
	namespace contours {

		/**
		*
		* @author Aditya Chhabra @date 2016 
		*/


		
            class CONTOURS_EXPORT ParseContourCL {
		public:

                ParseContourCL();
                ~ParseContourCL();

				ProcessingFunc process_func;

                bool readSkeletonXml(hbm::FEModel& c_fem, hbm::Metadata& c_meta);

				bool skeleParse(tinyxml2::XMLElement*, hbm::ContourCLj*, hbm::Metadata& c_meta);

				hbm::ContourCLbr* parseSkeleInfo(tinyxml2::XMLElement*);

				bool readContourCLxml(hbm::FEModel& c_fem, hbm::Metadata& c_meta);

				bool populateInfo(tinyxml2::XMLElement*, hbm::Metadata& c_meta, hbm::ContourCLj*, hbm::FEModel& c_fem );


		};



	}
}
#endif

