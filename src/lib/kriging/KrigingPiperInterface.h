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

    void setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt, piper::hbm::VId const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight);

    void setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt, piper::hbm::VId const& piperTargetCtrlPt, double nuggetForAllPoints);
    
    void setControlPointsWeight(std::vector<double> const& piperCtrlPtWeight);

    void compute(bool autoRemoveCtrlPtDuplication=false, double minDuplicationDist=0.0);
    
    void reCompute();

    void clearSystemMatrix();

    void applyDeformation(Nodes& srcNodes, Nodes* outputNodes);

    double getRelativeError(Nodes& nodesToCompareWith);

    double getReprojectionRelativeError();


private:

std::shared_ptr<MatrixXd> srcCtrlPt ; 
std::shared_ptr<MatrixXd> destCtrlPt ; 
std::shared_ptr<ArrayXd> ctrlPtWeight;
std::shared_ptr<MatrixXd> srcMesh ; 
std::shared_ptr<MatrixXd> destMesh ;
std::unique_ptr<KrigingDeformation> krigingDeformer;
};

#endif //KRIGING_PIPER_INTERFACE