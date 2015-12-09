#ifndef KRIGING_DEFORMATION
#define KRIGING_DEFORMATION

#include <Eigen/Dense>
#include <Eigen/Sparse>
#include <memory>
#include <set>

#ifdef _OPENMP
#include "omp.h"
#endif

using namespace Eigen;



class KrigingDeformation {
public :
    enum class KernelType { euclidian } ;
    enum class SolverType { partialPivLU , fullPivLU, sparseLU } ;
  //  enum class MatrixType { dense, sparse } ;

private:
    //TODOThomasD : selon la methode de mise a jour des noeuds, le mesh est ou pas un matrixXd ou un node de hbm
    //TODOThomasD : reflechir egalement si les ctrlpt sont des matrixXd ou des node hbm (copie memoire ou pas vs question d'alignement)
    std::shared_ptr<MatrixXd>  _destCtrlPt, _srcCtrlPt, _srcMesh, _destMesh;
    std::shared_ptr<MatrixXd>  _systemMat, _solutionMat; //TODOThomasD : voir comment eviter d'avoir plusieurs copie memoire du meme jeu de points (eigen mat * 2 pour ctrlPt, hbm..)
    std::shared_ptr<ArrayXd> _ctrlPtWeightArray;
    MatrixXd _systDestCtrlPt;
    // SparseMatrix<double> systemMatSparse;
    // SparseLU<SparseMatrix<double> > solverSparseLU;
    
    std::set<unsigned int> _identicalCtrlPtId;
    //enum class kernel
    std::size_t _nbCtrlPt, _nbDim, _nbHomogeneousDim;
    enum class InitState{ notInit,
                    ctrlPtInit,
                    systemInit,
                    ctrlPtVerifInit,
                    ctrlPtCleanedInit,
                    correlationInit,
                    fillSystemInit,
                  } _initState;

    enum class SolverSystemState { notSolved,
                             systemSolved,
                             systemCleared
    } _solverState;

    KernelType _kernelType;
    SolverType _solverType;
    //MatrixType _matrixType;

public:
    KrigingDeformation (std::shared_ptr<MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt);
    KrigingDeformation (std::shared_ptr<MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt, std::shared_ptr< ArrayXd > ctrlPtWeight);
    //~KrigingDeformation()

    bool FillSystemMatrixDense(bool autoRemoveCtrlPtDuplicates=0, double minDuplicationDist=0.0 );
    bool FillSystemMatrixDense(std::shared_ptr<MatrixXd > srcCtrlPt,  std::shared_ptr<MatrixXd > destCtrlPt);
    bool SolveSystemMatrixDense();
    void ClearSystemMatrix();
    //FillSystemMatrixSparse()
    //FillSystemMatrixSparse(const Ref<const MatrixXd>& srcCtrlPt, const Ref<const MatrixXd>& destCtrlPt)

    bool ApplyDeformationDense(std::shared_ptr<MatrixXd > srcMesh, std::shared_ptr< MatrixXd > destMesh, int srcOffset, int destOffset, int subsetSize);
    bool ApplyDeformationDense(std::shared_ptr<MatrixXd > srcMesh, std::shared_ptr< MatrixXd > destMesh);
    bool ApplyDeformationDense(std::shared_ptr<MatrixXd > meshIO);
    //ApplyDeformationSparse()

    //SetNugget()
    void SetKernelType(KernelType kernelType);
    KernelType GetKernelType();

    void SetSolverType(SolverType solverType);
    SolverType GetSolverType();

    void setCtrlPtWeight(std::shared_ptr<ArrayXd> ctrlPtWeight);
    std::shared_ptr<const ArrayXd> getCtrlPtWeight();

//    void SetMatrixType(MatrixType matrixType);
 //   MatrixType GetMatrixType();

    std::shared_ptr<const MatrixXd> GetSystemMatrix();
    std::shared_ptr<const MatrixXd> GetSolutionMatrix();

protected:
    bool InitCtrlPt();
    bool verifyCtrlPtAreDistinct(double minDist=0.0);
    bool autoRemoveIdenticalCtrlPt(bool autoRemoveCtrlPtDuplication);
    bool InitSystem();
    bool ComputeCorrelationMatrix();
    bool FillSystemWithCtrlPt();

    //ApplyNugget()
    bool ComputeEuclidianDistCorrelationMatrix();

};

#endif