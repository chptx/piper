#ifndef PIPER_HBM_CONTROLPOINT_H
#define PIPER_HBM_CONTROLPOINT_H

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
#include <tinyxml/tinyxml2.h>
#include "Node.h"

namespace piper {
namespace hbm {
	class FEModel;

/**
 * @brief A ControlPoint.
 *
 * \todo do we need an Id ?
 * @author Thomas Dupeux @date 2015
 */
    class HBM_EXPORT GenericControlPoint {
public:
    typedef std::set<Coord> Point3DCont;

   GenericControlPoint();
   GenericControlPoint(std::string const& name);

   void parseXml(tinyxml2::XMLElement* element);
   void serializeXml(tinyxml2::XMLElement* element) const;
   void serializePmr(tinyxml2::XMLElement* element, FEModel& fem) const;

   void clear(FEModel& fem);

   std::string const& name() const;
   void setName(std::string const& name);
   std::vector<Coord> const& getControlPt3dCont() const;
   VId const& getGroupNodeId() const;
   size_t getNbControlPt() const;
   void addNodeId(Id& id);
   void getCoordControlPoint(hbm::FEModel const& femModel, std::vector<Coord>& vcoord) const;


   void move3DPointsToFEModel(hbm::FEModel& femModel);
   void moveFEModelNodeSIdTo3DPoints(hbm::FEModel& femModel);
   void duplicateCtrlPtFromFEModel(hbm::FEModel& femModel);
   void clearCtrlPtFromFEModel(hbm::FEModel& femModel);

private:
    virtual void doParseXml(tinyxml2::XMLElement* element)=0;
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const =0;
    virtual void doSerializePmr(tinyxml2::XMLElement* element, FEModel& fem) const = 0;

protected:
    std::string m_name;
    VId groupNodeId;
    VCoord point3dCont;
};

class HBM_EXPORT InteractionControlPoint : public GenericControlPoint{
public :
    enum class ControlPointRole { CONTROLPOINT_ROLENOTSET=-1, CONTROLPOINT_SOURCE, CONTROLPOINT_TARGET };
    InteractionControlPoint();
    InteractionControlPoint(tinyxml2::XMLElement* element);
    InteractionControlPoint(std::string const& name);
    InteractionControlPoint(std::string const& name, const VId& ctrlPtNodeSId);
    void setControlPointRole(const char* role);
    ControlPointRole getControlPointRole() const;

    std::vector<double> const& getWeight() const;
    std::string getControlPointRoleStr() const;

    void setControlPointRole(ControlPointRole iControlPointRole);

    std::vector<Coord> & getControlPt3dCont();
    std::vector<Coord> const& getControlPt3dCont() const;
     std::vector<double> & getWeight() ;



private :
    virtual void doParseXml(tinyxml2::XMLElement* element);
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const;
    virtual void doSerializePmr(tinyxml2::XMLElement* element, FEModel& fem) const;
    bool getControlPointRoleString(std::string& iControlPointRole) const;

public :

private :
    ControlPointRole ctrlPtRole;
    std::vector<double> weightCont;
};

}
}

#endif // PIPER_HBM_CONTROLPOINT_H
