#include "EnvironmentModels.h"

#include "ParserModelFile.h"
#include "Helper.h"



namespace piper { 
	namespace hbm {

		EnvironmentModels::~EnvironmentModels() {
			clear();
		}

		void EnvironmentModels::clear() {
			for (MapEnvironmentModel::iterator it=m_models.begin(); it!=m_models.end(); ++it) {
				it->second->clear();
			}
			m_models.clear();
		}

		void EnvironmentModels::deleteEnvironmentModel( std::string const& name) {
			if (isExistingName( name)) {
				MapEnvironmentModel::iterator it=m_models.find( name);
				it->second->clear();
				m_models.erase( it);
			}
		}


		bool EnvironmentModels::isExistingName( std::string const& name) const {
			if (m_models.find( name) == m_models.end())
				return false;
			else return true;

		}

		bool EnvironmentModels::addModel(std::string const& name, std::string const& file, std::string const& formatrulesFile, std::string const& lengthUnit) {
			std::string nameok = space2underscore( name);
			EnvironmentModel* env = new EnvironmentModel(nameok, file, formatrulesFile, lengthUnit);
			if (!isExistingName( nameok)) {
				m_models[nameok] = env;
				return true;
			}
			else return false;
		}


		EnvironmentModel& EnvironmentModels::getEnvironmentModel(std::string const& name) const {
			if (isExistingName( name))
				return *(m_models.at(name));
		}

		std::vector<std::string> EnvironmentModels::getListNames() const {
			std::vector<std::string> list;
			for (MapEnvironmentModel::const_iterator it=m_models.begin(); it!=m_models.end(); ++it) {
				list.push_back( it->first);
			}
			return list;
		}

		void EnvironmentModels::serializeXml(tinyxml2::XMLElement* element, std::string const& modelpath) const{


			std::vector<std::string> vlist=getListNames();
			for (std::vector<std::string>::const_iterator it=vlist.begin(); it!=vlist.end(); ++it) {
				tinyxml2::XMLElement* elementadd;
				elementadd = element->GetDocument()->NewElement("EnvironmentModel");
				elementadd->SetAttribute("name", getEnvironmentModel(*it).name().c_str());
				element->InsertEndChild(elementadd);

				//formatrules
				tinyxml2::XMLElement* xmlFormat = element->GetDocument()->NewElement("format_rules");
				boost::filesystem::path sourceFormatt(getEnvironmentModel(*it).sourceFormat(modelpath));
				std::string relativesourceFormatpath = relativePath(sourceFormatt, modelpath).string();
				xmlFormat->SetText(relativesourceFormatpath.c_str());
				elementadd->InsertEndChild(xmlFormat);

				//file
				tinyxml2::XMLElement* xmlFile = element->GetDocument()->NewElement("file");
				boost::filesystem::path sourceEnv(getEnvironmentModel(*it).file(modelpath));
				std::string relativesourcepath = relativePath(sourceEnv, modelpath).string();
				xmlFile->SetText(relativesourcepath.c_str());
				elementadd->InsertEndChild(xmlFile);

				// units
				tinyxml2::XMLElement* xmlUnit = element->GetDocument()->NewElement("units");
				xmlUnit->SetAttribute("length", getEnvironmentModel(*it).lengthUnit().c_str());
				elementadd->InsertEndChild(xmlUnit);

				//element->InsertEndChild(elementadd);
			}

		}

		//void EnvironmentModels::read(const std::string& filemetadata, std::string const& modelpath) {
		//	tinyxml2::XMLDocument model;
		//	model.LoadFile(filemetadata.c_str());
		//	if (model.Error()) {
		//		std::cerr << "[FAILED] Load model file: " << filemetadata << std::endl;
		//		if(model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
		//		if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
		//		if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
		//		return;
		//	}

		//	clear();
		//	tinyxml2::XMLElement* element;

		//	//
		//	element = model.FirstChildElement("piper")->FirstChildElement("EnvironmentModel");
		//	while(element!=nullptr) {
		//		std::string name=element->Attribute("name");
		//		std::string sourceformat = element->FirstChildElement("format_rules")->GetText();
		//		std::string file = element->FirstChildElement("file")->GetText();
		//		std::string unit = element->FirstChildElement("units")->Attribute("length");
		//		addModel(name, EnvironmentModel::absolutePath(file, modelpath), EnvironmentModel::absolutePath(sourceformat, modelpath), unit);
		//		element = element->NextSiblingElement("EnvironmentModel");
		//	}
		//}


	}
}