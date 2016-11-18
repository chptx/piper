#include "hbm/HumanBodyModel.h"
#include "hbm/target.h"
#include "BodySectionPersonalizer/BodySectionPersonalizer.h"

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"


using namespace piper::hbm;
using namespace piper;

class BodySectionPersonalizer_test : public ::testing::Test {

protected:

    virtual void SetUp() {
        mypersonalizer.importBodySection("Bodysection.xml");
    }

    void checkBodysection() {
        EXPECT_EQ(2, mypersonalizer.getListBodySection().size());
        EXPECT_EQ("CALF_CIRC_L1", mypersonalizer.getListBodySection()[0]);
        EXPECT_EQ("CALF_CIRC_L2", mypersonalizer.getListBodySection()[1]);
        EXPECT_EQ(2, mypersonalizer.getListBodySectionDimension().size());
        EXPECT_EQ("CALF_CIRC_DOWN", mypersonalizer.getListBodySectionDimension()[0].first);
        EXPECT_EQ("CALF_CIRC_UP", mypersonalizer.getListBodySectionDimension()[1].first);
        EXPECT_EQ("CALF_CIRC_L1", mypersonalizer.getBodyDimension("CALF_CIRC_UP").getReferenceBodysection());
        EXPECT_EQ("CALF_CIRC_L2", mypersonalizer.getBodyDimension("CALF_CIRC_DOWN").getReferenceBodysection());
        EXPECT_EQ(BodyDimensionType::CIRC, mypersonalizer.BodyDimension_getType("CALF_CIRC_UP"));
        EXPECT_EQ(BodyDimensionType::WIDTH, mypersonalizer.BodyDimension_getType("CALF_CIRC_DOWN"));
        EXPECT_EQ("controlpoint_1", mypersonalizer.heightcontrolPoints());
    }

    BodySectionPersonalizer mypersonalizer;

};

TEST_F(BodySectionPersonalizer_test, read) {
    checkBodysection();
}

TEST_F(BodySectionPersonalizer_test, write) {
    // write current model to tmp
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_body_section_export.xml";
    mypersonalizer.exportBodySection(tmp.string());

    // read it
    mypersonalizer.clear();
    mypersonalizer.importBodySection(tmp.string());
    checkBodysection();
}

TEST(BodySection_test, initBodySection) {
    BodySection bodysection("test");
    EXPECT_TRUE("test"==bodysection.name());
    EXPECT_TRUE(0==bodysection.getControlPoints().size());
    EXPECT_TRUE(0==bodysection.getContourCoord().cols());
    EXPECT_FALSE(bodysection.hasControlPointatCenter());
    EXPECT_FALSE(bodysection.hasControlPointatMinMaxDepth());
    EXPECT_FALSE(bodysection.hasControlPointatMinMaxWidth());
    EXPECT_TRUE(0==bodysection.getcontrolPointsPosition().size());
    EXPECT_TRUE(0==bodysection.getSkinRegion().size());
    EXPECT_TRUE(0==bodysection.getRotationAngleAxial());
    EXPECT_TRUE(0==bodysection.getTiltangle());
    EXPECT_TRUE(0.0==bodysection.getPosition());
    //EXPECT_TRUE(0==bodysection.getRefFrameName().size());
    EXPECT_TRUE(0==bodysection.getProxLandmarks().size());
    EXPECT_TRUE(0==bodysection.getDistLandmarks().size());
    EXPECT_TRUE(hbm::Coord(0, 0, 0)==bodysection.getProxCenterCoord());
    EXPECT_TRUE(hbm::Coord(0, 0, 0)==bodysection.getDistCenterCoord());

}


//int main(int argc, char **argv) {
//    QCoreApplication app(argc, argv);
//    LoggingParameter::instance().addMessageHandler(piper::consoleMessageHandler);
//    ::testing::InitGoogleTest(&argc, argv);
//    return RUN_ALL_TESTS();
//}

