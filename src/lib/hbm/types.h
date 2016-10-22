#ifndef TYPES_H
#define TYPES_H

#pragma warning(disable:4251) // this should eventually be removed and dealt with properly through pImpl or other means

#include <limits>
#include <vector>
#include <set>

#include <Eigen/Core>


namespace piper {
    namespace hbm {

    /** \ingroup libhbm
     * Some standard basic types for hbm
     * @{
     */

    typedef unsigned int Id;
    const Id ID_UNDEFINED = std::numeric_limits<Id>::max();
    typedef std::vector<Id> VId;
    typedef std::set<Id> SId;

    typedef Eigen::Vector3d Coord;
    typedef std::vector<Coord> VCoord;

    typedef std::vector< Id > ElemDef;

    /// @}

    }
}

#endif // TYPES_H
