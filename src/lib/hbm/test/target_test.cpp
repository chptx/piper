#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

#include "hbm/target.h"

using namespace piper::hbm;

class target_test : public ::testing::Test {

protected:

    virtual void SetUp()
    {
        targetList.read("data/target_01.xml");
    }

    void checkAnthropometricLengthTarget()
    {
        EXPECT_EQ(1, targetList.anthropometricLength.size());
        AnthropometricLengthTarget const& target = targetList.anthropometricLength.front();
        EXPECT_EQ("Left_femur_length", target.name());
        EXPECT_EQ("Left_femur_head", target.landmarkA);
        EXPECT_EQ("Left_femur_medial_epicondyle", target.landmarkB);
        EXPECT_EQ(300., target.value());
    }

    void checkLandmarkTarget()
    {
        EXPECT_EQ(1, targetList.landmark.size());
        LandmarkTarget const& target = targetList.landmark.front();
        EXPECT_EQ("Tip_of_the_nose", target.name());
        EXPECT_EQ("Tip_of_the_nose", target.landmark);
        Coord p; p << 50, 0, 150;
        EXPECT_TRUE(target.value().isApprox(p));
    }

	void checkScalingParameterTarget()
	{
		EXPECT_EQ(1, targetList.scalingparameter.size());
		ScalingParameterTarget const& target = targetList.scalingparameter.front();
		EXPECT_EQ("YoungModulusMaterialtarget", target.name());
		EXPECT_EQ("YoungModulusMaterial", target.hbmparameter);
		double checkvalue = 0.52;
		EXPECT_EQ(checkvalue, target.value());
	}
	
	TargetList targetList;
};

TEST_F(target_test, AnthropometricLengthTarget) {
    checkAnthropometricLengthTarget();
}

TEST_F(target_test, ScalingParameterTarget) {
	checkScalingParameterTarget();
}


TEST_F(target_test, LandmarkTarget) {
	checkLandmarkTarget();
}

TEST_F(target_test, write) {
    // write current target to tmp
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_hbm_test_target.xml";
    targetList.write(tmp.string());

    // read it
    targetList.clear();
    targetList.read(tmp.string());
    checkAnthropometricLengthTarget();
    checkLandmarkTarget();
	checkScalingParameterTarget();
}
