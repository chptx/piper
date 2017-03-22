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
        mypersonalizer.read("anthropoModelTest.xml");
    }

    void checkAnthropoModel() {
        EXPECT_EQ(2, mypersonalizer.listAnthropoBodySegment().size());
        EXPECT_TRUE(mypersonalizer.hasAnthropoBodySegment("forearm_hand"));
        EXPECT_TRUE(mypersonalizer.hasAnthropoBodySegment("shoulder_elbow"));
        EXPECT_EQ(2, mypersonalizer.listAnthropoBodySection().size());
        EXPECT_TRUE(mypersonalizer.hasAnthropoBodySection("section_1"));
        EXPECT_TRUE(mypersonalizer.hasAnthropoBodySection("section_2"));
        EXPECT_EQ(2, mypersonalizer.listAnthropoBodyDimension().size());
        EXPECT_TRUE(mypersonalizer.hasAnthropoBodyDimension("dim_1"));
        EXPECT_TRUE(mypersonalizer.hasAnthropoBodyDimension("dim_2"));
        EXPECT_TRUE(mypersonalizer.getAnthropoBodyDimension("dim_1")->isScalingRelative());
        EXPECT_FALSE(mypersonalizer.getAnthropoBodyDimension("dim_2")->isScalingRelative());
        EXPECT_TRUE(mypersonalizer.getAnthropoComponent("section_1")->getParent()->name() == "shoulder_elbow");
        EXPECT_TRUE(mypersonalizer.getAnthropoComponent("shoulder_elbow")->getChildren().size() == 1);
        EXPECT_FALSE(mypersonalizer.getAnthropoComponent("shoulder_elbow")->getChildren().find(mypersonalizer.getAnthropoBodySection("section_1")) == mypersonalizer.getAnthropoComponent("shoulder_elbow")->getChildren().end());
        EXPECT_TRUE(mypersonalizer.getAnthropoBodySection("section_1")->centerOnParent());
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

TEST_F(BodySectionPersonalizer_test, setRelactiveScaling) {
    mypersonalizer.setScalingRelative(true);
    EXPECT_TRUE(mypersonalizer.getAnthropoBodyDimension("dim_1")->isScalingRelative());
    EXPECT_TRUE(mypersonalizer.getAnthropoBodyDimension("dim_2")->isScalingRelative());
    mypersonalizer.setScalingRelative(false);
    EXPECT_FALSE(mypersonalizer.getAnthropoBodyDimension("dim_1")->isScalingRelative());
    EXPECT_FALSE(mypersonalizer.getAnthropoBodyDimension("dim_2")->isScalingRelative());
}

TEST_F(BodySectionPersonalizer_test, overconstrained) {
    AnthropoModel mypersonalizer; 
    //mypersonalizer.read("anthropoModelTest_overconstrainted1.xml");
    EXPECT_NO_THROW(mypersonalizer.read("anthropoModelTest_overconstrainted1.xml"), std::runtime_error);
    EXPECT_THROW(mypersonalizer.read("anthropoModelTest_overconstrainted2.xml"), std::runtime_error);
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

