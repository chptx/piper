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
#include "SpaceTransform.h"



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

						SpaceTransform trans;
//		private:
			//new
//		public:


					

						std::vector<double> cervicalTwist(std::vector<double>, double);
						
						/**
						* Cervical Region Lateral Rotation.  For spinal movement in the lateral plane, cervical flexion angle is defined as the angle between the line of T1-C1 and the superior direction.
						* @param centoids. C1-C7 centroids.
						* @param all_nodes. Vector of Vector of vertebral Nodes (C1 to C7)
						* @param angle double argument. Input angle by the user by which the Knee Joint is rotated.
						* @param fracAngle. Fraction of the angles for re
						* @return void
						*/
						std::pair<std::vector<hbm::NodePtr>, std::vector<double>> cervicalLateralFlexion(std::vector<hbm::NodePtr > centroids, double angle, hbm::Id frameId, std::vector<double>[3], hbm::FEModel& c_fem);

						std::pair<std::vector<Eigen::MatrixXd>, std::vector<double>> cervicalLateralFlexionBasic(std::vector<Eigen::MatrixXd> centroids, double angle, std::vector<double>[3], Eigen::MatrixXd axis);

						

				};



	}
}
#endif

