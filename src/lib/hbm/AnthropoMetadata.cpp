#include "AnthropoMetadata.h"


using namespace std;

namespace piper {
    namespace hbm {

        AnthropoMetadataHeight::AnthropoMetadataHeight() : AnthropoMetadata<units::UnitLength>("height") {}

        AnthropoMetadataHeight:: AnthropoMetadataHeight(tinyxml2::XMLElement* element) {
            AnthropoMetadata<units::UnitLength>::parseXml(element);
        }

        AnthropoMetadataWeight::AnthropoMetadataWeight() : AnthropoMetadata<units::UnitMass>("weight") {}

        AnthropoMetadataWeight::AnthropoMetadataWeight(tinyxml2::XMLElement* element) {
            AnthropoMetadata<units::UnitMass>::parseXml(element);
        }

        AnthropoMetadataAge::AnthropoMetadataAge() : AnthropoMetadata<units::UnitAge>("age") {}

        AnthropoMetadataAge::AnthropoMetadataAge(tinyxml2::XMLElement* element) {
            AnthropoMetadata<units::UnitAge>::parseXml(element);
        }

        void Anthropometry::clear() {
            age.setValue(-1.0);
            height.setValue(-1.0);
            weight.setValue(-1.0);
        }


        void Anthropometry::setAnthropometry(tinyxml2::XMLElement* element) {
            if (element->FirstChildElement("name") != nullptr && element->FirstChildElement("name")->GetText() != nullptr) {
                if (element->FirstChildElement("name")->GetText() == height.name()) {
                    AnthropoMetadataHeight tmp(element);
                    height.setValue(tmp.value());
                }
                else if (element->FirstChildElement("name")->GetText() == age.name()) {
                    AnthropoMetadataAge tmp(element);
                    age.setValue(tmp.value());
                }
                else if (element->FirstChildElement("name")->GetText() == weight.name()) {
                    AnthropoMetadataWeight tmp(element);
                    weight.setValue(tmp.value());
                }
            }
        }
        void Anthropometry::serializeXml(tinyxml2::XMLElement* element) {
            if (height.isDefined())
                height.serializeXml(element);
            if (weight.isDefined())
                weight.serializeXml(element);
            if (age.isDefined())
                age.serializeXml(element);
        }
        void Anthropometry::convertToUnit(units::Length targetLengthUnit) {
            height.convertToUnit(targetLengthUnit);
        }
        void Anthropometry::convertToUnit(units::Mass targetMassUnit) {
            weight.convertToUnit(targetMassUnit);
        }
        void Anthropometry::convertToUnit(units::Age targetAgeUnit) {
            age.convertToUnit(targetAgeUnit);
        }

        void Anthropometry::convertToUnit(units::Length targetLengthUnit, units::Mass targetMassUnit, units::Age targetAgeUnit) {
            convertToUnit(targetLengthUnit);
            convertToUnit(targetMassUnit);
            convertToUnit(targetAgeUnit);
        }

    }
}