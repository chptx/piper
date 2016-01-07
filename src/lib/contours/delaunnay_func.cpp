#include "delaunnay_func.h"
#include <iostream>

namespace piper {
	namespace contours {


		DelaunnayFunc::DelaunnayFunc()
		{

		}

		double DelaunnayFunc::tet_volume(tet_element tet){

			std::vector<double> a, b, c;

			double volume;
			for (int i = 0; i < 4; i++)
			{
				a.push_back(tet_node_list[hash_tet_node[tet.v_label[i]]].p_x);
				b.push_back(tet_node_list[hash_tet_node[tet.v_label[i]]].p_y);
				c.push_back(tet_node_list[hash_tet_node[tet.v_label[i]]].p_z);
			}
			volume = abs((a[0] - a[3])*((b[1] - b[3])*(c[2] - c[3]) - (b[2] - b[3])*(c[1] - c[3])) - (a[1] - a[3])*((b[0] - b[3])*(c[2] - c[3]) - (b[2] - b[3])*(c[0] - c[3])) + (a[2] - a[3])*((b[0] - b[3])*(c[1] - c[3]) - (b[1] - b[3])*(c[0] - c[3]))) / 6;
			return volume;
		}




}
}