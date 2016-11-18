#include "hbm/HumanBodyModel.h"
#include "hbm/target.h"
#include "BodySectionPersonalizer/AnthropoModel.h"

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"


using namespace piper::hbm;
using namespace piper::anthropometricmodel;

class BodySectionPersonalizer_test : public ::testing::Test {

protected:

    virtual void SetUp() {
        mypersonalizer.read("Bodysection.xml");
    }

    void checkAnthropoModel() {
        EXPECT_EQ(2, mypersonalizer.listAnthropoBodySegment().size());
        EXPECT_EQ("forearm_hand", mypersonalizer.listAnthropoBodySegment()[0]);
        EXPECT_EQ("shoulder_elbow", mypersonalizer.listAnthropoBodySegment()[1]);
        EXPECT_EQ(2, mypersonalizer.listAnthropoBodySection().size());
        EXPECT_EQ("section_1", mypersonalizer.listAnthropoBodySection()[0]);
        EXPECT_EQ("section_2", mypersonalizer.listAnthropoBodySection()[1]);
        EXPECT_EQ(2, mypersonalizer.listAnthropoBodyDimension().size());
        EXPECT_EQ("dim_1", mypersonalizer.listAnthropoBodyDimension()[0]);
        EXPECT_EQ("dim_2", mypersonalizer.listAnthropoBodyDimension()[1]);
        EXPECT_EQ("controlpoint_1", mypersonalizer.heightcontrolPoints());
    }

    AnthropoModel mypersonalizer;

};

TEST_F(BodySectionPersonalizer_test, read) {
    checkAnthropoModel();
}

TEST_F(BodySectionPersonalizer_test, write) {
    // write current model to tmp
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_body_section_export.xml";
    mypersonalizer.write(tmp.string());

    // read it
    mypersonalizer.clearAnthropoModel();
    mypersonalizer.read(tmp.string());
    checkAnthropoModel();
}

//TEST(BodySection_test, initBodySection) {
//    BodySection bodysection("test");
//    EXPECT_TRUE("test"==bodysection.name());
//    EXPECT_TRUE(0==bodysection.getControlPoints().size());
//    EXPECT_TRUE(0==bodysection.getContourCoord().cols());
//    EXPECT_FALSE(bodysection.hasControlPointatCenter());
//    EXPECT_FALSE(bodysection.hasControlPointatMinMaxDepth());
//    EXPECT_FALSE(bodysection.hasControlPointatMinMaxWidth());
//    EXPECT_TRUE(0==bodysection.getcontrolPointsPosition().size());
//    EXPECT_TRUE(0==bodysection.getSkinRegion().size());
//    EXPECT_TRUE(0==bodysection.getRotationAngleAxial());
//    EXPECT_TRUE(0==bodysection.getTiltangle());
//    EXPECT_TRUE(0.0==bodysection.getPosition());
//}


//int main(int argc, char **argv) {
//    QCoreApplication app(argc, argv);
//    LoggingParameter::instance().addMessageHandler(piper::consoleMessageHandler);
//    ::testing::InitGoogleTest(&argc, argv);
//    return RUN_ALL_TESTS();
//}

