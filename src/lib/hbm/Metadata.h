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
 * metadata are stored in xml format, tinyxml2 is used for reading and writting.
 *
 * @author Thomas Lemaire @date 2015
 */
class Metadata {
public:

    typedef std::map<std::string, Landmark> LandmarkCont; ///< Container type for landmarks
    typedef std::map<Id, InteractionControlPoint> InteractionControlPointCont; ///< Container type for landmarks
    typedef std::map<std::string, Entity> EntityCont; ///< Container type for entities

    Metadata();

    void read(std::string file);
    void write(std::string file);

    std::string const& modelPath() const;
    std::string sourcePath() const;
    FE_FORMAT sourceFormat() const;

    std::string meshPath() const;

    LandmarkCont const& landmarks() const;
    Landmark& getLandmark(std::string const& name);

    //getControlPoint  //TODO

    EntityCont const& entities() {return m_entities;}
    EntityCont::iterator findEntity(std::string const& name) {return m_entities.find(name);}
    bool addEntity(Entity const& entity);

private:
     LandmarkCont m_landmarks;
     InteractionControlPointCont m_controlPoints;
     std::string m_modelPath;
     std::string m_source;
     std::string m_mesh;
     FE_FORMAT m_sourceFormat;
     EntityCont m_entities;

};

}
}

#endif // PIPER_HBM_METADATA_H
