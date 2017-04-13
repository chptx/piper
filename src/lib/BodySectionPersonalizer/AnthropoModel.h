#ifndef PIPER_ANTHROPOMODEL_H
#define PIPER_ANTHROPOMODEL_H

#ifdef WIN32
#	ifdef AnthropoModel_EXPORTS
#		define ANTHROPOMODEL_EXPORT __declspec( dllexport )
#	else
#		define ANTHROPOMODEL_EXPORT __declspec( dllimport )
#	endif
#else
#	define ANTHROPOMODEL_EXPORT
#endif

#include "AnthropoComponent.h"
#include "ComponentSegment.h"
#include "kriging/KrigingPiperInterface.h"
#include "boost/container/vector.hpp"

#include <map>

#define _PIPER_NUGGET_MAP "nuggetMap" // name of the scalar array containing nuggets
#define _PIPER_DECIMATION_MAP "decimationMap" // name of the scalar array marking decimated points by IS_NOT_PRIMITIVE_SELECTED, not-decimated by IS_PRIMITIVE_SELECTED

namespace piper {

    namespace hbm {
        class HumanBodyModel;
        class Nodes;
    }
    namespace anthropometricmodel {

        typedef std::map<std::string, std::shared_ptr<AbstractAnthropoComponentNode>> AnthropoComponentCont;
        typedef std::set<std::string> ComponentList;
        typedef std::map<std::string, std::shared_ptr<AnthropoBodyDimension>> AnthropoBodyDimensionCont;

        enum class OptionScaleSkeleton {
            CONTROLPOINT_SET = 0,     ///< 
            CONTROLPOINT_SEGMENT,     ///< 
            NONE,     ///< 
        };

        static const std::array<std::string, 3> OptionScaleSkeleton_str = { { "controlpoint_set", "controlpoint_segment", "none" } };

        class ANTHROPOMODEL_EXPORT AnthropoModel {
        public:
            AnthropoModel() : m_hbm(nullptr) {};
            AnthropoModel(piper::hbm::HumanBodyModel* hbmref);
            void setModel(piper::hbm::HumanBodyModel* hbmref);
            void resetModel();
            void resetKrigingInterface();
            // should be called when source points of the model changed (components added/removed/modified)
            void sourcesReset();
            void read(std::string const& file);
            void write(std::string const& file);
            void serialize(tinyxml2::XMLElement* element) const;
            void parseXml(tinyxml2::XMLElement* element, AnthropoModel& anthropomodel);
            void check();
            void clearAnthropoModel();

            std::list<std::string> listComponents() const;
            bool hasAnthropoComponent(std::string const& name) const;
            AbstractAnthropoComponentNode* getAnthropoComponent(std::string const& compname);
            AbstractAnthropoComponentNode const*const getAnthropoComponent(std::string const& compname) const;

            std::set<std::string> const& listAnthropoBodySegment() const;
            bool hasAnthropoBodySegment(std::string const& name) const;
            AnthropoBodySegment* getAnthropoBodySegment(std::string const& sectionname);
            AnthropoBodySegment const*const getAnthropoBodySegment(std::string const& sectionname) const;

            std::set<std::string> const& listAnthropoBodySection() const;
            bool hasAnthropoBodySection(std::string const& name) const;
            AnthropoBodySection* getAnthropoBodySection(std::string const& sectionname);
            AnthropoBodySection const*const getAnthropoBodySection(std::string const& sectionname) const;

            std::set<std::string> listAnthropoBodyDimension() const;
            bool hasAnthropoBodyDimension(std::string const& name) const;
            AnthropoBodyDimension * getAnthropoBodyDimension(std::string const& sectionname);
            AnthropoBodyDimension const*const getAnthropoBodyDimension(std::string const& sectionname) const;


            /*!
            *  \brief return true is the anthropometric model is defined
            *
            * \return true: if at least one dimension
            */
            bool isDefined() { return (m_bodysegment.size() > 0 || m_bodysection.size() > 0); }
            /*!
            *  \brief set option to scale the skeleton
            *
            * \param type: the AnthropoDimensionType
            */
            void setOptionScaleSkeleton(OptionScaleSkeleton const& option);
            /*!
            *  \brief get the type of the anthropometric dimension
            *
            * \return: the OptionScaleSkeleton
            */
            OptionScaleSkeleton const& getOptionScaleSkeleton() const;
            /*!
            *  \brief set target height
            *
            * \param value: the target height
            */
            void setTargetHeight(double const& value);
            /*!
            *  \brief get target height
            *
            * \return return the target height
            */
            double const& getTargetHeight() const;
            /*!
            *  \brief add a new anthropometric component
            *
            * \param comptype: the component type
            * \param compname: the component name
            */
            void newAnthropoComponent(AnthropoComponentType const& comptype, std::string const& compname);
            /*!
            *  \brief delete a anthropometric component
            *
            * \param comptype: the component type
            * \param compname: the component name
            */
            void deleteAnthropoComponent(AnthropoComponentType const& comptype, std::string const& compname, bool const& children=false);
            /*!
            *  \brief rename a anthropometric component
            *
            * \param comptype: the component type
            * \param compname: the component name
            */
            void renameAnthropoComponent(AnthropoComponentType const& comptype, std::string const& oldname, std::string const& newname);
            /*!
            *  \brief get control point set for height scaling
            *
            * \return: name of the set
            */
            std::string const& getHeightcontrolPointSet() const;
            /*!
            *  \brief set control point set for height scaling
            *
            * \param name: name of the set
            */
            void setHeightcontrolPoints(std::string const& name);

            /*!
            *  \brief set the type of scaling for all dimensions of the model
            *
            * \param type: boolean equal to false if the dimension defines an absolute value and true for a relative scale value
            */

            void setScalingRelative(bool const& truefalse);

            void setLandmarksTarget(std::list<hbm::LandmarkTarget> const& landtargets);
            std::set<std::string> getRootComponentName() const;

            std::vector<piper::hbm::Coord> const& controlpointsHeight_source() const { 
                return m_controlpointsHeight_source;
            }

            std::vector<piper::hbm::Coord> const& controlpointsHeight_target() const {
                return m_controlpointsHeight_target;
            }
            
            /// <summary>
            /// Sets the global nugget.
            /// </summary>
            /// <param name="nugget">This nugget will be used for kriging if no other nugget is specified.</param>
            void setGlobalNugget(double nugget) { this->globalNugget = nugget; }

            void setUseGeodesicSkin(bool usegeo);

            bool getUseGeodesicSkin() { return m_useGeodesicSkin; }

            double getNuggetBoneWeight();
                 
            /// <summary>
            /// Sets the decimation radius.
            /// </summary>
            /// <param name="radius">What radius is considered around each control node candidate to compare
            /// the average displacement of the points within that radius with the displacement of the candidate point when evaluating decimation and nugget.</param>
            void setDecimationRadius(double radius);
            double getDecimationRadius();
            
            /// <summary>
            /// Sets the decimation deviation.
            /// </summary>
            /// <param name="deviation">The maximum deviation between the average displacement of points in surroundings
            /// of a given point and the displacement of that point for which the point is considered inconsequential for kriging (and therefore is not used).</param>
            void setDecimationDeviation(double deviation);
            double getDecimationDeviation();
            
            /// <summary>
            /// Sets the nugget scale.
            /// </summary>
            /// <param name="scale">The multiplier that will be applied to the nugget after it has been automatically computed.</param>
            void setNuggetScale(double scale);
            double getNuggetScale();
            
            /// <summary>
            /// Sets the if default nugget should be used or not.
            /// </summary>
            /// <param name="useDefault">If set to <c>true</c>, no smart nugget will be computed, instead the default nugget will be used for all points.</param>
            void setUseDefaultNugget(bool useDefault);
            bool getUseDefaultNugget();

            /// <summary>
            /// Sets the precision to use when topology aware distance is used for scaling the skin.
            /// </summary>
            /// <param name="precision">Precision of geodesic distance computation (i.e. EigenPrecision of vtkSurfaceDistance).</param>
            void setGeoDistancePrecision(double precision);
            double getGeoDistancePrecision();

            
            /// <summary>
            /// Sets the nugget bone weight.
            /// </summary>
            /// <param name="weight">The bone to skin importance weight - takes value 0-1:
            /// if it is 0.5, both are treated equally, 1 = bones are assigned 0 nugget (are perfectly respected) while
            /// skin is assigned high nugget, i.e. all discontinuities in the deformation field are treated by moving the skin; if 0 = the other way around..</param>
            void setNuggetBoneWeight(double weight);

            /// <summary>
            /// Gets the control points.
            /// </summary>
            /// <param name="controlPointsSource">This container will be filled with source positions.</param>
            /// <param name="controlPointsTarget">This container will be filled with target positions.</param>
            /// <param name="allowedCompTypes">Only control points with the specified AnthropoComponentType will be added to the result.
            /// Use bitwise operations on AnthropoComponentType to allow multiple types (e.g (AnthropoComponentType::SEGMENT | AnthropoComponentType::SECTION) will
            /// get control points from all segment and section-typed components). Default is all types are allowed.</param>
            void getControlPoints(piper::hbm::VCoord& controlPointsSource, piper::hbm::VCoord& controlPointsTarget,
                unsigned int allowedCompTypes = (unsigned int)(AnthropoComponentType::ALL));
                        
            /// <summary>
            /// Scales only skin of the HBM using geodesic distance-based kriging or standard kriging based on the useGeodesicSkin flag and all SECTION components as control points.
            /// </summary>
            void scaleSkin();

            /// <summary>
            /// Gets the mesh of the skin after it was scaled.
            /// </summary>
            /// <returns>Scaled skin.</returns>
            vtkSmartPointer<vtkPolyData> getScaledSkin();
            
            /// <summary>
            /// Scales only the bones of this HBM using standard kriging and all SEGMENT and DIMENSION components as control points.
            /// </summary>
            void scaleBones();

            /// <summary>
            /// Gets the meshes of bones after they were scaled.
            /// </summary>
            /// <returns>Scaled bone meshes, mapped by the name of the entity they belong to.</returns>
            boost::container::map<std::string, vtkSmartPointer<vtkUnstructuredGrid>> getScaledBones();
            
            /// <summary>
            /// Decimates the control points on skin and bones. If skin and bones were not scaled yet, this will scale them.
            /// Each point is evaluated based on the deviation from average displacement of other points in it's vicinity.
            /// </summary>
            void decimateCtrlPoints();
            
            /// <summary>
            /// Computes the nuggets for kriging automatically.
            /// Based on the displacements of skin and bones nodes around each node it detects areas of potential problems (large shear, penetration...) and assigns high nugget to them.
            /// </summary>
            void computeNuggetsSmartKriging();

            /// <summary>
            /// Scales the hbm set as the referenced model of this AnthropoModel using the "Smart dense-control-points kriging",
            /// i.e. scales bones and skin separately using only control points respective to bones/skin and then
            /// using all skin and bone points of the generated surfaces as control points (hence "dense" - there
            /// is significantly more of them then in the initial set of control points) to get the final transformation.
            /// Also, non-euclidean distance and other tools are used to ensure correct area of infulence for each control point
            /// to avoid artifacts such as control points on arms affecting trunk etc.
            /// !!! This method relies on having the anatomyDB set up correctly for the model to be able to distinguish parts that are skin and bones.
            /// </summary>
            /// <param name="outputNodes">Upon completion, these nodes will hold the deformed coordinates of the HBM's nodes.
            /// This will be filled by the method, you only need to provide a valid, initialized pointer.
            /// The nodes coordinates of the hbm instance set as reference model will not be directly changed - do it yourself using this container.</param>
            /// <param name="splitBoxThresholdCP">Kriging in a box parameter - see KrigingPiperInterface::applyDeformationInABox.</param>
            /// <param name="splitBoxThresholdTP">Kriging in a box parameter - see KrigingPiperInterface::applyDeformationInABox.</param>
            /// <param name="globalNugget">The nugget to be assigned to each control point.</param>
            /// <seealso cref="applyDeformation"/>
            void scaleHBMDenseSmartKriging(piper::hbm::Nodes* outputNodes,
                unsigned int splitBoxThresholdCP, unsigned int splitBoxThresholdTP, double globalNugget = 0.0);
            
            /// <summary>
            /// Scales the specified set of nodes using the transformation field generated by this anthropo model (all of it's control points)
            /// using standard euclidean distance-based dual kriging.
            /// </summary>
            /// <param name="srcNodes">Nodes in the initial position.</param>
            /// <param name="outputNodes">Upon completion, this will hold the deformed coordinates of the srcNodes.
            /// !!! WARNING - the IDs of the nodes are not taken into account when setting the output positions - 
            /// the order and number of the output nodes must exactly match the order and number of the srcNodes!</param>
            /// <param name="nugget">The nugget to be assigned to each control point.</param>
            /// <seealso cref="scaleHBMDenseSmartKriging"/>
            void applyDeformation(piper::hbm::Nodes& srcNodes, piper::hbm::Nodes* outputNodes, double nugget = 0.0);

            bool getIsSkinValid() { return m_skinTransValid; }
            void clearTargetsValue();

            bool getIsBonesValid() { return m_bonesTransValid; }

            KrigingPiperInterface *getKrigingInterfaceEuclidSkin() { return &m_krigingEuclidSkin; }
            KrigingPiperInterface *getKrigingInterfaceEuclidBones() { return &m_krigingEuclidBones; }
            KrigingPiperInterface *getKrigingInterfaceGeodesic() { return &m_krigingGeodesic; }

            // sets whether bones should be used as a target for doing smart kriging or not.
            // Note that at least bones or skin has to be chosen, otherwise there can't be any transformation
            void setUseSmartKrigingBones(bool flag) { this->m_smartUseBones = flag; }

            // sets whether skin should be used as a target for doing smart kriging or not.
            // Note that at least bones or skin has to be chosen, otherwise there can't be any transformation
            void setUseSmartKrigingSkin(bool flag) { this->m_smartUseSkin = flag; }
            
            /// <summary>
            /// Creates a scalar pointData vtkDoubleArray _PIPER_NUGGET_MAP for the provided skin mesh containing the computed nuggets.
            /// Nodes of the mesh that are not control nodes (and therefore have no nugget) will have the value 1 (otherwise nugget will be nonpositive).
            /// </summary>
            /// <param name="skinMesh">The skin mesh.</param>
            void createNuggetMapSkin(vtkSmartPointer<vtkPolyData> skinMesh);

            /// <summary>
            /// Creates a scalar pointData vtkDoubleArray _PIPER_NUGGET_MAP for all the bone points.
            /// Since all bones use all points of the HBM as their points array, the returned array matches that.
            /// </summary>
            /// <returns>Nugget map for all the points. Nodes that are not used as control point have a value of 1, other points are nonpositive.
            /// Returns NULL if nuggets are not computed.</returns>
            vtkSmartPointer<vtkDoubleArray> createNuggetMapBones();
            
            /// <summary>
            /// Creates a scalar vtkBitArray marking which points have been decimated and which have not.
            /// </summary>
            /// <returns>Array marking decimated points by IS_NOT_PRIMITIVES_SELECTED, kept points by IS_PRIMITIVE_SELECTED.
            /// If decimation has not been done yet returns NULL.</returns>
            vtkSmartPointer<vtkBitArray> createDecimationMapBones();
            void createDecimationMapSkin(vtkSmartPointer<vtkPolyData> skinMesh);

        private:
            piper::hbm::HumanBodyModel* m_hbm;
            ComponentList m_bodysegment, m_bodysection;
            AnthropoComponentCont m_components;
            AnthropoBodyDimensionCont m_bodydimension;
            mutable std::set<std::string> m_roots;
            //height scaling
            OptionScaleSkeleton m_optionscaling;
            double m_targetHeight;
            std::string m_controlpointset;
            std::vector<piper::hbm::Coord> m_controlpointsHeight_source, m_controlpointsHeight_target;
            KrigingPiperInterface m_krigingGeodesic, m_krigingEuclidSkin, m_krigingEuclidBones;
            bool m_sourceValidGeodesic = false, m_sourceValidEuclidSkin = false, m_sourceValidEuclidBones = false; // flag notifying if source points of the model have changed or not since they were last used for kriging

            // topology-aware kriging
            bool m_smartUseBones = true, m_smartUseSkin = true;
            piper::hbm::Nodes m_skinSource, m_bonesSource, m_skinTransformed, m_bonesTransformed; // contains the dones before and after transformation for skin and bones separately - valid only when the skin/boneTransValid flags are set to true
            bool m_skinTransValid = false, m_bonesTransValid = false, m_nuggetsValid = false, m_decimationValid = false;
            vtkSmartPointer<vtkPoints> m_skinAndBonesTargetPoints = NULL, m_skinAndBonesPointsSrc = NULL; // vtk representation of concatenated m_skin/bonesSource/Transformed
            boost::container::vector<bool> mapRejected; // output of smart kriging decimation, for each point denotes which has been decimated, first are bones then skin nodes
            double globalNugget = 0; // nugget to use for all points if no other nugget is specified
            boost::container::vector<double> smartNuggets; // contains nuggets for smart kriging computed for the current control point set by computeNuggetsSmartKriging, first are bones then skin nodes
            bool m_useGeodesicSkin = true, m_useDefaultNugget = false;
            double m_nuggetBoneWeight = 0.5, m_deciDeviation = 0.15, m_deciRadius = 30, m_nuggetScale = 1, m_geodesicPrecision = 50;

            /// create a new anthropometric component of the given \a type and add it to the corresponding container
            std::shared_ptr<AbstractAnthropoComponent> addAnthropoComponent(std::string const& type, std::string const& name);

            template<class AnthropoComponentType>
            void AnthropoComponentSerializeXml(AnthropoComponentType const& AnthropoComponent, tinyxml2::XMLElement* xmlAnthropoModel) const
            {
                tinyxml2::XMLElement* xmlComponent = xmlAnthropoModel->GetDocument()->NewElement("anthropoComponent");
                xmlComponent->SetAttribute("type", AnthropoComponentType_str.at(AnthropoComponent->type()).c_str());
                AnthropoComponent->serializeXml(xmlComponent);
                xmlAnthropoModel->InsertEndChild(xmlComponent);
            }

            void defineHeightcontrolPoints();
            static bool isSegmentDimensionType(AnthropoDimensionType const& type);
            
            /// <summary>
            /// Creates the data structures concatenating skin and bone targets needed for decimating points and computing nuggets for the smart kriging.
            /// </summary>
            void preprocessSmartKriging();
                        
            /// <summary>
            /// Initializes the kriging deformer.
            /// </summary>
            /// <param name="allowedCompTypes">The allowed component types to take into account when fetching control points - 
            /// only control points belonging to dimensions of the specified type will be used to create the transformation field.
            /// Use bitwise operations on AnthropoComponentType to allow multiple types (e.g (AnthropoComponentType::SEGMENT | AnthropoComponentType::SECTION) will
            /// get control points from all segment and section-typed components).</param>
            /// <param name="nugget">The nugget to assign to each control point.</param>
            /// <param name="isSkin">Flag to separate skin and bones kriging.</param>
            /// <param name="surface">The surface to use for computing non-euclidean distance between control points,
            /// i.e. "surface", "geodesic-like" distance between the points - how far they are from each other when marching over this surface.
            /// If the control points are not directly on this surface, surface points closest to these control points will be used instead
            /// as the source points, while the target remains unchanged. This may result in small violations of the targets, but should not be critical,
            /// unless the control points are far from the surface - but in such a case, the surface distance should not be used in the first place.
            /// To use euclidean distance, keep this at the default (NULL) parameter.</param>
            void initDeformation(unsigned int allowedCompTypes, double nugget, bool isSkin, vtkSmartPointer<vtkPolyData> surface = NULL);
        };


    }
}
#endif