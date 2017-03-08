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
            InteractionControlPoint();
            InteractionControlPoint(tinyxml2::XMLElement* element);
            InteractionControlPoint(std::string const& name);
            InteractionControlPoint(std::string const& name, const VId& ctrlPtNodeSId);

            std::vector<double> const& getWeight() const;


            std::vector<Coord> & getControlPt3dCont();
            std::vector<Coord> const& getControlPt3dCont() const;
            std::vector<double> & getWeight() ;    

            /// <summary>
            /// Sets the specified weight to be used by all control points in this set.
            /// </summary>
            /// <param name="weight">The weight to assign. 
            /// When this is set, it should be used to override the individual weights stored in weightcont. Set to NAN to not use it.</param>
            void setGlobalWeight(double weight);
            
            /// <summary>
            /// Gets the weight that should be used with all control points in this subset of control points.
            /// </summary>
            /// <returns>The weight to use or NAN if no global weight should be used (use weights obtained from getWeight instead or the default weight).</returns>
            double getGlobalWeight();
    
            /// <summary>
            /// Sets the name of the part of the model to which these control points are associated to.
            /// </summary>
            /// <param name="">The association, empty string for "general".</param>
            void setAssociation(std::string);
            
            /// <summary>
            /// Describes which part of the model is the control point associated. Empty string for "general"
            /// </summary>
            /// <returns>"" if no association is assigned, otherwise name of the part of the model to which it is associated.</returns>
            std::string getAssociation();

        private :
            virtual void doParseXml(tinyxml2::XMLElement* element);
            virtual void doSerializeXml(tinyxml2::XMLElement* element) const;
            virtual void doSerializePmr(tinyxml2::XMLElement* element, FEModel& fem) const;

            std::vector<double> weightCont;
            double globalWeight;
            std::string association; // the name of the part of the model to which these control points are associated to.
    };
    
    /// <summary>
    /// Container of a set of control points, grouped into subsets based on their association to various parts of the model.
    /// </summary>
    class HBM_EXPORT InteractionControlPointSet
    {
        public:
            enum class ControlPointRole { CONTROLPOINT_ROLENOTSET=-1, CONTROLPOINT_SOURCE, CONTROLPOINT_TARGET };
            InteractionControlPointSet(){}            
            /// <summary>
            /// Initializes a new instance of the <see cref="InteractionControlPointSet"/> class based on data from the provided XML serialization.
            /// </summary>
            /// <param name="element">The XML representation of InteractionControlPointSet.</param>
            InteractionControlPointSet(tinyxml2::XMLElement* element);
            ~InteractionControlPointSet(){}
            
            /// <summary>
            /// Adds the specified subset to this set of control points.
            /// </summary>
            /// <param name="subset">The subset to add. The association of the subset should be defined, otherwise it will be added under the name "".</param>
            void addControlPointSubset(InteractionControlPoint subset);

            InteractionControlPoint & getControlPointsSubset(std::string association);
            InteractionControlPoint const& getControlPointsSubset(std::string association) const;
            
            /// <summary>
            /// All subsets of this control points set, mapped by their association.
            /// </summary>
            /// <returns>Subsets of control points, mapped by association.</returns>
            std::map<std::string, InteractionControlPoint> const& getAllSubsets() const;

            std::string const& name() const;
            void setName(std::string const& name);

            void setControlPointRole(const char* role);
            ControlPointRole getControlPointRole() const;
            void setControlPointRole(ControlPointRole iControlPointRole);
            std::string getControlPointRoleStr() const;

            void serializeXml(tinyxml2::XMLElement* element) const;
            void serializePmr(tinyxml2::XMLElement* element, FEModel& fem) const;
            void parseXml(tinyxml2::XMLElement* element);
            
            /// For iterating through the collection of control point subsets
            std::map<std::string, InteractionControlPoint>::iterator begin() { return setsByAssociation.begin(); }
            std::map<std::string, InteractionControlPoint>::const_iterator begin() const { return setsByAssociation.begin(); }
            std::map<std::string, InteractionControlPoint>::iterator end() { return setsByAssociation.end(); }
            std::map<std::string, InteractionControlPoint>::const_iterator end() const { return setsByAssociation.end(); }

            /// <summary>
            /// Gets the total number of control points in this set across all subsets (associations).
            /// </summary>
            /// <returns>The total amount of control points in this set.</returns>
            size_t getNbControlPt() const;

        protected:

            bool getControlPointRoleString(std::string& iControlPointRole) const;

            std::string m_name;
            ControlPointRole ctrlPtRole;
            std::map<std::string, InteractionControlPoint> setsByAssociation;

        };

    }
}

#endif // PIPER_HBM_CONTROLPOINT_H
