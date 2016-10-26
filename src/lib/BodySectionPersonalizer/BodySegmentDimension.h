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
#include <hbm/types.h>
#include <hbm/xmlTools.h>

namespace piper {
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
        * \return: Coord of proximal extremitiy of the segment
        */
        hbm::Coord getProxCenterCoord(piper::hbm::HumanBodyModel* model) const;
        /*!
        *  \brief get coordinates of the distal points computed from proximal landmarks
        *
        * \return: Coord of distal extremitiy of the segment
        */
        hbm::Coord getDistCenterCoord(piper::hbm::HumanBodyModel* model) const;
        /*!
        *  \brief check if metadata that support body segment definition are defined
        *
        * \param model: pointer to human body model
        */
        void checkmetadata(piper::hbm::HumanBodyModel const * const model);
        /*!
        *  \brief get list of proximal landmark names
        *
        * \return: vector of names
        */
        std::vector<std::string> const& getProxLandmarks() const { return m_prox_axis; }
        /*!
        *  \brief get list of distal landmark names
        *
        * \return: vector of names
        */
        std::vector<std::string> const& getDistLandmarks() const { return m_dist_axis; }
    private:
        std::string m_name;
        std::vector<std::string> m_prox_axis;
        std::vector<std::string> m_dist_axis;

        void parseXml(tinyxml2::XMLElement* element);


    };

    typedef std::map<std::string, BodySegment> BodySegmentCont;


}
#endif