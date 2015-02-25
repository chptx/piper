#include "hbm/MathHelper.h"
#include "hbm/Frame.h"

#include <vector>

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;


TEST(quat_to_rotmat,MathHelper_test) {
	Orient rotcheck = {0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 1.0};
	Quaternion q(sqrt(2)/2, 0.0, 0.0, sqrt(2)/2.0);
	Orient rot;
	Quaternion_to_matrotation( q, rot);
	for (int n=0; n<8; n++) {
		EXPECT_GE(1e-6,std::abs(rotcheck[n] - rot[n]));
	}
}

TEST(frame_orientMat1,MathHelper_test) {
	Orient orient;
	Quaternion q, qcheck;
	Orient orientcheck = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0};
	Quaternion_from_matrotation( qcheck, orientcheck);
	Nodecoord org(0,0,0);
	Nodecoord first(1,0,0);
	Nodecoord plane(0,1,0);
	Frame::getMatOrientation( org, first, plane, Frame::AxisName::X, Frame::AxisName::Y, orient);
	Quaternion_from_matrotation( q, orient);
	EXPECT_TRUE(q==qcheck);
	for (int n=0; n<8; n++) {
		EXPECT_GE(1e-6,std::abs(orient[n] - orientcheck[n]));
	}
	//for (int n=0; n<8; n++) {
	//	EXPECT_GE(1e-6,std::abs(rotcheck[n] - rot[n]));
	//}
}

TEST(frame_orientMat2,MathHelper_test) {
	Orient orient;
	Quaternion q, qcheck;
	Orient orientcheck = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0};
	Quaternion_from_matrotation( qcheck, orientcheck);
	Nodecoord org(0,0,0);
	Nodecoord first(1,0,0);
	Nodecoord plane(0,0,1);
	Frame::getMatOrientation( org, first, plane, Frame::AxisName::X, Frame::AxisName::Z, orient);
	Quaternion_from_matrotation( q, orient);
	EXPECT_TRUE(q==qcheck);
	for (int n=0; n<8; n++) {
		EXPECT_GE(1e-6,std::abs(orient[n] - orientcheck[n]));
	}
}

TEST(frame_orientMat3,MathHelper_test) {
	Orient orient;
	Quaternion q, qcheck;
	Orient orientcheck = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0};
	Quaternion_from_matrotation( qcheck, orientcheck);
	Nodecoord org(0,0,0);
	Nodecoord first(0,1,0);
	Nodecoord plane(1,0,0);
	Frame::getMatOrientation( org, first, plane, Frame::AxisName::Y, Frame::AxisName::X, orient);
	Quaternion_from_matrotation( q, orient);
	EXPECT_TRUE(q==qcheck);
	for (int n=0; n<8; n++) {
		EXPECT_GE(1e-6,std::abs(orient[n] - orientcheck[n]));
	}
}

TEST(frame_orientMat4,MathHelper_test) {
	Orient orient;
	Quaternion q, qcheck;
	Orient orientcheck = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0};
	Quaternion_from_matrotation( qcheck, orientcheck);
	Nodecoord org(0,0,0);
	Nodecoord first(0,1,0);
	Nodecoord plane(0,0,1);
	Frame::getMatOrientation( org, first, plane, Frame::AxisName::Y, Frame::AxisName::Z, orient);
	Quaternion_from_matrotation( q, orient);
	EXPECT_TRUE(q==qcheck);
	for (int n=0; n<8; n++) {
		EXPECT_GE(1e-6,std::abs(orient[n] - orientcheck[n]));
	}
}

TEST(frame_orientMat5,MathHelper_test) {
	Orient orient;
	Quaternion q, qcheck;
	Orient orientcheck = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0};
	Quaternion_from_matrotation( qcheck, orientcheck);
	Nodecoord org(0,0,0);
	Nodecoord first(0,0,1);
	Nodecoord plane(1,0,0);
	Frame::getMatOrientation( org, first, plane, Frame::AxisName::Z, Frame::AxisName::X, orient);
	Quaternion_from_matrotation( q, orient);
	EXPECT_TRUE(q==qcheck);
	for (int n=0; n<8; n++) {
		EXPECT_GE(1e-6,std::abs(orient[n] - orientcheck[n]));
	}
}


TEST(frame_orientMat6,MathHelper_test) {
	Orient orient;
	Quaternion q, qcheck;
	Orient orientcheck = {1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0};
	Quaternion_from_matrotation( qcheck, orientcheck);
	Nodecoord org(0,0,0);
	Nodecoord first(0,0,1);
	Nodecoord plane(0,1,0);
	Frame::getMatOrientation( org, first, plane, Frame::AxisName::Z, Frame::AxisName::Y, orient);
	Quaternion_from_matrotation( q, orient);
	EXPECT_TRUE(q==qcheck);
	for (int n=0; n<8; n++) {
		EXPECT_GE(1e-6,std::abs(orient[n] - orientcheck[n]));
	}
}