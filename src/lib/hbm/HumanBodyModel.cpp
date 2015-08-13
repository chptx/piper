#include "HumanBodyModel.h"
namespace piper {
namespace hbm {

HumanBodyModel::HumanBodyModel() {}



HumanBodyModel::HumanBodyModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile)
{
    setSource(formatrulesFile, modelrulesFile, sourceModelFile);
}

HumanBodyModel::HumanBodyModel(std::string const& file)
{
    read(file);
}

void HumanBodyModel::clear()
{
    m_metadata.clear();
    m_fem.clear();
}

bool HumanBodyModel::empty()
{
    return m_metadata.sourceFormat().empty();
}



void HumanBodyModel::setSource(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile)
{
    clear();
    try { 
		m_metadata.setSource(formatrulesFile, modelrulesFile, sourceModelFile);
		m_fem.parseMesh( m_metadata);
	}
	catch(std::exception e) {
		clear();
		std::stringstream str;
		str << "[FAILED] when  creating the model " << std::endl;
		str << e.what() << std::endl;
		std::cerr << str.str() << std::endl;
		return ;
	}

}

void HumanBodyModel::read(std::string const& file)
{
    clear();
    try { 
		m_metadata.read(file);
		m_fem.readModel(m_metadata.meshPath());
		m_fem.readModelMetadata( file);
	}
	catch(std::exception e) {
		clear();
		std::stringstream str;
		str << "[FAILED] when  loading " << file.c_str() << std::endl;
		str << e.what() << std::endl;
		std::cerr << str.str() << std::endl;
		return ;
	}
}

void HumanBodyModel::write(std::string const& file)
{
    m_metadata.write(file);
    m_fem.writeModel(m_metadata.meshPath());
	m_fem.writeModelMetadata( file);
}

void HumanBodyModel::exportModel(std::string const& directory, std::vector<std::string> const& msg) {
	m_fem.update( m_metadata, directory, msg);
}

void HumanBodyModel::exportModel(std::string const& directory) {
	std::vector<std::string> msg;
	m_fem.update( m_metadata, directory, msg);
}

}
}
