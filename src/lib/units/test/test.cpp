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


TEST(units_test, LengthUnit) {
    units::LengthUnit test;
    EXPECT_EQ("m", test.getUnitStr());
    EXPECT_EQ(units::Length::m, test.getUnit());
    double testvalue = 7;
    test.convert(testvalue, units::Length::mm);
    EXPECT_EQ(7000, testvalue);
    test.setUnit(units::Length::mm);
    EXPECT_EQ("mm", test.getUnitStr());
    EXPECT_EQ(units::Length::mm, test.getUnit());
    test.setDefaultunit();
    EXPECT_EQ("m", test.getUnitStr());
    EXPECT_EQ(units::Length::m, test.getUnit());
}

TEST(units_test, AgeUnit) {
    units::AgeUnit test;
    EXPECT_EQ("year", test.getUnitStr());
    EXPECT_EQ(units::Age::year, test.getUnit());
    double testvalue = 7;
    test.convert(testvalue, units::Age::month);
    EXPECT_EQ(7*12, testvalue);
    test.setUnit(units::Age::month);
    EXPECT_EQ("month", test.getUnitStr());
    EXPECT_EQ(units::Age::month, test.getUnit());
    test.setDefaultunit();
    EXPECT_EQ("year", test.getUnitStr());
    EXPECT_EQ(units::Age::year, test.getUnit());
}


TEST(units_test, MassUnit) {
    units::MassUnit test;
    EXPECT_EQ("kg", test.getUnitStr());
    EXPECT_EQ(units::Mass::kg, test.getUnit());
    double testvalue = 7;
    test.convert(testvalue, units::Mass::mg);
    EXPECT_EQ(7000, testvalue);
    test.setUnit(units::Mass::mg);
    EXPECT_EQ("mg", test.getUnitStr());
    EXPECT_EQ(units::Mass::mg, test.getUnit());
    test.setDefaultunit();
    EXPECT_EQ("kg", test.getUnitStr());
    EXPECT_EQ(units::Mass::kg, test.getUnit());
}