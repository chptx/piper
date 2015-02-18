#include "hbm/HumanBodyModel.h"

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;

class HumanBodyModel_test : public ::testing::Test {

protected:

    virtual void SetUp() {
    }
};

TEST(read, HumanBodyModel_test) {
    HumanBodyModel hbm;
    hbm.read("data/model_01.xml");
    EXPECT_EQ(21, hbm.fem().getNbNode());
    EXPECT_EQ(1, hbm.metadata().entities().size());
}

TEST(setSource, HumanBodyModel_test) {
    HumanBodyModel hbm;
    hbm.setSource(FE_FORMAT::LS_DYNA, "data/model_01.dyn");
    EXPECT_EQ(21, hbm.fem().getNbNode());
    EXPECT_EQ(0, hbm.metadata().entities().size());
}

TEST(write, HumanBodyModel_test) {
    HumanBodyModel hbm01("data/model_01.xml");
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_hbm_test_HumanBodyModel.xml";
    hbm01.write(tmp.string());

    HumanBodyModel hbm02(tmp.string());
    EXPECT_EQ(21, hbm02.fem().getNbNode());
    EXPECT_EQ(1, hbm02.metadata().entities().size());
}
