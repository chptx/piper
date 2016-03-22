#include "gtest/gtest.h"

#include "anatomyDB/FrameFactory.h"
#include "anatomyDB/computeFrameISB.h"

using namespace anatomydb;
using namespace anatomydb::isb;

TEST(computeFrameISB_test, init)
{
    FrameFactory & ff = FrameFactory::instance();
    EXPECT_TRUE(ff.isFrameRegistered("Pelvis_Right_hip"));
    EXPECT_TRUE(ff.isFrameRegistered("Pelvis_Left_hip"));
}
