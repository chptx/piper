#ifndef MESHOPTIMIZER_PIPER_INTERFACE_H
#define MESHOPTIMIZER_PIPER_INTERFACE_H

#include "meshDamageDetector.h"

#ifdef WIN32
#	ifdef meshoptimizer_EXPORTS
#		define MESHOPTIMIZER_EXPORT __declspec( dllexport )
#	else
#		define MESHOPTIMIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define MESHOPTIMIZER_EXPORT
#endif

class vtkOBBNode; // forward declaration, defined in vtkOBBTree.h (included in meshOptimizer.cpp)


namespace piper {

	namespace hbm {
		class HumanBodyModel;
	}

    namespace meshoptimizer {


        // names of the smoothing parameters
        const std::string SMOOTH_OPT_NO_OF_ITERATIONS = "numberOfIterations";
        const std::string SMOOTH_OPT_TAUBIN_PASS_BAND_VALUE = "passBandValue";
        const std::string SMOOTH_OPT_SELECTED_ONLY = "smoothSelectedOnly";
        const std::string SMOOTH_OPT_KRIG_SPLITBOX_OVERLAP = "overlapOfSplittedBoxes";
        const std::string SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_CP = "controlPointsCountToSplitBox";
        const std::string SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_TP = "totalPointsCountToSplitBox";
        const std::string SMOOTH_OPT_KRIG_NUGGET_BY_DISTANCE_TO_BONE = "computeNuggetByDistanceToBone";
        const std::string SMOOTH_OPT_KRIG_SKIN_NUGGET_BY_DISTANCE_TO_BONE = "computeSkinNuggetByDistanceToBone";
        const std::string SMOOTH_OPT_KRIG_NUGGET_INTERNALP = "nuggetForInternalNodes";
        const std::string SMOOTH_OPT_KRIG_NUGGET_BONES = "nuggetForBones";
        const std::string SMOOTH_OPT_KRIG_NUGGET_SKIN = "nuggetForSkin";
        const std::string SMOOTH_OPT_KRIG_DECIMATE_CP = "decimateControlPoints";
        const std::string SMOOTH_OPT_KRIG_PROGRESSIVE = "useProgressiveBoxKriging";

        enum class METRIC_TYPE {
            MESQUITE = 0,
            CREASEDET,
			SURFSMOOTH,
            SIZE,
        };
		
		/// <summary>
		/// Algorithms used by the surface smoothing
		/// </summary>
		enum class SURFSMOOTH_ALG {
			LAPLACE,
			TAUBIN_FIR,
			KRIG_BOX,
			ELE_INV_KRIG
		};

        class MESHOPTIMIZER_EXPORT meshOptimizerInterface {
        public:
            meshOptimizerInterface();
            ~meshOptimizerInterface();

            void reset();
			// allows to write threshold values into the meshQuality objects
			void updateThresholds(std::map<meshoptimizer::QualityMetrics, double>& thresholds);
            void setMetric(METRIC_TYPE metric);
            void setOptimized(bool truefalse);
			void setIsQualityComputed(bool truefalse);
            METRIC_TYPE getMetric() const;

            void initialize(piper::hbm::FEModel& hbm);			
			/// <summary>
			/// Sets the model in the state before deformation. The mesh is not necessarily stored or copied, only relevant information is extracted from it,
            /// so all changes you make to it after calling this method will likely not affect the operation of the optimizer. So call it directly before.
            /// When relevant, don't forget to call setEntityToProcess before this call.
            /// Use this before invoking mesh optimization for quality computers that are based on comparing the model before and after deformation.
			/// </summary>
			/// <param name="fem">The FE model.</param>
            void processBaselineMesh(piper::hbm::FEModel& fem);
            
            /// <summary>
            /// Defines whether the quality should be computed relative to the baseline model.
            /// Call this before calling processBaselineMesh, otherwise the baseline mesh will be ignored (i.e. if this is set to false,
            /// there is no reason to waste time calling the processBaselineMesh with some optimizers so it will be skipped)
            /// </summary>
            /// <param name="compareToBaseline">If set to <c>true</c>, quality computed by this optimizer will be relative to the set baseline mesh.</param>
            void setQualityUseBaselineModel(bool compareToBaseline);

            /// <summary>
            /// Sets the names of the entities that should be processed for the cases when only a subset of entities is being used.
            /// </summary>
            /// <param name="entityNames">List of names of the entities.</param>
            void setEntitiesToProcess(std::list<std::string> entityNames);                     
            
            /// <summary>
            /// Generates the selection boxes based on the computed quality. If quality was not computed yet, does nothing.
            /// </summary>
            /// <param name="mergeOverlapping">If set to <c>true</c>, overlapping boxes will be merged.</param>
            /// <returns>A collection of boxes. Receiver of this return value is responsible for deleting the objects!</returns>
            boost::container::vector<vtkOBBNodePtr> generateSelectionBoxes(bool mergeOverlapping);

            void computeMeshQuality();		
            void identifyLowQualityGroup(std::map<meshoptimizer::QualityMetrics, double> const& threshold, std::vector<hbm::Id>& Vid, std::vector<std::vector<int>>& numbelem, hbm::VId & vid_ignore);

            void optimizeMeshQuality();

            
            /// <summary>
            /// Performs kriging in a box over the specified boxes. The result (i.e. new node positions) is written directly
            /// into the "deformedMesh" - make a copy of it if you want it intact.
            /// </summary>
            /// <param name="deformedMesh">The mesh that contains the state of the mesh after the transformation that should be smoothed.</param>
            /// <param name="referencePoints">Points of the initial state of the mesh to use as a reference.</param>
            /// <param name="controlNodesCandidates">The control nodes candidates. This vector should contain IDs of only those nodes,
            /// which should be considered for control points - for example only nodes of bone surfaces if only those should be used as control points.
            /// Only the subset of these nodes that is also inside the given box will be used as the actual control points.</param>
            /// <param name="fixedNodes">Nodes that will not be krieged. Must have the size equal to the number of nodes in the mesh, have false for nodes
            /// that are to be krieged and true for nodes that should be fixed.</param>
            /// <param name="ctrlPtWeight">The nuggets for ALL the points in the mesh. Of course, only those that are used as control points will be used,
            /// but it is not know beforehand exactly what points will end up being used (it can change based on the chosen "spliting policy" of the boxes),
            /// so define them for all the points.</param>
            /// <param name="OBBNodes">A set of oriented bounding boxes inside which to smooth the transformation using kriging.</param>
            /// <param name="useProgressiveKriging">If a node is contained in more boxes, kriging of each box will assign new position to that node. This means multiple values
            /// for one point. The available solution is either progressive handling - this variable set to <c>true</c> - or cummulative (this variable set to <c>false</c>).
            /// Progressive handling = position computed in one box will be used as the target for the next box.
            /// Cummulative = target is always the same, results are cummulated and in the end, after all boxes are processed, averaged.
            /// <param name="decimateControlPoints"> If set to <c>true</c>, the number of control points will be reduces by removing those points
            /// that have another control point as a direct neighbour, i.e. there is an edge between them.</param>
            /// <param name="splitBoxThresholdCP">Maximum amount of control points per box (box will be splitted if it has more).</param>
            /// <param name="splitBoxThresholdTP">Maximum amount of all points per box (box will be splitted if it has more).</param>
            /// <param name="splitBoxOverlap">Percentage of the box that will be moved towards the other box when the box are splitted,
            /// making them overlap. This is done for both boxes, so e.g. overlap = 0.1 will cause box A to shift 10% of its size towards box B,
            /// but also box B towards box A, resulting in 20% of the volume being shared => overlap 0.5 will result in a 100% overlap.</param>
            void doKrigingInABox(vtkUnstructuredGrid *deformedMesh, vtkSmartPointer<vtkPoints> referencePoints,
                hbm::VId &controlNodesCandidates, std::vector<bool> fixedNodes, boost::container::vector<double> &ctrlPtWeight,
                boost::container::vector<vtkOBBNodePtr> &OBBNodes, 
                bool useProgressiveKriging, bool decimateControlPoints, int splitBoxThresholdCP, int splitBoxThresholdTP, double splitBoxOverlap);

            /// <summary>
            /// Smoothes the mesh based on its surface.
            /// </summary>
            /// <param name="alg">The algorithm to use for the smoothing.</param>
            /// <param name="hbm">The HBM that is being smoothed.</param>
            /// <param name="paramInt">List of integer parameters mapped using the names defined by the macros SMOOTH_OPT.....</param>
            /// <param name="paramDouble">List of double parameters mapped using the names defined by the macros SMOOTH_OPT.....</param>
            /// <param name="paramBool">List of bool parameters mapped using the names defined by the macros SMOOTH_OPT.....</param>
            /// <param name="selectionBoxes">Collection of selection boxes to which the processing should be limited.</param>
            /// <param name="referencePoints">Points of a baseline model to use for smoothing techniques that require it. Keep at default (NULL) for techniques that don't.</param>
            /// <returns><c>True</c> in case of success, <c>false</c> in case smoothing was not performed (usually because the needed parameters are not set).</returns>
            bool smoothMeshSurface(SURFSMOOTH_ALG alg, hbm::HumanBodyModel *hbm, std::map<std::string, int> &paramInt,
                std::map<std::string, double> &paramDouble, std::map<std::string, bool> &paramBool, boost::container::vector<vtkOBBNodePtr> &selectionBoxes,
                vtkSmartPointer<vtkPoints> referencePoints = NULL);
            void optimizeMeshQuality(hbm::Id const id);
            void optimizeMeshQuality(hbm::Id const id, hbm::VId const& vidSkin, std::vector<meshoptimizer::QualityMetrics> const& metrics);

            double getMaxValueMetric3D(meshoptimizer::QualityMetrics const& metric) const;
            double getMinValueMetric3D(meshoptimizer::QualityMetrics const& metric) const;
			
			/// returns the object that computed the quality
			/// temporary, should not be needed once all mesh quality modules return output in the same format. TJ
			meshQualityAbstract* getMeshQualityComputer() { return m_quality; };

            bool isOptimized() const {return m_isOptimized; };
            bool isQualityComputed() const { return m_isQualityComputed; };

            void exportQuality(std::string const& filename) const;
			
			/// <summary>
			/// Returns sets of elements with quality below the selected threshold.
			/// Make sure quality was computed before calling this, otherwise it will be empty.
			/// </summary>
			/// <returns>A pointer to a map of element IDs. Each entry is indexed by the ID of the group to which the elements belong
			/// and each of these entries is itself a map of vectors with element IDs, mapped based on a quality metric.</returns>
			std::map<hbm::Id, std::map<meshoptimizer::QualityMetrics, hbm::VId>> *getLowQualityElements();

        private:
            piper::hbm::FEModel* m_fem;
            meshQualityAbstract* m_quality;
            bool m_isOptimized;
            bool m_isQualityComputed;
            hbm::VId m_groupToOptimize;
            METRIC_TYPE m_metricType;
            std::map<hbm::Id, std::map<meshoptimizer::QualityMetrics,hbm::VId>> m_lowQualityElements;
            hbm::VId m_skinnodeid;
        };

    }//meshoptimizer
}//piper



#endif
