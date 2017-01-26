#ifndef vtkGeodesicDistanceByHeat_h
#define vtkGeodesicDistanceByHeat_h

/**
* This code is a slightly modified transcription of the ANSI C code provided by Keenan Crane
* on the website: https://www.cs.cmu.edu/~kmcrane/Projects/GeodesicsInHeat/ into a C++ VTK filter.
* The following is a licence statement by the author which, by its article 1, extends to this source code as well:
*
* Copyright 2012 Keenan Crane. All rights reserved.
*
* Redistribution and use in source and binary forms, with or without modification,
* are permitted provided that the following conditions are met:
*
* 1. Redistributions of source code must retain the above copyright notice, this
*    list of conditions and the following disclaimer.
* 2. Redistributions in binary form must reproduce the above copyright notice,
*    this list of conditions and the following disclaimer in the documentation
*    and/or other materials provided with the distribution.
*
* THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR IMPLIED
* WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
* MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
* SHALL THE FREEBSD PROJECT OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
* INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
* LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
* PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
* LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
* OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
* ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*
* The views and conclusions contained in the software and documentation are those
* of the author and should not be interpreted as representing official policies,
* either expressed or implied, of any other person or institution.
*
*/

#include <vtkPolyDataAlgorithm.h>
#include <vtkSmartPointer.h>
#include <vtkVector.h>
#include <vtkBitArray.h>

#include <Eigen/Sparse>


/// <summary>
/// A vtkPolyData filter that computes the "geodesic distance by heat" for the input mesh's vertices according to:
/// Geodesics in Heat: A New Approach to Computing Distance Based on Heat Flow
/// by Keenan Crane and Clarisse Weischedel and Max Wardetzky
/// published in ACM Transactions on Graphics 32, issue 5, 2013.
/// </summary>
/// <author>Tomas Janak</author>
/// <date>2017</date>
/// <seealso cref="vtkPolyDataAlgorithm" />
class vtkGeodesicDistanceByHeat : public vtkPolyDataAlgorithm
{
public:
    vtkTypeMacro(vtkGeodesicDistanceByHeat, vtkPolyDataAlgorithm);
    void PrintSelf(ostream& os, vtkIndent indent);

    static vtkGeodesicDistanceByHeat *New();
    
    /// <summary>
    /// Sets the time step to a specified value.
    /// It is recommended to NOT set this - if not set, it will computed automatically as the square of mean edge length of the input.
    /// </summary>
    /// <param name="_arg">The time step. Must be a positive number, otherwise will be ignored and time step will be estimated.</param>
    vtkSetMacro(TimeStep, double);

    /// <summary>
    /// Sets the boundary conditions for the heat equation.
    /// </summary>
    /// <param name="_arg">The boundary condition. bc = 0 -> pure Neumann, 1 > bc > 0 -> Dirichlet/Neumann interpolated, bc > 1 -> pure Dirichlet. Default 0.</param>
    vtkSetMacro(BoundaryConditions, double);
    
protected:
    vtkGeodesicDistanceByHeat();
    ~vtkGeodesicDistanceByHeat();

    /// <summary>
    /// Estimates the length of the time step as a square of mean edge length of the input mesh.
    /// </summary>
    /// <param name="input">The input data.</param>
    void estimateTimeMeanEdgeLength(vtkPolyData *input);

    /// <summary>
    /// Builds the laplacian of the input mesh; allocates and initializes matrices for storing the results of heat computation.
    /// </summary>
    /// <param name="input">The input data.</param>
    void buildMatrices(vtkPolyData *input);
        
    /// <summary>
    /// Computes and stores the required mesh data, namely the cotangent weights (0.5 * cot(a), where a is the angle between respective edges),
    /// edge normals and weighted edge vectors (scaled by the cotangent weights of opposing vertices) for each edge pair of each triangle,
    /// and the vertex areas as a sum of one third of the area of each adjacent triangles.
    /// </summary>
    /// <param name="input">The input, must be only triangles.</param>
    void cacheMeshData(vtkPolyData *input);

    virtual int RequestData(vtkInformation *, vtkInformationVector **, vtkInformationVector *);
    
    double TimeStep; // time step to set to override estimation
    double dt; // time step actually used in the last update call
    unsigned long inputLastMTime; // the modification time of the input when it was used to compute the time step - to know whether it needs to be recomputed or not

    double BoundaryConditions;
    double lastUsedBC; // boundary conditions that were used in the last run - if they changed, the matrices have to be recomputed

    bool matricesBuilt;

    Eigen::VectorXd distance;
    Eigen::VectorXd potential;
    Eigen::VectorXd isSource;
    Eigen::VectorXd heatNeumann;
    Eigen::VectorXd heatDirichlet;

    Eigen::SparseMatrix<double> heatFlowDirichlet;
    Eigen::SparseMatrix<double> heatFlowNeumann;
    Eigen::SparseMatrix<double> laplacian;

    // pre-processed mesh data 
    // these arrays are stored outside the mesh in order not to pollute the input mesh (and to avoid creating a copy of it),
    // but effectively are cellData/pointData arrays of the input

    // cellData array, 3-dimensional (3 values per tuple), first is the weight for vertex 0 (index in the cell), then 1 then 2.
    vtkSmartPointer<vtkDoubleArray> cotWeights;
    // cellData array, 9-dimensional (9 values per tuple), first 3 are the normal for edge opposite to vertex 0, then opposite to 1 and opposite to 2
    vtkSmartPointer<vtkDoubleArray> edgeNormals; 
    // cellData array, 9-dimensional (9 values per tuple), first 3 are edge opposite to vertex 0, then opposite to 1 and opposite to 2
    vtkSmartPointer<vtkDoubleArray> weightedEdges;
    // pointData array, 1-dimensional, area associated with that vertex (sum of 1/3 of areas of adjacent triangles)
    vtkSmartPointer<vtkDoubleArray> vertexAreas;
    // pointData array, contains lists of IDs of neighbor vertices for each vertex for each face they share, i.e. the entries can be duplicated
    std::vector<vtkSmartPointer<vtkIdList>> vertexNeighbors;
    // pointData array, marks 0 if the vertex is not on the boundary and 1 if it is
    vtkSmartPointer<vtkBitArray> boundaryVertices;
};

#endif
