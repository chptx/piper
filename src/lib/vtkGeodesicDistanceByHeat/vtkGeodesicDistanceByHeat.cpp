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
    ComputeOnlySubset = false;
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
    output->ShallowCopy(inputData);

    // 3. solve 
    // set up structures for writing the results
    if (ComputeForSource) // setup the one vector
    {
        Eigen::VectorXd isSource(npts);
        isSource.fill(0);
        // setup the source array - 1 for source nodes, 0 for the rest
        for (vtkIdType i = 0; i < SourcePoints->GetNumberOfIds(); i++)
        {
            vtkIdType id = SourcePoints->GetId(i);
            if (id <= npts) // to make sure it doesn't crash on wrong input, ignore wrong IDs
                isSource[id] = 1;
        }
        // get the solution
        Eigen::VectorXd distance = solve(isSource);
        // 4. write output
        double minDistance = distance.minCoeff(); // the minimum value of distance - to be subtracted from the results
        vtkSmartPointer<vtkDoubleArray> result = vtkSmartPointer<vtkDoubleArray>::New();
        result->SetNumberOfComponents(1);
        result->SetNumberOfTuples(npts);
        result->SetName(heatDistanceMapName.c_str());

        for (vtkIdType i = 0; i < npts; i++)
            result->SetValue(i, distance[i] - minDistance);

        output->GetPointData()->AddArray(result);
    }
    else // prepare matrix for all the distance fields
    {
        vtkSmartPointer<vtkBitArray> isCtrlPoint = vtkBitArray::SafeDownCast(input->GetPointData()->GetArray(_GEODESIC_CHOSENPOINTS));
        if (ComputeOnlySubset && isCtrlPoint != NULL) // use only the specified points if that was requested
        {
            std::vector<vtkIdType> chosenIDs;
            for (vtkIdType i = 0; i < isCtrlPoint->GetNumberOfTuples(); i++)
            {
                if (isCtrlPoint->GetValue(i))
                    chosenIDs.push_back(i);
            }
            int nptsChosen = chosenIDs.size();
            DistanceMatrix = std::make_shared<Eigen::MatrixXd>(nptsChosen, nptsChosen);

            #pragma omp parallel for
            for (vtkIdType i = 0; i < nptsChosen; i++) // for each node
            {
                Eigen::VectorXd isSource(npts);
                isSource.fill(0);
                isSource[chosenIDs[i]] = 1; // set that node as source

                // get the solution
                Eigen::VectorXd distance = solve(isSource);
                double sourceEnergy = distance[chosenIDs[i]];
                // 4. write output - fill the solution into the matrix
                for (vtkIdType j = 0; j < nptsChosen; j++)
                    (*DistanceMatrix)(i, j) = abs(distance[chosenIDs[j]] - sourceEnergy);// we want 0 in the source and increasing with distance to source
            }
        }
        else
        {
            DistanceMatrix = std::make_shared<Eigen::MatrixXd>(npts, npts);
            #pragma omp parallel for
            for (vtkIdType i = 0; i < npts; i++) // for each node
            {
                Eigen::VectorXd isSource(npts);
                isSource.fill(0);
                isSource[i] = 1; // set that node as source

                // get the solution
                Eigen::VectorXd distance = solve(isSource);
                double sourceEnergy = distance[i];
                // 4. write output - fill the solution into the matrix
                for (vtkIdType j = 0; j < npts; j++)
                    (*DistanceMatrix)(i, j) = abs(distance[j] - sourceEnergy); // we want 0 in the source and increasing with distance to source
            }
        }
    }
    return 1;
}

Eigen::VectorXd vtkGeodesicDistanceByHeat::solve(Eigen::VectorXd& isSource)
{
    vtkIdType npts = inputData->GetNumberOfPoints();
    vtkIdType nCells = inputData->GetNumberOfCells();
    Eigen::VectorXd potential(npts);
    potential.fill(0);
    Eigen::VectorXd heatNeumann;
    Eigen::VectorXd heatDirichlet;
    // allocate space only for solutions that will be actually computed
    if (BoundaryConditions < 1)
        heatNeumann.resize(npts);
    if (BoundaryConditions > 0)
        heatDirichlet.resize(npts);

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
    Eigen::VectorXd &heat = (BoundaryConditions == 0 ? heatNeumann : heatDirichlet);
    // current triangle data 
    double u0, u1, u2; // heat values 
    double rMag; // reciprocal of magnitude
    double eN[9]; // edge normals
    double e[9]; // cotan-weighted edge vectors
    double X[3]; // normalized gradient
    double e0DotX, e1DotX, e2DotX;

    vtkSmartPointer<vtkDoubleArray> edgeNormals = vtkDoubleArray::SafeDownCast(inputData->GetCellData()->GetArray(vtkLaplacianPolyData::ArrNameEdgeNormals.c_str()));
    vtkSmartPointer<vtkDoubleArray> weightedEdges = vtkDoubleArray::SafeDownCast(inputData->GetCellData()->GetArray(vtkLaplacianPolyData::ArrNameWeightedEdges.c_str()));

    vtkIdType cellNpts; //not really used, we know it's 3
    vtkIdType *cellPoints;
    // add contribution from each face
    for (vtkIdType i = 0; i < nCells; i++)
    {
        edgeNormals->GetTuple(i, eN);
        weightedEdges->GetTuple(i, e);
        inputData->GetCellPoints(i, cellNpts, cellPoints);
        // get heat values at three vertices
        vtkIdType id0 = cellPoints[0];
        vtkIdType id1 = cellPoints[1];
        vtkIdType id2 = cellPoints[2];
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

    // 3.c - solve Poisson equation
    return choleskyLaplacian.solve(potential);
}


void vtkGeodesicDistanceByHeat::buildMatrices()
{
    vtkIdType npts = inputData->GetNumberOfPoints();

    // build mesh data - weights etc. - needed to fill the matrices
    inputData->ComputeLaplacian();
    // get the required mesh data
    std::vector<std::map<vtkIdType, double>>& neighborsWithWeights = inputData->GetNeighborsWithWeights();
    vtkSmartPointer<vtkBitArray> boundaryVertices = vtkBitArray::SafeDownCast(inputData->GetPointData()->GetArray(vtkLaplacianPolyData::ArrNameBoundaryPoints.c_str()));
    vtkSmartPointer<vtkDoubleArray> vertexAreas = vtkDoubleArray::SafeDownCast(inputData->GetPointData()->GetArray(vtkLaplacianPolyData::ArrNamePointAreas.c_str()));

    // fill nonzero entries
    std::vector<Eigen::Triplet<double>> nonzerosNeumann;
    std::vector<Eigen::Triplet<double>> nonzerosDirichlet;
    int nz = 0;
    for (vtkIdType i = 0; i < npts; i++)
    {
        // get the (duplicated) neighbors of this vertex
        std::map<vtkIdType, double> neighbors = neighborsWithWeights[i];

        // get sum of neighbors' weights
        double columnSum = vtkLaplacianPolyData::regularizationTerm;

        for (auto neighbor : neighbors)
            columnSum += neighbor.second;
        
        // set off-diagonal entries below the diagonal (we are filling per-column -> filling column i, row currentNeighbor)
        for (auto neighbor : neighbors)
        {
            if (neighbor.first > i) // fill only rows below the diagonal - the matrices are symetric
            {
                if (BoundaryConditions < 1) 
                    nonzerosNeumann.push_back(Eigen::Triplet<double>(neighbor.first, i, -neighbor.second * dt));
                if (BoundaryConditions > 0)
                {
                    if (boundaryVertices->GetValue(i) || boundaryVertices->GetValue(neighbor.first))
                        // set off-diagonals to zero so that we retain the same sparsity pattern as other matrices
                        nonzerosDirichlet.push_back(Eigen::Triplet<double>(neighbor.first, i, 0));
                    else
                        nonzerosDirichlet.push_back(Eigen::Triplet<double>(neighbor.first, i, -neighbor.second * dt));
                }
            }
        }
        // set the diagonal entry (for eigen it does not matter where in the initializer list it is)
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
    if(BoundaryConditions < 1) // partial Neumann
    {
        choleskyNeumann.analyzePattern(heatFlowNeumann); // how to just copy the pattern created from laplacian?
        choleskyNeumann.factorize(heatFlowNeumann); 
    }
    if(BoundaryConditions > 0) // partial Dirichlet
    {
        choleskyDirichlet.analyzePattern(heatFlowDirichlet);
        choleskyDirichlet.factorize(heatFlowDirichlet);
    }
    matricesBuilt = true;
}

void vtkGeodesicDistanceByHeat::PrintSelf(ostream& os, vtkIndent indent)
{
    this->Superclass::PrintSelf(os, indent);
    if (DistanceMatrix != NULL)
    {
        int nonzero = 0;
        int posi = 0;
        int tri = 0;
        int asymm = 0;
        for (vtkIdType i = 0; i < DistanceMatrix->rows(); i++) // for each node
        {
            for (vtkIdType j = 0; j < DistanceMatrix->cols(); j++)
            {
                double testDist = (*DistanceMatrix)(i, j);
                if (testDist != (*DistanceMatrix)(j, i))
                    asymm++;
                if (i == j && testDist != 0)
                    nonzero++;
                else if (i != j && testDist <= 0)
                    posi++;
                if (DistanceMatrix->cols() < 200) // to be able to finish this within some reasonable time - it's a n^3 algorithm...
                {
                    for (vtkIdType k = 0; k < DistanceMatrix->cols(); k++)
                    {
                        if (k != i && k != j)
                        {
                            if (testDist >((*DistanceMatrix)(i, k) + (*DistanceMatrix)(k, j)))
                                tri++;
                        }
                    }
                }
            }
        }
        os << "Distance metric check:" << std::endl
            << "# of points with non-zero distance to themselves: " << nonzero << std::endl
            << "# of non-positive distances (for distinct points): " << posi << std::endl
            << "# of assymetric distances: " << asymm << std::endl;
        if (DistanceMatrix->cols() < 300)
            os << "# of triangle inequality violations: " << tri << std::endl;
        else
            os << "# of triangle inequality violations was not checked - the number of points is too high, it would take long."<< std::endl;
    }
}
