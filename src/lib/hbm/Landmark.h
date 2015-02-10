#ifndef PIPER_HBM_LANDMARK_H
#define PIPER_HBM_LANDMARK_H

#include <string>
#include <set>

#include <tinyxml/tinyxml2.h>
#include "IMeshComponent.h"

namespace piper {
namespace hbm {

/**
 * @brief A Landmark.
 *
 * \todo do we need an Id ?
 * @author Thomas Lemaire @date 2015
 */
class Landmark {
public:
    typedef std::set<Id> IdCont;

    Landmark();
    
    void parseXml(tinyxml2::XMLElement* element);

    std::string const& name() const;

private:
    


    std::string m_name;
    
    IdCont nodeIdCont;

};

}
}

#endif // PIPER_HBM_LANDMARK_H
