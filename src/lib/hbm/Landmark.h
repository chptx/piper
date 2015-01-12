#ifndef PIPER_HBM_LANDMARK_H
#define PIPER_HBM_LANDMARK_H

#include <string>

#include <tinyxml/tinyxml2.h>

namespace piper {
namespace hbm {

/**
 * A Landmark.
 *
 * \todo do we need an Id ?
 */
class Landmark {
public:

    Landmark();

    void parseXml(tinyxml2::XMLElement* landmark);

    std::string const& name() const;

private:
    std::string m_name;

};

}
}

#endif // PIPER_HBM_LANDMARK_H
