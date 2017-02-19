#include "AnthropoMetadata.h"


using namespace std;

namespace piper {
    namespace hbm {

        AnthropoMetadataHeight::AnthropoMetadataHeight() : AnthropoMetadata<units::Length>("height") {}

        AnthropoMetadataHeight:: AnthropoMetadataHeight(tinyxml2::XMLElement* element) {
            AnthropoMetadata<units::Length>::parseXml(element);
        }

        AnthropoMetadataWeight::AnthropoMetadataWeight() : AnthropoMetadata<units::Mass>("weight") {}

        AnthropoMetadataWeight::AnthropoMetadataWeight(tinyxml2::XMLElement* element) {
            AnthropoMetadata<units::Mass>::parseXml(element);
        }

        AnthropoMetadataAge::AnthropoMetadataAge() : AnthropoMetadata<units::Age>("age") {}

        AnthropoMetadataAge::AnthropoMetadataAge(tinyxml2::XMLElement* element) {
            AnthropoMetadata<units::Age>::parseXml(element);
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
        void Anthropometry::serializePmr(tinyxml2::XMLElement* element) {
            if (height.isDefined())
                height.serializePmr(element);
            if (weight.isDefined())
                weight.serializePmr(element);
            if (age.isDefined())
                age.serializePmr(element);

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
