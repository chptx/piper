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
    
    virtual void parseXml(tinyxml2::XMLElement* element);

private:
    NodeIdCont nodeIdCont;
};


class Landmark : public GenericControlPoint {
public :
    Landmark();
    std::string const& name() const;
    virtual void parseXml(tinyxml2::XMLElement* element);

private :

public : 

private :
  std::string m_name;
};


class InteractionControlPoint : public GenericControlPoint{
public :
    InteractionControlPoint();

private :

public :

private :

};

}
}

#endif // PIPER_HBM_LANDMARK_H
