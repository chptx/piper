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
#include "ANSUR_section.h"


using namespace piper;

class ANSURPERSONALIZER_EXPORT ANSURpersonalizer {
public:



	void readANSUR_section(std::string file);
    void apply(hbm::HumanBodyModel& hbmref);
    std::vector<std::string> getListANSURSection() const;
	std::vector<hbm::Coord> const& getANSURcontrolpoints(std::string const& namedimension) const;

private:

    void check(hbm::HumanBodyModel& hbmref);


	ANSUR_sectionCont m_ansurdim;


};




#endif