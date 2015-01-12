#include "HumanBodyModel.h"

namespace piper {
namespace hbm {

HumanBodyModel::HumanBodyModel(std::string const& file)
{
    m_metadata.read(file);
}

Metadata& HumanBodyModel::metadata()
{
    return m_metadata;
}

}
}
