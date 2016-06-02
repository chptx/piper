#include "units/units.h"

#include "gtest/gtest.h"

using namespace piper;

TEST(units_test, convertLength) {
    EXPECT_DOUBLE_EQ(1500., units::convert(1.5, units::Length::m, units::Length::mm)  );
    EXPECT_DOUBLE_EQ(1.5, units::convert(15., units::Length::cm, units::Length::dm)  );
}

TEST(units_test, convertWeight) {
    EXPECT_DOUBLE_EQ(1500., units::convert(1.5, units::Mass::kg, units::Mass::mg));
    EXPECT_DOUBLE_EQ(1.5, units::convert(15., units::Mass::cg, units::Mass::dg));
}

TEST(units_test, convertAge) {
    EXPECT_DOUBLE_EQ(18., units::convert(1.5, units::Age::year, units::Age::month));
    EXPECT_DOUBLE_EQ(1.5, units::convert(18.0, units::Age::month, units::Age::year));
}