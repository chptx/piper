#include <vector>

#include "hbm/Entity.h"
#include "hbm/types.h"

#ifdef WIN32
#	ifdef sofaTools_EXPORTS
#		define SOFATOOLS_EXPORT __declspec( dllexport )
#	else
#		define SOFATOOLS_EXPORT __declspec( dllimport )
#	endif
#else
#	define SOFATOOLS_EXPORT
#endif

namespace piper {
namespace sofaTools {

/// return the indices in the entity \param entityName node list of nodes specified in the group \param groupId
SOFATOOLS_EXPORT std::vector<unsigned int> getEntityNodesIndex(std::string const& entityName, hbm::Id groupId);


}
}
