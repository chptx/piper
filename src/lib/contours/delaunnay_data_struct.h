#ifndef PIPER_HBM_delaunnay_data_struct_H
#define PIPER_HBM_delaunnay_data_struct_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <iostream>
#include <unordered_map>
#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>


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

		class tet_element{
				public:

					//Id of tet
					int id_label;

					//The vector list of vertices
					vector<int> v_label;
					double volume;
	
					//Constructor
					tet_element();
	
					tet_element(int l, vector<int> vertices);
			};

			class volume_cordinates{

				public:
					int node_label;
					int tet_id;
					vector<double> v_ratio;
					volume_cordinates(int l, int t_id, vector<double> ratios);
				};






	
	}

}
#endif

