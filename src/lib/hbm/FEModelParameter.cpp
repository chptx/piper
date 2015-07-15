#include "FEModelParameter.h"

#include <sstream>
#include <algorithm>

using namespace std;
namespace piper { 
	namespace hbm {

		FEModelParameter::FEModelParameter(tinyxml2::XMLElement* element) {
			parseXml( element);
		}

		void FEModelParameter::setValue( const std::string& valuename, const std::vector<double>& value) {
			string lowervaluename( valuename);
			std::transform(lowervaluename.begin(), lowervaluename.end(), lowervaluename.begin(), ::tolower);
			m_def[lowervaluename] = value;
		}

		vector<double> FEModelParameter::get( const string& valuename) const {
			string lowervaluename( valuename);
			std::transform(lowervaluename.begin(), lowervaluename.end(), lowervaluename.begin(), ::tolower);
			return m_def.at(lowervaluename);
		}

		void FEModelParameter::deleteParam( const std::string& valuename) {
			string lowervaluename( valuename);
			std::transform(lowervaluename.begin(), lowervaluename.end(), lowervaluename.begin(), ::tolower);
			m_def.erase( lowervaluename);
		}

		set<string> FEModelParameter::getListParameterNames() const {
			std::set<std::string> names;
			for (map_parameter::const_iterator it=m_def.begin(); it!=m_def.end(); ++it) {
				std::string curname=it->first;
				names.insert( curname);
			}
			return names;
		}

		void FEModelParameter::serializeXml(tinyxml2::XMLElement* element) const {
			tinyxml2::XMLElement* xmlParamId;
			xmlParamId = element->GetDocument()->NewElement("Id");
			xmlParamId->SetText( m_id);
			element->InsertEndChild(xmlParamId);
			for (map_parameter::const_iterator it=m_def.begin(); it!=m_def.end(); ++it) {
				tinyxml2::XMLElement* xmlParam = element->GetDocument()->NewElement("Parameter");
				element->InsertEndChild(xmlParam);
				tinyxml2::XMLElement* elementparam = element->GetDocument()->NextSiblingElement("Parameter");
				tinyxml2::XMLElement* xmlParamName = xmlParam->GetDocument()->NewElement("name");
				xmlParamName->SetText( it->first.c_str());
				xmlParam->InsertEndChild(xmlParamName);
				tinyxml2::XMLElement* xmlParamValue = xmlParam->GetDocument()->NewElement("values");
				serializeValue( xmlParamValue, it->second);
				xmlParam->InsertEndChild(xmlParamValue);
			}
		}

		void FEModelParameter::parseXml(tinyxml2::XMLElement* element) {
			std::stringstream ids(element->FirstChildElement("Id")->GetText());
			ids >> m_id;
			tinyxml2::XMLElement* elementparam=element->FirstChildElement("Parameter");
			while(elementparam!=nullptr) {
				string name;
				stringstream names(elementparam->FirstChildElement("name")->GetText());
				vector<double> values;
				parseValue(values, elementparam->FirstChildElement("values"));
				if (names >> name)
					m_def[name] = values;
				elementparam=elementparam->NextSiblingElement("Parameter");
			}
		}

		map<string, SId> FEModelParameters::getListParameters() const {
			map<string, SId> map_nameparameter;
			for (FEModelParameters::const_iterator it=begin(); it!=end(); ++it) {
				set<string> curdef=this->curDef( it)->getListParameterNames();
				for (set<string>::const_iterator itt=curdef.begin(); itt!=curdef.end(); ++itt) {
					if (map_nameparameter.find( *itt) == map_nameparameter.end()) {
						SId sid;
						sid.insert( curId( it));
						map_nameparameter.insert( pair<string, SId>( *itt, sid));
					}
					else {
						map_nameparameter[ *itt].insert( curId( it));
					}
				}
			}
			return map_nameparameter;
		}

	}
}