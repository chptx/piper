#ifndef PIPER_CONTOURS_CONTOURSHBMINTERFACE_H
#define PIPER_CONTOURS_CONTOURSHBMINTERFACE_H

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

		class ContoursHbmInterface {
		public:


		};
	}
}
#endif

