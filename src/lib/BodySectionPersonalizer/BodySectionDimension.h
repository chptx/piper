#ifndef BODYSECTIONDIMENSION
#define BODYSECTIONDIMENSION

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
#include <hbm/types.h>
#include <hbm/xmlTools.h>

#include "anatomyDB/query.h"
#include "anatomyDB/FrameFactory.h"

#include <vtkCutter.h>


namespace piper {

	enum class BodyDimensionType {
        CIRC = 0,     ///< defined a skin circumference
        WIDTH,     ///< defined a skin width
        BREADTH,     ///< defined a skin breadth
    };

	static const std::array<std::string, 4> AxisName_str = { { "X", "Y", "Z" } };
    static const std::array<std::string, 4> BodyDimensionType_str = { { "CIRC", "WIDTH", "BREADTH" } };

    class BodySection;
    class BODYSECTIONPERSONALIZER_EXPORT BodySectionTarget {
    public:
        BodySectionTarget() {};
        BodySectionTarget(std::string const& name);
        void setTargetValue(double const& value);
        void updateTargetBodySection(BodySection const& bodysection, BodyDimensionType const& type);
        Eigen::Matrix3Xd const getContour() const;

    private:
        std::string m_nametarget;
        std::vector<hbm::Coord> m_controlpointstarget;
        Eigen::Matrix3Xd m_contourtarget;
        double m_targetvalue;

    };

	
	class BODYSECTIONPERSONALIZER_EXPORT BodySectionDimension {
	public:

		BodySectionDimension();
        BodySectionDimension(std::string const& name, BodyDimensionType const& type);
        BodySectionDimension(std::string const& name, std::string const& type);
		BodySectionDimension(tinyxml2::XMLElement* element);
		~BodySectionDimension();

        void serialize(tinyxml2::XMLElement* parentElement) const;

		std::string const& name() const;
        void setName(std::string const& name) { m_name = name; }
		double getValue(BodySection const& section) const;
		std::vector<std::string const> const& getSectionNames() const { return m_sections; }
		std::vector<std::string const>& getSectionNames() { return m_sections; }


        void setType(const char* type);
        BodyDimensionType const& getType() const { return m_type; }

		void setBodysection(std::string const& nameBodysection);
		void removeBodysection(std::string const& nameBodysection);

	private:
		std::string m_name;
		BodyDimensionType m_type;
		std::vector<std::string const> m_sections;


		void parseXml(tinyxml2::XMLElement* element);
	};

	class BODYSECTIONPERSONALIZER_EXPORT BodySection {
        friend class BodySectionTarget;

	public:
		enum class AxisName { X = 0, Y, Z, SIZE }; // SIZE must be the last element

		BodySection();
		BodySection(std::string const& name);
		BodySection(tinyxml2::XMLElement* element);
		~BodySection();

        void serialize(tinyxml2::XMLElement* parentElement) const;


		std::string const& name() const;
		void setName(std::string const& newname);

		std::vector<hbm::Coord> const& getControlPoints() const;
        Eigen::Matrix3Xd getContourCoord() const;

        void defineControlPoints(piper::hbm::HumanBodyModel* model);
        bool hasControlPointatCenter() const;
        void setControlPointatCenter(bool const& value);
        bool hasControlPointatMinMaxWidth() const;
        void setControlPointatMinMaxWidth(bool const& value);
        bool hasControlPointatMinMaxDepth() const;
        void setControlPointatMinMaxDepth(bool const& value);
        std::vector<double> const& getcontrolPointsPosition() const;
        void setcontrolPointsPosition(std::vector<double> const& values);

        std::string getSkinRegion() const;
        void setSkinRegion(std::string const& reg);
        double getRotationAngleAxial() const;
        void setRotationAngleAxial(double const& value);
        double getTiltangle() const;
        void setTiltangle(double const& value);
		double getPosition() const;
		void setPosition(double const& value);
		std::string getRefFrameName() const;
		void setRefFrameName(std::string const& value);

        std::vector<std::string const> const& getProxLandmarks() const;
        Eigen::Matrix3Xd getProxLandmarksCoord() const;
		void addProxLandmarks(std::string const& name);
		void removeProxLandmarks(std::string const& name);

        hbm::Coord getProxCenterCoord() const;
		hbm::Coord getDistCenterCoord() const;

        std::vector<std::string const> const& getDistLandmarks() const;
        Eigen::Matrix3Xd getDistLandmarksCoord() const;
		void addDistLandmarks(std::string const& name);
		void removeDistLandmarks(std::string const& name);

        std::map<std::string, vtkSmartPointer<vtkCutter>>& getBodySectionCutters();

		void setSkinRegion(std::vector<std::string> const& regionnames);

		void defineBodySection(piper::hbm::HumanBodyModel* model);


		hbm::Coord const getCenterSection() const;


		double const* getMatrix() const;



		//void getFrameSection(piper::hbm::HumanBodyModel* model, anatomydb::Frame& sectionframe);

		void checkmetadata(piper::hbm::HumanBodyModel* model) const;

		double getValue(BodyDimensionType const& type) const;

	private:
		// body section description
		std::string m_name;
		std::vector<hbm::Coord> m_controlpoints;
		std::map<std::string, vtkSmartPointer<vtkCutter>> m_cutter;
		anatomydb::Frame m_sectionentity;

		// skin region
		std::vector<std::string> m_skinregion;
		//section center and normale
        double m_rotY, m_rotaxis;
		//section contour
		bool m_isSectionDefined;
		Eigen::Matrix3Xd m_contour;
		//control point
		bool m_minmaxWidth, m_minmaxDepth, m_center;
		std::vector<double> m_pos_controlpoints;
		//
		std::vector<std::string const> m_prox_axis;
		std::vector<std::string const> m_dist_axis;
        Eigen::Matrix3Xd prox, dist;
        hbm::Coord proxcenter, distcenter;
		double m_position;
		AxisName m_axeWidth;
		AxisName m_axeDepth;
		AxisName m_axisNormal;

		std::string m_nameframe; //todo: to remove when pose frame are available in anatomyDB


		void parseXml(tinyxml2::XMLElement* element);
		void defineCutter(piper::hbm::HumanBodyModel* model);
		void defineContour(piper::hbm::HumanBodyModel* model);



		static AxisName getAxisName(const std::string& dir);
		static size_t getAxisIndex(AxisName& axisname);
		void ComputeFrameSection(piper::hbm::HumanBodyModel* model);
		void orientFrameSection();


		struct sort_pred {
			bool operator()(const std::pair<size_t, double> &left, const std::pair<size_t, double> &right) {
				return left.second < right.second;
			}
		};

	};



    typedef std::map<std::string, BodySectionTarget> BodySectionTargetCont;


	typedef std::map<std::string, BodySection> BodySectionCont;
	typedef std::map<std::string, BodySectionDimension> BodySectionDimensionCont;


}

#endif