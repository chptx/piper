#ifndef PIPER_HBM_METADATA_H
#define PIPER_HBM_METADATA_H

#include <string>
#include <map>

#include "Landmark.h"
#include "Entity.h"
#include "FEModel.h"

namespace piper {
namespace hbm {

/**
 * @brief The Metadata class encapsulates reading/writting of the metadata model file.
 *
 * metadata are stored in xml format, tinyxml2 is used for parsing.
 *
 * @author Thomas Lemaire @date 2015
 */
class Metadata {
public:

    typedef std::map<std::string, Landmark> LandmarkCont; ///< Container type for landmarks
    typedef std::map<std::string, Entity> EntityCont; ///< Container type for entities

    Metadata();

    void read(std::string file);

    std::string const& source() const;
    FE_FORMAT sourceFormat() const;

    LandmarkCont const& landmarks() const;
    Landmark& getLandmark(std::string const& name);

    EntityCont const& entities() const;
    Entity& getEntity(std::string const& name);

private:
     LandmarkCont m_landmarks;
     EntityCont m_entities;
     std::string m_source;
     FE_FORMAT m_sourceFormat;

};

}
}

#endif // PIPER_HBM_METADATA_H
