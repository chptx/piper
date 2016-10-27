#ifndef PIPER_SOFAPIPER_TOOLS_H
#define PIPER_SOFAPIPER_TOOLS_H

#include <vector>

#include "initPlugin.h"

#include "application/common/Project.h"

#include "hbm/Entity.h"
#include "hbm/types.h"


namespace sofaPiper {

/** \return the indices in the entity \param entityName node list of nodes specified in the group \param groupId
 *  \throw std::runtime_error if a node included in the group cannot be found in the entity envelop
 */
SOFA_SofaPiper_API std::vector<unsigned int> getEntityNodesIndex(std::string const& entityName, piper::hbm::Id groupId);

SOFA_SofaPiper_API void setProject(piper::Project & project);
SOFA_SofaPiper_API piper::Project & project();


}


#endif
