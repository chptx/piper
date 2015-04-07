#include "HumanBodyModel.h"
namespace piper {
namespace hbm {

HumanBodyModel::HumanBodyModel() {}

HumanBodyModel::HumanBodyModel(FE_FORMAT sourceFormat, std::string const& sourceModelFile)
{
    setSource(sourceFormat, sourceModelFile);
}

HumanBodyModel::HumanBodyModel(std::string const& rulesFile, std::string const& sourceModelFile)
{
    setSource(rulesFile, sourceModelFile);
}

HumanBodyModel::HumanBodyModel(std::string const& file)
{
    read(file);
}

Metadata& HumanBodyModel::metadata()
{
    return m_metadata;
}

FEModel& HumanBodyModel::fem()
{
    return m_fem;
}

void HumanBodyModel::clear()
{
    m_metadata.clear();
    m_fem.clear();
}

bool HumanBodyModel::empty()
{
    return m_metadata.sourceFormat() == FE_FORMAT::UNDEFINED;
}

void HumanBodyModel::setSource(FE_FORMAT sourceFormat, std::string const& sourceModelFile)
{
    clear();
    m_metadata.setSource(sourceFormat, sourceModelFile);
    m_fem.readMesh( m_metadata.sourceFormat(), m_metadata.sourcePath(), true);
}

void HumanBodyModel::setSource(std::string const& rulesFile, std::string const& sourceModelFile)
{
    clear();
    m_metadata.setSource(rulesFile, sourceModelFile);
    m_fem.parseMesh( m_metadata);
}

void HumanBodyModel::read(std::string const& file)
{
    clear();
    m_metadata.read(file);
    m_fem.readModel(m_metadata.meshPath());
	m_fem.readModelMetadata( file);
}

void HumanBodyModel::write(std::string const& file)
{
    m_metadata.write(file);
    m_fem.writeModel(m_metadata.meshPath());
	m_fem.writeModelMetadata( file);
}

void HumanBodyModel::exportModel(std::string const& directory, std::vector<std::string> const& msg) {
	m_fem.update( m_metadata.sourcePath(), m_metadata.rulePath(), directory, msg);
}

void HumanBodyModel::exportModel(std::string const& directory) {
	std::vector<std::string> msg;
	m_fem.update( m_metadata.sourcePath(), m_metadata.rulePath(), directory, msg);
}

}
}
