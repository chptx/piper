#ifndef PIPER_HBM_ANTHROPOMETADATA_H
#define PIPER_HBM_ANTHROPOMETADATA_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "BaseMetadata.h"
#include "units/units.h"


namespace piper {
    namespace hbm {




        template <typename anthropounit>
        class HBM_EXPORT AnthropoMetadataUnit {
        public:
            AnthropoMetadataUnit() {}

            /// parse target unit from \a element
            void parseXml(const tinyxml2::XMLElement* element) {
                if (element->FirstChildElement("units") != nullptr)
                    m_unit.setUnit(element->FirstChildElement("units")->Attribute("length"));
            }

            /// add xml representation of this target unit to \a element
            void serializeXml(tinyxml2::XMLElement* element) const {
                tinyxml2::XMLElement* xmlName = element->GetDocument()->NewElement("units");
                xmlName->SetAttribute("length", m_unit.getUnitSymbol().c_str());
                element->InsertEndChild(xmlName);
            }

            anthropounit const& unit() const { return m_unit; }
            anthropounit& unit() { return m_unit; }

            /// convert the metadata value
            template <typename targetunittype>
            void convertToUnit(targetunittype targetUnit) {
                if (m_unit.getUnit() == targetUnit)
                    return;
                doConvertToUnit(targetUnit, m_value);
                m_unit.setUnit(targetUnit);
            }

        protected:
            /// do the actual conversion job
            template <typename targetunittype, typename DataType>
            void doConvertToUnit(targetunittype targetUnit, DataType& value) {
                m_unit.convert(value, targetUnit);
            }
            anthropounit m_unit; ///< unit of the metadata
        };

        ///**
        //* @brief Anthropometric caracteristics of the hbm (height, age and weight).
        //*
        //* @author Erwan Jolivet @date 2016
        //*/
        template <typename anthropounit>
        class HBM_EXPORT AnthropoMetadata : public BaseMetadata, public AnthropoMetadataUnit<anthropounit> {
        public:
            AnthropoMetadata() : m_value(0) {}
            AnthropoMetadata(std::string const& name) : BaseMetadata(name){}
            AnthropoMetadata(tinyxml2::XMLElement* element) {
                parseXml(element);
            }

            void serializeXml(tinyxml2::XMLElement* element) {
                tinyxml2::XMLElement* xmlAnthropo = element->GetDocument()->NewElement("anthropometry");
                BaseMetadata::serializeXml(xmlAnthropo);
                //AnthropoMetadataUnit<anthropounit>::serializeXml(xmlAnthropo);
                tinyxml2::XMLElement* xmlValue = element->GetDocument()->NewElement("value");
                std::stringstream ss;
                ss << value();
                xmlValue->SetText(ss.str().c_str());
                xmlAnthropo->InsertEndChild(xmlValue);
                element->InsertEndChild(xmlAnthropo);
            }

            bool isDefined() const { return (m_value != 0); }

            void setValue(double const& value) {
                if (value < 0)
                    throw std::runtime_error("Anthropometric Metadata::setValue: negative value");
                m_value = value;
            }
            double const& value() const { return m_value; }


            //static auto getUnit(const AnthropoMetadata const * anthorpo) -> decltype(anthorpo->getUnit()) {
            //    auto unit = anthorpo.getUnit();
            //    return unit;
            //}


        protected:
            double m_value;
            void parseXml(tinyxml2::XMLElement* element) {
                BaseMetadata::parseXml(element);
                //AnthropoMetadataUnit<anthropounit>::parseXml(element);
                double value;
                if (element->FirstChildElement("value") != nullptr && element->FirstChildElement("value")->GetText() != nullptr){
                    std::stringstream ss(element->FirstChildElement("value")->GetText());
                    ss >> value;
                    setValue(value);
                }
            }

        };

        class HBM_EXPORT AnthropoMetadataHeight : public AnthropoMetadata<units::UnitLength> {
        public:
            AnthropoMetadataHeight();
            AnthropoMetadataHeight(tinyxml2::XMLElement* element);
        };

        class HBM_EXPORT AnthropoMetadataWeight : public AnthropoMetadata<units::UnitMass> {
        public:
            AnthropoMetadataWeight();
            AnthropoMetadataWeight(tinyxml2::XMLElement* element);
        };

        class HBM_EXPORT AnthropoMetadataAge : public AnthropoMetadata<units::UnitAge> {
        public:
            AnthropoMetadataAge();
            AnthropoMetadataAge(tinyxml2::XMLElement* element);
        };

        class HBM_EXPORT Anthropometry {

        public:
            Anthropometry() {};
            void setAnthropometry(tinyxml2::XMLElement* element);
            void serializeXml(tinyxml2::XMLElement* element);
            void convertToUnit(units::Length targetLengthUnit, units::Mass targetMassUnit, units::Age targetAgeUnit);
            void convertToUnit(units::Length targetLengthUnit);
            void convertToUnit(units::Mass targetMassUnit);
            void convertToUnit(units::Age targetAgeUnit);
            AnthropoMetadataAge age;
            AnthropoMetadataWeight weight;
            AnthropoMetadataHeight height;
        };
    }
}

#endif