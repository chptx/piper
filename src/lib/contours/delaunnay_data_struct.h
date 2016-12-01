#ifndef PIPER_delaunnay_data_struct_H
#define PIPER_delaunnay_data_struct_H

#pragma warning(disable:4251) // this should eventually be removed and dealt with properly through pImpl or other means

//#define CONTOURS_EXPORT __declspec( dllexport )

#ifdef WIN32
#	ifdef contours_EXPORTS
#		define CONTOURS_EXPORT __declspec( dllexport )
#	else
#		define CONTOURS_EXPORT __declspec( dllimport )
#	endif
#else
#	define CONTOURS_EXPORT
#endif


#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>


namespace piper {
	namespace contours {


		class point{
		public:


			//The vector list of vertices
			int point_id;
			double p_x;
			double p_y;
			double p_z;


			//Constructor
			point();

			point(int id, double x, double y, double z);

		};

		class CONTOURS_EXPORT tet_element{
				public:

					//Id of tet
					int id_label;

					//The vector list of vertices
					std::vector<int> v_label;
					double volume;
	
					//Constructor
					tet_element();
	
					tet_element(int l, std::vector<int> vertices);
			};

		class CONTOURS_EXPORT volume_cordinates{

				public:
					int node_label;
					int tet_id;
					std::vector<double> v_ratio;
					volume_cordinates(int l, int t_id, std::vector<double> ratios);
				};


		class CONTOURS_EXPORT tet_element_new
		{
		public:
			tet_element t;
			double zmin;
			double zmax;
			double ymin;
			double ymax;
			double xmin;
			double xmax;

			tet_element_new()
			{
			}

		};



	
	}

}
#endif

