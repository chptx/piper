#ifndef UNITS_UNITS_H
#define UNITS_UNITS_H

#include <map>
#include <string>

namespace piper {
namespace units {

/// length units
enum class Length {m, dm, cm, mm};
/// weight units
enum class Weight { kg };
/// age units
enum class Age { year };

/// string representation to Weight unit map
static std::map<std::string, Weight> strToWeight = { { "kg", Weight::kg }};
/// Weight unit to string representation map
static std::map<Weight, std::string> weightToStr = { { Weight::kg, "kg" } };

/// string representation to Weight unit map
static std::map<std::string, Age> strToAge = { { "year", Age::year } };
/// Weight unit to string representation map
static std::map<Age, std::string> ageToStr = { { Age::year, "year" } };


/// string representation to length unit map
static std::map<std::string, Length> strToLength = { { "m", Length::m }, { "dm", Length::dm }, { "cm", Length::cm }, { "mm", Length::mm } };
/// length unit to string representation map
static std::map<Length, std::string> lengthToStr = { { Length::m, "m" }, { Length::dm, "dm" }, { Length::cm, "cm" }, { Length::mm, "mm" } };

/// @return \a value converted from \a sourceUnit to \a targetUnit
template <typename DataType>
DataType convert(DataType const& value, Length sourceUnit, Length targetUnit)
{
    DataType result = value;
    convert(sourceUnit, targetUnit, result);
    return result;
}

/// convert \a value from \a sourceUnit to \a targetUnit (inplace convertion)
template <typename DataType>
void convert(Length sourceUnit, Length targetUnit, DataType& value)
{
    // internal datastructure to convert length
    static std::map<Length, double> lengthUnitValue = { { Length::m, 1.0 }, { Length::dm, 0.1 }, { Length::cm, 0.01 }, { Length::mm, 0.001 } };
    value *= lengthUnitValue.at(sourceUnit) / lengthUnitValue.at(targetUnit);
}

template <typename DataType>
DataType convert(DataType const& value, std::string const& sourceUnit, std::string const& targetUnit)
{
    return convert(value, strToLength.at(sourceUnit), strToLength.at(targetUnit));
}

template <typename DataType>
void convert(std::string const& sourceUnit, std::string const& targetUnit, DataType& value)
{
    return convert(strToLength.at(sourceUnit), strToLength.at(targetUnit), value);
}

}
}

#endif
