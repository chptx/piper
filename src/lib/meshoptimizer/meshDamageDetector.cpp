#include "meshDamageDetector.h"
#include "vtkCellData.h"
#include "vtkCellArray.h"
#include "vtkSmartPointer.h"
#include "vtkPolygon.h"
#include "vtkVector.h"


/// <summary>
/// Computes the normals for a given vtkPolyData mesh and add them as cell data array "Normals" (accessible by getNormals())
/// Strangely enough, there is apparently no such functionality inside vtk (vtkPolyDataNormals creates a new polydata instance
/// and does a lot of other useless things we do not care about).
/// If anybody feels like you can use it and want to move this function to some more easily accesible location, feel free to do so.
/// </summary>
/// <param name="mesh">The mesh for which to compute normals without altering anything about it (except for adding the normals ;))</param>
void computeNormalsInPlace(vtkPolyData *mesh)
{
	vtkSmartPointer<vtkDataArray> normals = vtkSmartPointer<vtkDataArray>::New();
	normals->SetNumberOfComponents(3); // x,y,z for each normal
	normals->SetNumberOfTuples(mesh->GetNumberOfPolys()); // normal for each element
	vtkIdType *pts;
	double normal[3];
	vtkIdType npts;
	vtkCellArray *meshPolys = mesh->GetPolys();
	meshPolys->InitTraversal(); // init so that we can use GetNextCell safely to get all cells
	for (vtkIdType i = 0; i < mesh->GetNumberOfPolys(); i++)
	{
		meshPolys->GetNextCell(npts, pts);
		vtkPolygon::ComputeNormal(mesh->GetPoints(), npts, pts, normal);
		normals->InsertNextTuple(normal);
	}
	mesh->GetCellData()->SetNormals(normals);
}

meshDamageDetector::meshDamageDetector()
{
}

meshDamageDetector::meshDamageDetector(vtkPolyData *original, vtkPolyData *deformed, double dihedralAngleDifThreshold, double damagedClusterSizeDef)
{
	this->original = original;
	this->deformed = deformed;
	this->dihedralAngleDifThreshold = dihedralAngleDifThreshold;
	this->damagedClusterSizeDef = damagedClusterSizeDef;
}


meshDamageDetector::~meshDamageDetector()
{
}


inline void meshDamageDetector::setOriginalModel(vtkPolyData *original) { this->original = original; }
inline void meshDamageDetector::setDeformedModel(vtkPolyData *deformed) { this->deformed = deformed; }
inline vtkPolyData *meshDamageDetector::getOriginalModel() { return this->original; }
inline vtkPolyData *meshDamageDetector::getDeformedModel() { return this->deformed; }

inline void meshDamageDetector::setDihedralAngleDifThreshold(double threshold) { this->dihedralAngleDifThreshold = threshold; }
inline void meshDamageDetector::setDamageSizeDef(double damagedClusterSizeDef) { this->damagedClusterSizeDef = damagedClusterSizeDef; }

/// <summary>
/// Executes the damage detection.
/// </summary>
/// <returns>True in case of an error, false in case of success.</returns>
bool meshDamageDetector::Update()
{
	if (original == nullptr || deformed == nullptr)
		return true;
	// check if models have normals, if not, compute them
	if (original->GetCellData()->GetNormals() == nullptr)
		computeNormalsInPlace(original);
	if (deformed->GetCellData()->GetNormals() == nullptr)
		computeNormalsInPlace(deformed);


}
