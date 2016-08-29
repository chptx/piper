#include "units.h"

using namespace piper::units;



template<>
UnitTraits<Length>::mapStrToUnit UnitTraits < Length >::m_strToUnit = { { "m", Length::m }, { "dm", Length::dm }, { "cm", Length::cm }, { "mm", Length::mm } };

template<>
UnitTraits<Length>::mapUnitToStr UnitTraits < Length >::m_UnitToStr = { { Length::m, "m" }, { Length::dm, "dm" }, { Length::cm, "cm" }, { Length::mm, "mm" } };


template<>
UnitTraits<Mass>::mapStrToUnit UnitTraits < Mass >::m_strToUnit = { { "kg", Mass::kg }, { "dm", Mass::dg }, { "cm", Mass::cg }, { "mm", Mass::mg } };


template<>
UnitTraits<Mass>::mapUnitToStr UnitTraits < Mass >::m_UnitToStr = { { Mass::kg, "kg" }, { Mass::dg, "dm" }, { Mass::cg, "cm" }, { Mass::mg, "mm" } };


template<>
UnitTraits<Age>::mapStrToUnit UnitTraits < Age >::m_strToUnit = { { "year", Age::year }, { "month", Age::month } };

template<>
UnitTraits<Age>::mapUnitToStr UnitTraits < Age >::m_UnitToStr = { { Age::year, "year" }, { Age::month, "month" } };

