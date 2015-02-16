#include "HumanBodyModel.h"

namespace piper {
namespace hbm {

HumanBodyModel::HumanBodyModel(FE_FORMAT sourceFormat, std::string const& sourceModelFile)
    : m_metadata(sourceFormat, sourceModelFile)
{
    readSourceFEM();
}

HumanBodyModel::HumanBodyModel(std::string const& rulesFile, std::string const& sourceModelFile)
    : m_metadata(rulesFile, sourceModelFile)
{
    parseSourceFEM();
}

HumanBodyModel::HumanBodyModel(std::string const& file)
    : m_metadata(file)
{
    readFEM();
}

Metadata& HumanBodyModel::metadata()
{
    return m_metadata;
}

FEModel& HumanBodyModel::fem()
{
    return m_fem;
}

void HumanBodyModel::readFEM()
{
    m_fem.clear();
    m_fem.readModel(m_metadata.meshPath());
}

void HumanBodyModel::readSourceFEM()
{
    m_fem.clear();
    m_fem.readMesh( m_metadata.sourceFormat(), m_metadata.sourcePath(), true);
}

void HumanBodyModel::parseSourceFEM()
{
    m_fem.clear();
	m_fem.parseMesh( m_metadata.rulePath(), m_metadata.sourcePath(), true);
}

void HumanBodyModel::write(std::string const& file)
{
    m_metadata.write(file);
    m_fem.writeModel(m_metadata.meshPath());
}

}
}
