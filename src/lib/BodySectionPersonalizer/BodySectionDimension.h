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


#include "BodySegmentDimension.h"

#include <vtkCutter.h>


namespace piper {
    namespace bodypersonalizer {

        /*!
        *  \brief Defined type of body section dimension
        *
        */
        enum class BodyDimensionType {
            CIRC = 0,     ///< defined a skin circumference
            WIDTH,     ///< defined a skin width
            DEPTH,     ///< defined a skin depth
        };

        static const std::array<std::string, 4> AxisName_str = { { "X", "Y", "Z" } };
        /*!
        *  \brief Defined string equivalent to BodyDimensionType
        *
        */
        static const std::array<std::string, 4> BodyDimensionType_str = { { "CIRC", "WIDTH", "DEPTH" } };

        BODYSECTIONPERSONALIZER_EXPORT BodyDimensionType getBodyDimensionTypeFromString(std::string const& typestr);

        class BodySection;

        /**
        * @brief A target body section.
        *
        * Defined a target body section, from a source body section defined on current hbm and a AnthropometricBodySectiontarget
        *
        * @author Erwan Jolivet @date 2016
        */
        class BODYSECTIONPERSONALIZER_EXPORT BodySectionTarget {
        public:

            /*!
            *  \brief Constructor of BodySectionTarget
            *
            */
            BodySectionTarget();
            /*!
            *  \brief Constructor of BodySectionTarget
            *
            * \param name: The string that identifies the name of the BodySectionTarget
            */
            BodySectionTarget(std::string const& name);
            /*!
            *  \brief set name of BodySectionTarget
            *
            * \param name: The string that identifies the name of the BodySectionTarget
            */
            void setName(std::string const& name) { m_nametarget = name; }


            /*!
            *  \brief update target description: recompute the target contour, target control points from a source body section on HBM and a body section type
            *
            * \param bodysection: a BodySection defined on HBM
            * \param type: the BodyDimensionType of the BodySectionDimension
            */
            void updateTargetBodySection(BodySection const& bodysection, std::vector<double> scalefactors, std::vector<BodyDimensionType> types, double const& globalscalefactor = 1.0);

            void updateTargetControlPoints(BodySection const& bodysection, std::vector<double> scalefactors, std::vector<BodyDimensionType> types, double const& globalscalefactor = 1.0);

            /*!
            *  \brief get the target contour
            *
            * \return the contour as a eigen matrix
            */
            Eigen::Matrix3Xd const getContour() const;
            /*!
            *  \brief get the target control points
            *
            * \return the vector of control points
            */
            std::vector<hbm::Coord> const& getControlPoints() const;
            ///*!
            //*  \brief get value of the target contour
            //*
            //* \param type: the BodyDimensionType of the dimension to compute the value
            //* \param type: the BodyDimensionType of the BodySectionDimension
            //* \return the value
            //*/
            //double const& getValue(BodyDimensionType const& type ) const;

            //bool isTargetDefined() const;

            void reset();

            bool isDefined() const;

        private:
            std::string m_nametarget;
            std::vector<hbm::Coord> m_controlpointstarget;
            Eigen::Matrix3Xd m_contourtarget;

            void init();
        };


        /**
        * @brief A body section dimension.
        *
        * A body section dimension is defined by a name, a type and a list of associated BodySection name
        *
        * @author Erwan Jolivet @date 2016
        */
        class BODYSECTIONPERSONALIZER_EXPORT BodySectionDimension {
        public:

            /*!
            *  \brief Constructor of BodySectionDimension
            *
            */
            BodySectionDimension();
            /*!
            *  \brief Constructor of BodySectionDimension
            *
            * \param name: The string that identifies the name of the BodySectionDimension
            * \param type: The BodyDimensionType that identifies the type of the BodySectionDimension
            */
            BodySectionDimension(std::string const& name, BodyDimensionType const& type);
            /*!
            *  \brief Constructor of BodySectionDimension
            *
            * \param name: The string that identifies the name of the BodySectionDimension
            * \param type: The string BodyDimensionType_str that identifies the type of the BodySectionDimension
            */
            BodySectionDimension(std::string const& name, std::string const& type);
            /*!
            *  \brief Constructor of BodySectionDimension
            *
            * \param element: The XMLElement to parse to contruct the BodySectionDimension
            */
            BodySectionDimension(tinyxml2::XMLElement* element);
            /*!
            *  \brief Destructor of BodySectionDimension
            *
            */
            ~BodySectionDimension();

            void serialize(tinyxml2::XMLElement* parentElement) const;

            std::string const& name() const;
            void setName(std::string const& name) { m_name = name; }
            double const& getValue() const;
            std::vector<std::string> const getSectionNames() const;
            std::map<std::string, double> const& getSections() const {
                //std::cout << "m_sections.size() " << m_sections.size() << std::endl;
                return m_sections;
            }


            void setType(std::string const& type);
            void setType(BodyDimensionType const& type);
            BodyDimensionType const& getType() const { return m_type; }

            void setBodysection(std::string const& nameBodysection, double const& weight = 1.0);
            void removeBodysection(std::string const& nameBodysection);

            void setReferenceBodysection(std::string const& nameBodysection);
            std::string const& getReferenceBodysection() const;
            void removeReferenceBodysection();
            bool isBodySectionRefDefined() const;
            /*!
            *  \brief set target value of the body section
            *
            * \param value: target value of the body section
            * \param type: BodyDimensionType to scale the body section
            */
            void setTargetValue(double const& value);

            bool isTargetValueDefined() const;

        private:
            std::string m_name;
            BodyDimensionType m_type;
            std::map<std::string, double> m_sections;
            std::string m_refsection;
            double m_targetvalue;


            void parseXml(tinyxml2::XMLElement* element);
        };

        class BODYSECTIONPERSONALIZER_EXPORT BodySection {
            friend class BodySectionTarget;

        public:
            enum class AxisName { X = 0, Y, Z, SIZE }; // SIZE must be the last element

            BodySection(std::string const& name);
            BodySection(tinyxml2::XMLElement* element);
            ~BodySection();

            void serialize(tinyxml2::XMLElement* parentElement) const;

            /*!
            *  \brief get name of the body section
            *
            * \return: The string that identifies the name of the BodySection
            */
            std::string const& name() const;


            void setName(std::string const& newname);
            /*!
            *  \brief get name of the body segment that support the body section
            *
            * \return: The string that identifies the name of the body segment
            */
            std::string const& bodySegment() const { return m_segment; }
            /*!
            *  \brief set name of the body segment that support the body section
            *
            * \param bodysegmentname: The string that identifies the name of the body segment
            */
            void setBodySegment(std::string const& bodysegmentname) { m_segment = bodysegmentname; }
            /*!
            *  \brief get control points defined on the body section
            *
            * \return: vector of Coord
            */
            std::vector<hbm::Coord> const& getControlPoints() const;
            /*!
            *  \brief get contout that defines the body section
            *
            * \return: return the contour as a Eigen Matrix3Xd
            */
            Eigen::Matrix3Xd getContourCoord() const;

            void defineControlPoints();

            /*!
            *  \brief check if a control point is defined at origin of frame associated with the body section
            *
            * \return: return true if a control point is defined at origin of frame associated with the body section
            */
            bool hasControlPointatCenter() const;
            void setControlPointatCenter(bool const& value);
            /*!
            *  \brief check if control points are defined on min/max width of the body section contour
            *
            * \return: return true if control points are defined on min/max width of the body section contour
            */
            bool hasControlPointatMinMaxWidth() const;
            void setControlPointatMinMaxWidth(bool const& value);
            /*!
            *  \brief check if control points are defined on min/max depth of the body section contour
            *
            * \return: return true if control points are defined on min/max depth of the body section contour
            */
            bool hasControlPointatMinMaxDepth() const;
            void setControlPointatMinMaxDepth(bool const& value);
            /*!
            *  \brief get angular position of control points defined on the body section contour
            *
            * \return: return vector of angles in degre that define control points on the body section contour
            */
            std::vector<double> const& getcontrolPointsPosition() const;
            void setcontrolPointsPosition(std::vector<double> const& values);

            /*!
            *  \brief get name  of the sin region used to define the skin region
            *
            * \return: the name of the skin region
            */
            std::vector<std::string> const& getSkinRegion() const;
            void setSkinRegion(std::vector<std::string> const& reg);
            void setSkinRegion(std::string const& reg);
            void removeSkinRegion(std::string const& reg);
            /*!
            *  \brief get angle that defines axial rotation of the reference frame
            *
            * \return: the angle value in degre
            */
            double getRotationAngleAxial() const;
            void setRotationAngleAxial(double const& value);
            /*!
            *  \brief get angle that defines the tilt of the reference frame
            *
            * \return: the angle value in degre
            */
            double getTiltangle() const;
            void setTiltangle(double const& value);
            /*!
            *  \brief get the normalized position of the origin of the reference frame
            *
            * \return: the normalized position
            */
            double getPosition() const;
            void setPosition(double const& value);
            /*!
            *  \brief get the name of the reference frame
            *
            * \return: the string that identifies the reference frame
            */
            std::string getRefFrameName() const;
            void setRefFrameName(std::string const& value);

            vtkSmartPointer<vtkCutter>& getBodySectionCutters();

            void defineBodySection(piper::hbm::HumanBodyModel* model, BodySegment const& segment);

            double const* getMatrix() const;


            double getValue(BodyDimensionType const& type) const;

            void setBodyDimension(std::string const& nameBodydim, double const& scale = 1.0);
            void removeBodyDimension(std::string const& nameBodydim);
            std::map<std::string, double> const& getBodyDimensions() const;
            /*!
            *  \brief check if metadata that support body segment definition are defined
            *
            * \param model: pointer to human body model
            */
            void checkmetadata(piper::hbm::HumanBodyModel const * const model);
        private:
            // body section description
            std::string m_name;
            std::string m_segment;
            std::vector<hbm::Coord> m_controlpoints;
            vtkSmartPointer<vtkCutter> m_cutter;
            vtkSmartPointer<vtkUnstructuredGrid> m_skinregionVTK;

            SectionFrame m_sectionentity;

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
            double m_position;
            AxisName m_axeWidth;
            AxisName m_axeDepth;
            AxisName m_axisNormal;

            std::string m_nameframe; //todo: to remove when pose frame are available in anatomyDB

            std::map<std::string, double> m_dimensions;


            void parseXml(tinyxml2::XMLElement* element);
            void defineSkinRegion(piper::hbm::HumanBodyModel* model);
            void defineCutter(piper::hbm::HumanBodyModel* model);
            void defineContour(piper::hbm::HumanBodyModel* model);
            std::vector<hbm::Coord> defineControlPoints(Eigen::Matrix3Xd & contour) const;



            static AxisName getAxisName(const std::string& dir);
            static size_t getAxisIndex(AxisName const& axisname);
            void ComputeFrameSection(piper::hbm::HumanBodyModel* model, BodySegment const& bodysegment);
            void orientFrameSection();


            struct sort_pred {
                bool operator()(const std::pair<size_t, double> &left, const std::pair<size_t, double> &right) {
                    return left.second < right.second;
                }
            };

            static double angulardistance(double const& v1, double const& v2);

        };



        typedef std::map<std::string, BodySectionTarget> BodySectionTargetCont;


        typedef std::map<std::string, BodySection> BodySectionCont;
        typedef std::map<std::string, BodySectionDimension> BodySectionDimensionCont;

    }
}

#endif