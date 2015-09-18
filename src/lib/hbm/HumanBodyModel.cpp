#include "HumanBodyModel.h"
namespace piper {
namespace hbm {

HumanBodyModel::HumanBodyModel() {}

HumanBodyModel::HumanBodyModel(std::string const& file)
{
    read(file);
}

void HumanBodyModel::clear()
{
    m_metadata.clear();
    m_fem.clear();
	m_env.clear();
}

bool HumanBodyModel::empty()
{
    return m_metadata.sourceFormat().empty();
}



void HumanBodyModel::setSource(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit)
{
    clear();
    m_metadata.setSource(formatrulesFile, modelrulesFile, sourceModelFile);
    m_fem.parseMesh( m_metadata);
    m_metadata.setLengthUnit(lengthUnit);
	m_fem.normalizedFrame( lengthUnit);
}

void HumanBodyModel::read(std::string const& file)
{
    clear();
    m_metadata.read(file);
    m_fem.readModelMetadata( file);
    m_fem.readModel(m_metadata.meshPath());
	if (!m_metadata.sourceEnvPath().empty())
		setSourceEnv( m_metadata.sourceEnvPath());
}

void HumanBodyModel::setSourceEnv(std::string const& file) {
	m_env.clear();
	m_metadata.setSourceEnv( file);
	m_env.parseMesh( m_metadata.sourceFormat(), m_metadata.rulePath(), m_metadata.sourceEnvPath(), false);
}

void HumanBodyModel::write(std::string const& file)
{
    m_metadata.write(file);
    m_fem.writeModel(m_metadata.meshPath());
	m_fem.writeModelMetadata( file);
}

void HumanBodyModel::exportModel(std::string const& directory, std::vector<std::string> const& msg) {
	m_fem.restoreFrame();
	m_fem.update( m_metadata, directory, msg);
}

}
}
