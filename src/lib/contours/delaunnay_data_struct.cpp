#include "delaunnay_data_struct.h"
#include <iostream>


using namespace std;
using namespace piper::hbm;

namespace piper {
	namespace contours {

		point::point()
		{
		}


		point::point(int id, double x, double y, double z){
			point_id = id;
			p_x = x;
			p_y = y;
			p_z = z;
		}


		tet_element::tet_element()
		{
		}


		tet_element::tet_element(int l, vector<int> vertices){
			int size = vertices.size();
			if (size != 4)
			{
				cout << "Invalid Mesh";
				exit(0);
			}
			id_label = l;

			for (int i = 0; i<4; i++)
			{
				v_label.push_back(vertices[i]);
			}

		}

		volume_cordinates::volume_cordinates(int l, int t_id, vector<double> ratios){
			{
				int size = ratios.size();
				if (size != 4)
				{
					cout << "Invalid Mesh";
					exit(0);
				}
				node_label = l;
				tet_id = t_id;
				for (int i = 0; i<4; i++)
				{
					v_ratio.push_back(ratios[i]);
				}
			}

		}

}
}