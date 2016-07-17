#ifndef PIPER_CONTOURS_SPLINE_H
#define PIPER_CONTOURS_SPLINE_H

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
#include "delaunnay_data_struct.h"
#include <math.h>
#include "matrix.h"
namespace piper {
	namespace contours {

		/**
		* @brief A class which involves the data structure of Spline.
		* It is intended for defining the tangent spline.  
		*
		* @author Aditya Chhabra @date 2016 
		*/

		class CONTOURS_EXPORT Spline {
		public:
			Spline(void);
			~Spline(void);


			std::string point0;
			std::string point1;
			std::string tangent1;
			std::string tangent2;


			std::vector <hbm::Node> IPs;		//input// 4 Interpolation points (points through with the curve should pass
			std::vector <double> ui;		//input// Assumed or computed Uis of the 4 interpolation points

			std::vector <hbm::Node> CPs;		// Controls points in case of bezier curve // should be computed
			//Matrix b_mat(int, int);	 // B the control points matrix

			std::vector <hbm::Node> Upd_CPs;		// Updated controls points in case of bezier curve // modify CPs according to the requirement and store in Upd_CPs


			std::vector <hbm::Node> ini_points;
			std::vector <hbm::Node> trans_points;



			//void compute_points_on_spline(spline s, int num);
			void compute_points_on_spline(int num);
			void compute_points_on_Upd_spline(int num);



/*			vector <point> IPs;		//input// 4 Interpolation points (points through with the curve should pass
			vector <double> ui;		//input// Assumed or computed Uis of the 4 interpolation points

			vector <point> CPs;		// Controls points in case of bezier curve // should be computed
			//Matrix b_mat(int, int);	 // B the control points matrix

			vector <point> Upd_CPs;		// Updated controls points in case of bezier curve // modify CPs according to the requirement and store in Upd_CPs


			vector <point> ini_points;
			vector <point> trans_points;



			//void compute_points_on_spline(spline s, int num);
			void compute_points_on_spline(int num);
			void compute_points_on_Upd_spline(int num);

			*/
		};



	}
}
#endif

