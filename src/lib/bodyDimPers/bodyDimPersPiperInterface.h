#ifndef BODYDIMPERS_PIPER_INTERFACE
#define BODYDIMPERS_PIPER_INTERFACE

#include "BodyDimensionPersonalizing.h"
#include "BodyDimensionDataBase.h"
#include "tempHardCodedMetadata.h"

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

using namespace piper::BodyDimPers;

class BodyDimPersPiperInterface {
public :

    BodyDimPersPiperInterface();
    ~BodyDimPersPiperInterface();

    void init(piper::hbm::HumanBodyModel const& model, std::shared_ptr<BodyDimensionDataBase> bodyDimDBPtr);

    void queryDB(std::string subjectType, bool use_percentile, bool isTransformAbsolute, std::string equationName, std::vector<std::pair<std::string,double > >& valuesVect, std::vector<std::pair<std::string,double > >& initialValuesVect  );

    void generateTransformations(std::string subjectType, bool isTransformAbsolute, bool isPosSeated);

    void updateTargetControlPoints();

    //void exportTargetControlPoints(std::vector<VectorXd> & piperTargetCtrlPt);
	//void exportTargetControlPoints(std::vector<hbm::Coord> & piperTargetCtrlPt);

    void exportTargetControlPoints(piper::hbm::FEModel & model, piper::hbm::SId const & piperTargetCtrlPt);


private:

    void createGraph();

public:

    void setControlPoints(std::vector<Coord> const& piperSrcCtrlPt);

    void setControlPoints(piper::hbm::FEModel const& model, piper::hbm::SId const& piperSrcCtrlPt);
    
  //  void compute(bool autoRemoveCtrlPtDuplication=false, double minDuplicationDist=0.0);
    
  //  void reCompute();

  //  void applyDeformation(Nodes& srcNodes, Nodes* outputNodes);
private:



private:
BodyGraph _bodyGraph;
tempHardCodedMetadata _metadata;

std::shared_ptr<BodyDimensionDataBase > _bodyDimDB;
std::shared_ptr<std::vector<VectorXd > > _srcCtrlPt ; 
std::shared_ptr<std::vector<VectorXd > > _destCtrlPt ; 
std::map<std::string, double>* _lastTargetDimensionResult;

std::shared_ptr<ArrayXd> ctrlPtWeight;
std::shared_ptr<MatrixXd> srcMesh ; 
std::shared_ptr<MatrixXd> destMesh ;
//std::unique_ptr<KrigingDeformation> krigingDeformer;
};

#endif //KRIGING_PIPER_INTERFACE