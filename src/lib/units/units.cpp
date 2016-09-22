#include "units.h"

namespace piper {
namespace units {

template<>
std::map<std::string, Length> UnitTraits<Length>::strToUnitMap = { { "m", Length::m }, { "dm", Length::dm }, { "cm", Length::cm }, { "mm", Length::mm } };

template<>
std::map<Length, std::string> UnitTraits<Length>::unitToStrMap = { { Length::m, "m" }, { Length::dm, "dm" }, { Length::cm, "cm" }, { Length::mm, "mm" } };

template<>
std::map<std::string, Mass> UnitTraits<Mass>::strToUnitMap = { { "kg", Mass::kg }, { "dm", Mass::dg }, { "cm", Mass::cg }, { "mm", Mass::mg } };
template<>
std::map<Mass, std::string> UnitTraits<Mass>::unitToStrMap = { { Mass::kg, "kg" }, { Mass::dg, "dm" }, { Mass::cg, "cm" }, { Mass::mg, "mm" } };

template<>
std::map<std::string, Age> UnitTraits<Age>::strToUnitMap = { { "year", Age::year }, { "month", Age::month } };
template<>
std::map<Age, std::string> UnitTraits<Age>::unitToStrMap = { { Age::year, "year" }, { Age::month, "month" } };

template class UnitTraits< Length >;
template class UnitTraits< Mass >;
template class UnitTraits< Age >;

}
}
