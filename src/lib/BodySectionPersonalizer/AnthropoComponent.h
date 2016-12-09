#ifndef PIPER_ANTHROPOCOMPONENT_H
#define PIPER_ANTHROPOCOMPONENT_H

#ifdef WIN32
#	ifdef AnthropoModel_EXPORTS
#		define ANTHROPOMODEL_EXPORT __declspec( dllexport )
#	else
#		define ANTHROPOMODEL_EXPORT __declspec( dllimport )
#	endif
#else
#	define ANTHROPOMODEL_EXPORT
#endif

#include "hbm/types.h"

#include <tinyxml/tinyxml2.h>
#include <Eigen/Geometry>

#include <vtkSmartPointer.h>

#include <vector>
#include <array>
#include <map>
#include <memory>

namespace piper {

    namespace hbm {
        class HumanBodyModel;
    }
    namespace anthropometricmodel {
        typedef Eigen::Affine3d AnthropoFrame;
        typedef Eigen::DiagonalMatrix<double, 3> ScalingMatrix;
        class AnthropoModel;
        /*!
        *  \brief Defined type of body section dimension
        *
        */
        enum class AnthropoDimensionType {
            SECTION_CIRC = 0,     ///< defined a skin circumference
            SECTION_WIDTH,     ///< defined a  width
            SECTION_DEPTH,     ///< defined a  depth
            SEGMENT_LENGTH,     ///< defined a  length
            SEGMENT_MULTILENGTH,     ///< defined a length on multi linear segment
        };

        /*!
        *  \brief Defined string equivalent to AnthropoDimensionType
        *
        */
        static const std::array<std::string, 5> AnthropoDimensionType_str = { { "SECTION_CIRC", "SECTION_WIDTH", "SECTION_DEPTH", "SEGMENT_LENGTH", "SEGMENT_MULTILENGTH" } };

        enum class AnthropoComponentType {
            SEGMENT = 0,     ///< 
            SECTION,     ///< 
            DIMENSION,     ///< 
        };
        /*!
        *  \brief Defined string equivalent to AnthropoDimensionType
        *
        */
        static const std::array<std::string, 3> AnthropoComponentType_str = { { "SEGMENT", "SECTION", "DIMENSION" } };
        
        /** Base class for classes which anthropometric component (body section & body segment &  body dimension).
        *
        * A anthropometric component classe should define
        * - a static AnthropoComponentType type(); to return a string representation of their type.
        * - a checkmetadata to check if metadata used to defined the anthropometric component exist
        * - parseXml/serializeXml the target to/from an xml file.
        * - a isDefined(); equal to true when the component is defined (meaning it can be display for example)
        */
        class ANTHROPOMODEL_EXPORT AbstractAnthropoComponent {
        public:

            AbstractAnthropoComponent();
            virtual ~AbstractAnthropoComponent() {}

            /// set \a name of the component 
            void setName(std::string const& name) { m_name = name; }

            /// get \a name of the component 
            std::string const& name() const { return m_name; }

            /// parse this target from \a element
            virtual void parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel);

            /// add xml representation of this component to \a element
            virtual void serializeXml(tinyxml2::XMLElement* element) const;

            /*!
            *  \brief get type of the component
            *
            * \return: the AnthropoComponentType
            */
            virtual AnthropoComponentType type() = 0;
            /*!
            *  \brief check if metadata that support body segment definition are defined
            *
            * \param model: a human body model
            */
            virtual void checkmetadata(piper::hbm::HumanBodyModel const * const model) = 0;
            /*!
            *  \brief check if the component is defined (with minimal description available)
            *
            * \return: true is component is defined
            */
            virtual bool isDefined() const = 0;

            /// get AnthropoComponentType from string that define the type
            static AnthropoComponentType AnthropoComponentTypefromString(std::string const& typestr);

        protected:
            /// a component has a name
            std::string m_name;
        };

        class AnthropoBodyDimension;
        /** Base class for classes which anthropometric component Node (body section & body segment).
        *
        * A anthropometric component classe should define
        *  
        */
        class ANTHROPOMODEL_EXPORT AbstractAnthropoComponentNode: public AbstractAnthropoComponent {
        public:
            AbstractAnthropoComponentNode();
            /// parse this target from \a element
            virtual void parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel);

            /// add xml representation of this target to \a element
            virtual void serializeXml(tinyxml2::XMLElement* element) const;

            /// parse this target from \a element
            virtual void parseXmlNode(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel, std::string const& parentstr = "none");

            /// add xml representation of this target to \a element
            virtual void serializeXmlNode(tinyxml2::XMLElement* element) const;
            /*!
            *  \brief get vector of segment extremity (proximal to distal)
            *
            * \param model: a human body model
            * \return: eigen matrix with coordinates
            */
            virtual Eigen::Matrix3Xd const& getComponentCoord(piper::hbm::HumanBodyModel *const model);
            /*!
            *  \brief get vector of segment extremity (proximal to distal)
            *
            * \param model: a human body model
            * \return: eigen matrix with coordinates
            */
            virtual Eigen::Matrix3Xd const& getComponentControlPoints(piper::hbm::HumanBodyModel *const model);
            /*!
            *  \brief get vector of segment extremity (proximal to distal)
            *
            * \param model: a human body model
            * \return: eigen matrix with coordinates
            */
            virtual Eigen::Matrix3Xd const& getComponentCoordTarget(piper::hbm::HumanBodyModel *const model);
            /*!
            *  \brief get vector of segment extremity (proximal to distal)
            *
            * \param model: a human body model
            * \return: eigen matrix with coordinates
            */
            virtual Eigen::Matrix3Xd const& getComponentControlPointsTarget(piper::hbm::HumanBodyModel *const model);
            /*!
            *  \brief get matrix 4*4 that defines the component local frame
            *
            * \return: pointer to the first element of the matrix
            */
            double const* getLocalFrameMatrix(piper::hbm::HumanBodyModel *const model);
            /*!
            *  \brief get the value of the component dimensions according to a AnthropoDimensionType
            *
            * \param hbm: pointer to an hbm
            * \param type: type of dimension
            * \return value: value of the dimension
            */
            virtual double getValue(piper::hbm::HumanBodyModel *const model, AnthropoDimensionType const& type) = 0;
            /*!
            *  \brief get the normalized position of the reference frame on parent component
            *
            * \return: the normalized position
            */
            double getPosition() const;
            /*!
            *  \brief set the normalized position of the origin of the reference frame on parent component
            *
            * \param value: the normalized position
            */
            void setPosition(double const& value);
            /*!
            *  \brief define a frame on the component at normalized position (the definition of the position depends of the componentNode Type
            *
            * \param model: a human body model
            * \param position: normalized position between 0.0 and 1.0
            * \return: local frame at the requested position
            */
            virtual AnthropoFrame getPointatPosition(piper::hbm::HumanBodyModel *const model, double const& position) = 0;
            /*!
            *  \brief indicates if target need to be recompute
            *
            * \param truefalse: if set to false, target will be recompute when needed
            */
            void setTargetComputed(bool const& truefalse);

            //TODO_EJ: add doc
            void setAnthropoBodyDimension(AnthropoBodyDimension* dim);
            void removeAnthropoBodyDimension(std::string const& dimname);
            bool hasParent() { return parent != nullptr; };
            void setParent(AbstractAnthropoComponentNode * component);
            AbstractAnthropoComponentNode* getParent();
            void removeParent();
            void addChild(AbstractAnthropoComponentNode * component);
            void removeChild(AbstractAnthropoComponentNode * component);
            std::set<AbstractAnthropoComponentNode*>&  getChildren();

        protected:
            std::set<AnthropoBodyDimension*> m_dim;

            Eigen::Matrix3Xd m_controlpoints, m_component;
            Eigen::Matrix3Xd m_controlpointsTarget, m_componentTarget;
            AnthropoFrame m_sectionentity, m_TargetTransf;
            double m_position;

            bool m_isComputed, m_isTargetComputed;

            virtual bool const& isComputed() const;
            virtual bool compute(piper::hbm::HumanBodyModel *const model);

            bool const& isTargetComputed() const;
            virtual void doCompute(piper::hbm::HumanBodyModel *const model) = 0;

            virtual void computeTarget(piper::hbm::HumanBodyModel *const model);

            bool doComputeScaleTransformation(piper::hbm::HumanBodyModel *const model, AnthropoFrame& scaling);

            AbstractAnthropoComponentNode* parent;
            std::set<AbstractAnthropoComponentNode*> children;

           /*!
            *  \brief define a frame on the segment extremity at normalized position
            *
            * \param model: a human body model
            * \param position: normalized position between 0.0 and 1.0
            * \return: local frame at the requested position on target segment
            */
            virtual AnthropoFrame getPointatPositionTarget(piper::hbm::HumanBodyModel *const model, double const& position) = 0;

            virtual AnthropoFrame getTransformationTarget(piper::hbm::HumanBodyModel *const model);

            void setComputed(bool const& truefalse);

        };
        /**
        * @brief The AnthropoBodySegment class stores the description of a body segment to define an anthropometric length.
        *
        * @author Erwan Jolivet @date 2016
        */
        class ANTHROPOMODEL_EXPORT AnthropoBodySegment : public AbstractAnthropoComponentNode {

        public:
            /// @return a string representation of the target type
            AnthropoComponentType type() { return AnthropoComponentType::SEGMENT; }

            AnthropoBodySegment();

            /*!
            *  \brief write the AnthropoBodySegment in xml format
            *
            */
            virtual void serializeXml(tinyxml2::XMLElement* element) const;
            /*!
            *  \brief write the AnthropoBodySegment in xml format
            *
            */
            void parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel);
            /*!
            *  \brief check if metadata that support body segment definition are defined
            *
            * \param model: a human body model
            */
            virtual void checkmetadata(piper::hbm::HumanBodyModel const * const model);
            /*!
            *  \brief get list of proximal landmark names
            *
            * \return: vector of landmark names
            */
            std::set<std::string> const& getProxLandmarks() const;
            /*!
            *  \brief get list of distal landmark names
            *
            * \return: vector of landmark names
            */
            std::set<std::string> const& getDistLandmarks() const;
            /*!
            *  \brief add a proximal landmark
            *
            * \param newname: name of the landmark
            */
            void addProxLandmarks(std::string const& name);
            /*!
            *  \brief remove a proximal landmark
            *
            * \param newname: name of the landmark to be removed
            */
            void removeProxLandmarks(std::string const& name);
            /*!
            *  \brief add a distal landmark
            *
            * \param newname: name of the landmark
            */
            void addDistLandmarks(std::string const& name);
            /*!
            *  \brief remove a distal landmark
            *
            * \param newname: name of the landmark to be removed
            */
            void removeDistLandmarks(std::string const& name);
            /*!
            *  \brief get the value of the body section for a AnthropoDimensionType
            *
            * \param hbm: pointer to an hbm
            * \param type: type of dimension
            * \return value: value of the dimension
            */
            virtual double getValue(piper::hbm::HumanBodyModel *const model, AnthropoDimensionType const& type);
            /*!
            *  \brief check if the component is defined (with minimal description available)
            *
            * \return: true is component is defined
            */
            virtual bool isDefined() const;
            /*!
            *  \brief define a frame on the segment at normalized position
            *
            * \param model: a human body model
            * \param position: normalized position between 0.0 and 1.0
            * \return: local frame at the requested position
            */
            AnthropoFrame getPointatPosition(piper::hbm::HumanBodyModel *const model, double const& position);
        private:
            typedef std::set<std::string> listlandmark;
            listlandmark m_proxlandmark;
            listlandmark m_distlandmark;
            std::vector<listlandmark> m_interlandmark;



            virtual void doCompute(piper::hbm::HumanBodyModel *const model);

            static void getPointatPosition(Eigen::Matrix3Xd& segmentcoord, double const& position, AnthropoFrame& frame);
            /*!
            *  \brief define a frame on the segment extremity at normalized position
            *
            * \param model: a human body model
            * \param position: normalized position between 0.0 and 1.0
            * \return: local frame at the requested position on target segment
            */
            AnthropoFrame getPointatPositionTarget(piper::hbm::HumanBodyModel *const model, double const& position);

        };

        /**
        * @brief The AnthropoBodySection class stores the description of a body section to define an anthropometric body width or depth or circ.
        *
        * @author Erwan Jolivet @date 2016
        */
        class ANTHROPOMODEL_EXPORT AnthropoBodySection : public AbstractAnthropoComponentNode {

        public:
            /// @return a string representation of the target type
            AnthropoComponentType type() { return AnthropoComponentType::SECTION; }

            AnthropoBodySection();


            /*!
            *  \brief write the AnthropoBodySection in xml format
            *
            */
            virtual void serializeXml(tinyxml2::XMLElement* element) const;
            /*!
            *  \brief write the AnthropoBodySection in xml format
            *
            */
            void parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel);
            /*!
            *  \brief check if metadata that support body section definition are defined
            *
            * \param model: a human body model
            */
            virtual void checkmetadata(piper::hbm::HumanBodyModel const * const model);
            /*!
            *  \brief check if a control point is defined at center of the body section
            *
            * \return: return true if a control point is defined at center of the body section
            */
            bool hasControlPointatCenter() const;
            /*!
            *  \brief set control pointsat center of the body section
            *
            * \param truefalse: true to define a control point
            */
            void setControlPointatCenter(bool const& truefalse);
            /*!
            *  \brief check if control points are defined on min/max width of the body section contour
            *
            * \return: return true if control points are defined on min/max width of the body section contour
            */
            bool hasControlPointatMinMaxWidth() const;
            /*!
            *  \brief set control points on min/max width of the body section contour
            *
            * \param truefalse: true to define control points
            */
            void setControlPointatMinMaxWidth(bool const& truefalse);
            /*!
            *  \brief check if control points are defined on min/max depth of the body section contour
            *
            * \return: return true if control points are defined on min/max depth of the body section contour
            */
            bool hasControlPointatMinMaxDepth() const;
            /*!
            *  \brief set control points on min/max depth of the body section contour
            *
            * \param truefalse: true to define control points
            */
            void setControlPointatMinMaxDepth(bool const& truefalse);
            /*!
            *  \brief get angular position of control points defined on the body section contour
            *
            * \return: return vector of angles in degre that define control points on the body section contour
            */
            std::vector<double> const& getcontrolPointsPosition() const;
            /*!
            *  \brief get angular position of control points defined on the body section contour
            *
            * \param values: vector of angles in degree that define control points on the body section contour
            */
            void setcontrolPointsPosition(std::vector<double> const& values);
            /*!
            *  \brief get name  of the skin entities used to define the skin region
            *
            * \return: vector of skin entity names
            */
            std::set<std::string> const& getSkinEntity() const;
            /*!
            *  \brief set name of the skin entities used to define the skin region
            *
            * \param entitiesname: vector of skin entity names
            */
            void setSkinEntity(std::vector<std::string> const& entitiesname);
            /*!
            *  \brief add skin entity used to define the skin region
            *
            * \param entityname: name of skin entity to add
            */ 
            void setSkinEntity(std::string const& entityname);
            /*!
            *  \brief remove skin entity used to define the skin region
            *
            * \param entityname: name of skin entity to remove
            */
            void removeSkinEntity(std::string const& entityname);
            /*!
            *  \brief get angle that defines axial rotation of the body section
            *
            * \return: the angle value in degre
            */
            double getRotationAngleAxial() const;
            /*!
            *  \brief set angle that defines axial rotation of the body section
            *
            * \param value: the angle value in degre
            */
            void setRotationAngleAxial(double const& value);
            /*!
            *  \brief get angle that defines the tilt of of the body section
            *
            * \return: the angle value in degre
            */
            double getTiltangle() const;
            /*!
            *  \brief set angle that defines tilt of the body section
            *
            * \param value: the angle value in degre
            */
            void setTiltangle(double const& value);
            /*!
            *  \brief get the value of the body section for a AnthropoDimensionType
            *
            * \param hbm: pointer to an hbm
            * \param type: type of dimension
            * \return value: value of the dimension
            */
            virtual double getValue(piper::hbm::HumanBodyModel *const model, AnthropoDimensionType const& type);
            /*!
            *  \brief check if minimal information is provided to compute a body section
            *
            * \return: true is a body section contour can be computed
            */
            bool isDefined() const;
            /*!
            *  \brief define a frame on the segment at normalized position
            *
            * \param model: a human body model
            * \param position: normalized position between 0.0 and 1.0
            * \return: local frame at the requested position
            */
            virtual AnthropoFrame getPointatPosition(piper::hbm::HumanBodyModel *const model, double const& position) { return AnthropoFrame(); };

        private:
            std::set<std::string> m_skinregion;
            //control point
            bool m_minmaxWidth, m_minmaxDepth, m_center;
            std::vector<double> m_pos_controlpoints;
            //section center and normale
            double m_rotY, m_rotaxis;

            void doCompute(piper::hbm::HumanBodyModel *const model);


            struct sort_pred {
                bool operator()(const std::pair<size_t, double> &left, const std::pair<size_t, double> &right) {
                    return left.second < right.second;
                }
            };

            static double angulardistance(double const& v1, double const& v2);
            /*!
            *  \brief define a frame on the segment extremity at normalized position
            *
            * \param model: a human body model
            * \param position: normalized position between 0.0 and 1.0
            * \return: local frame at the requested position on target segment
            */
            virtual AnthropoFrame getPointatPositionTarget(piper::hbm::HumanBodyModel *const model, double const& position) { return AnthropoFrame(); };

        };

        /**
        * @brief The BodySegment class stores the description of a body dimension.
        *
        * @author Erwan Jolivet @date 2016
        */
        class ANTHROPOMODEL_EXPORT AnthropoBodyDimension : public AbstractAnthropoComponent {

        public:
            /// @return a string representation of the target type
            AnthropoComponentType type() { return AnthropoComponentType::DIMENSION; }

            AnthropoBodyDimension();

            /*!
            *  \brief write the AnthropoBodyDimension in xml format
            *
            */
            virtual void serializeXml(tinyxml2::XMLElement* element) const;
            /*!
            *  \brief write the AnthropoBodyDimension in xml format
            *
            */
            void parseXml(const tinyxml2::XMLElement* element, AnthropoModel& anthropomodel);
            /*!
            *  \brief check if metadata that support body section definition are defined
            *
            * \param model: a human body model
            */
            virtual void checkmetadata(piper::hbm::HumanBodyModel const * const model) {};
            /*!
            *  \brief get the target value for body dimension
            *
            * \return: the target value
            */
            double const& getTargetValue() const;
            /*!
            *  \brief get anthropometric component associated wth the body dimension with weight
            *
            * \return: map of anthropometric component weight with anthropometric component name
            */
            std::map<AbstractAnthropoComponentNode*, double> const& getAnthropoComponent() const;
            /*!
            *  \brief set anthropometric dimension type
            *
            * \param type: the AnthropoDimensionType
            */
            void setType(AnthropoDimensionType const& type);
            /*!
            *  \brief set anthropometric dimension type
            *
            * \param type: string that defines the type
            */
            void setType(std::string const& type);
            /*!
            *  \brief get the type of the anthropometric dimension
            *
            * \return: the AnthropoDimensionType
            */
            AnthropoDimensionType const& getType() const;
            /*!
            *  \brief set a anthropometric component with weight
            *
            * \param name: the name of the anthropometric component
            * \param weight: weight associated with the anthropometric component
            */
            void setAnthropoComponent(AbstractAnthropoComponentNode* component, double const& weight = 1.0);
            /*!
            *  \brief set a anthropometric component
            *
            * \param name: the name of the anthropometric component
            */
            void removeAnthropoComponent(std::string const& name);
            /*!
            *  \brief set a anthropometric component used to compute scale factor (target value / value of anthropometric dimensions on current hbm)
            *
            * \param name: the name of the anthropometric component
            */
            void setReferenceAnthropoComponent(AbstractAnthropoComponentNode* component);
            /*!
            *  \brief get the anthropometric component used to compute scale factor (target value / value of anthropometric dimensions on current hbm)
            *
            * \return: the name of the anthropometric component
            */
            std::string getReferenceAnthropoComponent() const;
            /*!
            *  \brief remove the anthropometric component used to compute scale factor (target value / value of anthropometric dimensions on current hbm)
            *
            */
            void removeReferenceAnthropoComponent();
            /*!
            *  \brief set target value of the body section
            *
            * \param value: target value of the body section
            */
            void setTargetValue(double const& value);
            /*!
            *  \brief return true if a target value is defined
            *
            */
            bool isTargetValueDefined() const;
            /*!
            *  \brief get scale factor for a component associated with the dimension
            *
            */
            double getScalingWeight(AbstractAnthropoComponentNode* comp) const;
            /*!
            *  \brief get the value of the body section for a AnthropoDimensionType
            *
            * \param hbm: pointer to an hbm
            * \param type: type of dimension
            * \return value: value of the dimension
            */
            double getValue(piper::hbm::HumanBodyModel *const model);
            /*!
            *  \brief check if the component is defined (with minimal description available)
            *
            * \return: true is component is defined
            */
            virtual bool isDefined() const;

            static AnthropoDimensionType AnthropoBodyDimensionTypefromString(std::string const& typestr);

        private:
            //member with accessor
            AnthropoDimensionType m_type;
            std::map<AbstractAnthropoComponentNode*, double> m_component;
            AbstractAnthropoComponentNode* m_componentReference;
            double m_targetvalue;



            static bool isSegmentDimensionType(AnthropoDimensionType const& type);

        };




    }
}

#endif