#include "hbm/HumanBodyModel.h"

#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

using namespace piper::hbm;

class HumanBodyModel_test : public ::testing::Test {

protected:

    virtual void SetUp() {
    }
};

TEST(open_model, HumanBodyModel_test) {
    std::string modelFile="data/model_01.xml";
    HumanBodyModel hbm(modelFile);
    EXPECT_EQ(21, hbm.fem().getNbNode());
    EXPECT_EQ(1, hbm.metadata().entities().size());
}

TEST(new_model, HumanBodyModel_test) {
    std::string sourceModelFile="data/model_01.dyn";
    HumanBodyModel hbm(FE_FORMAT::LS_DYNA, sourceModelFile);
    EXPECT_EQ(21, hbm.fem().getNbNode());
    EXPECT_EQ(0, hbm.metadata().entities().size());
}

TEST(write_model, HumanBodyModel_test) {
    std::string modelFile="data/model_01.xml";
    HumanBodyModel hbm01(modelFile);
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_hbm_test_HumanBodyModel.xml";
    hbm01.write(tmp.string());

    HumanBodyModel hbm02(tmp.string());
    EXPECT_EQ(21, hbm02.fem().getNbNode());
    EXPECT_EQ(1, hbm02.metadata().entities().size());
}
