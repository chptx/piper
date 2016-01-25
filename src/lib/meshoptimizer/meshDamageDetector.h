#ifndef MESHDAMAGEDETECTOR_PIPER_H
#define MESHDAMAGEDETECTOR_PIPER_H

#include "hbm/FEModel.h"
#include "vtkPolyData.h"
#include <boost/container/vector.hpp>
#include "meshQualityAbstract.h"
#include "hbm/MeshLoaderVTK.h"
#include <vtkWindowedSincPolyDataFilter.h>

#ifdef WIN32
#	ifdef meshoptimizer_EXPORTS
#		define MESHOPTIMIZER_EXPORT __declspec( dllexport )
#	else
#		define MESHOPTIMIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif


namespace piper {
	namespace meshoptimizer {

		/// <summary>
		/// Detects unwanted deformation in a mesh after it has been transoformed based on
		/// the mesh before the transformation. 
		/// The algorithm clusters deformed triangles based on the change of dihedral angles after the deformation.
		/// If the angle change is low between two triangles, they are considered as the same cluster, so in an
		/// undeformed model, the whole mesh is one cluster. After deformation, several clusters can appear, with 
		/// small (meaning majority of elements on the boundary of the cluster) clusters marking a potential error.
		/// The detection is processed in the ComputeQuality method, results can be obtained by getClusters and getDamagedClustersIDs methods.
		/// Nodes that are part of damaged clusters are marked in the output polydata in the "selectedNodes" (macro SELECTED_NODE_SCALAR_ARRAY) scalar point data array.
		/// @author Tomas Janak
		/// </summary>
		class MESHOPTIMIZER_EXPORT meshDamageDetector : public meshQualityAbstract
		{

		public:

			// identifier of a map of elements on the boundary of their clusters. it marks each element with -1 if is not, ID of the neighbor element if it is
			const char *IS_ON_CLUSTER_BOUND = "is_on_cluster_boundary_meshDamageDetector";

			/// <summary>
			/// Initializes a new instance of the <see cref="meshDamageDetector"/> class.
			/// </summary>
			/// <param name="dihedralAngleThreshold">The dihedral angle difference threshold, meaning the maximal allowed change in
			/// dihedral angle before and after the deformation. It is used to decide whether to put neighboring
			/// triangles into the same cluster or not. In radians. Default = 0.09 ~ 5 degrees.</param>
			/// <param name="damagedClusterSizeDef">Percentage of elements that have to be on the boundary of a cluster
			/// for that cluster to be considered damaged.</param>
			meshDamageDetector(double dihedralAngleDifThreshold = 0.09, double damagedClusterSizeDef = 0.6);
			~meshDamageDetector();

			/// <summary>
			/// Initializes a new instance of the <see cref="meshDamageDetector"/> class.
			/// </summary>
			/// <param name="original">The original mesh before the deformation.</param>
			/// <param name="deformed">The deformed mesh on which to look for damage.</param>
			/// <param name="dihedralAngleThreshold">The dihedral angle difference threshold, meaning the maximal allowed change in
			/// dihedral angle before and after the deformation. It is used to decide whether to put neighboring
			/// triangles into the same cluster or not. In radians. Default = 0.09 ~ 5 degrees.</param>
			/// <param name="damagedClusterSizeDef">Percentage of elements that have to be on the boundary of a cluster
			/// for that cluster to be considered damaged.</param>
			meshDamageDetector(vtkPolyData *original, vtkPolyData *deformed, double dihedralAngleDifThreshold = 0.09, double damagedClusterSizeDef = 0.6);

			void setOriginalModel(vtkPolyData *original);
			void setDeformedModel(vtkPolyData *deformed);			
			/// <summary>
			/// Gets the original model polygons.
			/// </summary>
			/// <returns>2D elements of the original model</returns>
			vtkPolyData *getOriginalModelPolys();			
			/// <summary>
			/// Gets the deformed model polygons.
			/// </summary>
			/// <returns>2D elements of the deformed model</returns>
			vtkPolyData *getDeformedModelPolys();

			piper::hbm::vtkUnstructuredGridPIPER *getOriginalModel();
			piper::hbm::vtkUnstructuredGridPIPER *getDeformedModel();

			/// <summary>
			/// Sets the dihedral angle difference threshold. If the angle between two neighbouring elements
			/// have not changed after the deformation by more than this threshold, they will be considered
			/// as part of the same cluster. Large change marks a potential damage - they are put in separate clusters.
			/// </summary>
			/// <param name="threshold">The threshold in radians.</param>
			void setDihedralAngleDifThreshold(double threshold);

			/// <summary>
			/// Sets a governing variable that define what clusters are to be considered as errors.
			/// </summary>
			/// <param name="damagedClusterSizeDef">Minimal percentage of elements that have to be on a 
			/// boundary of the cluster for it to be considered erroneus.
			/// E.g. if set to 0.6, clusters that have 60% or more of elements on their boundaries will be considered
			/// as damage (this should localize small and narrow clusters of elements).</param>
			void setDamageSizeDef(double damagedClusterSizeDef);

			/// <summary>
			/// Gets the clusters.
			/// </summary>
			/// <returns>Vector of clusters. Each cluster is a vector of IDs of elements from the input vtkPolyData (it assumed that both 
			/// original and deformed model have exactly the same elements, IDs of them and connectivity, otherwise the algorithm does not work!).</returns>
			boost::container::vector<boost::container::vector<int>> getClusters();

			/// <summary>
			/// Gets the IDs of damaged clusters.
			/// </summary>
			/// <returns>Vector of IDs of clusters marked as damaged by the damageSizeDef. The IDs point to the vector obtainable by getClusters().
			/// (so getClusters()[getDamagedClustersIDs()[0]] gets you the first damaged cluster etc.).</returns>
			boost::container::vector<int> getDamagedClustersIDs();


			/// <summary>
			/// Executes the damage detection.
			/// </summary>
			void computeQuality();

			void reset();
			// None of these is used - perhaps remove them from the abstract class as pure virtual??
			void writeQualityResults(std::string const& filename)  { return; };
			bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue)  const { return false; };
			bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue) const  { return false; };
			bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) const  { return false; };
			bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) const  { return false; };
			bool getQualityMetrics_2D(QualityMetrics const& metric, std::vector<double>& metricvalue) const  { return false; };
			bool getQualityMetrics_3D(QualityMetrics const& metric, std::vector<double>& metricvalue)const  { return false; };
			double getMaxValueMetric3D(meshoptimizer::QualityMetrics const& metric) const   { return false; };
			double getMinValueMetric3D(meshoptimizer::QualityMetrics const& metric) const { return false; };
			/// Finds all 3D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
			bool findmetrics_3D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
				std::function<bool(double, double)> compareOperation) const  { return false;	};
			/// Finds all 2D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
			bool findmetrics_2D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
				std::function<bool(double, double)> compareOperation) const { return false;	};

		protected:
			vtkPolyData *original; // the model before deformation
			vtkPolyData *deformed; // the model after deformation
			piper::hbm::vtkUnstructuredGridPIPER m_modelOrig; // vtkUnstructuredGridPIPER representation of the original model
			piper::hbm::vtkUnstructuredGridPIPER m_model; // vtkUnstructuredGridPIPER representation of the deformed model			
			double dihedralAngleDifThreshold; // The maximal allowed dihedral angle difference after deformation
			double damagedClusterSizeDef; // definition of what should be considered a damaged cluster in percentage of elements on its boundary
			boost::container::vector<boost::container::vector<int>> clusters; // vector containing individual clusters (clusters = lists of element IDs)
			boost::container::vector<int> damagedClusters; // IDs into the "clusters" vector of clusters that are damaged


			void generateClusters();
			void identifyDamagedClusters();

		};
		
		/// <summary>
		/// Enhances vtkWindowedSincPolyDataFilter with the ability to exclude selected vertices from the smoothing process.
		/// This is done by setting the scalar array "selectedNodes" (macro SELECTED_NODE_SCALAR_ARRAY) as the point data of the input mesh - 0 to fix the vertex, 1 to not fix it.
		/// @author Tomas Janak
		/// </summary>
		/// <seealso cref="vtkWindowedSincPolyDataFilter" />
		class MESHOPTIMIZER_EXPORT vtkWindowedSincPolyDataFilterSelective : public vtkWindowedSincPolyDataFilter
		{

#define SELECTED_NODE_SCALAR_ARRAY "selectedNodes"

		public:
			static vtkWindowedSincPolyDataFilterSelective *New();

		protected:
			vtkWindowedSincPolyDataFilterSelective() {}
			~vtkWindowedSincPolyDataFilterSelective() {}
			int RequestData(vtkInformation *, vtkInformationVector **, vtkInformationVector *);

		};
	}
}

#endif
