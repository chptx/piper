#include "HumanBodyModel.h"

namespace piper {
namespace hbm {

HumanBodyModel::HumanBodyModel(std::string const& file)
{
    m_metadata.read(file);
    readFEM();
}

Metadata& HumanBodyModel::metadata()
{
    return m_metadata;
}

FEModel HumanBodyModel::fem()
{
    return m_fem;
}

void HumanBodyModel::readFEM()
{
    // TODO
}

void HumanBodyModel::readSourceFEM()
{
    m_fem.clear();
    m_fem.readMesh( m_metadata.sourceFormat(), m_metadata.sourcePath(), true);
}

}
}
