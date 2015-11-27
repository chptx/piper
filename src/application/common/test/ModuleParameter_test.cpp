#include "gtest/gtest.h"

#include "common/ModuleParameter.h"

using namespace piper;

TEST(ModuleParameter_test, init) {
    ModuleParameter setting;
    EXPECT_EQ(600,setting.getUInt("PhysPosiInter","affineDensity"));
}
