#include "gtest/gtest.h"

#include "anatomyDB/FrameFactory.h"
#include "anatomyDB/query.h"

using namespace anatomydb;

TEST(computeFrameISB_test, init)
{
    FrameFactory & ff = FrameFactory::instance();
    EXPECT_TRUE(ff.isFrameRegistered("Pelvis_right_hip_frame"));
    EXPECT_TRUE(ff.isFrameRegistered("Pelvis_left_hip_frame"));
    EXPECT_TRUE(ff.isFrameRegistered("C3_frame"));
    EXPECT_EQ(3, ff.countFrameRegistered("C3_frame"));
    EXPECT_TRUE(ff.isFrameRegistered("T10_frame"));
    EXPECT_EQ(3, ff.countFrameRegistered("T10_frame"));
}

TEST(computeFrameISB_test, frameNames)
{
    for (std::string const& name : FrameFactory::instance().registeredFrameList()) {
        EXPECT_TRUE(anatomydb::exists(name)) << "frame: " << name;
        EXPECT_TRUE(anatomydb::isEntitySubClassOf(name, "Frame")) << "frame: " << name;
    }
}
