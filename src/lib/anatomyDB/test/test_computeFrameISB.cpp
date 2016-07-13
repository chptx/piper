#include "gtest/gtest.h"

#include "anatomyDB/FrameFactory.h"

using namespace anatomydb;

TEST(computeFrameISB_test, init)
{
    FrameFactory & ff = FrameFactory::instance();
    EXPECT_TRUE(ff.isFrameRegistered("Pelvis_right_hip_frame"));
    EXPECT_TRUE(ff.isFrameRegistered("Pelvis_left_hip_frame"));
    EXPECT_TRUE(ff.isFrameRegistered("C3_frame"));
    EXPECT_TRUE(ff.isFrameRegistered("T10_frame"));
}
}
