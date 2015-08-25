#include "common/target.h"

#include "gtest/gtest.h"

using namespace piper;

class target_test : public ::testing::Test {

protected:

    virtual void SetUp()
    {
        targetList.read("data/target_01.xml");
    }

    void checkFrameOrientationTarget()
    {
        EXPECT_EQ(1, targetList.frameOrientation.size());
        EXPECT_TRUE(targetList.frameOrientation.find("A_to_B")!=targetList.frameOrientation.end());
        FrameOrientationTarget const& target = targetList.frameOrientation["A_to_B"];
        EXPECT_EQ(1, target.frameA);
        EXPECT_EQ(2, target.frameB);
        EXPECT_EQ(0., target.value().x());
        EXPECT_EQ(0., target.value().y());
        EXPECT_EQ(0., target.value().z());
        EXPECT_EQ(1., target.value().w());

    }

    TargetList targetList;
};

TEST_F(target_test, FrameOrientationTarget) {
    checkFrameOrientationTarget();
}
