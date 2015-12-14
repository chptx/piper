#include "gtest/gtest.h"

#include "common/ModuleParameter.h"

using namespace piper;

TEST(ModuleParameter_test, init) {
    ModuleParameter setting;
    EXPECT_EQ(0,setting.getUInt("PhysPosiInter","affineDensity"));
    EXPECT_EQ(1000,setting.getUInt("PhysPosiDefo","affineDensity"));
}

TEST(ModuleParameter_test, parseXml) {
    ModuleParameter setting;
    tinyxml2::XMLDocument xmlProject;
    xmlProject.LoadFile("data/project_01.ppj");
    ASSERT_TRUE(!xmlProject.Error());
    setting.parseXml(xmlProject.RootElement());
    EXPECT_EQ(10,setting.getUInt("PhysPosiInter","affineDensity"));
    EXPECT_FLOAT_EQ(1e-3,setting.getFloat("PhysPosiInter","voxelSize"));
}
