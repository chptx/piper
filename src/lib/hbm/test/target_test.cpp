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

    void checkJointTarget()
    {
        EXPECT_EQ(1, targetList.joint.size());
        JointTarget const& target = targetList.joint.front();
        EXPECT_EQ("Left_hip", target.name());
        EXPECT_EQ("Left_hip_joint", target.joint);
        EXPECT_TRUE(target.value().find(0)==target.value().end());
        EXPECT_TRUE(target.value().find(1)==target.value().end());
        EXPECT_TRUE(target.value().find(2)==target.value().end());
        ASSERT_TRUE(target.value().find(3)!=target.value().end());
        EXPECT_DOUBLE_EQ(0., target.value().at(3));
        ASSERT_TRUE(target.value().find(4)!=target.value().end());
        EXPECT_DOUBLE_EQ(0.78, target.value().at(4));
        ASSERT_TRUE(target.value().find(5)!=target.value().end());
        EXPECT_DOUBLE_EQ(0., target.value().at(5));
    }

    TargetList targetList;
};

TEST_F(target_test, AnthropometricLengthTarget) {
    checkAnthropometricLengthTarget();
}

TEST_F(target_test, LandmarkTarget) {
    checkLandmarkTarget();
}

TEST_F(target_test, JointTarget) {
    checkJointTarget();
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
    checkJointTarget();
}
