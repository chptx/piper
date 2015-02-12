#include "hbm/HumanBodyModel.h"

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
