#include "gtest/gtest.h"

#include "common/ModuleParameter.h"

using namespace piper;

TEST(ModuleParameter_test, init) {
    ModuleParameter setting;
    EXPECT_EQ(0,setting.getUInt("PhysPosiInter","affineDensity"));
    EXPECT_EQ(1000,setting.getUInt("PhysPosiDefo","affineDensity"));
}
