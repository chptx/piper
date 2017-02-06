#ifndef vtkGeodesicDistanceByHeat_h
#define vtkGeodesicDistanceByHeat_h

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

#include "vtkLaplacianPolyData.h"

#include <vtkPolyDataAlgorithm.h>

#include <memory>


#define _GEODESIC_CHOSENPOINTS "_geodesic_chosenpoints" // name of the pointdata vtkBitArray that marks for which point to compute the distance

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
    /// <param name="_arg">The time step. Must be a positive number, 
    /// otherwise will be ignored and time step will be estimated by mean edge length.</param>
    vtkSetMacro(TimeStep, double);
    vtkGetMacro(TimeStep, double);
    
    /// <summary>
    /// Uses the square of mean edge length as the time step. This is the default behaviour - 
    /// you don't need to call this unless you have previously called SetTimeStep and want to go back to the default.
    /// </summary>
    void UseMeanEdgeLengthForTimeStep();

    /// <summary>
    /// Sets the boundary conditions for the heat equation.
    /// </summary>
    /// <param name="_arg">The boundary condition. bc = 0 -> pure Neumann, 1 > bc > 0 -> Dirichlet/Neumann interpolated, bc > 1 -> pure Dirichlet. Default 0.</param>
    vtkSetMacro(BoundaryConditions, double);
    vtkGetMacro(BoundaryConditions, double);
    
    /// <summary>
    /// Sets the list of point IDs to be used as sources for the distance computations, i.e. for them distance = 0;
    /// Typically will contain only a single node to get the distance field for it.
    /// !!! Call SetComputeForSource(true) to use these points, otherwise they will be ignored and distance fields for all singular points will be computed.
    /// </summary>
    /// <param name="_arg">List of IDs to the input mesh. The pointer itself is stored - if you modify it after setting it here,
    /// the modification will be taken into account.</param>
    /// <seealso cref="SetComputeForSource" />
    vtkSetMacro(SourcePoints, vtkIdList *);
    vtkGetMacro(SourcePoints, vtkIdList *);
    
    /// <summary>
    /// Specifies the mode of the filter. Default is false - computes distance fields for all points.
    /// Result in the ComputeForSource mode is a single distance field,
    /// stored as pointData named using the vtkGeodesicDistanceByHeat::heatDistanceMapName of the output mesh, 
    /// that is equal to zero for the source points and grows with geodesic distance from them.
    /// For the global mode, result is a nptsXnpts symmetric matrix that in i-th row and j-th column 
    /// contains the geodesic distance of the point i to the point j, obtainable through GetDistanceMatrix().
    /// </summary>
    /// <param name="_arg">If set to true, only one distance field will be computed,
    /// using the points set through SetSourcePoints as sources.
    /// If set to false, distance fields for all points as singular sources will be computed.</param>
    /// <seealso cref="SetSourcePoints" />
    vtkSetMacro(ComputeForSource, bool);
    vtkGetMacro(ComputeForSource, bool);

    /// <summary>
    /// Specifies the mode of the filter. Default is false - computes distance fields for all points.
    /// In the ComputeOnlySubset mode, distance is computed for each point to each other point,
    /// but only among the points marked in the _GEODESIC_CHOSENPOINTS pointData array (vtkBitArray, 0 for not marked, 1 for marked).
    /// IF THIS ARRAY IS NOT PRESENT IN THE INPUT POLYDATA, THIS OPTION WILL BE IGNORED.
    /// The result is then a nptsXnpts symmetric matrix that in i-th row and j-th column 
    /// contains the geodesic distance of the point i to the point j, obtainable through GetDistanceMatrix(). *
    /// In this case, npts is only the number of marked points. All the mesh points are used to compute the heat distribution,
    /// but the distance is computed only for the marked points.
    /// </summary>
    /// <param name="_arg">If set to true, only the marked points will be taken into account when computing distances.
    /// ComputeForSource must be false, otherwise this option will be ignored.</param>
    /// <seealso cref="SetComputeForSource" />
    vtkSetMacro(ComputeOnlySubset, bool);
    vtkGetMacro(ComputeOnlySubset, bool);
    
    /// <summary>
    /// Gets the distance matrix. Use SetComputeForSource(false) (the default) to turn on computation of this matrix.
    /// </summary>
    /// <returns>The matrix containing the distances from point i to point j on index (i,j) for each points of the input mesh.</returns>
    /// <seealso cref="SetComputeForSource" />
    vtkGetMacro(DistanceMatrix, std::shared_ptr<Eigen::MatrixXd>);
    
    static const std::string heatDistanceMapName;
protected:
    vtkGeodesicDistanceByHeat();
    ~vtkGeodesicDistanceByHeat();
    
    /// <summary>
    /// Builds the laplacian of the input mesh; allocates and initializes matrices for storing the results of heat computation.
    /// </summary>
    void buildMatrices();
    
    /// <summary>
    /// Solves the built system - computes the heat, then potential and finally the distance. Make sure builtMatrices was called before.
    /// </summary>
    /// <param name="isSource">Vector containing 1 for source point(s) and 0 for all other points.</param>
    /// <returns>The distance from source(s) for each point.</returns>
    Eigen::VectorXd solve(Eigen::VectorXd& isSource);
        
    virtual int RequestData(vtkInformation *, vtkInformationVector **, vtkInformationVector *);
    
    bool ComputeForSource; // defines the mode of the filter - either compute the distance only for points set through SetSourcePoints, or if false for all pairs of points
    bool ComputeOnlySubset; // defines the mode of the filter - computes the distances only for points marked in the _GEODESIC_CHOSENPOINTS array
    vtkIdList *SourcePoints;

    double TimeStep; // time step to set to override estimation
    double dt; // time step actually used in the last update call
    unsigned long inputLastMTime; // the modification time of the input when it was used to compute the time step - to know whether it needs to be recomputed or not

    double BoundaryConditions;
    double lastUsedBC; // boundary conditions that were used in the last run - if they changed, the matrices have to be recomputed

    bool matricesBuilt;

    Eigen::SparseMatrix<double> heatFlowDirichlet;
    Eigen::SparseMatrix<double> heatFlowNeumann;

    // factors if the matrices
    Eigen::SimplicialLLT<Eigen::SparseMatrix<double>> choleskyLaplacian;
    Eigen::SimplicialLLT<Eigen::SparseMatrix<double>> choleskyNeumann;
    Eigen::SimplicialLLT<Eigen::SparseMatrix<double>> choleskyDirichlet;

    vtkSmartPointer<vtkLaplacianPolyData> inputData; // input data transformed to vtkLaplacianPolyData
    std::shared_ptr<Eigen::MatrixXd> DistanceMatrix;
};

#endif
