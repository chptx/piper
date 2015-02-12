#ifndef PIPER_HBM_HUMANBODYMODEL_H
#define PIPER_HBM_HUMANBODYMODEL_H

#include <string>

#include "Metadata.h"
#include "FEModel.h"

namespace piper {
namespace hbm {

/**
 * @brief The HumanBodyModel class is composed of Metadata and FEmodel.
 *
 * @author Thomas Lemaire @date 2015
 */
class HumanBodyModel {
public:

    /// Create a new model from the given source model
    HumanBodyModel(FE_FORMAT sourceFormat, std::string const& sourceModelFile);

    /// Open an existing model
    HumanBodyModel(std::string const& file);

    Metadata& metadata();
    FEModel& fem();

    /// read the model stored in the vtk file
    void readFEM();

    /// read the source model stored in the vendor file
    void readSourceFEM();

    /// write the current model to @param file
    void write(std::string const& file);

private:
    Metadata m_metadata;
    FEModel m_fem;
};

}
}
#endif // PIPER_HBM_HUMANBODYMODEL_H
