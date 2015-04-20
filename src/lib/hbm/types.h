#ifndef TYPES_H
#define TYPES_H

#include <vector>
#include <set>

namespace piper {
namespace hbm {

/** \defgroup hbm_types
 * Some standard basic types for hbm
 * @{
 */

typedef unsigned int Id;
typedef std::vector<Id> VId;
typedef std::set<Id> SId;
typedef double coord;

/// @}

}
}

#endif // TYPES_H
