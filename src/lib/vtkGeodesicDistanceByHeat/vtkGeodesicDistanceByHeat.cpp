#include "vtkGeodesicDistanceByHeat.h"

#include <vtkObjectFactory.h>
#include <vtkCell.h>
#include <vtkMath.h>
#include <vtkDoubleArray.h>
#include <vtkCellData.h>
#include <vtkSortDataArray.h>

vtkStandardNewMacro(vtkGeodesicDistanceByHeat);

vtkGeodesicDistanceByHeat::vtkGeodesicDistanceByHeat()
{
    this->SetNumberOfInputPorts(1);
    this->SetNumberOfOutputPorts(1);
    TimeStep = -1;
    dt = -1;
    BoundaryConditions = 0;
    lastUsedBC = nan("");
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
    if (lastUsedBC == nan("") || !matricesBuilt
        || inputLastMTime != input->GetMTime() || lastUsedBC != BoundaryConditions) // if the input changed since last time or the matrices have not been built yet
    {
        input->BuildLinks(); // to be able to get cells adjacent to point
        buildMatrices(input);
    }
    inputLastMTime = input->GetMTime(); // note the MTime of the input to know if time step and matrices need to be updated in case of future querries
    lastUsedBC = BoundaryConditions;

    // 2.b initialize
    distance.fill(0);
    potential.fill(0);
    isSource.fill(0);

    // 3. solve 

    // 4. write output

    output->ShallowCopy(input);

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
    // allocate space only for solutions that will be actually computed
    if (BoundaryConditions < 1)
        heatNeumann.resize(npts);
    if (BoundaryConditions > 0)
        heatDirichlet.resize(npts);

    // build mesh data - weights etc. - needed to fill the matrices
    cacheMeshData(input);

    // fill nonzero entries
    std::vector<Eigen::Triplet<double>> nonzerosLaplacian;
    std::vector<Eigen::Triplet<double>> nonzerosNeumann;
    std::vector<Eigen::Triplet<double>> nonzerosDirichlet;
    int nz = 0;
    vtkSmartPointer<vtkIdList> adjCells = vtkSmartPointer<vtkIdList>::New();
    for (vtkIdType i = 0; i < npts; i++)
    {
        // get the (duplicated) neighbors of this vertex
        vtkSmartPointer<vtkIdList> neighbors = vertexNeighbors[i];

        // get sum of neighbors' weights
        double columnSum = 0;
        // array to store sum of weights of each neighbor vertex across faces that it shares with the current vertex
        vtkSmartPointer<vtkDoubleArray> neighborContribution = vtkSmartPointer<vtkDoubleArray>::New();
        neighborContribution->SetNumberOfComponents(1);
        neighborContribution->SetNumberOfTuples(neighbors->GetNumberOfIds());
        neighborContribution->FillComponent(0, 0);// start with 0 weight, then append to this
        input->GetPointCells(i, adjCells);
        for (vtkIdType j = 0; j < adjCells->GetNumberOfIds(); j++) // for each adjacent cell to vertex i
        {
            vtkIdType cellID = adjCells->GetId(j);
            vtkIdList* cellPoints = input->GetCell(cellID)->GetPointIds();
            for (vtkIdType k = 0; k < cellPoints->GetNumberOfIds(); k++) // for each vertex of that cell
            {
                vtkIdType neiID = cellPoints->GetId(k);
                if (neiID != i) // if it's not the current vertex -> it is neighbor -> add the contribution
                    neighborContribution->SetValue(neiID, neighborContribution->GetValue(neiID) + cotWeights->GetTuple(cellID)[k]); 
            }
        }
        for (vtkIdType j = 0; j < neighborContribution->GetNumberOfTuples(); j++)
            columnSum += neighborContribution->GetValue(j);
        
        // set off-diagonal entries below the diagonal (we are filling per-column -> filling column i, row currentNeighbor)
        for (vtkIdType j = 0; j < neighbors->GetNumberOfIds(); j++)
        {
            vtkIdType currentNeighbor = neighbors->GetId(j); // index of the j-th neighbor

            if (currentNeighbor > i) // fill only rows below the diagonal - the matrices are symetric
            {
                // !!!!!! Potential issue with neighbor contribution - the original code fills it with weights that to me look like they belong to the other neighbor
                // i.e. for neighbors of vertex f[0], it assigns weight w[2] to vertex f[1] and for f[2] assigns weight w[1], which seems to be incorrect with regards
                // to how the weight array is constructed, but probably does not have a big impact on "nice" meshes (with evenly sized triangles)
                // ...or maybe I am wrong, in that case, the code above that generates the neighborContribution has to be changed 
                nonzerosLaplacian.push_back(Eigen::Triplet<double>(currentNeighbor, i, -neighborContribution->GetValue(currentNeighbor)));

                // prepare neumann and dirichlet soutions only as necessarry
                if (BoundaryConditions < 1) 
                    nonzerosNeumann.push_back(Eigen::Triplet<double>(currentNeighbor, i, -neighborContribution->GetValue(currentNeighbor) * dt));
                if (BoundaryConditions > 0)
                {
                    if (boundaryVertices->GetValue(i) || boundaryVertices->GetValue(currentNeighbor))
                    {
                        // set off-diagonals to zero so that we retain
                        // the same sparsity pattern as other matrices
                        nonzerosDirichlet.push_back(Eigen::Triplet<double>(currentNeighbor, i, 0));
                    }
                    else
                        nonzerosNeumann.push_back(Eigen::Triplet<double>(currentNeighbor, i, -neighborContribution->GetValue(currentNeighbor) * dt));
                }
            }
        }
        // set the diagonal entry (for eigen it does not matter where in the initializer list it is
        nonzerosLaplacian.push_back(Eigen::Triplet<double>(i, i, columnSum)); // !!! Removed regularization term for strict positive definitness - we will see if it's required for eigen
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
    laplacian.resize(npts, npts);
    laplacian.setFromTriplets(nonzerosLaplacian.begin(), nonzerosLaplacian.end());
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

    //TODO hmTriDistanceFactorMatrices(distance);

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
    std::vector<vtkSmartPointer<vtkIdList>> duplVertexNeighbors;
    duplVertexNeighbors.resize(input->GetNumberOfPoints());
    for (int i = 0; i < duplVertexNeighbors.size(); i++)
        duplVertexNeighbors[i] = vtkSmartPointer<vtkIdList>::New();

    double p[3][3];
    double e[9], eN[9], N[9], w[3], u[3], v[3];
    vtkPoints *points = input->GetPoints();
    for (vtkIdType i = 0; i < input->GetNumberOfCells(); i++)
    {
        // get vertex coordinates 
        vtkIdList *curCellPoints = input->GetCell(i)->GetPointIds();
        int id0 = curCellPoints->GetId(0);
        int id1 = curCellPoints->GetId(1);
        int id2 = curCellPoints->GetId(2);
        points->GetPoint(id0, p[0]);
        points->GetPoint(id1, p[1]);
        points->GetPoint(id2, p[2]);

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
        vertexAreas->SetValue(id0, area + vertexAreas->GetValue(id0));
        vertexAreas->SetValue(id1, area + vertexAreas->GetValue(id1));
        vertexAreas->SetValue(id2, area + vertexAreas->GetValue(id2));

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

        // to each vertex, add the other two as neighbors. they will be duplicated (for each face they share), but that is later use to find out which are boundary
        vertexNeighbors[id0]->InsertNextId(id1);
        vertexNeighbors[id0]->InsertNextId(id2);
        vertexNeighbors[id1]->InsertNextId(id0);
        vertexNeighbors[id1]->InsertNextId(id2);
        vertexNeighbors[id2]->InsertNextId(id0);
        vertexNeighbors[id2]->InsertNextId(id1);
    }

    // make neighbors list unique and mark boundary neighbors
    vertexNeighbors.resize(input->GetNumberOfPoints());

    boundaryVertices = vtkSmartPointer<vtkBitArray>::New();
    boundaryVertices->SetNumberOfComponents(1);
    boundaryVertices->SetNumberOfTuples(input->GetNumberOfPoints());
    boundaryVertices->FillComponent(0, 1); // at the beggining, set all as boundary
    for (vtkIdType i = 0; i < input->GetNumberOfPoints(); i++)
    {
        vertexNeighbors[i] = vtkSmartPointer<vtkIdList>::New();
        for (vtkIdType j = 0; j < duplVertexNeighbors[i]->GetNumberOfIds(); j++)
        {
            vtkIdType neiID = duplVertexNeighbors[i]->GetId(j);
            if (vertexNeighbors[i]->IsId(neiID))
                boundaryVertices->SetValue(neiID, 0);
            else
                vertexNeighbors[i]->InsertNextId(neiID);
        }
        vtkSortDataArray::Sort(vertexNeighbors[i]);
    }
}


void vtkGeodesicDistanceByHeat::PrintSelf(ostream& os, vtkIndent indent)
{
    this->Superclass::PrintSelf(os, indent);
}
