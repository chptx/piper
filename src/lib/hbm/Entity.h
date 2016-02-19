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

#include <tinyxml/tinyxml2.h>

#include "types.h"
#include "Element.h"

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



    /// @return the ids of the nodes of the 2D envelop of the entity
    VId const& getEnvelopNodes(FEModel const& femodel) const;
    /// @return a map to get the index from the id of a node of the envelop
    std::map<Id, unsigned int> const& getEnvelopNodesToIndexMap(FEModel const& femodel) const;
    /// @return the ids of the 2D elements which make up the envelop of the entity
    std::vector<ElemDef> const& getEnvelopElements(FEModel const& femodel) const;
	
	/// <summary>
	/// Get nodes ids that composed the entity
	/// </summary>
	/// <param name="femodel">The femodel.</param>
	/// <param name="skip1D">If true, nodes belonging to 1D elements will not be added to the output list.</param>
	/// <param name="skip2D">If true, nodes belonging to 2D elements will not be added to the output list.</param>
	/// <param name="skip3D">If true, nodes belonging to 3D elements will not be added to the output list.</param>
	/// <returns>Sorted listed of entity IDs</returns>
	VId getEntityNodesIds(const FEModel& femodel, bool skip1D = false, bool skip2D = false, bool skip3D = false) const;

    SId groupNode;
    SId groupElement1D;
    SId groupElement2D;
    SId groupElement3D;
    SId groupGroup;

private:

    void parseXml(tinyxml2::XMLElement* element);

    /// fill a vector of element definition with 2D elements that constitute the envelopp of the entity
    void computeEntityEnvelop(const FEModel& femodel) const;

    std::string m_name;

    mutable bool m_isEnvelopComputed;
    mutable VId m_envelopNodes;
    mutable std::map<Id, unsigned int> m_envelopNodesToIndex;
    mutable std::vector<ElemDef> m_envelopElements;

};

}
}

#endif // PIPER_HBM_ENTITY_H
