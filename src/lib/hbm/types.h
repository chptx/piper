#ifndef TYPES_H
#define TYPES_H

#include <vector>
#include <set>



#include <Eigen/Dense>


namespace piper {
namespace hbm {

/** \ingroup libhbm
 * Some standard basic types for hbm
 * @{
 */

typedef unsigned int Id;
typedef std::vector<Id> VId;
typedef std::set<Id> SId;
typedef double coord;

typedef Eigen::Vector3d Coord;

/// @}

}
}

#endif // TYPES_H
