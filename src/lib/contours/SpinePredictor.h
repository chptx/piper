#ifndef PIPER_CONTOURS_SPINEPREDICTOR_H
#define PIPER_CONTOURS_SPINEPREDICTOR_H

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
                * @brief A class which predicts the spine positioning
                *
		*
		* @author Aditya Chhabra @date 2016 
		*/


                class CONTOURS_EXPORT SpinePredictor {
		public:

                        SpinePredictor();
                        ~SpinePredictor();

//		private:
			//new
//		public:
                        void cervicalLateralFlexion(std::string name);
		};



	}
}
#endif

