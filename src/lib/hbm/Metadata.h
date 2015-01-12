#ifndef PIPER_HBM_METADATA_H
#define PIPER_HBM_METADATA_H

#include <string>
#include <map>

#include "Landmark.h"

namespace piper {
namespace hbm {

class Metadata {
public:

    typedef std::map<std::string, Landmark> LandmarkCont; ///< Container type for landmarks

    Metadata();

    void read(std::string file);

    LandmarkCont const& landmarks() const;
    Landmark& getLandmark(std::string const& name);

private:
     LandmarkCont m_landmarks;

};

}
}

#endif // PIPER_HBM_METADATA_H
