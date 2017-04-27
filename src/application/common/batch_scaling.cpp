#include "batch.h"

#include "logging.h"

#include "BodySectionPersonalizer/AnthropoModel.h"
#include "hbm/HumanBodyModel.h"

namespace piper {


    void importSimplifiedScalableModel(piper::Project & project, std::string const& filepath) {
        project.anthropoModel().clearAnthropoModel();
        project.anthropoModel().read(filepath);
    }

} // namespace piper
