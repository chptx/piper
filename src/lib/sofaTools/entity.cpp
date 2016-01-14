#include "entity.h"

#include "application/common/Context.h"
#include "hbm/HumanBodyModel.h"
#include "hbm/FEModel.h"
#include "hbm/Metadata.h"

namespace piper {
namespace sofaTools {

std::vector<unsigned int> getEntityNodesIndex(std::string const& entityName, hbm::Id groupId)
{
    // get the necessary data
    hbm::HumanBodyModel const& model = Context::instance().project().model();
    hbm::Entity const& entity = model.metadata().entity(entityName);

    hbm::SId const& nodesId = model.fem().getGroupNode(groupId).get();
    std::map<hbm::Id, unsigned int> const& nodesIdToIndex = entity.getEnvelopNodesToIndexMap(model.fem());

    // fill the index vector
    std::vector<unsigned int> nodesIndex;
    nodesIndex.reserve(nodesId.size());
    for (auto it=nodesId.begin(); it!=nodesId.end(); ++it)
        nodesIndex.push_back(nodesIdToIndex.at(*it));

    return nodesIndex;
}


}
}
