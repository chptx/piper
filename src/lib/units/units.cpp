#include "units.h"

namespace piper {
namespace units {

/*
 * Length
 */

template<>
std::map<std::string, Length> UnitTraits<Length>::strToUnitMap = { { "m", Length::m }, { "dm", Length::dm }, { "cm", Length::cm }, { "mm", Length::mm } };

template<>
std::map<Length, std::string> UnitTraits<Length>::unitToStrMap = { { Length::m, "m" }, { Length::dm, "dm" }, { Length::cm, "cm" }, { Length::mm, "mm" } };

template<>
std::map<Length, double> UnitTraits<Length>::unitValue =
    { { Length::m, 1.0 },
      { Length::dm, 0.1 },
      { Length::cm, 0.01 },
      { Length::mm, 0.001 } };

/*
 * Mass
 */

template<>
std::map<std::string, Mass> UnitTraits<Mass>::strToUnitMap = { { "kg", Mass::kg }, { "dg", Mass::dg }, { "cg", Mass::cg }, { "mg", Mass::mg } };

template<>
std::map<Mass, std::string> UnitTraits<Mass>::unitToStrMap = { { Mass::kg, "kg" }, { Mass::dg, "dg" }, { Mass::cg, "cg" }, { Mass::mg, "mg" } };

template<>
std::map<Mass, double> UnitTraits<Mass>::unitValue =
    { { Mass::kg, 1.0 },
      { Mass::dg, 0.1 },
      { Mass::cg, 0.01 },
      { Mass::mg, 0.001 } };

/*
 * Age
 */

template<>
std::map<std::string, Age> UnitTraits<Age>::strToUnitMap = { { "year", Age::year }, { "month", Age::month } };

template<>
std::map<Age, std::string> UnitTraits<Age>::unitToStrMap = { { Age::year, "year" }, { Age::month, "month" } };

template<>
std::map<Age, double> UnitTraits<Age>::unitValue =
    { { Age::year, 365.25*24.0*3600.0 },
      { Age::month, 365.25 * 24.0 * 3600.0 / 12.0 } };

/*
 * explicit template instantiation
 */

//template class UnitTraits< Length >;
//template class UnitTraits< Mass >;
//template class UnitTraits< Age >;

template UNITS_EXPORT class UnitTraits<Length>;
template UNITS_EXPORT class UnitTraits<Age>;
template UNITS_EXPORT class UnitTraits<Mass>;

}
}
