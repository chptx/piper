#include "EnvironmentModels.h"

#include "ParserModelFile.h"
#include "Helper.h"

#define BOOST_FILESYSTEM_NO_DEPRECATED
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>


namespace {

// boost::filesystem doesn't have this functionnality !
boost::filesystem::path relativePath( const boost::filesystem::path &path, const boost::filesystem::path &relative_to )
{
    namespace fs=boost::filesystem;
    // create absolute paths
    fs::path p = fs::absolute(path);
    fs::path r = fs::absolute(relative_to);

    // if root paths are different, return absolute path
    if( p.root_path() != r.root_path() )
        return p;

    // initialize relative path
    fs::path result;

    // find out where the two paths diverge
    fs::path::const_iterator it_path = p.begin();
    fs::path::const_iterator it_relative_to = r.begin();
    while( *it_path == *it_relative_to && it_path != p.end() && it_relative_to != r.end() ) {
        ++it_path;
        ++it_relative_to;
    }

    // add "../" for each remaining token in relative_to
    while( it_relative_to != r.end() ) {
        result /= "..";
        ++it_relative_to;
    }

    // add remaining path
    while( it_path != p.end() ) {
        result /= *it_path;
        ++it_path;
    }

    return result;
}
}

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

		void EnvironmentModels::deleteEnvirnomentModel( std::string const& name) {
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

		bool EnvironmentModels::addModel(std::string const& name, std::string const& file, std::string const& formatrulesFile, std::string const& modelrulesFile) {
			std::string nameok = space2underscore( name);
			EnvironmentModel* env=new EnvironmentModel( nameok, file, formatrulesFile, modelrulesFile);
			if (!isExistingName( nameok)) {
				m_models[nameok] = env;
				return true;
			}
			else return false;
		}

		EnvironmentModel const& EnvironmentModels::getEnvironmentModel( std::string const& name) const {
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

		void EnvironmentModels::writeEnvironmentModelMetadata(const std::string& filemetadata, Metadata const& metadata) {

			tinyxml2::XMLDocument model;
			model.LoadFile(filemetadata.c_str());
			tinyxml2::XMLElement* xmlPiper = model.FirstChildElement("piper");

			tinyxml2::XMLElement* element;
			std::vector<std::string> vlist=getListNames();
			for (std::vector<std::string>::const_iterator it=vlist.begin(); it!=vlist.end(); ++it) {
				element = model.NewElement("EnvironmentModel");
				boost::filesystem::path sourceEnv( getEnvironmentModel( *it).file());
				std::string relativesourcepath=relativePath(sourceEnv, metadata.modelPath()).string();
				std::cout << getEnvironmentModel( *it).name() << std::endl;
				element->SetAttribute( "name", getEnvironmentModel( *it).name().c_str());
				element->SetText(relativesourcepath.c_str());
				xmlPiper->InsertEndChild(element);
			}
			model.SaveFile(filemetadata.c_str());

		}

		void EnvironmentModels::read( const std::string& filemetadata, Metadata const& metadata) {
			tinyxml2::XMLDocument model;
			model.LoadFile(filemetadata.c_str());
			if (model.Error()) {
				std::cerr << "[FAILED] Load model file: " << filemetadata << std::endl;
				if(model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
				if(model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
				if(model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
				return;
			}


			tinyxml2::XMLElement* element;

			//
			element = model.FirstChildElement("piper")->FirstChildElement("EnvironmentModel");
			while(element!=nullptr) {
				std::string source = element->GetText();
				std::string name=element->Attribute("name");
				addModel(name, metadata.absolutePath( source), metadata.sourceFormat(), metadata.rulePath());
				element = element->NextSiblingElement("EnvironmentModel");
			}
		}


	}
}