#ifndef PIPER_HBM_LANDMARK_H
#define PIPER_HBM_LANDMARK_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <string>
#include <set>

#include <tinyxml/tinyxml2.h>
#include "types.h"
#include "MeshComponent.h"
#include "Node.h"
#include "FEModel.h"

namespace piper {
namespace hbm {

/**
 * A Landmark defines a named point, its coordinate can be computed. There are several types of landmarks :
 *  - POINT: defined by a single node, its coordinate is obvious
 *  - SPHERE: defined by several nodes, its coordinate is the center of the least-squared sphere compuited throught the nodes
 *  - BARYCENTER: defined by several nodes, its coordinate is the barycenter of the nodes
 *
 * @author Thomas Lemaire @date 2015
 */
class HBM_EXPORT Landmark {
public :
    enum class LandmarkType { LANDMARK_NOTYPE=-1, LANDMARK_POINT, LANDMARK_SPHERE, LANDMARK_BARYCENTER };
    Landmark();
	Landmark(std::string const& name);
	Landmark(std::string const& name, LandmarkType type, const SId& gnid);
    std::string const& name() const;
    LandmarkType getLandmarkType();

    void parseXml(tinyxml2::XMLElement* element);
    void serializeXml(tinyxml2::XMLElement* element) const;

    SId node;      ///< ids of the nodes
    SId groupNode; ///< ids of the nodeGroups

private :
    void setLandmarkType(const char* type);
    bool getLandmarkTypeString(std::string& iLandmarkType) const;

public : 
    
private :
    std::string m_name;
    LandmarkType _landmarkType;

};

}
}

#endif // PIPER_HBM_LANDMARK_H
