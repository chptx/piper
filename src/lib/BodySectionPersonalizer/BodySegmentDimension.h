#ifndef BODYSEGMENTDIMENSION
#define BODYSEGMENTDIMENSION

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
#include <Eigen/Geometry>

namespace piper {
    namespace bodypersonalizer {
        typedef Eigen::Isometry3d SectionFrame;

        /**
        * @brief The BodySegment class stores the description of a body segment to define an anthropometric length.
        *
        * @author Erwan Jolivet @date 2016
        */
        class BODYSECTIONPERSONALIZER_EXPORT BodySegment {

        public:
            BodySegment(std::string const& name);
            BodySegment(tinyxml2::XMLElement* element);
            ~BodySegment();

            /*!
            *  \brief write the bodysegment in xml format
            *
            */
            void serialize(tinyxml2::XMLElement* parentElement) const;
            /*!
            *  \brief get name of the body segment
            *
            * \return: The string that identifies the name of the body segment
            */
            std::string const& name() const;
            /*!
            *  \brief set name of the body segment
            *
            * \param newname: name of the body segment
            */
            void setName(std::string const& newname);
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
            *  \brief get coordinates of the proximal points computed from proximal landmarks
            *
            * \param model: a human body model
            * \return: Coord of proximal extremitiy of the segment
            */
            hbm::Coord getProxCenterCoord(piper::hbm::HumanBodyModel const*const model) const;
            /*!
            *  \brief get coordinates of the distal points computed from proximal landmarks
            *
            * \param model: a human body model
            * \return: Coord of distal extremitiy of the segment
            */
            hbm::Coord getDistCenterCoord(piper::hbm::HumanBodyModel const*const model) const;
            /*!
            *  \brief check if metadata that support body segment definition are defined
            *
            * \param model: a human body model
            */
            void checkmetadata(piper::hbm::HumanBodyModel const * const model);
            /*!
            *  \brief get list of proximal landmark names
            *
            * \return: vector of names
            */
            std::vector<std::string> const& getProxLandmarks() const { return m_proxlandmark; }
            /*!
            *  \brief get list of distal landmark names
            *
            * \return: vector of names
            */
            std::vector<std::string> const& getDistLandmarks() const { return m_distlandmark; }
            /*!
            *  \brief get list of all landmark names used to define the segment
            *
            * \return: vector of names
            */
            std::vector<std::string> getListLandmarks() const;
            /*!
            *  \brief get vector of segment extremity (proximal to distal)
            *
            * \param model: a human body model
            * \return: vector of coord
            */
            std::vector<hbm::Coord> getSegment(piper::hbm::HumanBodyModel const*const model) const;
            /*!
            *  \brief get vector of segment extremity (proximal to distal)
            *
            * \param model: a human body model
            * \return: coord of the point at the requested position
            */
            SectionFrame getPointatPosition(piper::hbm::HumanBodyModel const*const model, double const& position) const;
            /*!
            *  \brief get value of the body length
            *
            * \param model: a human body model
            * \return: length value
            */
            double getValue(piper::hbm::HumanBodyModel const*const model) const;
            /*!
            *  \brief set target value of the body segment
            *
            * \param value: target value of the body segment
            */
            void setTargetValue(double const& value);
            /*!
            *  \brief set target value of the body segment
            *
            * \return: return true if a target value is defined
            */
            bool isTargetValueDefined() const;
            /*!
            *  \brief get target value of the body length
            *
            * \return: the target value
            */
            double const& getTargetValue() const;
        private:
            typedef std::vector<std::string> listlandmark;
            std::string m_name;
            listlandmark m_proxlandmark;
            listlandmark m_distlandmark;
            std::vector<listlandmark> m_interlandmark;
            double m_targetvalue;

            void parseXml(tinyxml2::XMLElement* element);


        };

        typedef std::map<std::string, BodySegment> BodySegmentCont;
    }

}
#endif