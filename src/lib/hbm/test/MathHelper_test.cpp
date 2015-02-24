#include "hbm/MathHelper.h"

#include <vector>

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;


TEST(quat_to_rotmat,MathHelper_test) {
	double rotcheck[9] = {0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 1.0};
	Quaternion q(sqrt(2)/2, 0.0, 0.0, sqrt(2)/2.0);
	double* rot=new double[9];
	Quaternion_to_matrotation( q, rot);
	for (int n=0; n<8; n++) {
		EXPECT_GE(1e-6,std::abs(rotcheck[n] - rot[n]));
	}


}