#ifndef PIPER_HBM_ENTITY_H
#define PIPER_HBM_ENTITY_H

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
#include <vector>
#include <set>

#include <tinyxml/tinyxml2.h>

#include "types.h"

namespace piper {
namespace hbm {

class FEModel;

/**
 * @brief Anatomical entity.
 *
 * @author Thomas Lemaire @date 2015
 */
class HBM_EXPORT Entity {
public:

    Entity();
    Entity(std::string const& name);
    Entity(tinyxml2::XMLElement* element);

    void serializeXml(tinyxml2::XMLElement* element) const;

	void setName( const std::string& name);

    std::string const& name() const;

    /// Returns any vertex which belongs to that entity
    std::vector<double> getOneVertex(FEModel const* fem) const;

	/// fill a femodel with 2D envelopp of the entity
	void getEntityEnvelop( FEModel& fementity, const FEModel& femodel) const;

    SId groupNode;
    SId groupElement1D;
    SId groupElement2D;
    SId groupElement3D;
    SId groupGroup;

private:

    void parseXml(tinyxml2::XMLElement* element);

    std::string m_name;

};

}
}

#endif // PIPER_HBM_ENTITY_H
