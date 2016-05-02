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
	void setModel(hbm::HumanBodyModel& hbmref);
	void readANSUR_section(std::string file);
	void computeBodySection();
	void computeControlPoints();
	void computeDimensions();
	std::vector<std::string> getListANSURSection() const;
	std::vector<std::string> getListANSURdimension() const;

	std::vector<hbm::Coord> const& getBodySectioncontrolpoints(std::string const& namedimension) const;
	ANSUR_section& getBodySection(std::string const& sectionname);
	void computeBodySection(std::string const& sectionname);
	//std::vector<hbm::Coord> const& getANSURDimensionValue(std::string const& namedimension) const;

	void check();
	void clear();

private:

	hbm::HumanBodyModel& m_hbm;



	ANSUR_sectionCont m_ansursection;
	ANSUR_dimensionCont m_ansurdimension;

};




#endif