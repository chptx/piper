#ifndef BODYSECTIONPERSONALIZER
#define BODYSECTIONPERSONALIZER

#ifdef WIN32
#	ifdef BodySectionPersonalizer_EXPORTS
#		define BODYSECTIONPERSONALIZER_EXPORT __declspec( dllexport )
#	else
#		define BODYSECTIONPERSONALIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define BODYSECTIONPERSONALIZER_EXPORT
#endif

#include "hbm/HumanBodyModel.h"
#include "hbm/target.h"
#include "BodySectionDimension.h"

using namespace piper;

class BodySectionTarget {
public:
	BodySectionTarget() {};
	BodySectionTarget(std::string const& name);
	void setTargetValue(double const& value);
private:
	std::string m_name;
	std::vector<hbm::Coord> m_controlpoints;
	Eigen::Matrix3Xd m_contour;
	double m_targetvalue;

};

typedef std::map<std::string, BodySectionTarget> BodySectionTargetCont;


class BODYSECTIONPERSONALIZER_EXPORT BodySectionPersonalizer {
public:
	BodySectionPersonalizer(hbm::HumanBodyModel& hbmref);
	void setModel(hbm::HumanBodyModel& hbmref);
	void readBodySection(std::string file);
	std::vector<std::string const> getListBodySection() const;

	void computeControlPoints();
	void computeControlPoints(std::string const& sectionname);
	std::vector<hbm::Coord> const& getBodySectioncontrolpoints(std::string const& namedimension) const;


	void computeBodySection();
	void computeBodySection(std::string const& sectionname);
	double getBodySectionValue(std::string const& sectionname, BodyDimensionType) const;
	BodySection& getBodySection(std::string const& sectionname);
	BodySection const& getBodySection(std::string const& sectionname) const;
	void deleteBodysection(std::string const& name);
	bool renameBodysection(std::string const& oldname, std::string const& newname);
	bool addNewBodySection(std::string const& name);

    void computeDimensions();
    BodySectionDimension& getBodyDimension(std::string const& dimname);
	BodySectionDimension const& getBodyDimension(std::string const& dimname) const;
	std::vector<std::pair<std::string, BodyDimensionType>> getListBodySectionDimension() const;
	std::vector<std::string const> const& getAssociatedBodySection(std::string const& bodydim) const;

	//std::vector<hbm::Coord> const& getANSURDimensionValue(std::string const& namedimension) const;

	void check();
	void clear();

	//void loadTargets(piper::hbm::TargetList& target);
	std::vector<std::string> getListTargets() const;
	void addTarget(hbm::AnthropometricBodySectiontarget const& target);

private:

	hbm::HumanBodyModel& m_hbm;



	BodySectionCont m_bodysection;
	BodySectionDimensionCont m_bodydimension;
	BodySectionTargetCont m_bodysectiontarget;

};




#endif