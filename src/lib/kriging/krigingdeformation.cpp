#include "krigingdeformation.h"
#include <iostream>
#include <exception>


KrigingDeformation::KrigingDeformation(std::shared_ptr< MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd> destCtrlPt)
    :_srcCtrlPt(srcCtrlPt),_destCtrlPt(destCtrlPt),_initState(notInit),_solverState(notSolved),_kernelType(euclidian), _solverType(partialPivLU),
    _systemMat(NULL),_solutionMat(NULL)
{
    _ctrlPtWeightArray=std::make_shared<ArrayXd>(ArrayXd::Zero(_srcCtrlPt->rows()));
    InitCtrlPt();
}

KrigingDeformation::KrigingDeformation(std::shared_ptr<MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt, std::shared_ptr< ArrayXd > ctrlPtWeight)
    :_srcCtrlPt(srcCtrlPt),_destCtrlPt(destCtrlPt),_ctrlPtWeightArray(ctrlPtWeight),_initState(notInit),_solverState(notSolved),_kernelType(euclidian), _solverType(partialPivLU),
    _systemMat(NULL),_solutionMat(NULL)
{
        InitCtrlPt();
}

bool KrigingDeformation::FillSystemMatrixDense(std::shared_ptr< MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt)
{
    _initState=notInit ;
    _srcCtrlPt = srcCtrlPt ;
    _destCtrlPt = destCtrlPt ;
    
    InitCtrlPt();

    return FillSystemMatrixDense();
}

bool KrigingDeformation::FillSystemMatrixDense()
{
    if(_initState < ctrlPtInit)
        return false;
    if(!InitSystem())
        return false;
    if(!ComputeCorrelationMatrix())
        return false;
    if(!FillSystemWithCtrlPt())
        return false;
}

bool KrigingDeformation::InitSystem()
{
    if(_initState < ctrlPtInit)
        return false;
    if(_initState == ctrlPtInit){
        try{
            _systDestCtrlPt.resize(_nbCtrlPt+_nbHomogeneousDim,_nbDim); //TODOThomasD : voir si c'est vraiment une bonne option de faire une copie, ou si on ne devrait pas plutot resizer l'autre vecteur
        //    _systDestCtrlPt.setZero(_nbCtrlPt+_nbHomogeneousDim,_nbDim);
        }
        catch(std::bad_alloc e)
        {
         // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
            throw std::exception("Bad Alloc creating _systDestCtrlPt in ");
        }

        try{
            _solutionMat = std::make_shared<MatrixXd>();
            _solutionMat->resize(_nbCtrlPt+_nbHomogeneousDim,_nbDim); 
        //    _solutionMat->setZero(_nbCtrlPt+_nbHomogeneousDim,_nbDim);
        }
        catch(std::bad_alloc e)
        {
         // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
            throw std::exception("Bad Alloc creating _solutionMat in ");
        }

        try{
            _systemMat = std::make_shared<MatrixXd>();
            _systemMat->resize(_nbCtrlPt+_nbHomogeneousDim,_nbCtrlPt+_nbHomogeneousDim);
            MatrixXd temp(_nbCtrlPt+_nbHomogeneousDim,_nbCtrlPt+_nbHomogeneousDim); // testing to instanciate a second system matrix to check if memory is available since it will be required by solver later
         //   _systemMat->fill(0);//_nbCtrlPt+_nbHomogeneousDim,_nbCtrlPt+_nbHomogeneousDim);
        }
        catch(std::bad_alloc e)
        {
         // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
            throw std::exception("Bad Alloc creating _systemMat in ");
        }
        _systDestCtrlPt.topRows(_nbCtrlPt) = *_destCtrlPt;
        _systDestCtrlPt.bottomRows(_nbHomogeneousDim) = MatrixXd::Zero(_nbHomogeneousDim,_nbDim);
        _initState = systemInit;
        _solverState = notSolved;
    }
    return true;
}

bool KrigingDeformation::InitCtrlPt()
{
    if(_srcCtrlPt->rows() == _destCtrlPt->rows() && _srcCtrlPt->cols() == _destCtrlPt->cols() ){
        _nbCtrlPt = _srcCtrlPt->rows();
        _nbDim = _srcCtrlPt->cols();
        _nbHomogeneousDim = _nbDim + 1;
        _initState = ctrlPtInit;
        _solverState = notSolved;
        if(_ctrlPtWeightArray->size() != _nbCtrlPt)
            *_ctrlPtWeightArray = ArrayXd::Zero(_nbCtrlPt);
        return true;
        }
        else {
            _initState = notInit;
            return false;
        }
}



bool KrigingDeformation::ComputeCorrelationMatrix(){
    bool res=false;
    switch(_kernelType){
        case euclidian : {
                      res=ComputeEuclidianDistCorrelationMatrix();
                        break;}
    }
    return res;
}

    
bool KrigingDeformation::ComputeEuclidianDistCorrelationMatrix(){ //TODOThomas : changer ce nom et extraire seulement le kernel de calcul de distance ? a voir si tous les calculs de distance rentrent dans le cadre d'un kernel s'appliquant sur les meme donnees
    if(_initState<systemInit)
        return false;

    if(_initState==systemInit){
        double dist;
        MatrixXd coordTemp(1,_nbDim); //Beware to use row vector
   /*     std::vector<double> distV;
        Matrix<double,Dynamic,Dynamic,RowMajor> coordTemp;//1,_nbDim); //Beware to use row vector
        try{
        #ifdef USE_OPENMP
        coordTemp.resize(omp_get_max_threads(),_nbDim);
        distV.resize(omp_get_max_threads());
        #else
        coordTemp.resize(1,_nbDim);
        distV.resize(1);
        #endif
            }
        catch(std::bad_alloc e)
        {
         // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
            throw std::exception("Bad Alloc preparing coordTemp in ");
        }
     */   
        #pragma omp parallel  private(coordTemp,dist) // shared(coordTemp,distV)
        #pragma omp for nowait schedule(dynamic)
        for(int i=0;i<_nbCtrlPt;i++){
            coordTemp.resize(1,_nbDim); //Beware not to forget to resize in parallelized loop //Beware to use matrix as row vector and not vector which are column vector
            dist=0;/*
            int threadNum ;
            #ifdef USE_OPENMP
            threadNum=omp_get_thread_num();
            #else
            threadNum=0;
            #endif*/
            coordTemp.row(0)=(*_srcCtrlPt).row(i);
            for(int j=i+1;j<_nbCtrlPt;j++){
                dist = ((*_srcCtrlPt).row(j) - coordTemp.row(0)).norm();
			    (*_systemMat)(i,j)=dist;
			    (*_systemMat)(j,i)=dist;
            }
	    }
        
        _systemMat->topLeftCorner(_nbCtrlPt,_nbCtrlPt).diagonal()=*_ctrlPtWeightArray; 
       _initState=correlationInit;
    }
    return true;
}

bool KrigingDeformation::FillSystemWithCtrlPt(){
    if(_initState<correlationInit)
        return false;

    if(_initState == correlationInit){
        _systemMat->topRightCorner(_nbCtrlPt,_nbHomogeneousDim)<<MatrixXd::Ones(_nbCtrlPt,1),(*_srcCtrlPt);
	    _systemMat->bottomLeftCorner(_nbHomogeneousDim,_nbCtrlPt)<<MatrixXd::Ones(1,_nbCtrlPt),(*_srcCtrlPt).transpose();
	    _systemMat->bottomRightCorner(_nbHomogeneousDim,_nbHomogeneousDim)<<MatrixXd::Zero(_nbHomogeneousDim,_nbHomogeneousDim);
        _initState=fillSystemInit;
        _solverState = notSolved;
    }
    return true;
}

bool KrigingDeformation::SolveSystemMatrixDense(){
    if(_initState < fillSystemInit)
        return false;

    if(_initState == fillSystemInit){
        switch(_solverType){
            case partialPivLU : {
                *_solutionMat = _systemMat->partialPivLu().solve(_systDestCtrlPt);
                break;}
            case fullPivLU : {
                *_solutionMat = _systemMat->fullPivLu().solve(_systDestCtrlPt);
                break;}
           default : {
                *_solutionMat = _systemMat->partialPivLu().solve(_systDestCtrlPt);
                break;}

        }
        _solverState = systemSolved;
    }
}

bool KrigingDeformation::ApplyDeformationDense(std::shared_ptr<MatrixXd > srcMesh, std::shared_ptr< MatrixXd > destMesh){
    if(!srcMesh || !destMesh)
        return false;
    int nbRows=srcMesh->rows();
    return KrigingDeformation::ApplyDeformationDense(std::move(srcMesh),std::move(destMesh),0,0,nbRows);
}

bool KrigingDeformation::ApplyDeformationDense(std::shared_ptr<MatrixXd > srcMesh, std::shared_ptr< MatrixXd > destMesh, int srcOffset, int destOffset, int subsetSize){
    if(_solverState < systemSolved)
        return false;
    if(srcMesh->cols() != destMesh->cols() || srcMesh->cols() != _nbDim)
        return false;
    if( srcMesh->rows() < srcOffset+subsetSize || destMesh->rows() < destOffset + subsetSize)
        return false;

    try{
        MatrixXd matTest;
#ifdef USE_OPENMP
        matTest.resize(omp_get_max_threads(),_nbCtrlPt+_nbHomogeneousDim);
#else
        matTest.resize(1,_nbCtrlPt+_nbHomogeneousDim);
#endif
    }
    catch(std::bad_alloc e)
    {
     // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
        throw std::exception("Bad Alloc preparing matTemp in ");
    }

    MatrixXd matTemp;
    int srcOffsetI;
	#pragma omp parallel shared(subsetSize,srcMesh,destMesh) private(matTemp,srcOffsetI)
    #pragma omp for nowait schedule(dynamic) 
	for(int i=0;i<subsetSize;i++){
        srcOffsetI=i+srcOffset;
        matTemp.resize(1,_nbCtrlPt+_nbHomogeneousDim); //Beware not to forget to resize in parallelized loop //Beware to use row vector 
        matTemp.topRightCorner(1,_nbHomogeneousDim)<<1.0,srcMesh->row(srcOffsetI);
        for(int j=0;j<_nbCtrlPt;j++){
            matTemp(0,j) = (_srcCtrlPt->row(j) - srcMesh->row(srcOffsetI)).norm(); //TODOThomas : factoriser eventuellement le calcul de distance avec le remplissage de la matrice selon le type de kernel MAIS ne SURTOUT pas faire de switch(kernel)
        }
        destMesh->row(i+destOffset) = matTemp * *_solutionMat; //don't use noalias here !! row+noalias does not bring expected behavior!
    } 

    return true;
}

bool KrigingDeformation::ApplyDeformationDense(std::shared_ptr<MatrixXd > meshIO){
    if(!meshIO)
        return false;
    return ApplyDeformationDense(std::move(meshIO),std::move(meshIO));
}


void KrigingDeformation::ClearSystemMatrix(){
    _systemMat->resize(0,0);
    if(_initState>=InitState::ctrlPtInit)
        _initState=InitState::ctrlPtInit;
    if(_solverState == systemSolved)
        _solverState=systemCleared;
}


void KrigingDeformation::SetKernelType(KernelType kernelType){
    _kernelType=kernelType;
    if(_initState>=systemInit)
        _initState=ctrlPtInit;
}

KrigingDeformation::KernelType KrigingDeformation::GetKernelType(){
    return _kernelType;
}

void KrigingDeformation::SetSolverType(SolverType solverType){
    _solverType=solverType;
}

KrigingDeformation::SolverType KrigingDeformation::GetSolverType(){
    return _solverType;
}

std::shared_ptr<const MatrixXd> KrigingDeformation::GetSystemMatrix(){
return  _systemMat;
}

std::shared_ptr<const MatrixXd> KrigingDeformation::GetSolutionMatrix(){
    return _solutionMat;
}

void KrigingDeformation::setCtrlPtWeight(std::shared_ptr<ArrayXd> ctrlPtWeight){
    _ctrlPtWeightArray=ctrlPtWeight;

    if(_initState>=ctrlPtInit && _ctrlPtWeightArray->size()!=_nbCtrlPt)
        *_ctrlPtWeightArray = ArrayXd::Zero(_nbCtrlPt);

    if(_initState>=correlationInit){
        _systemMat->topLeftCorner(_nbCtrlPt,_nbCtrlPt).diagonal()=*_ctrlPtWeightArray; 
        _solverState=notSolved;
    }
}

std::shared_ptr<const ArrayXd> KrigingDeformation::getCtrlPtWeight(){
    return _ctrlPtWeightArray;
}