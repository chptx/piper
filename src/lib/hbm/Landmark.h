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
#include "IMeshComponent.h"
#include "Node.h"

namespace piper {
namespace hbm {

/**
 * @brief A Landmark.
 *
 * \todo do we need an Id ?
 * @author Thomas Lemaire Thomas Dupeux @date 2015
 */
class GenericControlPoint {
public:
    typedef std::set<Nodecoord> Point3DCont;

    GenericControlPoint();
    
    void parseXml(tinyxml2::XMLElement* element);
    void serializeXml(tinyxml2::XMLElement* element) const;

    bool id(Id& i_id);
    //getPoint3d //TODO
	const SId& getGroupNodeId() const {return groupNodeId;};
    //getContrPtId

private:
    virtual void doParseXml(tinyxml2::XMLElement* element)=0;
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const =0;

public:

protected:
    SId controlPointId;
    SId groupNodeId;
    std::vector<Nodecoord> point3dCont;
};


class HBM_EXPORT Landmark : public GenericControlPoint {
public :
    enum LandmarkType { LANDMARK_NOTYPE=-1, LANDMARK_POINT, LANDMARK_SPHERE, LANDMARK_BARYCENTER };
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


class InteractionControlPoint : public GenericControlPoint{
public :
    enum ControlPointRole { CONTROLPOINT_ROLENOTSET=-1, CONTROLPOINT_SOURCE, CONTROLPOINT_TARGET };
    InteractionControlPoint();
    ControlPointRole getControlPointRole();

    //getWeight //TODO

private :
    virtual void doParseXml(tinyxml2::XMLElement* element);
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const;
    void setControlPointRole(const char* role);
    bool getControlPointRoleString(std::string& iControlPointRole) const;

public :

private :
    ControlPointRole ctrlPtRole;
    std::vector<double> weightCont;
};

}
}

#endif // PIPER_HBM_LANDMARK_H
