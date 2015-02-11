#ifndef PIPER_HBM_LANDMARK_H
#define PIPER_HBM_LANDMARK_H

#include <string>
#include <set>

#include <tinyxml/tinyxml2.h>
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
    typedef std::set<Id> NodeIdCont;
    typedef std::set<Nodecoord> Point3DCont;

    GenericControlPoint();
    
    void parseXml(tinyxml2::XMLElement* element);
    void serializeXml(tinyxml2::XMLElement* element) const;


private:
    virtual void doParseXml(tinyxml2::XMLElement* element)=0;
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const =0;

public:

protected:
    NodeIdCont nodeIdCont;
    std::vector<Nodecoord> point3dCont;
};


class Landmark : public GenericControlPoint {
public :
    Landmark();
    std::string const& name() const;

private :
    virtual void doParseXml(tinyxml2::XMLElement* element);
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const;


public : 
    
private :
    std::string m_name;
};


class InteractionControlPoint : public GenericControlPoint{
public :
    InteractionControlPoint();

private :
    virtual void doParseXml(tinyxml2::XMLElement* element);
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const;

public :

private :

};

}
}

#endif // PIPER_HBM_LANDMARK_H
