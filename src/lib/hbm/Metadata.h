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

    /**
     * Construct an empty Metadata object which references to sourceModel
     */
    Metadata(FE_FORMAT sourceFormat, std::string const& sourceModelFile);

    /**
     * Construct an empty Metadata object which references to sourceModel and rule file
     */
    Metadata(std::string const& rulesFile, std::string const& sourceModelFile);

    /**
     * Construct a Metadata object from the modelFile
     */
    Metadata(std::string const& modelFile);

    /**
     * Write the Metadata to @param file, take care of sourceModel and mesh path, they are relative to @param file
     * mesh has the same name as @param file with ".vtu" extension.
     * \todo check if the file can be written beforehand
     */
    void write(std::string const& file);

    std::string const& modelPath() const;

    /**
     * @return absolute path to the source model
     */
    std::string sourcePath() const;
	std::string rulePath() const;
    FE_FORMAT sourceFormat() const;

    /**
     * @return absolute path to the mesh
     */
    std::string meshPath() const;

    LandmarkCont const& landmarks() const;
    Landmark& getLandmark(std::string const& name);

    //getControlPoint  //TODO

    EntityCont const& entities() {return m_entities;}
	Entity const& entity( const std::string& entityname);
	bool hasEntity( const std::string& entityname) const;
    bool addEntity(Entity const& entity);

private:

    void read(std::string file);
    void updateModelPath(std::string const& file);
    /**
     * @return @param path if @param path is absolute, or compose modelPath() with @param path if it is relative
     */
    std::string absolutePath(std::string const& path) const;

    std::string m_modelPath;
    std::string m_source;
    std::string m_mesh;
	std::string m_rules;
    FE_FORMAT m_sourceFormat;
    LandmarkCont m_landmarks;
    InteractionControlPointCont m_controlPoints;
    EntityCont m_entities;

};

}
}

#endif // PIPER_HBM_METADATA_H
