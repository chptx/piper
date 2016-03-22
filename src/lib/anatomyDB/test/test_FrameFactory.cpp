#include "gtest/gtest.h"

#include "anatomyDB/FrameFactory.h"

using namespace anatomydb;

void Center_of_AB(Frame& frame)
{
    FrameFactory & ff = FrameFactory::instance();
    frame.translation() = (ff.landmark("A")+ff.landmark("B"))/2;
}

TEST(FrameFactory_test, init)
{
    FrameFactory & ff = FrameFactory::instance();
    ff.registerFrame("Center_of_AB", Center_of_AB);
    ff.addLandmark("A", Vector3(1,0,0));
    ff.addLandmark("B", Vector3(0,1,0));
    ASSERT_TRUE(FrameFactory::instance().isFrameRegistered("Center_of_AB"));
}

TEST(FrameFactory_test, landmark)
{
    FrameFactory & ff = FrameFactory::instance();
    EXPECT_NO_THROW(ff.landmark("A"));
    EXPECT_THROW(ff.landmark("C"), std::runtime_error);
}

TEST(FrameFactory_test, frame)
{
    FrameFactory & ff = FrameFactory::instance();
    Frame I;
    EXPECT_NO_THROW(ff.computeFrame("Center_of_AB", I));
    EXPECT_TRUE(I.translation().isApprox(Vector3(0.5,0.5,0)));
    EXPECT_TRUE(I.rotation().isIdentity());
    EXPECT_THROW(ff.computeFrame("Center_of_CD", I), std::runtime_error);
}
