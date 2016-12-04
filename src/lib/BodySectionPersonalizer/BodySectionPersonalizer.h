#ifndef BODYSECTIONPERSONALIZER
#define BODYSECTIONPERSONALIZER

#ifdef WIN32
#	ifdef AnthropoModel_EXPORTS
#		define ANTHROPOMODEL_EXPORT __declspec( dllexport )
#	else
#		define ANTHROPOMODEL_EXPORT __declspec( dllimport )
#	endif
#else
#	define ANTHROPOMODEL_EXPORT
#endif

#include "hbm/target.h"
#include "BodySectionDimension.h"
#include "kriging/KrigingPiperInterface.h"

#define BODYSEC_COLOR_TARGET 0xFF00CCFF
#define BODYSEC_COLOR_HEIGHTSRC 0xFFFF6600
#define BODYSEC_COLOR_HEIGHTTRG 0xFFFFCC33

namespace piper {
    namespace bodypersonalizer {


        class ANTHROPOMODEL_EXPORT BodySectionPersonalizer {
        public:
            BodySectionPersonalizer() : m_hbm(nullptr) {};
            BodySectionPersonalizer(hbm::HumanBodyModel* hbmref);
            void setModel(hbm::HumanBodyModel* hbmref);

            void importBodySection(std::string file);
            void exportBodySection(std::string file);
            void serialize(tinyxml2::XMLElement* parentElement) const;
            void parseXml(tinyxml2::XMLElement* parentElement);

            bool isDefined() const;

            /*!
            *  \brief get list of body setion name
            *
            * \return: vector of names
            */
            std::vector<std::string> getListBodySection() const;
            /*!
            *  \brief get list of body segment name
            *
            * \return: vector of names
            */
            std::vector<std::string> getListBodySegment() const;



            void computeBodySection();
            void computeBodySection(std::string const& sectionname);
            void computeControlPoints();
            void computeControlPoints(std::string const& sectionname);
            void BodySection_setAnglerotationaxe(std::string const& sectionname, const double &value);
            void BodySection_setAngletilt(std::string const& sectionname, const double &value);
            void BodySection_setOptionAngularPosition(std::string const& sectionname, std::vector<double> const& values);
            void BodySection_setOptionCenter(std::string const& sectionname, bool truefalse);
            void BodySection_setOptionMinMaxDepth(std::string const& sectionname, bool truefalse);
            void BodySection_setOptionMinMaxWidth(std::string const& sectionname, bool truefalse);
            void BodySection_setPosition(std::string const& sectionname, const double &value);
            //void BodySection_setRefFrame(std::string const& sectionname, std::string const& framename);
            void BodySection_setSkinRegion(std::string const& sectionname, std::string const& regionname);
            void BodySection_removeSkinRegion(std::string const& sectionname, std::string const& regionname);
            void BodySection_setBodySegment(std::string const& sectionname, std::string const& segmentname);

            double getBodySectionValue(std::string const& sectionname, BodyDimensionType) const;
            /*!
            *  \brief check if  body section exists
            *
            * \param name: name of the body section
            */
            bool hasBodySection(std::string const& name) const;
            BodySection& getBodySection(std::string const& sectionname);
            BodySection const& getBodySection(std::string const& sectionname) const;
            void deleteBodysection(std::string const& name);
            bool renameBodysection(std::string const& oldname, std::string const& newname);
            bool addNewBodySection(std::string const& name);

            //void computeDimensions();
            /*!
            *  \brief check if  body dimension exists
            *
            * \param name: name of the body dimension
            */
            bool hasBodyDimension(std::string const& name) const;
            BodySectionDimension const& getBodyDimension(std::string const& dimname) const;
            BodySectionDimension& getBodyDimension(std::string const& dimname);
            std::vector<std::pair<std::string, BodyDimensionType>> getListBodySectionDimension() const;
            std::map<std::string, double> const getAssociatedBodySection(std::string const& bodydim) const;
            void deleteBodyDimension(std::string const& name);
            bool renameBodyDimension(std::string const& oldname, std::string const& newname);
            bool addNewBodyDimension(std::string const& name, std::string const& type);
            void setBodySectionRef(std::string const& nameBodydim, std::string const& nameBodysection);
            void removeBodySectionRef(std::string const& nameBodydim);
            void addBodySectiondim(std::string const& nameBodydim, std::string const& nameBodysection, double const& weight = 1.0);
            void setBodysectiondimWeight(std::string const& nameBodydim, std::string const& nameBodysection, double const& weight = 1.0);
            void removeBodySectiondim(std::string const& nameBodydim, std::string const& nameBodysection);
            void BodyDimension_setTargetValue(std::string const& nameBodydim, double const& value);
            void BodyDimension_setType(std::string const& nameBodydim, BodyDimensionType const& dimtype);
            BodyDimensionType const& BodyDimension_getType(std::string const& nameBodydim) const;
            //std::vector<hbm::Coord> const& getANSURDimensionValue(std::string const& namedimension) const;

            void check();
            void clear();

            //void loadTargets(piper::hbm::TargetList& target);
            std::vector<std::string> getListTargets() const;
            void initTargets();
            void updateTargets();
            void updateTargets(std::string const& bodysection);

            BodySectionTarget const& getBodySectionTarget(std::string const& targetname) const;
            BodySectionTarget& getBodySectionTarget(std::string const& targetname);
        
            /// <summary>
            /// Applies the kriging.
            /// </summary>
            /// <param name="outputnodes">Will contain node coordinates after kriging.</param>
            /// <param name="nugget">The nugget - set to project's default nugget if no other nugget is chosen.</param>
            void applyKriging(hbm::Nodes& outputnodes, double nugget);
            /*!
            *  \brief set option to scale to height of the hbm during transformation
            *
            */
            void setOptionScaleSkeleton(bool const& truefalse);
            /*!
            *  \brief get option to scale to height of the hbm during transformation
            *
            * \return true if this option is set to true otherwise it return false.
            */
            bool const& optionScaleSkeleton() const;
            /*!
            *  \brief set the name of the control point in metadata used to drive the skeleton scaling
            *
            * \return if this option is set to true, it return true if control points metadata of the hbm is defined in metadata otherwise it return false and option is set to false. If set to false, it returns alsways true.
            */
            bool setHeightcontrolPoints(std::string const& name);
            /*!
            *  \brief get the name of the control point in metadata used to drive the skeleton scaling
            *
            */
            std::string const& heightcontrolPoints() const;
            /*!
            *  \brief check if a HeightcontrolPoints is defined to drive the skeleton scaling
            *
            * \return true if it is defined
            */
            bool heightcontrolPointsDefined() const { return m_controlpointsid.size() > 0; }
            /*!
            *  \brief get source control points for height skeleton scaling
            *
            * \return return vector of Coord
            */
            std::vector<hbm::Coord> const& controlpointsHeight_source() const { return m_controlpointsHeight_source; }
            /*!
            *  \brief get target control points for height skeleton scaling
            *
            * \return return vector of Coord
            */
            std::vector<hbm::Coord> const& controlpointsHeight_target() const { return m_controlpointsHeight_target; }
            /*!
            *  \brief set target height
            *
            */
            void setTargetHeight(double const& value);
            /*!
            *  \brief get target height
            *
            * \return return the target height
            */
            double const& targetHeight() const { return m_targetHeight; }

            void getControlPoints(hbm::VCoord& controlPointsSource, hbm::VCoord& controlPointsTarget);

        void initDeformation(double nugget);

            void applyDeformation(Nodes& srcNodes, Nodes* outputNodes);
            /*!
            *  \brief check if  body segment exist
            *
            * \param name: name of the body segment
            */
            bool hasBodySegment(std::string const& name) const;
            /*!
            *  \brief get body segment using its name
            *
            * \param name: name of the body segment
            */
            BodySegment const& getBodySegment(std::string const& name) const;
            /*!
            *  \brief get body segment using its name
            *
            * \param name: name of the body segment
            */
            BodySegment& getBodySegment(std::string const& name);
            /*!
            *  \brief delete body segment identified by its name
            *
            * \param name: name of the body segment to be delete
            */
            void deleteBodySegment(std::string const& name);
            /*!
            *  \brief rename a body segment identified by its name
            *
            * \param oldname: current name of the body segment
            * \param name: new name of the body segment
            */
            bool renameBodySegment(std::string const& oldname, std::string const& newname);
            /*!
            *  \brief add a body segment
            *
            * \param name: new name of the new body segment
            */
            bool addNewBodySegment(std::string const& name);
            /*!
            *  \brief add a proximal landmark to the body segment
            *
            * \param segname: name of the body segment
            * \param landname: name of the landmark
            */
            void BodySegment_setProxLandmark(std::string const& segname, std::string const& landname);
            /*!
            *  \brief add a distal landmark to the body segment
            *
            * \param segname: name of the body segment
            * \param landname: name of the landmark
            */
            void BodySegment_setDistLandmark(std::string const& segname, std::string const& landname);
            /*!
            *  \brief remove a proximal landmark to the body segment
            *
            * \param segname: name of the body segment
            * \param landname: name of the landmark
            */
            void BodySegment_removeProxLandmark(std::string const& segname, std::string const& landname);
            /*!
            *  \brief remove a distal landmark to the body segment
            *
            * \param segname: name of the body segment
            * \param landname: name of the landmark
            */
            void BodySegment_removeDistLandmark(std::string const& segname, std::string const& landname);
            /*!
            *  \brief get length value of the body segment
            *
            * \param segname: name of the body segment
            * \return: length value
            */
            double BodySegment_getValue(std::string const& segname) const;


        private:

            hbm::HumanBodyModel* m_hbm;

            bool m_optionScaleSkeleton;
            std::string m_controlpointsid;
            std::vector<hbm::Coord> m_controlpointsHeight_source, m_controlpointsHeight_target;
            double m_targetHeight;
            double m_scalefactorHeight;

            BodySegmentCont m_bodysegment;
            BodySectionCont m_bodysection;
            BodySectionDimensionCont m_bodydimension;
            BodySectionTargetCont m_bodysectiontarget;
        KrigingPiperInterface m_kriging;

            void init();
            bool checkHeightMetadata();
            void defineHeightcontrolPoints();
            double getScaleFactorforHeight();



        };
    }
}


#endif
