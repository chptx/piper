#include "EnvironmentModels.h"

#include "ParserModelFile.h"
#include "Helper.h"

#include "version.h"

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

        bool EnvironmentModels::addModel(std::string const& name, std::string const& file, std::string const& formatrulesFile, units::Length lengthUnit) {
			std::string nameok = space2underscore( name);
			EnvironmentModel* env = new EnvironmentModel(nameok, file, formatrulesFile, lengthUnit);
			if (!isExistingName( nameok)) {
				m_models[nameok] = env;
				return true;
			}
            else {
                delete env;
                return false;
            }
		}

        bool EnvironmentModels::addModel(std::string const& name, std::string const& file, std::string const& formatrulesFile, units::Length lengthUnit, units::Length targetlenghtunit) {
			std::string nameok = space2underscore(name);
			EnvironmentModel* env = new EnvironmentModel(nameok, file, formatrulesFile, lengthUnit);
			env->scaleLength(targetlenghtunit);
            if (!isExistingName(nameok)) {
				m_models[nameok] = env;
				return true;
			}
            else {
                delete env;
                return false;
            }
        }

		EnvironmentModel& EnvironmentModels::getEnvironmentModel(std::string const& name) const {
			if (isExistingName( name))
				return *(m_models.at(name));
            return *m_models.begin()->second; // if the model with the name does not exist, return the first - perhaps print a warning? also does not solve the issue if there is no model at all...
		}

		std::vector<std::string> EnvironmentModels::getListNames() const {
			std::vector<std::string> list;
			for (MapEnvironmentModel::const_iterator it=m_models.begin(); it!=m_models.end(); ++it) {
				list.push_back( it->first);
			}
			return list;
		}

		void EnvironmentModels::write(const std::string& file) const {
			// build tinyxml document
			tinyxml2::XMLDocument project;

			project.InsertEndChild(project.NewDeclaration());
			project.InsertEndChild(project.NewUnknown("DOCTYPE piper SYSTEM \"piper.dtd\""));

			tinyxml2::XMLElement* xmlPiper = project.NewElement("piper");
			std::ostringstream version;
            version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR << "." << PIPER_VERSION_PATCH;
			xmlPiper->SetAttribute("version", version.str().c_str());
			project.InsertEndChild(xmlPiper);

			boost::filesystem::path filePath(file);
			serializeXml(xmlPiper, filePath.parent_path().string());

			// write tinyxml document
			project.SaveFile(file.c_str());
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
				boost::filesystem::path sourceFormatt(getEnvironmentModel(*it).sourceFormat());
				std::string relativesourceFormatpath = relativePath(sourceFormatt, modelpath).string();
				xmlFormat->SetText(relativesourceFormatpath.c_str());
				elementadd->InsertEndChild(xmlFormat);

				//file
				tinyxml2::XMLElement* xmlFile = element->GetDocument()->NewElement("file");
				boost::filesystem::path sourceEnv(getEnvironmentModel(*it).file());
				std::string relativesourcepath = relativePath(sourceEnv, modelpath).string();
				xmlFile->SetText(relativesourcepath.c_str());
				elementadd->InsertEndChild(xmlFile);

				// units
				tinyxml2::XMLElement* xmlUnit = element->GetDocument()->NewElement("units");
                xmlUnit->SetAttribute(units::LengthUnit::type().c_str(), units::LengthUnit::unitToStr(getEnvironmentModel(*it).lengthUnit()).c_str());
				elementadd->InsertEndChild(xmlUnit);

				//element->InsertEndChild(elementadd);
			}

		}

		std::vector<std::vector<std::string>> EnvironmentModels::read(const std::string& file) {
			std::vector<std::vector<std::string>> voutput;
			tinyxml2::XMLDocument model;
			model.LoadFile(file.c_str());
			if (model.Error()) {
				std::cerr << "[FAILED] Load model file: " << file << std::endl;
				if(model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
				if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
				if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
				return voutput;
			}

			clear();
			tinyxml2::XMLElement* element;

			//
			boost::filesystem::path filePath(file);
			std::string filepath = boost::filesystem::absolute(filePath).parent_path().string();

            element = model.RootElement()->FirstChildElement("EnvironmentModel");
			while(element!=nullptr) {
				std::vector<std::string> vtmp;
				std::string name = element->Attribute("name");
				vtmp.push_back(name);
				std::string fileenv = absolutePath(element->FirstChildElement("file")->GetText(), filepath);
				vtmp.push_back(fileenv);
				std::string sourceformat = absolutePath(element->FirstChildElement("format_rules")->GetText(), filepath);
				vtmp.push_back(sourceformat);
                std::string unit = element->FirstChildElement("units")->Attribute(units::LengthUnit::type().c_str());
				vtmp.push_back(unit);
				//addModel(name, fileenv, sourceformat, unit);
				voutput.push_back(vtmp);
				element = element->NextSiblingElement("EnvironmentModel");
			}
			return voutput;
		}

        void EnvironmentModels::addModel(const std::vector<std::vector<std::string>>& info, units::Length targetlenghtunit) {
            for (std::vector<std::vector<std::string>>::const_iterator it = info.begin(); it != info.end(); ++it) {
                addModel(*it, targetlenghtunit);
            }
		}

        void EnvironmentModels::addModel(const std::vector<std::string>& info, units::Length targetlenghtunit) {
            addModel(info[0], info[1], info[2], units::LengthUnit::strToUnit(info[3]), targetlenghtunit);
		}

        void EnvironmentModels::readandImport(const std::string& file, units::Length targetlenghtunit) {
			std::vector<std::vector<std::string>> info = read(file);
			addModel(info, targetlenghtunit);
		}

        void EnvironmentModels::scaleEnvModels(units::Length targetlenghtunit) {
            for (MapEnvironmentModel::const_iterator it = m_models.begin(); it != m_models.end(); ++it) {
                it->second->scaleLength(targetlenghtunit);
            }
        }


	}
}
