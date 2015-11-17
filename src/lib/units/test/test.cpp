#include "units/units.h"

#include "gtest/gtest.h"

using namespace piper::hbm;

TEST(units_test, convertLength) {
    EXPECT_DOUBLE_EQ(1500., units::convert(1.5, units::Length::m, units::Length::mm)  );
}
