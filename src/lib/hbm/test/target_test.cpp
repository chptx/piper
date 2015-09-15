#include <boost/filesystem.hpp>

#include "gtest/gtest.h"

#include "hbm/target.h"

using namespace piper::hbm;

class target_test : public ::testing::Test {

protected:

    virtual void SetUp()
    {
        targetList.read("data/target_01.xml");
    }

    void checkAnthropometricLengthTarget()
    {
        EXPECT_EQ(1, targetList.anthropometricLength.size());
        AnthropometricLengthTarget const& target = targetList.anthropometricLength.front();
        EXPECT_EQ("Left_femur_head", target.landmarkA);
        EXPECT_EQ("Left_femur_medial_epicondyle", target.landmarkB);
        EXPECT_EQ(300., target.value());
    }

    TargetList targetList;
};

TEST_F(target_test, AnthropometricLengthTarget) {
    checkAnthropometricLengthTarget();
}

TEST_F(target_test, write) {
    // write current target to tmp
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper_hbm_test_target.xml";
    targetList.write(tmp.string());

    // read it
    targetList.clear();
    targetList.read(tmp.string());
    checkAnthropometricLengthTarget();
}
