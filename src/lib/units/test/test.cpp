#include "units/units.h"

#include "gtest/gtest.h"

using namespace piper;

TEST(units_test, convertLength) {
    EXPECT_DOUBLE_EQ(1500., units::convert(1.5, units::Length::m, units::Length::mm)  );
    EXPECT_DOUBLE_EQ(1.5, units::convert(15., units::Length::cm, units::Length::dm)  );
}
