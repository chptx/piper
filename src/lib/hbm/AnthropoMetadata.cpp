#include "AnthropoMetadata.h"


using namespace std;

namespace piper {
    namespace hbm {

        AnthropoMetadataHeight::AnthropoMetadataHeight() : AnthropoMetadata<units::LengthUnit>("height") {}

        AnthropoMetadataHeight:: AnthropoMetadataHeight(tinyxml2::XMLElement* element) {
            AnthropoMetadata<units::LengthUnit>::parseXml(element);
        }

        AnthropoMetadataWeight::AnthropoMetadataWeight() : AnthropoMetadata<units::MassUnit>("weight") {}

        AnthropoMetadataWeight::AnthropoMetadataWeight(tinyxml2::XMLElement* element) {
            AnthropoMetadata<units::MassUnit>::parseXml(element);
        }

        AnthropoMetadataAge::AnthropoMetadataAge() : AnthropoMetadata<units::AgeUnit>("age") {}

        AnthropoMetadataAge::AnthropoMetadataAge(tinyxml2::XMLElement* element) {
            AnthropoMetadata<units::AgeUnit>::parseXml(element);
        }

        void Anthropometry::clear() {
            age.setValue(0.0);
            height.setValue(0.0);
            weight.setValue(0.0);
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
        void Anthropometry::convertToUnit(units::LengthUnit targetLengthUnit) {
            height.convertToUnit(targetLengthUnit);
        }
        void Anthropometry::convertToUnit(units::MassUnit targetMassUnit) {
            weight.convertToUnit(targetMassUnit);
        }
        void Anthropometry::convertToUnit(units::AgeUnit targetAgeUnit) {
            age.convertToUnit(targetAgeUnit);
        }

        void Anthropometry::convertToUnit(units::LengthUnit targetLengthUnit, units::MassUnit targetMassUnit, units::AgeUnit targetAgeUnit) {
            convertToUnit(targetLengthUnit);
            convertToUnit(targetMassUnit);
            convertToUnit(targetAgeUnit);
        }

    }
}