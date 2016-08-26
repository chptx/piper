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




        template <typename typeunit>
        class HBM_EXPORT AnthropoMetadataUnit {
        public:
            AnthropoMetadataUnit() {}

            typeunit const& unit() const { return m_unit; }
            typeunit& unit() { return m_unit; }


        protected:
            /// do the actual conversion job
            template <typename targetunittype, typename DataType>
            void doConvertToUnit(targetunittype targetUnit, DataType& value) {
                m_unit.convert(value, targetUnit);
            }
            typeunit m_unit; ///< unit of the metadata
        };

        ///**
        //* @brief Anthropometric caracteristics of the hbm (height, age and weight).
        //*
        //* @author Erwan Jolivet @date 2016
        //*/
        template <typename typeunit>
        class HBM_EXPORT AnthropoMetadata : public BaseMetadata, public AnthropoMetadataUnit<typeunit> {
        public:
            AnthropoMetadata() : BaseMetadata("undefined"), m_value(0.0) {}
            AnthropoMetadata(std::string const& name) : BaseMetadata(name){}
            AnthropoMetadata(tinyxml2::XMLElement* element) {
                parseXml(element);
            }

            void serializeXml(tinyxml2::XMLElement* element) {
                tinyxml2::XMLElement* xmlAnthropo = element->GetDocument()->NewElement("anthropometry");
                BaseMetadata::serializeXml(xmlAnthropo);
                //AnthropoMetadataUnit<typeunit>::serializeXml(xmlAnthropo);
                tinyxml2::XMLElement* xmlValue = element->GetDocument()->NewElement("value");
                std::stringstream ss;
                ss << value();
                xmlValue->SetText(ss.str().c_str());
                xmlAnthropo->InsertEndChild(xmlValue);
                element->InsertEndChild(xmlAnthropo);
            }

            bool isDefined() const { return (m_value != 0.0); }

            void setValue(double const& value) {
                if (value < 0)
                    throw std::runtime_error("Anthropometric Metadata::setValue: negative value");
                m_value = value;
            }
            double const& value() const { return m_value; }

            /// convert the metadata value
            template <typename targetunittype>
            void convertToUnit(targetunittype targetUnit) {
                if (AnthropoMetadataUnit < typeunit >::unit().getUnit() == targetUnit.getUnit())
                    return;
                AnthropoMetadataUnit < typeunit >::doConvertToUnit(targetUnit.getUnit(), m_value);
                AnthropoMetadataUnit < typeunit >::unit().setUnit(targetUnit.getUnit());
            }
        protected:
            double m_value;
            void parseXml(tinyxml2::XMLElement* element) {
                BaseMetadata::parseXml(element);
                //AnthropoMetadataUnit<typeunit>::parseXml(element);
                double value;
                if (element->FirstChildElement("value") != nullptr && element->FirstChildElement("value")->GetText() != nullptr){
                    std::stringstream ss(element->FirstChildElement("value")->GetText());
                    ss >> value;
                    setValue(value);
                }
            }

        };

        class HBM_EXPORT AnthropoMetadataHeight : public AnthropoMetadata<units::LengthUnit> {
        public:
            AnthropoMetadataHeight();
            AnthropoMetadataHeight(tinyxml2::XMLElement* element);
        };

        class HBM_EXPORT AnthropoMetadataWeight : public AnthropoMetadata<units::MassUnit> {
        public:
            AnthropoMetadataWeight();
            AnthropoMetadataWeight(tinyxml2::XMLElement* element);
        };

        class HBM_EXPORT AnthropoMetadataAge : public AnthropoMetadata<units::AgeUnit> {
        public:
            AnthropoMetadataAge();
            AnthropoMetadataAge(tinyxml2::XMLElement* element);
        };

        class HBM_EXPORT Anthropometry {

        public:
            Anthropometry() {};
            void setAnthropometry(tinyxml2::XMLElement* element);
            void serializeXml(tinyxml2::XMLElement* element);
            void convertToUnit(units::LengthUnit targetLengthUnit, units::MassUnit targetMassUnit, units::AgeUnit targetAgeUnit);
            void convertToUnit(units::LengthUnit targetLengthUnit);
            void convertToUnit(units::MassUnit targetMassUnit);
            void convertToUnit(units::AgeUnit targetAgeUnit);
            AnthropoMetadataAge age;
            AnthropoMetadataWeight weight;
            AnthropoMetadataHeight height;
            void clear();
        };
    }
}

#endif