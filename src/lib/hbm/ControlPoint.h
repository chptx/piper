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
#include <set>

#include <tinyxml/tinyxml2.h>
#include "types.h"
//#include "MeshComponent.h"
#include "Node.h"
//#include "FEModel.h"

namespace piper {
namespace hbm {
	class FEModel;

/**
 * @brief A ControlPoint.
 *
  * @author Thomas Dupeux @date 2015
 */
class GenericControlPoint {
public:
    typedef std::set<Coord> Point3DCont;

HBM_EXPORT    GenericControlPoint();

HBM_EXPORT    void parseXml(tinyxml2::XMLElement* element);
HBM_EXPORT    void serializeXml(tinyxml2::XMLElement* element) const;


HBM_EXPORT    Id id();
HBM_EXPORT    std::vector<Coord> const& getControlPt3dCont() const;
HBM_EXPORT    SId const& getNodes() const; 
HBM_EXPORT    std::map<std::string, Id> const& getCtrlPtNodeGroupNames() const;
HBM_EXPORT   void insertNodes(const SId& ctrlPtNodeSId);
HBM_EXPORT   void insertNodeGroups(const SId& ctrlPtNodeGoups, piper::hbm::FEModel& femodel);
HBM_EXPORT   bool insertNodeGroup(std::string const& ctrlPtNodeName, Id const& ctrlPtNodeId);
HBM_EXPORT   int getNbControlPt() const;
HBM_EXPORT   void setId(Id id);

HBM_EXPORT   void move3DPointsToFEModel(hbm::FEModel& femModel);
HBM_EXPORT   void moveFEModelNodeSIdTo3DPoints(hbm::FEModel& femModel);
HBM_EXPORT   void duplicateCtrlPtFromFEModel(hbm::FEModel& femModel);
HBM_EXPORT   void clearCtrlPtFromFEModel(hbm::FEModel& femModel);

private:
    virtual void doParseXml(tinyxml2::XMLElement* element)=0;
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const =0;
    void insertNodeGroup(std::vector<std::string > const& ctrlPtNodeNames, VId const& ctrlPtNodeSId);

    

public:

protected:
    Id _id;
    std::map<std::string,Id > ctrlPtNodeGroupNames;

    SId node;
    std::vector<Coord> point3dCont;
};

class HBM_EXPORT InteractionControlPoint : public GenericControlPoint{
public :
    enum class ControlPointRole { CONTROLPOINT_ROLENOTSET=-1, CONTROLPOINT_SOURCE, CONTROLPOINT_TARGET };
    InteractionControlPoint();
    InteractionControlPoint(const SId& ctrlPtNodeSId);
    void setControlPointRole(const char* role);
    ControlPointRole getControlPointRole() const;

    std::vector<double> const& getWeight() const;
    std::string getControlPointRoleStr() const;

    void setControlPointRole(ControlPointRole iControlPointRole);

     std::vector<Coord> & getControlPt3dCont() ;
     std::vector<double> & getWeight() ;



private :
    virtual void doParseXml(tinyxml2::XMLElement* element);
    virtual void doSerializeXml(tinyxml2::XMLElement* element) const;
    bool getControlPointRoleString(std::string& iControlPointRole) const;

public :

private :
    ControlPointRole ctrlPtRole;
    std::vector<double> weightCont;
};

}
}

#endif // PIPER_HBM_CONTROLPOINT_H
