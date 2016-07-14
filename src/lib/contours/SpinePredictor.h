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
#include "vector_func.h"
#include "processing_func.h"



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
			ProcessingFunc repo;
                        SpinePredictor();
                        ~SpinePredictor();

//		private:
			//new
//		public:
						void cervicalLateralFlexion(std::vector<hbm::Node* > centroids, std::vector<std::vector<hbm::Node*> > all_nodes, double angle, std::vector<double> fracAngle);
		};



	}
}
#endif

