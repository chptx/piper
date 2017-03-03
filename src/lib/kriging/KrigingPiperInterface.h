#ifndef KRIGING_PIPER_INTERFACE
#define KRIGING_PIPER_INTERFACE

#include "krigingdeformation.h"

#include <iostream>
#include <iomanip> 
#include <limits>

#ifdef _OPENMP
#include "omp.h"
#endif

#include "hbm/HumanBodyModel.h"

using namespace piper::hbm;
using namespace Eigen;

class KrigingPiperInterface {
public :
    
    KrigingPiperInterface();
    ~KrigingPiperInterface();

    void testWithRandomValues(int nbCtrlPt, int nbDim);

    void setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight);

    void setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt, double nuggetForAllPoints);
    
    /// <summary>
    /// Sets the control points for kriging.
    /// </summary>
    /// <param name="model">The model containing the control points to krige.</param>
    /// <param name="piperSrcCtrlPt">IDs of the model's points to be used as source control points.</param>
    /// <param name="piperTargetCtrlPt">IDs of the model's points to be used as target control points. Size (and correspondence) must match the piperSrcCtrlPt size.</param>
    /// <param name="piperCtrlPtWeight">For each control point, nugget to assign to it. Size must match piperSrcCtrlPt size.</param>
    /// <param name="surfaceMeshGeodesic">If specified, geodesic distance of control points on this mesh will be used instead of euclidean distance.
    /// The control points must be points on this mesh. Furthermore, the mesh must contain "nid" pointData array
    /// (vtkIdTypeArray) which for each point of the surfaceMeshGeodesic contains the original piper ID in the FE model. 
    /// If this array is not present, euclidean distance will be used - i.e. this surface mesh will be ignored.</param>
    void setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt,
        piper::hbm::VId const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic = NULL);

    void setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt,
        std::vector<Coord> const& piperTargetCtrlPt, double nuggetForAllPoints, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic = NULL);

    void setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt,
        std::vector<Coord> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic = NULL);

    void setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt,
        double nuggetForAllPoints, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic);

    void setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt,
        std::vector<double> const& piperCtrlPtWeight, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic);


    /// <summary>
    /// Sets the control points for kriging.
    /// </summary>
    /// <param name="model">The model containing the control points to krige.</param>
    /// <param name="piperSrcCtrlPt">IDs of the model's points to be used as source control points.</param>
    /// <param name="piperTargetCtrlPt">IDs of the model's points to be used as target control points. Size (and correspondence) must match the piperSrcCtrlPt size.</param>
    /// <param name="nuggetForAllPoints">Nugget to assign to all control points.</param>
    /// <param name="surfaceMeshGeodesic">If specified, geodesic distance of control points on this mesh will be used instead of euclidean distance.
    /// The control points must be points on this mesh. Furthermore, the mesh must contain "nid" pointData array
    /// (vtkIdTypeArray) which for each point of the surfaceMeshGeodesic contains the original piper ID in the FE model.
    /// If this array is not present, euclidean distance will be used - i.e. this surface mesh will be ignored.</param>
    void setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt,
        piper::hbm::VId const& piperTargetCtrlPt, double nuggetForAllPoints, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic = NULL);
    
    void setControlPointsWeight(std::vector<double> const& piperCtrlPtWeight);

    void compute(bool autoRemoveCtrlPtDuplication=false, double minDuplicationDist=0.0);
    
    void reCompute();

    void clearSystemMatrix();

    void applyDeformation(Nodes& srcNodes, Nodes* outputNodes);

    double getRelativeError(Nodes& nodesToCompareWith);

    double getReprojectionRelativeError();

    static const double krigingDuplPointLimit;
private:

    
    /// <summary>
    /// Checks if the mesh has necessarry data (original point IDs), then creates array marking which points of the mesh are control points and stores the mesh.
    /// The method also reorders the input arrays (source and target control points + weights) according to the order in which they are stored in the mesh.
    /// </summary>
    /// <param name="model">The FE mesh that has all the points in piperSrcCtrlPt.</param>
    /// <param name="surfaceMeshGeodesic">The input geodesic mesh.</param>
    /// <param name="piperSrcCtrlPt">The IDs of the source control points in the original FE mesh.</param>
    /// <param name="piperTargetCtrlPt">IDs of the model's points to be used as target control points. Size (and correspondence) must match the piperSrcCtrlPt size.</param>
    /// <param name="piperCtrlPtWeight">For each control point, nugget to assign to it. Size must match piperSrcCtrlPt size.</param>
    /// <param name="reorderedSrcCtrlPt">Upon finishing, this will contain the source control points in the order they are stored in the mesh.</param>
    /// <param name="reorderedTargetCtrlPt">Upon finishing, this will contain the target control points in the order they are stored in the mesh.</param>
    /// <param name="reorderedCtrlPtWeight">Upon finishing, this will contain the nuggets for control points in the order they are stored in the mesh.</param>
    template <typename T>
    void preprocessGeodesicMesh(piper::hbm::FEModel const& model, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic,
        piper::hbm::VId const& piperSrcCtrlPt, std::vector<T> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight,
        piper::hbm::VId *reorderedSrcCtrlPt, std::vector<T> *reorderedTargetCtrlPt, std::vector<double> *reorderedCtrlPtWeight);

    void preprocessGeodesicMesh(vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic,
        std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight,
        std::vector<Coord> *reorderedSrcCtrlPt, std::vector<Coord> *reorderedTargetCtrlPt, std::vector<double> *reorderedCtrlPtWeight);

    std::shared_ptr<MatrixXd> srcCtrlPt ; 
    std::shared_ptr<MatrixXd> destCtrlPt ; 
    std::shared_ptr<ArrayXd> ctrlPtWeight;
    std::shared_ptr<MatrixXd> srcMesh ; 
    std::shared_ptr<MatrixXd> destMesh ;
    std::unique_ptr<KrigingDeformation> krigingDeformer;
    vtkSmartPointer<vtkPolyData> _surfaceGeodesicMesh; // used when geodesic distance is supposed to be used for the kriging
};

#endif //KRIGING_PIPER_INTERFACE