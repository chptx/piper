#ifndef PIPER_HBM_ENTITY_H
#define PIPER_HBM_ENTITY_H

#include <string>
#include <set>

#include <tinyxml/tinyxml2.h>

#include "IMeshComponent.h"

namespace piper {
namespace hbm {
    

/**
 * @brief Anatomical entity.
 *
 * @author Thomas Lemaire @date 2015
 */
class Entity {
public:

    typedef std::set<Id> IdCont;

	Entity(){};
    Entity(std::string const& name);
    Entity(tinyxml2::XMLElement* element);

    void serializeXml(tinyxml2::XMLElement* element) const;

	void setName( const std::string& name);

    std::string const& name() const;

    IdCont groupNode;
    IdCont groupElement1D;
    IdCont groupElement2D;
    IdCont groupElement3D;

private:

    void parseXml(tinyxml2::XMLElement* element);

    std::string m_name;

};

}
}

#endif // PIPER_HBM_ENTITY_H
