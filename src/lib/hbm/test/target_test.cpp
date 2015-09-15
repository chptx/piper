#include "hbm/target.h"

#include "gtest/gtest.h"

using namespace piper::hbm;

class target_test : public ::testing::Test {

protected:

    virtual void SetUp()
    {
        targetList.read("data/target_01.xml");
    }

    void checkFrameOrientationTarget()
    {
        EXPECT_EQ(1, targetList.anthropometricLength.size());
        AnthropometricLengthTarget const& target = targetList.anthropometricLength.front();
        EXPECT_EQ("Left_femur_head", target.landmarkA);
        EXPECT_EQ("Left_femur_medial_epicondyle", target.landmarkB);
        EXPECT_EQ(300., target.value());
    }

    TargetList targetList;
};

TEST_F(target_test, FrameOrientationTarget) {
    checkFrameOrientationTarget();
}
