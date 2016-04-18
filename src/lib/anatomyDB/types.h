#ifndef ANATOMYDB_TYPES_H
#define ANATOMYDB_TYPES_H

#include <string>
#include <map>
#include <array>

#include <Eigen/Core>
#include <Eigen/Geometry>

namespace anatomydb {

/// to define side of the body
enum class Side {LEFT, RIGHT};

typedef Eigen::Vector3d Vector3;
typedef Eigen::Quaterniond Quaternion;
typedef Eigen::Isometry3d Frame;

}

#endif // ANATOMYDB_TYPES_H
