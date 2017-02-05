#ifndef PIPER_COMPONENTSEGMENT_H
#define PIPER_COMPONENTSEGMENT_H

#ifdef WIN32
#	ifdef AnthropoModel_EXPORTS
#		define ANTHROPOMODEL_EXPORT __declspec( dllexport )
#	else
#		define ANTHROPOMODEL_EXPORT __declspec( dllimport )
#	endif
#else
#	define ANTHROPOMODEL_EXPORT
#endif

#include "AnthropoComponent.h"

namespace piper {

    namespace hbm {
        class HumanBodyModel;
    }
    namespace anthropometricmodel {

        /**
        * @brief The AnthropoBodySegment class stores the description of a body segment to define an anthropometric length.
        *
        * @author Erwan Jolivet @date 2016
        */
        class ANTHROPOMODEL_EXPORT AnthropoBodySegment : public AbstractAnthropoComponentNode {

        public:
            /// @return a string representation of the target type
            AnthropoComponentType type() const { return AnthropoComponentType::SEGMENT; }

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
            *  \brief get list of landmark names
            *
            * \return: vector of set of landmark names
            */
            std::vector<std::set<std::string>> const& getLandmarks() const;
            /*!
            *  \brief get list of proximal landmark names
            *
            * \return: vector of landmark names
            */
            std::set<std::string> getProxLandmarks() const;
            /*!
            *  \brief get list of distal landmark names
            *
            * \return: vector of landmark names
            */
            std::set<std::string> getDistLandmarks() const;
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
            /*!
            *  \brief check if control points are defined at viapoint location
            *
            * \return: true if control points are defined at viapoint location
            */
            bool hasControlPointViaPoint() const { return m_cp_viapoint; }
            /*!
            *  \brief check if control points are defined at landmark location
            *
            * \return: true if control points are defined at landmark location
            */
            bool hasControlPointLandmark() const { return m_cp_landmark; }
            /*!
            *  \brief set control points are defined at viapoint location
            *
            * \param truefalse: true to define control points at viapoint location
            */
            void setControlPointViaPoint(bool const& truefalse);
            /*!
            *  \brief set control points are defined at landmark location
            *
            * \param truefalse: true to define control points at landmark location
            */
            void setControlPointtLandmark(bool const& truefalse);
        private:
            typedef std::set<std::string> listlandmark;
            std::vector<listlandmark> m_viapoint;
            bool m_cp_viapoint, m_cp_landmark;


            virtual void doCompute(piper::hbm::HumanBodyModel *const model);

            static void getPointatPosition(Eigen::Matrix3Xd& segmentcoord, double const& position, AnthropoFrame& frame);
        };


    }
}

#endif