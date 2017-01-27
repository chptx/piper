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

vtkGeodesicDistanceByHeat::~vtkGeodesicDistanceByHeat()
{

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
    vtkIdType npts = input->GetNumberOfPoints();
    if (input->GetNumberOfCells() < 1 || npts < 3)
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
    // set up structures for writing the results
    if (ComputeForSource) // setup the one vector
    {
        // setup the source array - 1 for source nodes, 0 for the rest
        for (vtkIdType i = 0; i < SourcePoints->GetNumberOfIds(); i++)
        {
            if (i <= npts) // to make sure it doesn't crash on wrong input, ignore wrong IDs
                isSource[i] = 1;
        }
    }
    else // prepare matrix for all the distance fields
        DistanceMatrix = std::make_shared<Eigen::MatrixXd>(npts, npts);

    // 3.a - solve heat equation
    // only compute both solutions if necessary
    if (BoundaryConditions < 1) // partial Neumann
        heatNeumann = choleskyNeumann.solve(isSource);
    if (BoundaryConditions > 0) // partial Dirichlet
        heatDirichlet = choleskyDirichlet.solve(isSource);

    // store the final solution, combining the two solutions if necessary
    if (BoundaryConditions > 0 && BoundaryConditions < 1)
    {
        double rBC = 1 - BoundaryConditions;
        // compute interpolated solution - write over the dirichlet solution
        for (vtkIdType i = 0; i < npts; i++)
            heatDirichlet[i] = rBC * heatNeumann[i] + BoundaryConditions * heatDirichlet[i];
    }

    // 3.b - compute the potential
    // in case of the combined solution, it is also in dirichlet, so use heatNeumann only for pure neumann
    computePotential(BoundaryConditions == 0 ? heatNeumann : heatDirichlet);

    // 3.c - solve Poisson equation
    distance = choleskyLaplacian.solve(potential);

    // 4. write output
    double minDistance = distance.minCoeff(); // the minimum value of distance - to be subtracted from the results
    if (ComputeForSource)
    {
        vtkSmartPointer<vtkDoubleArray> result = vtkSmartPointer<vtkDoubleArray>::New();
        result->SetNumberOfComponents(1);
        result->SetNumberOfTuples(npts);
        result->SetName(heatDistanceMapName.c_str());

        output->ShallowCopy(inputData);
        output->GetPointData()->AddArray(result);

        for (vtkIdType i = 0; i < npts; i++)
            result->SetValue(i, distance[i] - minDistance);
    }
    else
    {
        // TODO
    }

    return 1;
}

void vtkGeodesicDistanceByHeat::computePotential(Eigen::VectorXd &heat)
{
    vtkIdType nCells = inputData->GetNumberOfCells();
    vtkIdType npts = inputData->GetNumberOfPoints();

    // current triangle data 
    double u0, u1, u2; // heat values 
    double rMag; // reciprocal of magnitude
    double eN[9]; // edge normals
    double e[9]; // cotan-weighted edge vectors
    double X[3]; // normalized gradient
    double e0DotX, e1DotX, e2DotX;
    
    vtkSmartPointer<vtkDoubleArray> edgeNormals = vtkDoubleArray::SafeDownCast(inputData->GetCellData()->GetArray(vtkLaplacianPolyData::ArrNameEdgeNormals.c_str()));
    vtkSmartPointer<vtkDoubleArray> weightedEdges = vtkDoubleArray::SafeDownCast(inputData->GetCellData()->GetArray(vtkLaplacianPolyData::ArrNameWeightedEdges.c_str()));

    // add contribution from each face
    for (vtkIdType i = 0; i < nCells; i++)
    {
        edgeNormals->GetTuple(i, eN);
        weightedEdges->GetTuple(i, e);
        vtkCell *curCell = inputData->GetCell(i);
        vtkIdList *cellPoints = curCell->GetPointIds();
        // get heat values at three vertices
        vtkIdType id0 = cellPoints->GetId(0);
        vtkIdType id1 = cellPoints->GetId(1);
        vtkIdType id2 = cellPoints->GetId(2);
        u0 = fabs(heat[id0]);
        u1 = fabs(heat[id1]);
        u2 = fabs(heat[id2]);

        // normalize heat values so that they have roughly unit magnitude 
        rMag = 1.0 / vtkMath::Max(vtkMath::Max(u0, u1), u2);
        if (!isinf(rMag))
        {
            u0 *= rMag;
            u1 *= rMag;
            u2 *= rMag;

            // compute normalized gradient
            X[0] = u0*eN[0] + u1*eN[3] + u2*eN[6]; // x
            X[1] = u0*eN[1] + u1*eN[4] + u2*eN[7]; // y
            X[2] = u0*eN[2] + u1*eN[5] + u2*eN[8]; // z
            vtkMath::Normalize(X);

            // add contribution to divergence
            e0DotX = vtkMath::Dot(&(e[0]), X);
            e1DotX = vtkMath::Dot(&(e[3]), X);
            e2DotX = vtkMath::Dot(&(e[6]), X);

            // ignore values that would result in potential being nan
            double potPotential0 = potential[id0] - (e1DotX - e2DotX); // potential potential :)
            double potPotential1 = potential[id1] - (e2DotX - e0DotX);
            double potPotential2 = potential[id2] - (e0DotX - e1DotX);

            if (isnan(potPotential0) || isnan(potPotential1) || isnan(potPotential2))
                continue;

            potential[id0] = potPotential0;
            potential[id1] = potPotential1;
            potential[id2] = potPotential2;
        }
    }

    // remove mean value so that the potential is in the range of the Laplace operator 
    // compute mean 
    double mean = 0;
    for (vtkIdType i = 0; i < npts; i++)
        mean += potential[i];
    mean /= npts;
    // subtract mean from each entry
    for (vtkIdType i = 0; i < npts; i++)
        potential[i] -= mean;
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
    vtkSmartPointer<vtkBitArray> boundaryVertices = vtkBitArray::SafeDownCast(inputData->GetPointData()->GetArray(vtkLaplacianPolyData::ArrNameBoundaryPoints.c_str()));
    vtkSmartPointer<vtkBitArray> vertexAreas = vtkBitArray::SafeDownCast(inputData->GetPointData()->GetArray(vtkLaplacianPolyData::ArrNamePointAreas.c_str()));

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
