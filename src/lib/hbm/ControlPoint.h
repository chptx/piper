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
            /// <returns>The weight to use or NAN if no global weight should be used (use weights obtained from getWeight instead of the global weight).</returns>
            double getGlobalWeight();
            double getGlobalWeight() const;
    
            /// <summary>
            /// Sets if this set of control points is associated with bones or skin (or both).
            /// </summary>
            /// <param name="as_bone">0-1, describes how much should these control points affect bones.</param>
            /// <param name="as_skin">0-1, describes how much should these control points affect skin.</param>
            void setAssociation(double as_bones, double as_skin);
            
            /// <summary>
            /// Describes if this set of control points is associated with skin/bones.
            /// </summary>
            /// <returns>0-1, 0 = no association at all, 1 = exactly on skin/bone.</returns>
            double getAssociationSkin();
            double getAssociationBones();
            double getAssociationSkin() const;
            double getAssociationBones() const;

        private :
            virtual void doParseXml(tinyxml2::XMLElement* element);
            virtual void doSerializeXml(tinyxml2::XMLElement* element) const;
            virtual void doSerializePmr(tinyxml2::XMLElement* element, FEModel& fem) const;

            std::vector<double> weightCont;
            double globalWeight;
            double as_bones, as_skin;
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
            /// <param name="subset">The subset to add. The name of the subset is used to store it - should be unique.</param>
            void addControlPointSubset(InteractionControlPoint subset);

            InteractionControlPoint * getControlPointsSubset(std::string name);
            InteractionControlPoint const* getControlPointsSubset(std::string name) const;
            
            /// <summary>
            /// All subsets of this control points set, mapped by their association.
            /// </summary>
            /// <returns>Subsets of control points, mapped by association.</returns>
            std::map<std::string, InteractionControlPoint> const& getAllSubsets() const;
            std::map<std::string, InteractionControlPoint> & getAllSubsets();
            
            /// <summary>
            /// Removes all subsets of control points from this set.
            /// </summary>
            void clear();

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
            std::map<std::string, InteractionControlPoint>::iterator begin() { return subsets.begin(); }
            std::map<std::string, InteractionControlPoint>::const_iterator begin() const { return subsets.begin(); }
            std::map<std::string, InteractionControlPoint>::iterator end() { return subsets.end(); }
            std::map<std::string, InteractionControlPoint>::const_iterator end() const { return subsets.end(); }

            /// <summary>
            /// Gets the total number of control points in this set across all subsets (associations).
            /// </summary>
            /// <returns>The total amount of control points in this set.</returns>
            size_t getNbControlPt() const;

        protected:

            bool getControlPointRoleString(std::string& iControlPointRole) const;

            std::string m_name;
            ControlPointRole ctrlPtRole;
            std::map<std::string, InteractionControlPoint> subsets;

        };

    }
}

#endif // PIPER_HBM_CONTROLPOINT_H
