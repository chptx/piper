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
}

bool HumanBodyModel::empty() const
{
    return m_metadata.sourceFormat().empty();
}



void HumanBodyModel::setSource(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, units::Length lengthUnit)
{
    clear();
    m_metadata.setSource(formatrulesFile, modelrulesFile, sourceModelFile);
    m_fem.parseMesh(m_metadata);
    m_metadata.lengthUnit() = lengthUnit;
    m_fem.normalizedFrame(lengthUnit);
}

void HumanBodyModel::read(std::string const& file, bool reload)
{
    clear();
    m_metadata.read(file);
    m_fem.readModel(m_metadata.meshPath());
    m_fem.readModelMetadata( file);
    //
    if (reload)
        m_fem.reloadFEmesh(m_metadata.sourceFormat(), m_metadata.rulePath(), m_metadata.sourcePath());
}


void HumanBodyModel::write(std::string const& file)
{
    m_metadata.write(file);
    m_fem.writeModel(m_metadata.meshPath());
    m_fem.writeModelMetadata( file);
}

void HumanBodyModel::exportModel(std::string const& directory, std::vector<std::string> const& msg) {
	m_fem.restoreFrame();
    // apply scaling to parameter 
    m_fem.updateFEModelParameters(m_metadata.hbmParameters());
	m_fem.update( m_metadata, directory, msg);
    m_fem.normalizedFrame(m_metadata.lengthUnit());
    // restore scaling to parameter 
    m_fem.restoreFEModelParameters(m_metadata.hbmParameters());
}

}
}
