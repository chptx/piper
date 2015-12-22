#include <vector>

#include "initPlugin.h"

#include "hbm/Entity.h"
#include "hbm/types.h"


namespace piper {
namespace sofaTools {

/// return the indices in the entity \param entityName node list of nodes specified in the group \param groupId
SOFA_SofaPiper_API std::vector<unsigned int> getEntityNodesIndex(std::string const& entityName, hbm::Id groupId);


}
}
