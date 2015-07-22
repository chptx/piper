#ifndef ENTITYCONTACT_H
#define ENTITYCONTACT_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "types.h"

#include <string>
#include <array>

#include <tinyxml/tinyxml2.h>

namespace piper {
namespace hbm {

static const std::array<std::string, 3> EntityContactType_str={{"NOTYPE","ATTACHED", "SLIDING"}};

/**
* @brief metadata for contact.
* @todo more details about a list greater than two
*
* @author Thomas Lemaire @date 2015
*/
class HBM_EXPORT EntityContact {
public:

    /// Type of the contact
    enum class Type {NOTYPE=0,
                     ATTACHED, ///< the entities are attached at their contact surface
                     SLIDING,  ///< the entities can slide at their contact surface
                     SIZE }; // SIZE must be the last element

    EntityContact();
    EntityContact(tinyxml2::XMLElement* element);

    /// @todo
    void serializeXml(tinyxml2::XMLElement* element) const;

    std::string const& name() const {return m_name;}
    void setName(std::string const& name) {m_name = name;}

    Type type() const {return m_type;}
    void setType(Type type) {m_type = type;}
	void setType(const std::string& type);

	/// set the entity 2 of the contact and id of group of nodes involed in contact
    void setEntity2(std::string const& name, const Id& id);
	/// set the entity 1 of the contact and id of group of nodes involed in contact
    void setEntity1(std::string const& name, const Id& id);

    std::string const& entity2() const {return m_entity2;}
    std::string const& entity1() const {return m_entity1;}

	Id group2() const {return m_group2;}
	Id group1() const {return m_group1;}

	void setkeepThickness() {m_keepThickness=true;}
	bool keepThickness() const {return m_keepThickness;}

    /// @return the contact gap or thickness
    double thickness() const {return m_thickness;}
    /// @todo do something for negative thickness ?
    void setThickness(double thickness) {m_thickness = thickness;}

private:

    std::string m_name;
    Type m_type;
    double m_thickness;
	std::string m_entity1, m_entity2;
	Id m_group1, m_group2;
	bool m_keepThickness;

    /// @todo
    void parseXml(tinyxml2::XMLElement* element);
};


}
}


#endif // ENTITYCONTACT_H
