#ifndef PIPER_ANTHROPOMODEL_H
#define PIPER_ANTHROPOMODEL_H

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
#include "ComponentSegment.h"
#include "kriging/KrigingPiperInterface.h"

#include <map>

namespace piper {

    namespace hbm {
        class HumanBodyModel;
        class Nodes;
    }
    namespace anthropometricmodel {

        typedef std::map<std::string, std::shared_ptr<AbstractAnthropoComponentNode>> AnthropoComponentCont;
        typedef std::set<std::string> ComponentList;
        typedef std::map<std::string, std::shared_ptr<AnthropoBodyDimension>> AnthropoBodyDimensionCont;

        enum class OptionScaleSkeleton {
            CONTROLPOINT_SET = 0,     ///< 
            CONTROLPOINT_SEGMENT,     ///< 
            NONE,     ///< 
        };

        static const std::array<std::string, 3> OptionScaleSkeleton_str = { { "controlpoint_set", "controlpoint_segment", "none" } };

        class ANTHROPOMODEL_EXPORT AnthropoModel {
        public:
            AnthropoModel() : m_hbm(nullptr) {};
            AnthropoModel(piper::hbm::HumanBodyModel* hbmref);
            void setModel(piper::hbm::HumanBodyModel* hbmref);
            void resetModel();
            void read(std::string const& file);
            void write(std::string const& file);
            void serialize(tinyxml2::XMLElement* element) const;
            void parseXml(tinyxml2::XMLElement* element, AnthropoModel& anthropomodel);
            void check();
            void clearAnthropoModel();

            bool hasAnthropoComponent(std::string const& name) const;
            AbstractAnthropoComponentNode* getAnthropoComponent(std::string const& compname);
            AbstractAnthropoComponentNode const*const getAnthropoComponent(std::string const& compname) const;

            std::set<std::string> const& listAnthropoBodySegment() const;
            bool hasAnthropoBodySegment(std::string const& name) const;
            AnthropoBodySegment* getAnthropoBodySegment(std::string const& sectionname);
            AnthropoBodySegment const*const getAnthropoBodySegment(std::string const& sectionname) const;

            std::set<std::string> const& listAnthropoBodySection() const;
            bool hasAnthropoBodySection(std::string const& name) const;
            AnthropoBodySection* getAnthropoBodySection(std::string const& sectionname);
            AnthropoBodySection const*const getAnthropoBodySection(std::string const& sectionname) const;

            std::set<std::string> listAnthropoBodyDimension() const;
            bool hasAnthropoBodyDimension(std::string const& name) const;
            AnthropoBodyDimension * getAnthropoBodyDimension(std::string const& sectionname);
            AnthropoBodyDimension const*const getAnthropoBodyDimension(std::string const& sectionname) const;


            /*!
            *  \brief return true is the anthropometric model is defined
            *
            * \return true: if at least one dimension
            */
            bool isDefined() { return (m_bodysegment.size() > 0 || m_bodysection.size() > 0); }
            /*!
            *  \brief set option to scale the skeleton
            *
            * \param type: the AnthropoDimensionType
            */
            void setOptionScaleSkeleton(OptionScaleSkeleton const& option);
            /*!
            *  \brief get the type of the anthropometric dimension
            *
            * \return: the OptionScaleSkeleton
            */
            OptionScaleSkeleton const& getOptionScaleSkeleton() const;
            /*!
            *  \brief set target height
            *
            * \param value: the target height
            */
            void setTargetHeight(double const& value);
            /*!
            *  \brief get target height
            *
            * \return return the target height
            */
            double const& getTargetHeight() const;
            /*!
            *  \brief add a new anthropometric component
            *
            * \param comptype: the component type
            * \param compname: the component name
            */
            void newAnthropoComponent(AnthropoComponentType const& comptype, std::string const& compname);
            /*!
            *  \brief delete a anthropometric component
            *
            * \param comptype: the component type
            * \param compname: the component name
            */
            void deleteAnthropoComponent(AnthropoComponentType const& comptype, std::string const& compname);
            /*!
            *  \brief rename a anthropometric component
            *
            * \param comptype: the component type
            * \param compname: the component name
            */
            void renameAnthropoComponent(AnthropoComponentType const& comptype, std::string const& oldname, std::string const& newname);
            /*!
            *  \brief get control point set for height scaling
            *
            * \return: name of the set
            */
            std::string const& getHeightcontrolPointSet() const;
            /*!
            *  \brief set control point set for height scaling
            *
            * \param name: name of the set
            */
            void setHeightcontrolPoints(std::string const& name);

            std::set<std::string> const& getRootComponentName() const {
                return m_roots;
            }

            void clear() {};
            void updateTargets() {};
            void addTarget(std::string const& targetname, double const& value) {};
            void computeControlPoints() {};           
            std::vector<piper::hbm::Coord> const& controlpointsHeight_source() const { 
                return m_controlpointsHeight_source;
            };
            std::vector<piper::hbm::Coord> const& controlpointsHeight_target() const {
                return m_controlpointsHeight_target;
            };            
            /// <summary>
            /// Gets the control points.
            /// </summary>
            /// <param name="controlPointsSource">This container will be filled with source positions.</param>
            /// <param name="controlPointsTarget">This container will be filled with target positions.</param>
            /// <param name="allowedCompTypes">Only control points with the specified AnthropoComponentType will be added to the result.
            /// Use bitwise operations on AnthropoComponentType to allow multiple types (e.g (AnthropoComponentType::SEGMENT | AnthropoComponentType::SECTION) will
            /// get control points from all segment and section-typed components).
            /// Default is all types are allowed.</param>
            void getControlPoints(piper::hbm::VCoord& controlPointsSource, piper::hbm::VCoord& controlPointsTarget, unsigned int allowedCompTypes = 0xFFFFFFFF);
            void applyDeformation(piper::hbm::Nodes& srcNodes, piper::hbm::Nodes* outputNodes, double nugget=0.0);
            void initDeformation(double nugget = 0.0);
        private:
            piper::hbm::HumanBodyModel* m_hbm;
            ComponentList m_bodysegment, m_bodysection;
            AnthropoComponentCont m_components;
            AnthropoBodyDimensionCont m_bodydimension;
            std::set<std::string> m_roots;
            //height scaling
            OptionScaleSkeleton m_optionscaling;
            double m_targetHeight;
            std::string m_controlpointset;
            std::vector<piper::hbm::Coord> m_controlpointsHeight_source, m_controlpointsHeight_target;
            KrigingPiperInterface m_kriging;

            /// create a new anthropometric component of the given \a type and add it to the corresponding container
            std::shared_ptr<AbstractAnthropoComponent> addAnthropoComponent(std::string const& type, std::string const& name);

            template<class AnthropoComponentType>
            void AnthropoComponentSerializeXml(AnthropoComponentType const& AnthropoComponent, tinyxml2::XMLElement* xmlAnthropoModel) const
            {
                tinyxml2::XMLElement* xmlComponent = xmlAnthropoModel->GetDocument()->NewElement("anthropoComponent");
                xmlComponent->SetAttribute("type", AnthropoComponentType_str[(unsigned int)AnthropoComponent->type()].c_str());
                AnthropoComponent->serializeXml(xmlComponent);
                xmlAnthropoModel->InsertEndChild(xmlComponent);
            }

            void defineHeightcontrolPoints();
            static bool isSegmentDimensionType(AnthropoDimensionType const& type);

            
        };


    }
}
#endif