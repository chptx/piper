#ifndef ANSUR_SECTION
#define ANSUR_SECTION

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
#include "hbm/types.h"


using namespace piper;

static const std::array<std::string, 4> AxisName_str = { { "X", "Y", "Z" } };


class ANSURPERSONALIZER_EXPORT ANSUR_section {
public:
	enum class AxisName { X = 0, Y, Z, SIZE }; // SIZE must be the last element

	enum class Type {
		CIRC,     ///< defined a skin circumference
	};

	ANSUR_section();
	ANSUR_section(std::string const& name, Type type);
	ANSUR_section(tinyxml2::XMLElement* element);
	~ANSUR_section();

	std::string const& name() const;
	double const& getValue() const;
	std::vector<hbm::Coord> const& getControlPoints() const;

	std::string m_entitysegment;
	std::string m_entityframe; //todo: to remove when pose frame are available in anatomyDB
	std::vector<std::string> m_prox_axis;
	std::vector<std::string> m_dist_axis;
	std::vector<std::string> m_skinpart;
	double m_position;
	AxisName m_axeWidth;
	AxisName m_axeDepth;
	AxisName m_axisSegment;

	void definePlaneSection(piper::hbm::HumanBodyModel& model);


private:
	std::string m_name;
	Type m_type;
	double m_value;
	std::vector<hbm::Coord> m_controlpoints;


	void parseXml(tinyxml2::XMLElement* element);
	void setType(const char* type);

	static AxisName getAxisName(const std::string& dir);
	static size_t getAxisIndex(AxisName& axisname);

	struct sort_pred {
		bool operator()(const std::pair<size_t, double> &left, const std::pair<size_t, double> &right) {
			return left.second < right.second;
		}
	};

};

typedef std::map<std::string, ANSUR_section> ANSUR_sectionCont;


#endif