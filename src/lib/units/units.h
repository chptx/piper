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

namespace piper {
namespace units {

/** length units
 * \warning make sure you have initialized the units before using it
 * \sa UnitTraits::defaultUnit()
 */
enum class UNITS_EXPORT Length { m, dm, cm, mm };

/** mass units
 * \warning make sure you have initialized the units before using it
 * \sa UnitTraits::defaultUnit()
 */
enum class UNITS_EXPORT Mass { kg, dg, cg, mg };
/** age units
 * \warning make sure you have initialized the units before using it
 * \sa UnitTraits::defaultUnit()
 */
enum class UNITS_EXPORT Age { year, month };


/** Unit type traits class
 * \authors Erwan Jolivet, Thomas Lemaire \date 2016
 */
template <typename UnitType>
class UNITS_EXPORT UnitTraits {
public:

    static UnitType defaultUnit();

    /// \return the string representation of this unit
    static std::string type();

    static UnitType strToUnit(std::string const& unitstr) {
        checkStringUnit(unitstr);
        return strToUnitMap.at(unitstr);
    }

    static std::string unitToStr(UnitType const& unit) {
        return unitToStrMap.at(unit);
    }

    static void checkStringUnit(std::string const& unit) {
        if (strToUnitMap.find(unit) == strToUnitMap.end())
            throw std::runtime_error(type() + " invalid unit: " + unit);
    }

    /// @return \a value converted from \a sourceUnit to \a targetUnit
    template <typename DataType>
    static DataType convert(DataType const& value, UnitType sourceUnit, UnitType targetUnit) {
        DataType result = value;
        convert(sourceUnit, targetUnit, result);
        return result;
    }

    /// convert l \a value from \a sourceUnit to \a targetUnit for Length (inplace convertion)
    template <typename DataType>
    static void convert(UnitType sourceUnit, UnitType targetUnit, DataType& value) {
        value *= unitValue.at(sourceUnit) / unitValue.at(targetUnit);
    }

private:

    /// string to unit map to convert a string into a unit
    static std::map<std::string, UnitType> strToUnitMap;
    /// unit to string map to convert a unit into a string
    static std::map<UnitType, std::string> unitToStrMap;
    /// values for different units, used for convertion
    static std::map<UnitType, double> unitValue;

};

/*
 * utility functions
 */

/// @return \a value converted from \a sourceUnit to \a targetUnit
template <typename DataType, typename UnitType>
DataType convert(DataType const& value, UnitType sourceUnit, UnitType targetUnit)
{
    return UnitTraits<UnitType>::convert(value, sourceUnit, targetUnit);
}

/// convert l \a value from \a sourceUnit to \a targetUnit for Length (inplace convertion)
template <typename DataType, typename UnitType>
void convert(UnitType sourceUnit, UnitType targetUnit, DataType& value)
{
    UnitTraits<UnitType>::convert(sourceUnit, targetUnit, value);
}

/*
 * specialization for Length
 */

template<>
inline Length UnitTraits<Length>::defaultUnit() {
    return Length::m;
}

template<>
inline std::string UnitTraits<Length>::type() {
    return "length";
}

//template<> std::map<std::string, Length> UnitTraits<Length>::strToUnitMap;
//template<> std::map<Length, std::string> UnitTraits<Length>::unitToStrMap;
//template<> std::map<Length, double> UnitTraits<Length>::unitValue;

/*
 * specialization for Mass
 */

template<>
inline Mass UnitTraits<Mass>::defaultUnit() {
    return Mass::kg;
}

template<>
inline std::string UnitTraits<Mass>::type() {
    return "mass";
}

//template<> std::map<std::string, Mass> UnitTraits<Mass>::strToUnitMap;
//template<> std::map<Mass, std::string> UnitTraits<Mass>::unitToStrMap;
//template<> std::map<Mass, double> UnitTraits<Mass>::unitValue;

/*
 * specialization for Age
 */

template<>
inline Age UnitTraits<Age>::defaultUnit() {
    return Age::year;
}

template<>
inline std::string UnitTraits<Age>::type() {
    return "age";
}

//template<> std::map<std::string, Age> UnitTraits<Age>::strToUnitMap;
//template<> std::map<Age, std::string> UnitTraits<Age>::unitToStrMap;
//template<> std::map<Age, double> UnitTraits<Age>::unitValue;

/*
 * typesdefs and extern templates
 */

typedef UnitTraits< Length > LengthUnit;
typedef UnitTraits< Mass > MassUnit;
typedef UnitTraits< Age > AgeUnit;

//template class UNITS_EXPORT UnitTraits< Length >;
//template class UNITS_EXPORT UnitTraits< Mass >;
//template class UNITS_EXPORT UnitTraits< Age >;

}
}

#endif
