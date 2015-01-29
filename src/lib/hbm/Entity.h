#ifndef PIPER_HBM_ENTITY_H
#define PIPER_HBM_ENTITY_H

#include <string>

#include <tinyxml/tinyxml2.h>

namespace piper {
namespace hbm {

/**
 * @brief Anatomical entity.
 *
 * @author Thomas Lemaire @date 2015
 */
class Entity {
public:

    Entity();

    void parseXml(tinyxml2::XMLElement* element);

    std::string const& name() const;

private:

    std::string m_name;

};

}
}

#endif // PIPER_HBM_ENTITY_H
