#include "tools.h"

#include <exception>
#include <sstream>

#include "hbm/HumanBodyModel.h"
#include "hbm/FEModel.h"
#include "hbm/Metadata.h"

namespace sofaPiper {

std::vector<unsigned int> getEntityNodesIndex(std::string const& entityName, piper::hbm::Id groupId)
{
    // get the necessary data
    piper::hbm::HumanBodyModel const& model = project().model();
    piper::hbm::Entity const& entity = model.metadata().entity(entityName);

    piper::hbm::VId const& nodesId = model.fem().getGroupNode(groupId).get();
    std::map<piper::hbm::Id, unsigned int> const& nodesIdToIndex = entity.getEnvelopNodesToIndexMap(model.fem());

    // fill the index vector
    std::vector<unsigned int> nodesIndex;
    nodesIndex.reserve(nodesId.size());
    for (auto it=nodesId.begin(); it!=nodesId.end(); ++it) {
        std::map<piper::hbm::Id, unsigned int>::const_iterator indexIt = nodesIdToIndex.find(*it);
        if (indexIt == nodesIdToIndex.end()) {
            std::stringstream ss;
            ss << "Missing node " << *it << " in envelop of entity " << entityName << ", included in group " << groupId;
            throw std::runtime_error(ss.str());
        }
        nodesIndex.push_back(indexIt->second);
    }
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

