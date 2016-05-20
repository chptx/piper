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
        EXPECT_EQ(1, mypersonalizer.getListBodySectionDimension().size());
        EXPECT_EQ("CALF_CIRC", mypersonalizer.getListBodySectionDimension()[0].first);
        EXPECT_EQ(BodyDimensionType::CIRC, mypersonalizer.getBodyDimension("CALF_CIRC").getType());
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

//int main(int argc, char **argv) {
//    QCoreApplication app(argc, argv);
//    LoggingParameter::instance().addMessageHandler(piper::consoleMessageHandler);
//    ::testing::InitGoogleTest(&argc, argv);
//    return RUN_ALL_TESTS();
//}

