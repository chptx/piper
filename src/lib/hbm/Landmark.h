#ifndef PIPER_HBM_LANDMARK_H
#define PIPER_HBM_LANDMARK_H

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
#include <set>

#include <tinyxml/tinyxml2.h>
#include "types.h"
#include "MeshComponent.h"
#include "Node.h"

namespace piper {
namespace hbm {

class FEModel;

/**
 * A Landmark defines a named point, its coordinate can be computed. There are several types of landmarks :
 * Type::POINT, Type::SPHERE and Type::BARYCENTER.
 *
 * @author Thomas Lemaire @date 2015
 */
class HBM_EXPORT Landmark {
public :
    enum class Type { POINT,     ///< defined by a single node, its coordinate is obvious
                      SPHERE,    ///< defined by several nodes, its coordinate is the center of the least-squared sphere computed throught the nodes
                      BARYCENTER, ///< defined by several nodes, its coordinate is the barycenter of the nodes
                      IITD_WORKAROUND_GOUPNODE
                    };

    Landmark();
    Landmark(std::string const& name, Type type=Type::POINT);
    Landmark(tinyxml2::XMLElement* element);

    std::string const& name() const {return m_name;}
    Type type() const {return m_type;}
    void setType(Type type) {m_type = type;}

    /// compute the position of the landmark using nodes \a fem
    Coord position(FEModel const& fem) const;

    /// add the xml representation of this landmark under \a element
    void serializeXml(tinyxml2::XMLElement* element) const;

    SId node;      ///< ids of the nodes
    SId groupNode; ///< ids of the nodeGroups

private :
    void parseXml(tinyxml2::XMLElement* element);
    void setLandmarkType(const char* type);
    bool getLandmarkTypeString(std::string& iLandmarkType) const;
    void gatherNodesCoord(const FEModel &fem, VCoord& coords) const;

public : 
    
private :
    std::string m_name;
    Type m_type;

};

}
}

#endif // PIPER_HBM_LANDMARK_H
