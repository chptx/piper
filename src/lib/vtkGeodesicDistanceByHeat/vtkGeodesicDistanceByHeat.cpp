#include "vtkGeodesicDistanceByHeat.h"

#include <vtkObjectFactory.h>
#include <vtkCell.h>
#include <vtkMath.h>
#include <vtkDoubleArray.h>
#include <vtkCellData.h>

#include <Eigen/Sparse>

vtkStandardNewMacro(vtkGeodesicDistanceByHeat);

vtkGeodesicDistanceByHeat::vtkGeodesicDistanceByHeat()
{
    this->SetNumberOfInputPorts(1);
    this->SetNumberOfOutputPorts(1);
    TimeStep = -1;
    dt = -1;
    BoundaryConditions = 0;
    matricesBuilt = false;
}

int vtkGeodesicDistanceByHeat::RequestData(vtkInformation *vtkNotUsed(request),
    vtkInformationVector **inputVector,
    vtkInformationVector *outputVector)
{
    // get the input and output
    vtkPolyData* input = vtkPolyData::GetData(inputVector[0], 0);
    vtkPolyData* output = vtkPolyData::GetData(outputVector, 0);
    
    if (input->GetNumberOfCells() < 1 || input->GetNumberOfPoints() < 3)
        return 0; // false means failure
    // check the input has only triangular cells
    for (int i = 0; i < input->GetNumberOfCells(); i++)
    {
        if (input->GetCell(i)->GetCellType() != VTKCellType::VTK_TRIANGLE)
        {
            vtkErrorMacro(<< "Geodesic distance computation aborted: vtkGeodesicDistanceByHeat can process only triangular meshes.");
            return 0;
        }
    }
    // compute geodesics
    // 1. estimate time step if not set
    if (TimeStep > 0) // if the setting is overriden by the user, use the hard-set value
        dt = TimeStep;
    else if (dt <= 0 || input->GetMTime() != inputLastMTime) // otherwise, if it has not been estimated yet, or the input changed, estimate it
        estimateTimeMeanEdgeLength(input);

    // 2. build matrices and mesh data
    if (inputLastMTime != input->GetMTime() || !matricesBuilt) // if the input changed since last time or the matrices have not been built yet
    {
    }

    // 2.b initialize
    distance.fill(0);
    potential.fill(0);
    isSource.fill(0);

    // 3. solve 

    // 4. write output

    output->ShallowCopy(input);

    inputLastMTime = input->GetMTime(); // note the MTime of the input to know if time step and matrices need to be updated in case of future querries
    return 1;
}

vtkGeodesicDistanceByHeat::~vtkGeodesicDistanceByHeat()
{

}


void vtkGeodesicDistanceByHeat::estimateTimeMeanEdgeLength(vtkPolyData *input)
{
    double p0[3], p1[3], p2[3];
    double e01[3], e12[3], e20[3];
    double meanEdgeLength = 0.;
    vtkPoints *points = input->GetPoints();
    // iterate over faces 
    for (vtkIdType i = 0; i < input->GetNumberOfCells(); i++)
    {
        // get vertex coordinates p0, p1, p2 
        vtkIdList *curCellPoints = input->GetCell(i)->GetPointIds();
        points->GetPoint(curCellPoints->GetId(0), p0);
        points->GetPoint(curCellPoints->GetId(1), p1);
        points->GetPoint(curCellPoints->GetId(2), p2);

        // add edge lengths to mean
        vtkMath::Subtract(p1, p0, e01);
        vtkMath::Subtract(p2, p1, e12);
        vtkMath::Subtract(p0, p2, e20);
        meanEdgeLength += vtkMath::Norm(e01);
        meanEdgeLength += vtkMath::Norm(e12);
        meanEdgeLength += vtkMath::Norm(e20);
    }
    meanEdgeLength /= (input->GetNumberOfCells() * 3);

    // set t to square of mean edge length 
    dt = meanEdgeLength * meanEdgeLength;
}


void vtkGeodesicDistanceByHeat::buildMatrices(vtkPolyData *input)
{
    vtkIdType npts = input->GetNumberOfPoints();
    distance.resize(npts);
    potential.resize(npts);
    isSource.resize(npts);
    // allocate space for both solutions - this way we don't need to track if boundary conditions were changed in-between runs or not and the overhead is minimal
    heatNeumann.resize(npts);
    heatDirichlet.resize(npts);

    // build mesh data - weights etc. - needed to fill the matrices
    cacheMeshData(input);

  //  hmTriDistanceBuildMatrices(distance);
    //hmTriDistanceFactorMatrices(distance);

    matricesBuilt = true;
}


void vtkGeodesicDistanceByHeat::cacheMeshData(vtkPolyData *input)
{
    edgeNormals = vtkSmartPointer<vtkDoubleArray>::New();
    edgeNormals->SetNumberOfComponents(9);
    edgeNormals->SetNumberOfTuples(input->GetNumberOfCells());
    weightedEdges = vtkSmartPointer<vtkDoubleArray>::New();
    weightedEdges->SetNumberOfComponents(9);
    weightedEdges->SetNumberOfTuples(input->GetNumberOfCells());
    cotWeights = vtkSmartPointer<vtkDoubleArray>::New();
    cotWeights->SetNumberOfComponents(3);
    cotWeights->SetNumberOfTuples(input->GetNumberOfCells());
    vertexAreas = vtkSmartPointer<vtkDoubleArray>::New();
    vertexAreas->SetNumberOfComponents(1);
    vertexAreas->SetNumberOfTuples(input->GetNumberOfPoints());
    vertexAreas->FillComponent(0, 0); // initialize areas to zero for all vertices

    double p[3][3];
    double e[9], eN[9], N[9], w[3], u[3], v[3];
    vtkPoints *points = input->GetPoints();
    for (vtkIdType i = 0; i < input->GetNumberOfCells(); i++)
    {
        // get vertex coordinates 
        vtkIdList *curCellPoints = input->GetCell(i)->GetPointIds();
        points->GetPoint(curCellPoints->GetId(0), p[0]);
        points->GetPoint(curCellPoints->GetId(1), p[1]);
        points->GetPoint(curCellPoints->GetId(2), p[2]);

        // compute edge vectors 
        vtkMath::Subtract(p[2], p[1], &(e[0]));
        vtkMath::Subtract(p[2], p[0], &(e[3]));
        vtkMath::Subtract(p[1], p[0], &(e[6]));

        // compute cross products and their norms of all edge pairs - first is at vertex 0, then 1 then 2
        vtkMath::Cross(&(e[3]), &(e[6]), &(N[0]));
        vtkMath::Cross(&(e[6]), &(e[0]), &(N[3]));
        vtkMath::Cross(&(e[0]), &(e[3]), &(N[6]));
        double N0norm = vtkMath::Norm(&(N[0]));
        double N1norm = vtkMath::Norm(&(N[3]));
        double N2norm = vtkMath::Norm(&(N[6]));

        // compute (one-third of) the triangle area A = |u x v| 
        double area = N1norm / 6.0;

        // add contribution to each of the three corner vertices 
        vertexAreas->SetValue(curCellPoints->GetId(0), area + vertexAreas->GetValue(curCellPoints->GetId(0)));
        vertexAreas->SetValue(curCellPoints->GetId(1), area + vertexAreas->GetValue(curCellPoints->GetId(1)));
        vertexAreas->SetValue(curCellPoints->GetId(2), area + vertexAreas->GetValue(curCellPoints->GetId(2)));

        // compute cotangent weights as 0.5 * (cos / sin)
        w[0] = 0.5 * (vtkMath::Dot(&(e[3]), &(e[6])) / N0norm);
        w[1] = 0.5 * (vtkMath::Dot(&(e[6]), &(e[0])) / N1norm);
        w[2] = 0.5 * (vtkMath::Dot(&(e[0]), &(e[3])) / N2norm);

        // compute rotated edge vectors
        vtkMath::Cross(N, &(e[0]), &(eN[0]));
        vtkMath::Cross(N, &(e[3]), &(eN[3]));
        vtkMath::Cross(N, &(e[6]), &(eN[6]));

        // scale edge vectors by cotangent weights at opposing corners 
        vtkMath::MultiplyScalar(&(e[0]), w[0]);
        vtkMath::MultiplyScalar(&(e[3]), w[1]);
        vtkMath::MultiplyScalar(&(e[6]), w[2]);

        // store the results
        weightedEdges->SetTuple(i, e);
        edgeNormals->SetTuple(i, eN);
        cotWeights->SetTuple(i, w);
    }
}


void vtkGeodesicDistanceByHeat::PrintSelf(ostream& os, vtkIndent indent)
{
    this->Superclass::PrintSelf(os, indent);
}
