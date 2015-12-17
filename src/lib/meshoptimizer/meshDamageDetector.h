#ifndef MESHDAMAGEDETECTOR_PIPER_H
#define MESHDAMAGEDETECTOR_PIPER_H

#include "hbm/FEModel.h"
#include "vtkPolyData.h"
#include <boost\container\vector.hpp>

/// <summary>
/// Detects unwanted deformation in a mesh after it has been transoformed based on
/// the mesh before the transformation. Works with vtkPolyData, marks the damaged triangles/quads
/// using the cellData array "damaged" in the deformed polydata
/// (0 if its ok, positive integer as an index of a cluster of damaged elements).
/// The algorithm clusters deformed triangles based on the change of dihedral angles after the deformation.
/// If the angle change is low between two triangles, they are considered as the same cluster, so in an
/// undeformed model, the whole mesh is one cluster. After deformation, several clusters can appear, with 
/// small (meaning majority of elements on the boundary of the cluster) clusters marking a potential error.
/// @author Tomas Janak
/// </summary>
class meshDamageDetector
{
	
protected:
	vtkPolyData *original; // the model before deformation
	vtkPolyData *deformed; // the model after deformation
	double dihedralAngleDifThreshold; // The maximal allowed dihedral angle difference after deformation
	double damagedClusterSizeDef; // definition of what should be considered a damaged cluster in percentage of elements on its boundary

public:
	meshDamageDetector();	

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
	~meshDamageDetector();

	void setOriginalModel(vtkPolyData *original);
	void setDeformedModel(vtkPolyData *deformed);
	vtkPolyData *getOriginalModel();
	vtkPolyData *getDeformedModel();
	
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
	/// Executes the damage detection.
	/// </summary>
	/// <returns>True in case of an error, false in case of success.</returns>
	bool Update();

};

#endif