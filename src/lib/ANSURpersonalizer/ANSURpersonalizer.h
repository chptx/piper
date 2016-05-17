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
	std::vector<std::string const> getListANSURSection() const;

	void computeControlPoints();
	void computeControlPoints(std::string const& sectionname);
	std::vector<hbm::Coord> const& getBodySectioncontrolpoints(std::string const& namedimension) const;


	void computeBodySection();
	void computeBodySection(std::string const& sectionname);
	double getBodySectionValue(std::string const& sectionname, ANSUR_Dimension_Type) const;
	ANSUR_section& getBodySection(std::string const& sectionname);
	ANSUR_section const& getBodySection(std::string const& sectionname) const;
	void deleteBodysection(std::string const& name);
	bool renameBodysection(std::string const& oldname, std::string const& newname);
	bool addNewBodySection(std::string const& name);

    void computeDimensions();
    ANSUR_dimension& getBodyDimension(std::string const& dimname);
	ANSUR_dimension const& getBodyDimension(std::string const& dimname) const;
	std::vector<std::pair<std::string, ANSUR_Dimension_Type>> getListANSURdimension() const;
	std::vector<std::string const> const& getAssociatedBodySection(std::string const& bodydim) const;

	//std::vector<hbm::Coord> const& getANSURDimensionValue(std::string const& namedimension) const;

	void check();
	void clear();

private:

	hbm::HumanBodyModel& m_hbm;



	ANSUR_sectionCont m_ansursection;
	ANSUR_dimensionCont m_ansurdimension;

};




#endif