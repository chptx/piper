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
/// Mass units
enum class UNITS_EXPORT Mass { kg, dg, cg, mg };
/// age units
enum class UNITS_EXPORT Age { year, month };

///// string representation to Mass unit map
//static std::map<std::string, Mass> strToMass = { { "kg", Mass::kg }, { "dm", Mass::dg }, { "cm", Mass::cg }, { "mm", Mass::mg } };
///// Mass unit to string representation map
//static std::map<Mass, std::string> massToStr = { { Mass::kg, "kg" }, { Mass::dg, "dm" }, { Mass::cg, "cm" }, { Mass::mg, "mm" } };
//
///// string representation to Age unit map
//static std::map<std::string, Age> strToAge = { { "year", Age::year }, { "month", Age::month } };
///// Age unit to string representation map
//static std::map<Age, std::string> ageToStr = { { Age::year, "year" }, { Age::month, "month" } };
//
//
///// string representation to length unit map
//static std::map<std::string, Length> strToLength = { { "m", Length::m }, { "dm", Length::dm }, { "cm", Length::cm }, { "mm", Length::mm } };
///// length unit to string representation map
//static std::map<Length, std::string> lengthToStr = { { Length::m, "m" }, { Length::dm, "dm" }, { Length::cm, "cm" }, { Length::mm, "mm" } };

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

    //template <class U>
    //friend class UnitTraits;

    using mapStrToUnit = std::map<std::string, T>;
    using mapUnitToStr = std::map<T, std::string>;

    UnitTraits() {
        setDefaultunit();
    };

    std::string const& getType() const { return m_type; }

    std::string getUnitStr() const {
        return m_UnitToStr.at(m_unit);
    };

    T const& getUnit() const { 
        return m_unit;
    }

    void setUnit(T unit) { 
        m_unit = unit; 
    };

    void setUnit(std::string const& unit) {
        if (checkStringUnit(unit)) {
            auto str = m_strToUnit.find(unit);
            m_unit = str->second;
        }
    };

    //Operators
    bool operator ==(const UnitTraits<T>& other)
    {
        return (m_unit == other.m_unit && m_type == other.m_type);

    }

    template <typename DataType>
    void convert(DataType& value, std::string const& targetUnit)
    {
        if (checkStringUnit(targetUnit))
            units::convert(m_unit, m_strToUnit[targetUnit], value);
    }

    template <typename DataType>
    void convert(DataType& value, T targetUnit)
    {
        units::convert(m_unit, targetUnit, value);
    }

    void setDefaultunit() {};

    static T getUnit(std::string const& unitstr) {
        return m_strToUnit.at(unitstr);
    }

    static std::string getUnit(T const& unit) {
        return m_UnitToStr.at(unit);
    }

protected:
    static mapStrToUnit m_strToUnit;
    static mapUnitToStr m_UnitToStr;
    T m_unit;
    std::string m_type;
    bool checkStringUnit(std::string const& unit) const {
        auto str = m_strToUnit.find(unit);
        if (str == m_strToUnit.end())
            throw std::runtime_error("Invalid " + m_type + " unit: " + unit);
        return true;
    }
};


// specialization for Length
template<>
inline void UnitTraits<Length>::setDefaultunit() {
    m_unit = Length::m;
    m_type = "length";
}

// specialization for Mass
template<>
inline void UnitTraits<Mass>::setDefaultunit() {
    m_unit = Mass::kg;
    m_type = "mass";
}

// specialization for Age
template<>
inline void UnitTraits<Age>::setDefaultunit() {
    m_unit = Age::year;
    m_type = "age";
}

typedef UnitTraits< Length > LengthUnit;
typedef UnitTraits< Mass > MassUnit;
typedef UnitTraits< Age > AgeUnit;









//
//template <typename UnitType>
//class AbstractUnit {
//public:
//    AbstractUnit(UnitType unit) : m_unit(unit) {}
//    template <typename DataType>
//    void convert(DataType& value, UnitType targetUnit)
//    {
//        units::convert(m_unit, targetUnit, value);
//        m_unit = targetUnit;
//    }
//    std::string getUnitSymbol() const {};
//    void setUnit(UnitType unit) { m_unit = unit; };
//    void setUnit(std::string const& unit) {};
//
//    UnitType const& getUnit() const { return m_unit; }
//protected:
//    UnitType m_unit;
//};
//
//
//
//class UnitLength : public AbstractUnit<Length> {
//public:
//    UnitLength() : AbstractUnit(Length::m) {}
//    void setUnit(Length unit) { m_unit = unit; };
//
//    virtual std::string getUnitSymbol() const {
//        return units::lengthToStr.at(m_unit);
//    }
//    virtual void setUnit(std::string const& unit) {
//        auto str = units::strToLength.find(unit);
//        if (str == units::strToLength.end())
//            throw std::runtime_error("Invalid length unit: " + unit);
//        m_unit = str->second;
//    }
//};
//
//class UnitMass : public AbstractUnit<Mass> {
//public:
//    UnitMass() : AbstractUnit(Mass::kg) {}
//    void setUnit(Mass unit) { m_unit = unit; };
//
//    virtual std::string getUnitSymbol() const {
//        return units::massToStr.at(m_unit);
//    }
//    virtual void setUnit(std::string const& unit) {
//        auto str = units::strToMass.find(unit);
//        if (str == units::strToMass.end())
//            throw std::runtime_error("Invalid mass unit: " + unit);
//        m_unit = str->second;
//    }
//};
//
//class UnitAge : public AbstractUnit<Age> {
//public:
//    UnitAge() : AbstractUnit(Age::year) {}
//    void setUnit(Age unit) { m_unit = unit; };
//
//    virtual std::string getUnitSymbol() const {
//        return units::ageToStr.at(m_unit);
//    }
//    virtual void setUnit(std::string const& unit) {
//        auto str = units::strToAge.find(unit);
//        if (str == units::strToAge.end())
//            throw std::runtime_error("Invalid age unit: " + unit);
//        m_unit = str->second;
//    }
//};
//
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
