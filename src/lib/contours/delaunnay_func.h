#ifndef PIPER_HBM_DelaunayFunc_H
#define PIPER_HBM_DelaunayFunc_H



#include <iostream>
#include <unordered_map>
#include <vector>
#include "hbm/FEModel.h"
//#include "hbm/vectors.h"
#include "vector_func.h"
//#include "hbm/repositioning.h"
//#include "hbm/repoconst.h"
#include "hbm/Contour.h"
#include <iostream>
#include <sstream>
#include <fstream>
//#include "hbm/structures_del.h"
#include <math.h>
#include <algorithm>
#include <iomanip>
#include <time.h>
#include <list>
#include "delaunnay_data_struct.h"
#include "processing_func.h"
#define PI 3.1415926535897932384626433832795

using namespace piper::contours;

using namespace std;
using namespace piper::contours;

namespace piper {
	namespace contours {
		using namespace std;

		class DelaunnayFunc
		{

		public:
			string delaunayInputFileName = "tetGen_input.node";

			string tetNodeListInputFileName = "keypoints.1.node";
			string tetListInputFileName = "keypoints.1.ele";
			string mapNode2TetOutputFileName = "map_node_file.txt";
			string nodeListForMappingFileName = "transform_node.txt";

			string txTetNodeListInputFileName = "GHBMC_Hip_Joint_DelaunayInputTx.1.node";
			string txNodeListOutputFileName = "keypointstx.node";
			string new_node_FileName = "new_nodes.txt";
			string skippedNodesOutputFileName = "skipped_nodes_file.txt";
			string keywordFileName = "model.k";
			string tranformedKeywordFileName = "model_transformed.k";

			ProcessingFunc repo;
		private:

			std::vector<Node*> node_list;
			std::vector<point> tet_node_list;
			vector<tet_element> tet_list;
			vector<volume_cordinates> mapped_node_list;
			//Mapping of node id's to the indices in node_list
			map<Id, int> hash_node;
			map<int, int> hash_tet_node;
			std::vector<point> vec_pt;
			//Mapping of tet element id's to the indices in tet_list
			map<int, int> hash_tet;
			map<int, int> hash_map_node;
			point pt;
			//			double tet_volume(tet_element tet);
			//			double mtet_volume(tet_element tet, int j);
			// private functions for contour generation

			//double volume_tet(point p1, point p2, point p3, point p4);
			//			double volume_tet(const Node& p1, const Node& p2, const Node& p3, const Node& p4)


			inline double volume_tet(const point& p1, const point& p2, const point& p3, const point& p4)
			{
				//double volume = abs((a[0]-a[3])*((b[1]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[1]-c[3]))-(a[1]-a[3])*((b[0]-b[3])*(c[2]-c[3])-(b[2]-b[3])*(c[0]-c[3]))+(a[2]-a[3])*((b[0]-b[3])*(c[1]-c[3])-(b[1]-b[3])*(c[0]-c[3])))/6;

				double volume = ((p1.p_x - p4.p_x)*((p2.p_y - p4.p_y)*(p3.p_z - p4.p_z) - (p3.p_y - p4.p_y)*(p2.p_z - p4.p_z)) - (p2.p_x - p4.p_x)*((p1.p_y - p4.p_y)*(p3.p_z - p4.p_z) - (p3.p_y - p4.p_y)*(p1.p_z - p4.p_z)) + (p3.p_x - p4.p_x)*((p1.p_y - p4.p_y)*(p2.p_z - p4.p_z) - (p2.p_y - p4.p_y)*(p1.p_z - p4.p_z))) / 6;

				return volume;
			}


			class point_z_comparator
			{
			public:
                bool operator() (point const& a, point const& b)
				{
					return (a.p_z < b.p_z);
				}
			};

			class zmin_comparator
			{
			public:

                bool operator() (pair<vector<int>::size_type, double> const& a, pair<vector<int>::size_type, double> const& b)
				{
					return (a.second < b.second);
				}
			};

			//			bool tet_contains_point(const Node* p, const Node* p0, const Node* p1, const Node* p2, const Node* p3, vector<double>& vol_coord);


			inline bool tet_contains_point(const point& p, const point& p0, const point& p1, const point& p2, const point& p3, vector<double>& vol_coord)
			{
				bool result = false;

				// tolerances
				double d_sum = 0.0;

				double vol_tet = volume_tet(p0, p1, p2, p3);

				vol_coord[0] = volume_tet(p, p1, p2, p3) / vol_tet;
				vol_coord[1] = volume_tet(p0, p, p2, p3) / vol_tet;
				vol_coord[2] = volume_tet(p0, p1, p, p3) / vol_tet;
				vol_coord[3] = volume_tet(p0, p1, p2, p) / vol_tet;
				/*
				if ( (vol_coord[0] >= 0.0 - d_sum && vol_coord[0] <= 1.0 + d_sum) &&
				(vol_coord[1] >= 0.0 - d_sum && vol_coord[1] <= 1.0 + d_sum) &&
				(vol_coord[2] >= 0.0 - d_sum && vol_coord[2] <= 1.0 + d_sum) &&
				(vol_coord[3] >= 0.0 - d_sum && vol_coord[3] <= 1.0 + d_sum) )*/

				if ((vol_coord[0] >= -d_sum) &&
					(vol_coord[1] >= -d_sum) &&
					(vol_coord[2] >= -d_sum) &&
					(vol_coord[3] >= -d_sum))

					/*
					if ( (vol_coord[0] <= 1.0 + d_sum) &&
					(vol_coord[1] <= 1.0 + d_sum) &&
					(vol_coord[2] <= 1.0 + d_sum) &&
					(vol_coord[3] <= 1.0 + d_sum) &&
					*/

					//( (vol_coord[0] + vol_coord[1] + vol_coord[2] + vol_coord[3]) > (1.0 - d_sum) ) && 
					//( (vol_coord[0] + vol_coord[1] + vol_coord[2] + vol_coord[3]) < (1.0 + d_sum) ) )
				{
					result = true;
				}

				return result;
			}

			//			HANDLE out;

		public:
			DelaunnayFunc();


			double tet_volume(tet_element tet);

			string subDirPrefix;

			void delaunayTetGen(string fileName);




			void readTetNodeListFile(string node_fileName);


			void readTetListFile(string fileName, int calc_volume = 0);
//This should be improved, added it to resolve the linux build error, because delaunay code is referring itoa.

			void reverse(char str[], int length);
            // Implementation of itoa()
			char* itoa(int num, char* str, int base);


			void mappingNodesToTet4(std::vector<Node*>& nodes_for_mapping);

			void mappingNodesToTxTets(string node_fileName);



		





		









			
			




			
			void clear_all();


			std::vector<point> call_delaunay(string tetGen_file, string final_tet_file, vector<Node*>& mapping_nodes);

			std::vector<point> call_delaunay_2(string tetGen_file, string final_tet_file, vector<Node*>& mapping_nodes);




			bool mapping;







		};






	
	}

}
#endif

