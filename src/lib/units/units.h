#ifndef UNITS_UNITS_H
#define UNITS_UNITS_H

#ifdef WIN32
#	ifdef units_EXPORTS
#		define UNITS_EXPORT __declspec( dllexport )
#	else
#		define UNITS_EXPORT __declspec( dllimport )
#	endif
#else
#	define UNITS_EXPORT
#endif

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
enum class UNITS_EXPORT Length { m, dm, cm, mm };
/// mass units
enum class UNITS_EXPORT Mass { kg, dg, cg, mg };
/// age units
enum class UNITS_EXPORT Age { year, month };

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


//class traits pour chaque units Length, Mass and Age to give access to utility conversion and others...
template <typename T>
class UnitTraits {
public:

    static T defaultUnit();

    static std::string type();

    static T strToUnit(std::string const& unitstr) {
        checkStringUnit(unitstr);
        return strToUnitMap.at(unitstr);
    }

    static std::string unitToStr(T const& unit) {
        return unitToStrMap.at(unit);
    }

    static void checkStringUnit(std::string const& unit) {
        if (strToUnitMap.find(unit) == strToUnitMap.end())
            throw std::runtime_error(type() + " invalid unit: " + unit);

    }

private:

    /// string to unit map to convert a string into a unit
    static std::map<std::string, T> strToUnitMap;
    /// unit to string map to convert a unit into a string
    static std::map<T, std::string> unitToStrMap;

//    //Operators
//    bool operator ==(const UnitTraits<T>& other)
//    {
//        return (m_unit == other.m_unit && m_type == other.m_type);

//    }

//    template <typename DataType>
//    void convert(DataType& value, std::string const& targetUnit)
//    {
//        if (checkStringUnit(targetUnit))
//            units::convert(m_unit, m_strToUnit[targetUnit], value);
//    }

//    template <typename DataType>
//    static void convert(DataType& value, T targetUnit)
//    {
//        units::convert(m_unit, targetUnit, value);
//    }


};

// specialization for Length
template<>
inline Length UnitTraits<Length>::defaultUnit() {
    return Length::m;
}

template<>
inline std::string UnitTraits<Length>::type() {
    return "length";
}

template<> std::map<std::string, Length> UnitTraits<Length>::strToUnitMap;
template<> std::map<Length, std::string> UnitTraits<Length>::unitToStrMap;

// specialization for Mass
template<>
inline Mass UnitTraits<Mass>::defaultUnit() {
    return Mass::kg;
}

template<>
inline std::string UnitTraits<Mass>::type() {
    return "mass";
}

template<> std::map<std::string, Mass> UnitTraits<Mass>::strToUnitMap;
template<> std::map<Mass, std::string> UnitTraits<Mass>::unitToStrMap;


// specialization for Age
template<>
inline Age UnitTraits<Age>::defaultUnit() {
    return Age::year;
}

template<>
inline std::string UnitTraits<Age>::type() {
    return "age";
}

template<> std::map<std::string, Age> UnitTraits<Age>::strToUnitMap;
template<> std::map<Age, std::string> UnitTraits<Age>::unitToStrMap;

typedef UnitTraits< Length > LengthUnit;
typedef UnitTraits< Mass > MassUnit;
typedef UnitTraits< Age > AgeUnit;

extern template class UNITS_EXPORT UnitTraits< Length >;
extern template class UNITS_EXPORT UnitTraits< Mass >;
extern template class UNITS_EXPORT UnitTraits< Age >;

}
}

#endif
