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
#include "ControlPoint.h"

namespace piper {
namespace hbm {

/**
 * @brief A Landmark.
 *
 * \todo do we need an Id ?
 * @author Thomas Lemaire Thomas Dupeux @date 2015
 */
class HBM_EXPORT Landmark : public GenericControlPoint {
public :
    enum class LandmarkType { LANDMARK_NOTYPE=-1, LANDMARK_POINT, LANDMARK_SPHERE, LANDMARK_BARYCENTER };
    Landmark();
	Landmark(std::string const& name);
	Landmark(std::string const& name, LandmarkType type, const SId& gnid);
    std::string const& name() const;
    LandmarkType getLandmarkType();

private :
    virtual void doParseXml(tinyxml2::XMLElement* element);
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const;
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
