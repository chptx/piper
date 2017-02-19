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

#include "BaseMetadata.h"


#include <map>

namespace piper {
namespace hbm {

class FEModel;

/**
 * @brief Anatomical entity.
 *
 * @author Thomas Lemaire @date 2015
 */
class HBM_EXPORT Entity: public BaseMetadataGroup {
public:

    Entity();
    Entity(std::string const& name);
    Entity(tinyxml2::XMLElement* element);

    /// Returns any vertex which belongs to that entity
    std::vector<double> getOneVertex(FEModel const* fem) const;

    /// @return the ids of the nodes of the 2D envelop of the entity
    VId const& getEnvelopNodes(FEModel const& femodel) const;
    /// @return a map to get the index from the id of a node of the envelop
    std::map<Id, unsigned int> const& getEnvelopNodesToIndexMap(FEModel const& femodel) const;
    /// @return the ids of the 2D elements which make up the envelop of the entity
    std::vector<ElemDef> const& getEnvelopElements(FEModel const& femodel) const;
    
	/// gather nodes ids that composed the entity in \a vecId
    /// ids are sorted by increasing value and appear only once.
    ///
	/** gather element definition that composed the entity in \a vecElemDef
	*/
	void getEntityElemDef(const FEModel& femodel, std::vector<ElemDef> & vecElemDef) const;

    /// <param name="femodel">The femodel.</param>
	/// <param name="skip1D">If true, nodes belonging to 1D elements will not be added to the output list.</param>
	/// <param name="skip2D">If true, nodes belonging to 2D elements will not be added to the output list.</param>
	/// <param name="skip3D">If true, nodes belonging to 3D elements will not be added to the output list.</param>
    /// \returns the entity nodes id
    VId getEntityNodesIds(const FEModel& femodel, bool skip1D = false, bool skip2D = false, bool skip3D = false) const;

    /// \deprecated prefer the version which returns the VId
    void getEntityNodesIds(const FEModel& femodel, VId & vecNodeId, bool skip1D = false, bool skip2D = false, bool skip3D = false) const;

    const VId& get_groupElement1D() const { return groupElement1D; }
    const VId& get_groupElement2D() const { return groupElement2D; }
    const VId& get_groupElement3D() const { return groupElement3D; }
    //const VId& get_groupGroup() const { return groupGroup; }

    VId& get_groupElement1D() { return groupElement1D; }
    VId& get_groupElement2D() { return groupElement2D; }
    VId& get_groupElement3D() { return groupElement3D; }
    //VId& get_groupGroup() { return groupGroup; }

    mutable bool isEnvelopValid;
    mutable int numberClosePositiveSurface;
    mutable int numberCloseNegativeSurface;
    mutable bool hasInvertedElements;

    void setFlagNormalesInner(bool const& truefalse) { m_innernormal = truefalse; }

    virtual void serializeXml(tinyxml2::XMLElement* element) const;
    //virtual void serializePmr(tinyxml2::XMLElement* element, FEModel& fem) const;
private:


    /// fill a vector of element definition with 2D elements that constitute the envelopp of the entity
    void computeEntityEnvelop(const FEModel& femodel) const;

    bool m_innernormal;
    mutable bool m_isEnvelopComputed;
    mutable VId m_envelopNodes;
    mutable std::map<Id, unsigned int> m_envelopNodesToIndex;
    mutable std::vector<ElemDef> m_envelopElements;

    virtual bool has_groupNode() const { return false; }
    virtual bool has_groupElement1D() const { return true; }
    virtual bool has_groupElement2D() const { return true; }
    virtual bool has_groupElement3D() const { return true; }
    virtual bool has_groupGroup() const { return true; }

    virtual void parseXml(tinyxml2::XMLElement* element);
};

}
}

#endif // PIPER_HBM_ENTITY_H
