#include "vtkLaplacianPolyData.h"

#include <vtkObjectFactory.h>
#include <vtkCell.h>
#include <vtkMath.h>
#include <vtkDoubleArray.h>
#include <vtkCellData.h>
#include <vtkPointData.h>
#include <vtkSortDataArray.h>
#include <vtkTriangleFilter.h>

vtkStandardNewMacro(vtkLaplacianPolyData);

vtkLaplacianPolyData::vtkLaplacianPolyData()
{
    parent = NULL;
    parentlastMT = 0;
    laplacianBuilt = false;
}

vtkLaplacianPolyData::~vtkLaplacianPolyData()
{
}

const std::string vtkLaplacianPolyData::LPL_POLYD_CotWeights = "lplPolyData_CotWeights";
const std::string vtkLaplacianPolyData::LPL_POLYD_EdgeNormals = "lplPolyData_EdgeNormals";
const std::string vtkLaplacianPolyData::LPL_POLYD_WeightedEdges = "lplPolyData_WeightedEdges";
const std::string vtkLaplacianPolyData::LPL_POLYD_PointAreas = "lplPolyData_PointAreas";
const std::string vtkLaplacianPolyData::LPL_POLYD_BoundaryPoints = "lplPolyData_BoundaryPoints";


double vtkLaplacianPolyData::ComputeMeanEdgeLength()
{
    double p0[3], p1[3], p2[3];
    double e01[3], e12[3], e20[3];
    double meanEdgeLength = 0.;
    vtkPoints *points = this->GetPoints();
    // iterate over faces 
    for (vtkIdType i = 0; i < this->GetNumberOfCells(); i++)
    {
        // get vertex coordinates p0, p1, p2 
        vtkIdList *curCellPoints = this->GetCell(i)->GetPointIds();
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
    meanEdgeLength /= (this->GetNumberOfCells() * 3);

    return meanEdgeLength;
}

void vtkLaplacianPolyData::SetMesh(vtkPolyData *mesh)
{
    if (mesh != parent || mesh->GetMTime() != parentlastMT)
    {
        // copy points
        vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
        points->DeepCopy(mesh->GetPoints());
        
        // triangulate 2D cells
        vtkSmartPointer<vtkTriangleFilter> makeTris = vtkSmartPointer<vtkTriangleFilter>::New();
        makeTris->SetInputData(mesh);
        makeTris->PassLinesOff();
        makeTris->PassVertsOff();
        makeTris->Update();

        // copy the triangles
        vtkPolyData *output = makeTris->GetOutput();
        this->Allocate(output->GetNumberOfCells());
        for (vtkIdType i = 0; i < output->GetNumberOfCells(); i++)
        {
            vtkCell *curCell = output->GetCell(i);
            this->InsertNextCell(curCell->GetCellType(), curCell->GetPointIds());
        }

        laplacianBuilt = false;
        parentlastMT = mesh->GetMTime();
        this->Modified();
    }
}

std::vector<std::map<vtkIdType, double>>& vtkLaplacianPolyData::GetNeighborsWithWeights()
{
    return neighborsWithWeights;
}

Eigen::SparseMatrix<double>& vtkLaplacianPolyData::GetLaplacian()
{
    if (!laplacianBuilt || laplacian.rows() != GetNumberOfPoints())
        ComputeLaplacian();
    return laplacian;
}

void vtkLaplacianPolyData::ComputeLaplacian()
{
    vtkIdType npts = GetNumberOfPoints();

    // build mesh data - weights etc. - needed to fill the matrices
    cacheMeshData();

    // fill nonzero entries
    std::vector<Eigen::Triplet<double>> nonzerosLaplacian;
    int nz = 0;
    vtkSmartPointer<vtkIdList> adjCells = vtkSmartPointer<vtkIdList>::New();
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
                nonzerosLaplacian.push_back(Eigen::Triplet<double>(neighbor.first, i, -neighbor.second));
            }
        }
        // set the diagonal entry (for eigen it does not matter where in the initializer list it is
        nonzerosLaplacian.push_back(Eigen::Triplet<double>(i, i, columnSum)); // !!! Removed regularization term for strict positive definitness - we will see if it's required for eigen
    }
    // finally set the matrices
    laplacian.resize(npts, npts);
    laplacian.setFromTriplets(nonzerosLaplacian.begin(), nonzerosLaplacian.end());

    laplacianBuilt = true;
}


void vtkLaplacianPolyData::cacheMeshData()
{
    vtkIdType nCells = GetNumberOfCells();
    vtkIdType npts = GetNumberOfPoints();

    vtkSmartPointer<vtkDoubleArray> edgeNormals = vtkSmartPointer<vtkDoubleArray>::New();
    edgeNormals->SetNumberOfComponents(9);
    edgeNormals->SetNumberOfTuples(nCells);
    edgeNormals->SetName(LPL_POLYD_EdgeNormals.c_str());
    GetCellData()->AddArray(edgeNormals);

    vtkSmartPointer<vtkDoubleArray> weightedEdges = vtkSmartPointer<vtkDoubleArray>::New();
    weightedEdges->SetNumberOfComponents(9);
    weightedEdges->SetNumberOfTuples(nCells);
    weightedEdges->SetName(LPL_POLYD_WeightedEdges.c_str());
    GetCellData()->AddArray(weightedEdges);

    vtkSmartPointer<vtkDoubleArray> cotWeights = vtkSmartPointer<vtkDoubleArray>::New();
    cotWeights->SetNumberOfComponents(3);
    cotWeights->SetNumberOfTuples(nCells);
    cotWeights->SetName(LPL_POLYD_CotWeights.c_str());
    GetCellData()->AddArray(cotWeights);

    vtkSmartPointer<vtkDoubleArray> vertexAreas = vtkSmartPointer<vtkDoubleArray>::New();
    vertexAreas->SetNumberOfComponents(1);
    vertexAreas->SetNumberOfTuples(npts);
    vertexAreas->FillComponent(0, 0); // initialize areas to zero for all vertices
    vertexAreas->SetName(LPL_POLYD_PointAreas.c_str());
    GetPointData()->AddArray(vertexAreas);

    std::vector<vtkSmartPointer<vtkIdList>> duplVertexNeighbors;
    duplVertexNeighbors.resize(npts);
    for (int i = 0; i < npts; i++)
        duplVertexNeighbors[i] = vtkSmartPointer<vtkIdList>::New();

    double p[3][3];
    double e[9], eN[9], N[9], w[3], u[3], v[3];
    vtkPoints *points = GetPoints();
    for (vtkIdType i = 0; i < nCells; i++)
    {
        // get vertex coordinates 
        vtkIdList *curCellPoints = GetCell(i)->GetPointIds();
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
        duplVertexNeighbors[id0]->InsertNextId(id1);
        duplVertexNeighbors[id0]->InsertNextId(id2);
        duplVertexNeighbors[id1]->InsertNextId(id0);
        duplVertexNeighbors[id1]->InsertNextId(id2);
        duplVertexNeighbors[id2]->InsertNextId(id0);
        duplVertexNeighbors[id2]->InsertNextId(id1);
    }

    // make neighbors list unique and mark boundary neighbors
    neighborsWithWeights.resize(npts);

    vtkSmartPointer<vtkBitArray> boundaryVertices = vtkSmartPointer<vtkBitArray>::New();
    boundaryVertices->SetNumberOfComponents(1);
    boundaryVertices->SetNumberOfTuples(npts);
    boundaryVertices->SetName(LPL_POLYD_BoundaryPoints.c_str());
    GetPointData()->AddArray(boundaryVertices);

    boundaryVertices->FillComponent(0, 1); // at the beggining, set all as boundary
    for (vtkIdType i = 0; i < npts; i++)
    {
        if (duplVertexNeighbors[i]->GetNumberOfIds() == 0)
            continue;
        vtkSortDataArray::Sort(duplVertexNeighbors[i]);
        vtkIdType neiID = duplVertexNeighbors[i]->GetId(0);
        neighborsWithWeights[i][neiID] = 0; // set the weight to 0 for now - compute it later
        vtkIdType lastId = neiID; // use the last ID and the fact that it is sorted to know if we encountered the same ID twice or not
        int isBoundary = 0;
        for (vtkIdType j = 1; j < duplVertexNeighbors[i]->GetNumberOfIds(); j++)
        {
            neiID = duplVertexNeighbors[i]->GetId(j);
            if (neiID != lastId) // if this is different then previous one, it is a new unique neighbor -> add it
            {
                neighborsWithWeights[i][neiID] = 0;
                // the next one must be the same, if it is not -> this is the only time this neighbor was met -> this (i-th) vertex is on the boundary
                if (j == duplVertexNeighbors[i]->GetNumberOfIds() - 1 || duplVertexNeighbors[i]->GetId(j + 1) != neiID)
                    isBoundary = 1;
                lastId = neiID;
            }
        }
        boundaryVertices->SetValue(i, isBoundary);
    }

    // store sum of weights of each neighbor vertex across faces that it shares with the current vertex
    BuildLinks();
    vtkSmartPointer<vtkIdList> adjCells = vtkSmartPointer<vtkIdList>::New();
    for (vtkIdType i = 0; i < npts; i++)
    {
        GetPointCells(i, adjCells);
        for (vtkIdType j = 0; j < adjCells->GetNumberOfIds(); j++) // for each adjacent cell to vertex i
        {
            vtkIdType cellID = adjCells->GetId(j);
            vtkIdList* cellPoints = GetCell(cellID)->GetPointIds();
            for (vtkIdType k = 0; k < cellPoints->GetNumberOfIds(); k++) // for each vertex of that cell
            {
                vtkIdType neiID = cellPoints->GetId(k);
                if (neiID != i) // if it's not the current vertex -> it is neighbor -> add the contribution
                    neighborsWithWeights[i][neiID] += cotWeights->GetTuple(cellID)[k];
            }
        }
    }
}


void vtkLaplacianPolyData::PrintSelf(ostream& os, vtkIndent indent)
{
    this->Superclass::PrintSelf(os, indent);
}
