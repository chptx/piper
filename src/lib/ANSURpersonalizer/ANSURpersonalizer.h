#ifndef ANSUR_PERSONALIZER
#define ANSUR_PERSONALIZER

#ifdef WIN32
#	ifdef ANSURpersonalizer_EXPORTS
#		define ANSURPERSONALIZER_EXPORT __declspec( dllexport )
#	else
#		define ANSURPERSONALIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define ANSURPERSONALIZER_EXPORT
#endif

#include "hbm/HumanBodyModel.h"
#include "ANSUR_dimension.h"

using namespace piper;

class ANSURPERSONALIZER_EXPORT ANSURpersonalizer {
public:

	ANSURpersonalizer(hbm::HumanBodyModel& hbmref);

	void readANSUR_section(std::string file);
	void defineSections();
	void computeDimensions();
	std::vector<std::string> getListANSURSection() const;
	std::vector<std::string> getListANSURdimension() const;
	std::vector<hbm::Coord> const& getANSURcontrolpoints(std::string const& namedimension) const;

	//std::vector<hbm::Coord> const& getANSURDimensionValue(std::string const& namedimension) const;

private:

	hbm::HumanBodyModel& m_hbm;

    void check();


	ANSUR_sectionCont m_ansursection;
	ANSUR_dimensionCont m_ansurdimension;

};




#endif