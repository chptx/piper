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
namespace piper {
	namespace contours {

		/**
		* @brief A class which defines the full HumanBodySkeleton.
		* It is prepopulated by the landmarks when we load the contour module.
		* It inherits the Joint and Edge Class
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class CONTOURS_EXPORT HbmSkeleton {
		public:

			HbmSkeleton();
			~HbmSkeleton();

		};



	}
}
#endif

