#include "delaunnay_data_struct.h"
#include <iostream>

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


}
}