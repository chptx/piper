#ifndef BODYDIMPERS_PIPER_INTERFACE
#define BODYDIMPERS_PIPER_INTERFACE

#include "BodyDimensionPersonalizing.h"
#include "BodyDimensionDataBase.h"

#include <iostream>
#include <iomanip> 
#include <limits>
#include <Eigen/Dense>
#include <memory>
#include <map>
#include <vector>


#ifdef _OPENMP
#include "omp.h"
#endif

#include "hbm/HumanBodyModel.h"

using namespace piper::hbm;
using namespace Eigen;

class BodyDimPersPiperInterface {
public :

    BodyDimPersPiperInterface();
    ~BodyDimPersPiperInterface();

    void init();

    void queryDB();

    void generateTransformations();

    void updateTargetControlPoints();


private:

    void createGraph();

public:

    void setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight=std::vector<double>());

    void setControlPoints(piper::hbm::FEModel const& model, piper::hbm::SId const& piperSrcCtrlPt, piper::hbm::SId const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight=std::vector<double>());
    
    void compute(bool autoRemoveCtrlPtDuplication=false, double minDuplicationDist=0.0);
    
    void reCompute();

    void applyDeformation(Nodes& srcNodes, Nodes* outputNodes);


private:

std::shared_ptr<MatrixXd> srcCtrlPt ; 
std::shared_ptr<MatrixXd> destCtrlPt ; 
std::shared_ptr<ArrayXd> ctrlPtWeight;
std::shared_ptr<MatrixXd> srcMesh ; 
std::shared_ptr<MatrixXd> destMesh ;
//std::unique_ptr<KrigingDeformation> krigingDeformer;
};

#endif //KRIGING_PIPER_INTERFACE