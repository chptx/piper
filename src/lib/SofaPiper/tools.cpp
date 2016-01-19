#include "tools.h"

#include "application/common/Context.h"
#include "hbm/HumanBodyModel.h"
#include "hbm/FEModel.h"
#include "hbm/Metadata.h"

namespace sofaPiper {

std::vector<unsigned int> getEntityNodesIndex(std::string const& entityName, piper::hbm::Id groupId)
{
    // get the necessary data
    piper::hbm::HumanBodyModel const& model = piper::Context::instance().project().model();
    piper::hbm::Entity const& entity = model.metadata().entity(entityName);

    piper::hbm::SId const& nodesId = model.fem().getGroupNode(groupId).get();
    std::map<piper::hbm::Id, unsigned int> const& nodesIdToIndex = entity.getEnvelopNodesToIndexMap(model.fem());

    // fill the index vector
    std::vector<unsigned int> nodesIndex;
    nodesIndex.reserve(nodesId.size());
    for (auto it=nodesId.begin(); it!=nodesId.end(); ++it)
        nodesIndex.push_back(nodesIdToIndex.at(*it));

    return nodesIndex;
}

static piper::Project* _project=nullptr;
void setProject(piper::Project & project)
{
    _project = & project;
}
piper::Project & project()
{
    return *_project;
}

}

