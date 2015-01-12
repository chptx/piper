#ifndef PIPER_HBM_HUMANBODYMODEL_H
#define PIPER_HBM_HUMANBODYMODEL_H

#include <string>

#include "Metadata.h"

namespace piper {
namespace hbm {

class HumanBodyModel {
public:
    /**
     * Open an existing model
     */
    HumanBodyModel(std::string const& file);

    Metadata& metadata();

private:
    Metadata m_metadata;
};

}
}
#endif // PIPER_HBM_HUMANBODYMODEL_H
