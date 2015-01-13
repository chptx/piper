#ifndef PIPER_HBM_LANDMARK_H
#define PIPER_HBM_LANDMARK_H

#include <string>

#include <tinyxml/tinyxml2.h>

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

    Landmark();

    void parseXml(tinyxml2::XMLElement* element);

    std::string const& name() const;

private:
    std::string m_name;

};

}
}

#endif // PIPER_HBM_LANDMARK_H
