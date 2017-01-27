#ifndef vtkLaplacianPolyData_h
#define vtkLaplacianPolyData_h

/**
* This code is a slightly modified transcription of the ANSI C code provided by Keenan Crane
* on the website: https://www.cs.cmu.edu/~kmcrane/Projects/GeodesicsInHeat/ into a C++ VTK + Eigen filter.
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

#include <vtkSmartPointer.h>
#include <vtkVector.h>
#include <vtkBitArray.h>
#include <vtkPolyData.h>

#include <Eigen/Sparse>


/// <summary>
/// A modification of vtkPolyData that works only with triangle meshes,
/// but is able to compute and store the Laplace-Beltrami operator for the mesh in form of a sparse matrix using Eigen,
/// plus some by-product data relevant for the laplacian computation (cotangent weights of each triangle, edge normals, weighted edge vectors etc.).
/// </summary>
/// <author>Tomas Janak</author>
/// <date>2017</date>
/// <seealso cref="vtkPolyDataAlgorithm" />
class vtkLaplacianPolyData : public vtkPolyData
{
public:
    vtkTypeMacro(vtkLaplacianPolyData, vtkPolyData);
    void PrintSelf(ostream& os, vtkIndent indent);

    static vtkLaplacianPolyData *New();
    
    /// <summary>
    /// Computes the mean length of all edges in the mesh
    /// </summary>
    /// <returns>The mean of lengths of all edges.</returns>
    double ComputeMeanEdgeLength();
    
    /// <summary>
    /// Sets a mesh to use as a templace for this vtkLaplacianPolyData.
    /// The points array will be copied, 1D elements will be ignored, 2D elements will be converted to triangles (the input mesh will remain unchanged).
    /// No cell or point data arrays are copied, only the points and (relevant) cells.
    /// </summary>
    /// <param name="mesh">The geometry to use for this model. If the provided mesh is the same as the one previously used to set up this vtkLaplacianPolyData
    /// and it was not modified since then, this will do nothing - be sure to call Modified() on the mesh if you want the rebuild prior to invoking this method.</param>
    void SetMesh(vtkPolyData *mesh);
    
    /// <summary>
    /// Computes the Laplace-Beltrami operator for this mesh.
    /// This will allways rebuild the current laplacian even if the data (seemingly) did not change.
    /// <seealso cref="GetLaplacian" />
    /// </summary>
    void ComputeLaplacian();
    
    /// <summary>
    /// Gets the laplacian of this mesh. If laplacian was not built yet, this will call the ComputeLaplacian,
    /// however in some cases it will not be able to notice that the data changed (e.g. when you change coordinates of some of the points
    /// by directly callint getPoints()->SetPoint(...) ) -> in such cases it is better to directly call ComputeLaplacian before calling GetLaplacian.
    /// </summary>
    /// <returns>The laplacian of this mesh</returns>
    Eigen::SparseMatrix<double> &GetLaplacian();
    
    /// <summary>
    /// This returns the one-ring neighbors of each vertex together with accumulated cotangent weights for each neighbor entry.
    /// </summary>
    /// <returns>A pointer to vector with a map of neighbors for each points. The key to the map is the neighbor's ID, 
    /// the second value is the sum of cotangent weights of that neighbor across all faces it shares with the given vertex it neighbors with.</returns>
    std::vector<std::map<vtkIdType, double>>& GetNeighborsWithWeights();

    // names of mesh data arrays storing various additional information about the mesh

    // cellData array, 3-dimensional (3 values per tuple), first is the weight for vertex 0 (index in the cell), then 1 then 2.
    static const std::string LPL_POLYD_CotWeights;
    // cellData array, 9-dimensional (9 values per tuple), first 3 are the normal for edge opposite to vertex 0, then opposite to 1 and opposite to 2
    static const std::string LPL_POLYD_EdgeNormals;
    // cellData array, 9-dimensional (9 values per tuple), first 3 are edge opposite to vertex 0, then opposite to 1 and opposite to 2
    static const std::string LPL_POLYD_WeightedEdges;
    // pointData array, 1-dimensional, area associated with that vertex (sum of 1/3 of areas of adjacent triangles)
    static const std::string LPL_POLYD_PointAreas;
    // pointData array, marks 0 if the vertex is not on the boundary and 1 if it is
    static const std::string LPL_POLYD_BoundaryPoints;

protected:
    vtkLaplacianPolyData();
    ~vtkLaplacianPolyData();
        
    /// <summary>
    /// Computes and stores the required mesh data, namely the cotangent weights (0.5 * cot(a), where a is the angle between respective edges),
    /// edge normals and weighted edge vectors (scaled by the cotangent weights of opposing vertices) for each edge pair of each triangle,
    /// and the vertex areas as a sum of one third of the area of each adjacent triangles.
    /// </summary>
    void cacheMeshData();
        
    Eigen::SparseMatrix<double> laplacian;
    bool laplacianBuilt; // boolean flag tracing if the laplacian was built or not, it resets when input data change

    // if setMesh is used, the pointer of the provided vtkPolyData is stored in this variable for future reference to avoid unnecessary re-setting of this vtkLaplacianPolyData
    vtkPolyData *parent;
    unsigned long parentlastMT; // last modification time of the parent (when it was set through SetMesh())

    // contains lists of IDs of neighbor vertices for each vertex + their cotangent weight, summed over each face they share
    std::vector<std::map<vtkIdType, double>> neighborsWithWeights;
};

#endif
