#include "vtkGeodesicDistanceByHeat.h"

#include <vtkObjectFactory.h>
#include <vtkCell.h>
#include <vtkMath.h>
#include <vtkDoubleArray.h>
#include <vtkCellData.h>
#include <vtkPointData.h>
#include <vtkSortDataArray.h>

vtkStandardNewMacro(vtkGeodesicDistanceByHeat);

const std::string vtkGeodesicDistanceByHeat::heatDistanceMapName = "heatDistanceMap";

vtkGeodesicDistanceByHeat::vtkGeodesicDistanceByHeat()
{
    this->SetNumberOfInputPorts(1);
    this->SetNumberOfOutputPorts(1);
    TimeStep = -1;
    dt = -1;
    BoundaryConditions = 0;
    lastUsedBC = nan("");
    matricesBuilt = false;
    ComputeForSource = false;
    inputData = vtkSmartPointer<vtkLaplacianPolyData>::New();
}

void vtkGeodesicDistanceByHeat::UseMeanEdgeLengthForTimeStep()
{
    TimeStep = -1;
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
    if (ComputeForSource)
    {
        if (SourcePoints == NULL || SourcePoints->GetNumberOfIds() < 1)
        {
            vtkErrorMacro(<< "ComputeForSource set to true, but no sources were specified, aborting.");
            return 0; // false means failure
        }
    }

    inputData->SetMesh(input);

    // compute geodesics
    // 1. estimate time step if not set
    if (TimeStep > 0) // if the setting is overriden by the user, use the hard-set value
        dt = TimeStep;
    else if (dt <= 0 || inputData->GetMTime() != inputLastMTime) // otherwise, if it has not been estimated yet, or the input changed, estimate it
    {
        dt = inputData->ComputeMeanEdgeLength();
        dt *= dt; // set time step as square of mean edge length+
        matricesBuilt = false; // make sure the matrices are rebuilt
    }

    // 2. build matrices and mesh data
    if (lastUsedBC == nan("") || !matricesBuilt
        || inputLastMTime != inputData->GetMTime() || lastUsedBC != BoundaryConditions) // if the input changed since last time or the matrices have not been built yet
    {
        buildMatrices();
    }
    inputLastMTime = inputData->GetMTime(); // note the MTime of the input to know if time step and matrices need to be updated in case of future querries
    lastUsedBC = BoundaryConditions;

    // 2.b initialize
    distance.fill(0);
    potential.fill(0);
    isSource.fill(0);

    // 3. solve 


    // 4. write output

    output->ShallowCopy(inputData);

    return 1;
}

vtkGeodesicDistanceByHeat::~vtkGeodesicDistanceByHeat()
{

}


void vtkGeodesicDistanceByHeat::buildMatrices()
{
    vtkIdType npts = inputData->GetNumberOfPoints();
    distance.resize(npts);
    potential.resize(npts);
    isSource.resize(npts);
    // allocate space only for solutions that will be actually computed
    if (BoundaryConditions < 1)
        heatNeumann.resize(npts);
    if (BoundaryConditions > 0)
        heatDirichlet.resize(npts);

    // build mesh data - weights etc. - needed to fill the matrices
    inputData->ComputeLaplacian();
    // get the required mesh data
    std::vector<std::map<vtkIdType, double>>& neighborsWithWeights = inputData->GetNeighborsWithWeights();
    vtkSmartPointer<vtkBitArray> boundaryVertices = vtkBitArray::SafeDownCast(inputData->GetPointData()->GetArray(vtkLaplacianPolyData::LPL_POLYD_BoundaryPoints.c_str()));
    vtkSmartPointer<vtkBitArray> vertexAreas = vtkBitArray::SafeDownCast(inputData->GetPointData()->GetArray(vtkLaplacianPolyData::LPL_POLYD_PointAreas.c_str()));

    // fill nonzero entries
    std::vector<Eigen::Triplet<double>> nonzerosNeumann;
    std::vector<Eigen::Triplet<double>> nonzerosDirichlet;
    int nz = 0;
    for (vtkIdType i = 0; i < npts; i++)
    {
        // get the (duplicated) neighbors of this vertex
        std::map<vtkIdType, double> neighbors = neighborsWithWeights[i];

        // get sum of neighbors' weights
        double columnSum = 0;

        for (auto neighbor : neighbors)
            columnSum += neighbor.second;
        
        // set off-diagonal entries below the diagonal (we are filling per-column -> filling column i, row currentNeighbor)
        for (auto neighbor : neighbors)
        {
            if (neighbor.first > i) // fill only rows below the diagonal - the matrices are symetric
            {
                // !!!!!! Potential issue with neighbor contribution - the original code fills it with weights that to me look like they belong to the other neighbor
                // i.e. for neighbors of vertex f[0], it assigns weight w[2] to vertex f[1] and for f[2] assigns weight w[1], which seems to be incorrect with regards
                // to how the weight array is constructed, but probably does not have a big impact on "nice" meshes (with evenly sized triangles)
                // ...or maybe I am wrong, in that case, the code above that generates the neighborContribution has to be changed 
                // prepare neumann and dirichlet soutions only as necessarry
                if (BoundaryConditions < 1) 
                    nonzerosNeumann.push_back(Eigen::Triplet<double>(neighbor.first, i, -neighbor.second * dt));
                if (BoundaryConditions > 0)
                {
                    if (boundaryVertices->GetValue(i) || boundaryVertices->GetValue(neighbor.first))
                    {
                        // set off-diagonals to zero so that we retain
                        // the same sparsity pattern as other matrices
                        nonzerosDirichlet.push_back(Eigen::Triplet<double>(neighbor.first, i, 0));
                    }
                    else
                        nonzerosNeumann.push_back(Eigen::Triplet<double>(neighbor.first, i, -neighbor.second * dt));
                }
            }
        }
        // set the diagonal entry (for eigen it does not matter where in the initializer list it is
        if (BoundaryConditions < 1)
            nonzerosNeumann.push_back(Eigen::Triplet<double>(i, i, vertexAreas->GetValue(i) + dt * columnSum));
        if (BoundaryConditions > 0)
        {
            if (boundaryVertices->GetValue(i))
                nonzerosDirichlet.push_back(Eigen::Triplet<double>(i, i, vertexAreas->GetValue(i)));
            else
                nonzerosDirichlet.push_back(Eigen::Triplet<double>(i, i, vertexAreas->GetValue(i) + dt * columnSum));
        }
    }
    // finally set the matrices
    if (BoundaryConditions < 1)
    {
        heatFlowNeumann.resize(npts, npts);
        heatFlowNeumann.setFromTriplets(nonzerosNeumann.begin(), nonzerosNeumann.end());
    }
    if (BoundaryConditions > 0)
    {
        heatFlowDirichlet.resize(npts, npts);
        heatFlowDirichlet.setFromTriplets(nonzerosDirichlet.begin(), nonzerosDirichlet.end());
    }

    // factor the matrices
    // Laplacian
    choleskyLaplacian.analyzePattern(inputData->GetLaplacian());
    choleskyLaplacian.factorize(inputData->GetLaplacian());

   // only factor both heat flow operators if necessary 
   // (note that the symbolic factorization for Laplace can be reused in both
   // cases since all three matrices have the same sparsity pattern) 
   if(BoundaryConditions < 1) /* partial Neumann */
   {
       //choleskyNeumann.analyzePattern(heatFlowNeumann); // how to just copy the pattern created from laplacian?
       choleskyNeumann = choleskyLaplacian; // will that copy all necessarry underlying data??
       choleskyNeumann.factorize(heatFlowNeumann);
   }
   if(BoundaryConditions > 0) /* partial Dirichlet */
   {
       //choleskyDirichlet.analyzePattern(heatFlowDirichlet);
       choleskyDirichlet = choleskyLaplacian; // will that copy all necessarry underlying data??
       choleskyDirichlet.factorize(heatFlowDirichlet);
   }
    matricesBuilt = true;
}

void vtkGeodesicDistanceByHeat::PrintSelf(ostream& os, vtkIndent indent)
{
    this->Superclass::PrintSelf(os, indent);
}
