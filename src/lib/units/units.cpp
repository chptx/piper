#include "units.h"

using namespace piper::units;



template<>
UnitTraits<Length>::mapStrToUnit UnitTraits < Length >::m_strToUnit = { { "m", Length::m }, { "dm", Length::dm }, { "cm", Length::cm }, { "mm", Length::mm } };

template<>
UnitTraits<Length>::mapUnitToStr UnitTraits < Length >::m_UnitToStr = { { Length::m, "m" }, { Length::dm, "dm" }, { Length::cm, "cm" }, { Length::mm, "mm" } };

template<>
UnitTraits<Mass>::mapStrToUnit UnitTraits < Mass >::m_strToUnit = { { "kg", Mass::kg }, { "dg", Mass::dg }, { "cg", Mass::cg }, { "mg", Mass::mg } };

template<>
UnitTraits<Mass>::mapUnitToStr UnitTraits < Mass >::m_UnitToStr = { { Mass::kg, "kg" }, { Mass::dg, "dg" }, { Mass::cg, "cg" }, { Mass::mg, "mg" } };

template<>
UnitTraits<Age>::mapStrToUnit UnitTraits < Age >::m_strToUnit = { { "year", Age::year }, { "month", Age::month } };

template<>
UnitTraits<Age>::mapUnitToStr UnitTraits < Age >::m_UnitToStr = { { Age::year, "year" }, { Age::month, "month" } };

template UNITS_EXPORT class UnitTraits<Length>;
template UNITS_EXPORT class UnitTraits<Age>;
template UNITS_EXPORT class UnitTraits<Mass>;

