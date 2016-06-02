#ifndef UNITS_UNITS_H
#define UNITS_UNITS_H

#include <map>
#include <string>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/si/mass.hpp>
#include <boost/units/systems/si/time.hpp>
#include <boost/units/systems/si/prefixes.hpp>

namespace piper {
namespace units {

using namespace boost::units;




/// length units
enum class Length {m, dm, cm, mm};
/// Mass units
enum class Mass { kg, dg, cg, mg };
/// age units
enum class Age { year, month };

/// string representation to Mass unit map
static std::map<std::string, Mass> strToMass = { { "kg", Mass::kg }, { "dm", Mass::dg }, { "cm", Mass::cg }, { "mm", Mass::mg } };
/// Mass unit to string representation map
static std::map<Mass, std::string> massToStr = { { Mass::kg, "kg" }, { Mass::dg, "dm" }, { Mass::cg, "cm" }, { Mass::mg, "mm" } };

/// string representation to Age unit map
static std::map<std::string, Age> strToAge = { { "year", Age::year }, { "month", Age::month } };
/// Age unit to string representation map
static std::map<Age, std::string> ageToStr = { { Age::year, "year" }, { Age::month, "month" } };


/// string representation to length unit map
static std::map<std::string, Length> strToLength = { { "m", Length::m }, { "dm", Length::dm }, { "cm", Length::cm }, { "mm", Length::mm } };
/// length unit to string representation map
static std::map<Length, std::string> lengthToStr = { { Length::m, "m" }, { Length::dm, "dm" }, { Length::cm, "cm" }, { Length::mm, "mm" } };

/// @return \a value converted from \a sourceUnit to \a targetUnit
template <typename DataType, typename UnitType>
DataType convert(DataType const& value, UnitType sourceUnit, UnitType targetUnit)
{
    DataType result = value;
    convert(sourceUnit, targetUnit, result);
    return result;
}

/// convert l \a value from \a sourceUnit to \a targetUnit for Length (inplace convertion)
template <typename DataType>
void convert(Length sourceUnit, Length targetUnit, DataType& value)
{
    static std::map<Length, quantity<si::length>> lengthUnitValue = { { Length::m, 1.0 * si::meters },
    { Length::dm, 0.1 * si::meters }, 
    { Length::cm, 0.01 * si::meters },
    { Length::mm, 0.001 * si::meters } };
    value *= lengthUnitValue.at(sourceUnit) / lengthUnitValue.at(targetUnit);
}

/// convert \a value from \a sourceUnit to \a targetUnit for Mass (inplace convertion)
template <typename DataType>
void convert(Mass sourceUnit, Mass targetUnit, DataType& value)
{
    // internal datastructure to convert length
    static std::map<Mass, quantity<si::mass>> MassUnitValue = { { Mass::kg, 1.0 * si::kilograms },
    { Mass::dg, 0.1 * si::kilograms },
    { Mass::cg, 0.01* si::kilograms },
    { Mass::mg, 0.001 * si::kilograms } };
    value *= MassUnitValue.at(sourceUnit) / MassUnitValue.at(targetUnit);
}

/// convert \a value from \a sourceUnit to \a targetUnit for Age (inplace convertion)
template <typename DataType>
void convert(Age sourceUnit, Age targetUnit, DataType& value)
{
    // internal datastructure to convert length
    static std::map<Age, quantity<si::time>> ageUnitValue = { { Age::year, 365.25*24.0*3600.0 * si::second },
    { Age::month, 365.25 * 24.0 * 3600.0 / 12.0 * si::second } };
    value *= ageUnitValue.at(sourceUnit) / ageUnitValue.at(targetUnit);
}

//template <typename DataType>
//DataType convert(DataType const& value, std::string const& sourceUnit, std::string const& targetUnit)
//{
//    return convert(value, strToLength.at(sourceUnit), strToLength.at(targetUnit));
//}
//
//template <typename DataType>
//void convert(std::string const& sourceUnit, std::string const& targetUnit, DataType& value)
//{
//    return convert(strToLength.at(sourceUnit), strToLength.at(targetUnit), value);
//}

}
}

#endif
