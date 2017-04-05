#ifndef vtkSurfaceDistance_h
#define vtkSurfaceDistance_h

/**
* Part of this (computation of geodesic distance by heat) code is a slightly modified transcription of the ANSI C code provided by Keenan Crane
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

enum SurfaceDistance { GeodesicByHeat, Biharmonic };

/// <summary>
/// A vtkPolyData filter that computes a surface distance (i.e. topology-aware distance, such as geodesic distance)
/// for the input mesh's vertices. The implemented distances are:
/// 1) Geodesics in Heat: A New Approach to Computing Distance Based on Heat Flow
/// by Keenan Crane and Clarisse Weischedel and Max Wardetzky,
/// published in ACM Transactions on Graphics 32, issue 5, 2013.
/// 2) Biharmonic Distance
/// by Yaron Lipman, Raif Rustamov, Thomas Funkhouser, 
/// published in ACM Transactions on Graphics 29, issue 3, 2010.
/// </summary>
/// <author>Tomas Janak</author>
/// <date>2017</date>
/// <seealso cref="vtkPolyDataAlgorithm" />
class vtkSurfaceDistance : public vtkPolyDataAlgorithm
{
public:
    vtkTypeMacro(vtkSurfaceDistance, vtkPolyDataAlgorithm);
    void PrintSelf(ostream& os, vtkIndent indent);

    static vtkSurfaceDistance *New();
    
    /// <summary>
    /// Sets the time step for the GeodesicByHeat method to a specified value.
    /// It is recommended to NOT set this - if not set, it will computed automatically as the square of mean edge length of the input.
    /// </summary>
    /// <param name="_arg">The time step. Must be a positive number, 
    /// otherwise will be ignored and time step will be estimated by mean edge length.</param>
    vtkSetMacro(TimeStepHeat, double);
    vtkGetMacro(TimeStepHeat, double);
    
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
    /// !!! If the used distance type is Biharmonic (default), only the first point in the list will be taken into account - it is not possible 
    /// to have multiple "sources" for Biharmonic distance.
    /// </summary>
    /// <param name="_arg">List of IDs to the input mesh. The pointer itself is stored - if you modify it after setting it here,
    /// the modification will be taken into account.</param>
    /// <seealso cref="SetComputeForSource" />
    vtkSetMacro(SourcePoints, vtkIdList *);
    vtkGetMacro(SourcePoints, vtkIdList *);
    
    /// <summary>
    /// Specifies the mode of the filter. Default is false - computes distance fields for all points.
    /// Result in the ComputeForSource mode is a single distance field,
    /// stored as pointData named using the vtkSurfaceDistance::surfaceDistanceMapName of the output mesh, 
    /// that is equal to zero for the source points and grows with surface distance from them.
    /// For the global mode, result is a nptsXnpts symmetric matrix that in i-th row and j-th column 
    /// contains the surface distance of the point i to the point j, obtainable through GetDistanceMatrix().
    /// Note that for the biharmonic distance, there is no simplified way to compute the distance from one point to each other,
    /// so all distances are computed and only the distance for the chosen point written in the output array - 
    /// this means the computation is significantly longer, but at least the complete DistanceMatrix can be obtained.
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
    /// contains the surface distance of the point i to the point j, obtainable through GetDistanceMatrix().
    /// In this is set to <c>true</c>, npts is only the number of marked points. 
    /// All the mesh points are used when evaluating the distances, but the distance is computed only for the marked points.
    /// </summary>
    /// <param name="_arg">If set to true, only the marked points will be taken into account when computing distances.
    /// ComputeForSource must be false, otherwise this option will be ignored.</param>
    /// <seealso cref="SetComputeForSource" />
    vtkSetMacro(ComputeOnlySubset, bool);
    vtkGetMacro(ComputeOnlySubset, bool);
    
    /// <summary>
    /// Specifies the distance that will be computed. Default is BiharmonicDistance.
    /// </summary>
    /// <param name="_arg">Distance algorithm to use. GeodesicByHeat computes the distance according to 
    /// Geodesics in Heat : A New Approach to Computing Distance Based on Heat Flow
    /// by Keenan Crane and Clarisse Weischedel and Max Wardetzky
    /// published in ACM Transactions on Graphics 32, issue 5, 2013.
    /// Biharmonic computes the distance according to 
    /// Biharmonic Distance by Yaron Lipman, Raif Rustamov, Thomas Funkhouser, 
    /// published in ACM Transactions on Graphics 29, issue 3, 2010.
    /// </param>
    vtkSetMacro(ComputeDistance, SurfaceDistance);
    vtkGetMacro(ComputeDistance, SurfaceDistance);
    
    /// <summary>
    /// Gets the distance matrix. Use SetComputeForSource(false) (the default) to turn on computation of this matrix.
    /// </summary>
    /// <returns>The matrix containing the distances from point i to point j on index (i,j) for each points of the input mesh.</returns>
    /// <seealso cref="SetComputeForSource" />
    vtkGetMacro(DistanceMatrix, std::shared_ptr<Eigen::MatrixXd>);
    
    static const std::string surfaceDistanceMapName;
protected:
    vtkSurfaceDistance();
    ~vtkSurfaceDistance();
    
    /// <summary>
    /// Builds the laplacian of the input mesh and heat equation matrices and factorizes them.
    /// </summary>
    void buildMatricesGeodesicByHeat();
    
    /// <summary>
    /// Solves the built heat method system - computes the heat, then potential and finally the distance. Make sure buildMatricesGeodesicByHeat was called before.
    /// </summary>
    /// <param name="isSource">Vector containing 1 for source point(s) and 0 for all other points.</param>
    /// <returns>The distance from source(s) for each point.</returns>
    Eigen::VectorXd solveGeodesicByHeat(Eigen::VectorXd& isSource);        

    /// <summary>
    /// Builds the laplacian^2 of the input mesh; weighs it by inverse vertex areas and factorizes it.
    /// </summary>
    void buildMatricesBiharmonic();

    /// <summary>
    /// Performs computation of geodesic distance by heat for the provided nodes.
    /// Each node is treated as a single source, i.e. this is not useful for when you want to compute distance to a group of nodes.
    /// </summary>
    /// <param name="sources">The IDs of nodes for which to compute the distance to each other. If it is empty, 
    /// distances will be computed for each pair.</param>
    void processSingleSourcesGeodesicByHeat(std::vector<vtkIdType> &sources);

    /// <summary>
    /// Performs computation of biharmonic distance for the provided nodes.
    /// Each node is treated as a single source, i.e. this is not useful for when you want to compute distance to a group of nodes.
    /// </summary>
    /// <param name="sources">The IDs of nodes for which to compute the distance to each other. If it is empty, 
    /// distances will be computed for each pair.</param>
    void processSingleSourcesBiharmonic(std::vector<vtkIdType> &sources);

    virtual int RequestData(vtkInformation *, vtkInformationVector **, vtkInformationVector *);
    
    bool ComputeForSource; // defines the mode of the filter - either compute the distance only for points set through SetSourcePoints, or if false for all pairs of points
    bool ComputeOnlySubset; // defines the mode of the filter - computes the distances only for points marked in the _GEODESIC_CHOSENPOINTS array
    SurfaceDistance ComputeDistance;

    unsigned long inputLastMTime; // the modification time of the input when it was used to compute the time step - to know whether it needs to be recomputed or not
    unsigned long lastRunTime; // to compare with current modification time to know if some parameters changed or not
    vtkIdList *SourcePoints;
    bool matricesBuilt;

    vtkSmartPointer<vtkLaplacianPolyData> inputData; // input data transformed to vtkLaplacianPolyData
    std::shared_ptr<Eigen::MatrixXd> DistanceMatrix;

    // parameters for the heat method
    double TimeStepHeat; // time step to set to override estimation
    double dtHeat; // time step actually used in the last update call
    double BoundaryConditions;
    Eigen::SparseMatrix<double> heatFlowDirichlet;
    Eigen::SparseMatrix<double> heatFlowNeumann;
    Eigen::SimplicialLLT<Eigen::SparseMatrix<double>> choleskyLaplacian; // factors of the matrices
    Eigen::SimplicialLLT<Eigen::SparseMatrix<double>> choleskyNeumann;
    Eigen::SimplicialLLT<Eigen::SparseMatrix<double>> choleskyDirichlet;

};

#endif
