#include "krigingdeformation.h"
#include <vtkGeodesicDistanceByHeat/vtkGeodesicDistanceByHeat.h>
#include <vtkPointData.h>

#include <iostream>
#include <exception>

#ifdef WIN32
#ifndef __func__
#define __func__ __FUNCTION__
#endif
#endif


KrigingDeformation::KrigingDeformation(std::shared_ptr< MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd> destCtrlPt)
    :_srcCtrlPt(srcCtrlPt),_destCtrlPt(destCtrlPt),_initState(InitState::notInit),_solverState(SolverSystemState::notSolved),_kernelType(KernelType::euclidian), _solverType(SolverType::partialPivLU),
    _systemMatEuclid(NULL), _systemMatGeodesic(NULL), _solutionMat(NULL), _srcSurface(NULL)
{
    _ctrlPtWeightArray=std::make_shared<ArrayXd>(ArrayXd::Zero(_srcCtrlPt->rows()));
    InitCtrlPt();
}

KrigingDeformation::KrigingDeformation(std::shared_ptr<MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt, std::shared_ptr< ArrayXd > ctrlPtWeight)
    :_srcCtrlPt(srcCtrlPt),_destCtrlPt(destCtrlPt),_ctrlPtWeightArray(ctrlPtWeight),_initState(InitState::notInit),_solverState(SolverSystemState::notSolved),_kernelType(KernelType::euclidian), _solverType(SolverType::partialPivLU),
    _systemMatEuclid(NULL), _systemMatGeodesic(NULL), _solutionMat(NULL), _srcSurface(NULL)
{
        InitCtrlPt();
}

KrigingDeformation::KrigingDeformation(std::shared_ptr<MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt,
        std::shared_ptr< ArrayXd > ctrlPtWeight, vtkSmartPointer<vtkPolyData> geodesicSurface)
    :_srcCtrlPt(srcCtrlPt), _destCtrlPt(destCtrlPt), _ctrlPtWeightArray(ctrlPtWeight), _initState(InitState::notInit),
    _solverState(SolverSystemState::notSolved), _kernelType(KernelType::geodesic), _solverType(SolverType::partialPivLU),
    _systemMatEuclid(NULL), _systemMatGeodesic(NULL), _solutionMat(NULL), _srcSurface(geodesicSurface)
{
    InitCtrlPt();
}

KrigingDeformation::KrigingDeformation(std::shared_ptr<MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt, vtkSmartPointer<vtkPolyData> geodesicSurface)
    :_srcCtrlPt(srcCtrlPt), _destCtrlPt(destCtrlPt), _initState(InitState::notInit),
    _solverState(SolverSystemState::notSolved), _kernelType(KernelType::geodesic), _solverType(SolverType::partialPivLU),
    _systemMatEuclid(NULL), _systemMatGeodesic(NULL), _solutionMat(NULL), _srcSurface(geodesicSurface)
{
    _ctrlPtWeightArray = std::make_shared<ArrayXd>(ArrayXd::Zero(_srcCtrlPt->rows()));
    InitCtrlPt();
}

bool KrigingDeformation::FillSystemMatrixDense(std::shared_ptr< MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt)
{
    _initState=InitState::notInit ;
    _srcCtrlPt = srcCtrlPt ;
    _destCtrlPt = destCtrlPt ;
    
    InitCtrlPt();

    return FillSystemMatrixDense();
}

bool KrigingDeformation::FillSystemMatrixDense(bool autoRemoveCtrlPtDuplicates, double minDuplicationDist)
{
    if(_initState < InitState::ctrlPtInit)
        return false;
    if(!InitSystem())
        return false;
    if(!verifyCtrlPtAreDistinct(minDuplicationDist))
        return false;
    if(!autoRemoveIdenticalCtrlPt(autoRemoveCtrlPtDuplicates))
        return false;
    if(!ComputeCorrelationMatrix())
        return false;
    if(!FillSystemWithCtrlPt())
        return false;
    return true;
}

bool KrigingDeformation::InitSystem()
{
    if(_initState < InitState::ctrlPtInit)
        return false;
    if(_initState == InitState::ctrlPtInit){
        try{
            if (_kernelType == KernelType::euclidian) // use dual kriging when using euclidean distance
                _systDestCtrlPt.resize(_nbCtrlPt+_nbHomogeneousDim,_nbDim);
            else if (_kernelType == KernelType::geodesic) // don't use drift part when using geodesic
                _systDestCtrlPt.resize(_nbCtrlPt, _nbDim);
        //    _systDestCtrlPt.setZero(_nbCtrlPt+_nbHomogeneousDim,_nbDim);
        }
        catch(std::bad_alloc e)
        {
         // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
            throw std::runtime_error("Bad Alloc creating _systDestCtrlPt in ");
        }

        try{
            _solutionMat = std::make_shared<MatrixXd>();
            if (_kernelType == KernelType::euclidian) // use dual kriging when using euclidean distance
                _solutionMat->resize(_nbCtrlPt+_nbHomogeneousDim,_nbDim); 
            else if (_kernelType == KernelType::geodesic) // don't use drift part when using geodesic
                _solutionMat->resize(_nbCtrlPt, _nbDim);
        //    _solutionMat->setZero(_nbCtrlPt+_nbHomogeneousDim,_nbDim);
        }
        catch(std::bad_alloc e)
        {
         // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
            throw std::runtime_error("Bad Alloc creating _solutionMat in ");
        }

        try{
            _systemMatEuclid = std::make_shared<MatrixXd>();
            _systemMatEuclid->resize(_nbCtrlPt+_nbHomogeneousDim,_nbCtrlPt+_nbHomogeneousDim);
            if (_kernelType == KernelType::geodesic) // geodesic kernel needs the euclidean one in one step anyway, so create the euclidean one always, geodesic only when needed
            {
                _systemMatGeodesic = std::make_shared<MatrixXd>();
                _systemMatGeodesic->resize(_nbCtrlPt, _nbCtrlPt);
            }
            MatrixXd temp(_nbCtrlPt+_nbHomogeneousDim,_nbCtrlPt+_nbHomogeneousDim); // testing to instanciate a second system matrix to check if memory is available since it will be required by solver later
         //   _systemMat->fill(0);//_nbCtrlPt+_nbHomogeneousDim,_nbCtrlPt+_nbHomogeneousDim);
        }
        catch(std::bad_alloc e)
        {
         // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
            throw std::runtime_error("Bad Alloc creating _systemMat in ");
        }
        _systDestCtrlPt.topRows(_nbCtrlPt) = *_destCtrlPt;
        if (_kernelType == KernelType::euclidian)
            _systDestCtrlPt.bottomRows(_nbHomogeneousDim) = MatrixXd::Zero(_nbHomogeneousDim,_nbDim);
        _initState = InitState::systemInit;
        _solverState = SolverSystemState::notSolved;
    }
    return true;
}

bool KrigingDeformation::InitCtrlPt()
{
    if(_srcCtrlPt->rows() == _destCtrlPt->rows() && _srcCtrlPt->cols() == _destCtrlPt->cols() )
    {
        _nbCtrlPt = _srcCtrlPt->rows();
        _nbDim = _srcCtrlPt->cols();
        _nbHomogeneousDim = _nbDim + 1;
        _initState = InitState::ctrlPtInit;
        _solverState = SolverSystemState::notSolved;
        if(_ctrlPtWeightArray->size() != _nbCtrlPt)
            *_ctrlPtWeightArray = ArrayXd::Zero(_nbCtrlPt);
        return true;
    }
    else {
        _initState = InitState::notInit;
        return false;
    }
}

bool KrigingDeformation::verifyCtrlPtAreDistinct(double minDist)
{    
    if(_initState<InitState::systemInit)
        return false;

    _initState=InitState::ctrlPtCleanedInit; //hack to compute euclidian dist matrix only once and use it both to check duplication and as correlation mat  
    if(!ComputeEuclidianDistCorrelationMatrix())
        return false;
      
    _identicalCtrlPtId.clear();

#ifdef _OPENMP
    std::vector<std::vector<unsigned int> > identicalCtrlPtIdChunks;
    identicalCtrlPtIdChunks.resize(omp_get_max_threads());
    #pragma omp parallel
    {
    #pragma omp for nowait schedule(dynamic)
    for(int i=0;i<_nbCtrlPt;i++){
        for(int j=i+1;j<_nbCtrlPt;j++){
            if((*_systemMatEuclid)(i,j)<=minDist)
                identicalCtrlPtIdChunks.at(omp_get_thread_num()).push_back(i);
        }
	}
    }
    for(int i=0;i<identicalCtrlPtIdChunks.size();i++){
        if(identicalCtrlPtIdChunks.size()>0)
            _identicalCtrlPtId.insert(identicalCtrlPtIdChunks.at(i).begin(),identicalCtrlPtIdChunks.at(i).end());
    }
#else
     for(int i=0;i<_nbCtrlPt;i++){
        for(int j=i+1;j<_nbCtrlPt;j++){
            if((*_systemMat)(i,j)<=minDist)
                _identicalCtrlPtId.insert(i);
        }
	}
#endif

     if (_kernelType != KernelType::euclidian && _kernelType != KernelType::geodesic)
        _initState=InitState::ctrlPtVerifInit;

     return true;//_identicalCtrlPtId.empty();
}

bool KrigingDeformation::autoRemoveIdenticalCtrlPt(bool autoRemoveCtrlPtDuplication){
    if(_initState<InitState::ctrlPtVerifInit)
        return false;
    if(_identicalCtrlPtId.empty()){
        if (_kernelType != KernelType::euclidian && _kernelType != KernelType::geodesic)
            _initState=InitState::ctrlPtCleanedInit;
        return true;
    }

    if(!autoRemoveCtrlPtDuplication){
        std::string msg("Error, the Source Control-Point set provided contains one or more duplication. Remove duplication or use autoRemoveCtrlPtDuplication option. "+std::string(__func__)+" in "+std::string(__FILE__)); 
        throw std::runtime_error(msg.c_str());
        return false;
    }


    std::shared_ptr<MatrixXd> newCtrlPtSrc=std::make_shared<MatrixXd>();
    std::shared_ptr<MatrixXd> newCtrlPtDest=std::make_shared<MatrixXd>();
    std::shared_ptr<ArrayXd> newWeights=std::make_shared<ArrayXd>();
    std::shared_ptr<MatrixXd> newSystemMatEuclid = std::make_shared<MatrixXd>();
    std::shared_ptr<MatrixXd> newSystemMatGeodesic;
    if (_kernelType == KernelType::geodesic)
        newSystemMatGeodesic = std::make_shared<MatrixXd>();

    try{
         newCtrlPtSrc->resize(_nbCtrlPt-_identicalCtrlPtId.size(),_nbDim);
         newCtrlPtDest->resize(_nbCtrlPt-_identicalCtrlPtId.size(),_nbDim);
         newWeights->resize(_nbCtrlPt-_identicalCtrlPtId.size());
         if (_kernelType == KernelType::euclidian || _kernelType == KernelType::geodesic)
             newSystemMatEuclid->resize(_nbCtrlPt - _identicalCtrlPtId.size() + _nbHomogeneousDim, _nbCtrlPt - _identicalCtrlPtId.size() + _nbHomogeneousDim);
         if (_kernelType == KernelType::geodesic)
             newSystemMatGeodesic->resize(_nbCtrlPt - _identicalCtrlPtId.size(), _nbCtrlPt - _identicalCtrlPtId.size());
    }
    catch(std::bad_alloc e)
    {
        // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
        std::string msg("Bad Alloc creating matrices in " + std::string(__func__) + " in " + std::string(__FILE__));
        throw std::runtime_error(msg.c_str());
    }

    unsigned int new_lastIt=0, nbElem=0, lastIt=0;
    auto curIt=_identicalCtrlPtId.begin();
    std::vector<int> lastItVec,nbElemVec,new_lastItVec;
    for(;curIt!=_identicalCtrlPtId.end();++curIt){
        nbElem = (*curIt)-lastIt;
        if(lastIt<_nbCtrlPt && nbElem>0){
            newCtrlPtSrc->middleRows(new_lastIt,nbElem).noalias() = _srcCtrlPt->middleRows(lastIt,nbElem);
            newCtrlPtDest->middleRows(new_lastIt,nbElem).noalias() = _destCtrlPt->middleRows(lastIt,nbElem);
            newWeights->middleRows(new_lastIt,nbElem) = _ctrlPtWeightArray->middleRows(lastIt,nbElem);
            if (_kernelType == KernelType::euclidian || _kernelType == KernelType::geodesic){
                newSystemMatEuclid->block(new_lastIt,new_lastIt,nbElem,nbElem).noalias() = _systemMatEuclid->block(lastIt,lastIt,nbElem,nbElem);
                for(int i=0;i<lastItVec.size();i++){
                    newSystemMatEuclid->block(new_lastItVec[i], new_lastIt ,nbElemVec[i],nbElem).noalias() = _systemMatEuclid->block(lastItVec[i],lastIt,nbElemVec[i],nbElem);
                    newSystemMatEuclid->block(new_lastIt,new_lastItVec[i] ,nbElem,nbElemVec[i]).noalias() = _systemMatEuclid->block(lastIt,lastItVec[i],nbElem,nbElemVec[i]);
                }
            }
            if (_kernelType == KernelType::geodesic){
                newSystemMatGeodesic->block(new_lastIt, new_lastIt, nbElem, nbElem).noalias() = _systemMatGeodesic->block(lastIt, lastIt, nbElem, nbElem);
                for (int i = 0; i<lastItVec.size(); i++){
                    newSystemMatGeodesic->block(new_lastItVec[i], new_lastIt, nbElemVec[i], nbElem).noalias() = _systemMatGeodesic->block(lastItVec[i], lastIt, nbElemVec[i], nbElem);
                    newSystemMatGeodesic->block(new_lastIt, new_lastItVec[i], nbElem, nbElemVec[i]).noalias() = _systemMatGeodesic->block(lastIt, lastItVec[i], nbElem, nbElemVec[i]);
                }
            }
            lastItVec.push_back(lastIt);
            nbElemVec.push_back(nbElem);
            new_lastItVec.push_back(new_lastIt);
        }

        new_lastIt+=nbElem;
        lastIt=(*curIt)+1;
    }

    if(lastIt<_nbCtrlPt){
        newCtrlPtSrc->bottomRows(_nbCtrlPt-lastIt).noalias()  =_srcCtrlPt->bottomRows(_nbCtrlPt-lastIt);
        newCtrlPtDest->bottomRows(_nbCtrlPt-lastIt).noalias()  = _destCtrlPt->bottomRows(_nbCtrlPt-lastIt);
        newWeights->bottomRows(_nbCtrlPt-lastIt) = _ctrlPtWeightArray->bottomRows(_nbCtrlPt-lastIt);
        if (_kernelType == KernelType::euclidian || _kernelType == KernelType::geodesic){
            newSystemMatEuclid->bottomRightCorner(_nbCtrlPt-lastIt+_nbHomogeneousDim,_nbCtrlPt-lastIt+_nbHomogeneousDim).noalias() 
                =_systemMatEuclid->bottomRightCorner(_nbCtrlPt-lastIt+_nbHomogeneousDim,_nbCtrlPt-lastIt+_nbHomogeneousDim);
             for(int i=0;i<lastItVec.size();i++){
                    newSystemMatEuclid->block(new_lastItVec[i], new_lastIt ,nbElemVec[i],_nbCtrlPt-lastIt+_nbHomogeneousDim).noalias() 
                        = _systemMatEuclid->block(lastItVec[i],lastIt,nbElemVec[i],_nbCtrlPt-lastIt+_nbHomogeneousDim);
                    newSystemMatEuclid->block(new_lastIt,new_lastItVec[i] ,_nbCtrlPt-lastIt+_nbHomogeneousDim,nbElemVec[i]).noalias() 
                        = _systemMatEuclid->block(lastIt,lastItVec[i],_nbCtrlPt-lastIt+_nbHomogeneousDim,nbElemVec[i]);
                }
        }
        if (_kernelType == KernelType::geodesic){
            newSystemMatGeodesic->bottomRightCorner(_nbCtrlPt - lastIt, _nbCtrlPt - lastIt).noalias()
                = _systemMatGeodesic->bottomRightCorner(_nbCtrlPt - lastIt, _nbCtrlPt - lastIt);
            for (int i = 0; i<lastItVec.size(); i++){
                newSystemMatGeodesic->block(new_lastItVec[i], new_lastIt, nbElemVec[i], _nbCtrlPt - lastIt).noalias()
                    = _systemMatGeodesic->block(lastItVec[i], lastIt, nbElemVec[i], _nbCtrlPt - lastIt);
                newSystemMatGeodesic->block(new_lastIt, new_lastItVec[i], _nbCtrlPt - lastIt, nbElemVec[i]).noalias()
                    = _systemMatGeodesic->block(lastIt, lastItVec[i], _nbCtrlPt - lastIt, nbElemVec[i]);
            }
        }
    }
    
    _nbCtrlPt-=_identicalCtrlPtId.size();

    _srcCtrlPt=newCtrlPtSrc;
    _destCtrlPt=newCtrlPtDest;
    _ctrlPtWeightArray=newWeights;

    _systDestCtrlPt.resize(_nbCtrlPt+_nbHomogeneousDim,_nbDim);
    _systDestCtrlPt.topRows(_nbCtrlPt) = *_destCtrlPt;
    _systDestCtrlPt.bottomRows(_nbHomogeneousDim) = MatrixXd::Zero(_nbHomogeneousDim,_nbDim);

    if (_kernelType == KernelType::euclidian || _kernelType == KernelType::geodesic)
    {
        _systemMatEuclid = newSystemMatEuclid;
        if (_kernelType == KernelType::geodesic)
            _systemMatGeodesic = newSystemMatGeodesic;
    }
    else
        _initState=InitState::ctrlPtCleanedInit;
    return true;
}



bool KrigingDeformation::ComputeCorrelationMatrix(){
    bool res=false;
    switch(_kernelType)
    {
        case KernelType::euclidian : {
            res = ComputeEuclidianDistCorrelationMatrix();
            break;
        }
        case KernelType::geodesic : {
            res = ComputeGeodesicDistCorrelationMatrix();
            break;
        }
    }
    return res;
}

    
bool KrigingDeformation::ComputeEuclidianDistCorrelationMatrix(){ //TODOThomas : changer ce nom et extraire seulement le kernel de calcul de distance ? a voir si tous les calculs de distance rentrent dans le cadre d'un kernel s'appliquant sur les meme donnees
    if(_initState<InitState::ctrlPtCleanedInit)
        return false;

    if(_initState==InitState::ctrlPtCleanedInit){
        double dist;
        MatrixXd coordTemp(1,_nbDim); //Beware to use row vector
   /*     std::vector<double> distV;
        Matrix<double,Dynamic,Dynamic,RowMajor> coordTemp;//1,_nbDim); //Beware to use row vector
        try{
        #ifdef _OPENMP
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
            throw std::runtime_error("Bad Alloc preparing coordTemp in ");
        }
     */   
        #pragma omp parallel  private(coordTemp,dist) // shared(coordTemp,distV)
        #pragma omp for nowait schedule(dynamic)
        for(int i=0;i<_nbCtrlPt;i++){
            coordTemp.resize(1,_nbDim); //Beware not to forget to resize in parallelized loop //Beware to use matrix as row vector and not vector which are column vector
            dist=0;/*
            int threadNum ;
            #ifdef _OPENMP
            threadNum=omp_get_thread_num();
            #else
            threadNum=0;
            #endif*/
            coordTemp.row(0)=(*_srcCtrlPt).row(i);
            for(int j=i+1;j<_nbCtrlPt;j++){
                dist = ((*_srcCtrlPt).row(j) - coordTemp.row(0)).norm();
			    (*_systemMatEuclid)(i,j)=dist;
			    (*_systemMatEuclid)(j,i)=dist;
            }
	    }
        
        _systemMatEuclid->topLeftCorner(_nbCtrlPt,_nbCtrlPt).diagonal()=*_ctrlPtWeightArray; 
       _initState=InitState::correlationInit;
    }
    return true;
}

bool KrigingDeformation::ComputeGeodesicDistCorrelationMatrix()
{
    if (_initState<InitState::ctrlPtCleanedInit || _srcSurface == NULL)
        return false;

    if (_initState == InitState::ctrlPtCleanedInit)
    {
        // compute geodesic distance based on the provided surface mesh
        vtkSmartPointer<vtkGeodesicDistanceByHeat> gdist = vtkSmartPointer<vtkGeodesicDistanceByHeat>::New();
        gdist->SetComputeForSource(false); // it should be default, but just to be sure
        gdist->SetInputData(_srcSurface);

        if (_srcSurface->GetPointData()->HasArray(_GEODESIC_CHOSENPOINTS)) // if some control points are specified, use only those
            gdist->SetComputeOnlySubset(true);
        else if (_srcSurface->GetNumberOfPoints() != _nbCtrlPt) // else use all mesh points as control points
            return false;
        // compute the distance
        gdist->Update();
        std::shared_ptr<Eigen::MatrixXd> geoDis = gdist->GetDistanceMatrix(); // TODO - test if this works, i.e. if it's really this simple
        // copy the result (the _systemMat also has additional rows and columns - keep them)
        for (int i = 0; i<_nbCtrlPt; i++){
            for (int j = i+1 ; j<_nbCtrlPt; j++){
                double dist = (*geoDis)(i, j);
                (*_systemMatGeodesic)(i, j) = dist;
                (*_systemMatGeodesic)(j, i) = dist;
            }
        }
        _systemMatGeodesic->topLeftCorner(_nbCtrlPt, _nbCtrlPt).diagonal() = *_ctrlPtWeightArray; // put nuggets
        _initState = InitState::correlationInit;
    }
    return true;
}

bool KrigingDeformation::FillSystemWithCtrlPt(){
    if(_initState<InitState::correlationInit)
        return false;

    if(_initState == InitState::correlationInit){
        _systemMatEuclid->topRightCorner(_nbCtrlPt,_nbHomogeneousDim)<<MatrixXd::Ones(_nbCtrlPt,1),(*_srcCtrlPt);
	    _systemMatEuclid->bottomLeftCorner(_nbHomogeneousDim,_nbCtrlPt)<<MatrixXd::Ones(1,_nbCtrlPt),(*_srcCtrlPt).transpose();
	    _systemMatEuclid->bottomRightCorner(_nbHomogeneousDim,_nbHomogeneousDim)<<MatrixXd::Zero(_nbHomogeneousDim,_nbHomogeneousDim);
        _initState=InitState::fillSystemInit;
        _solverState = SolverSystemState::notSolved;
    }
    return true;
}

bool KrigingDeformation::SolveSystemMatrixDense(){
    if(_initState < InitState::fillSystemInit)
        return false;

    if(_initState == InitState::fillSystemInit){
        std::shared_ptr<MatrixXd> systemMat = _systemMatEuclid;
        if (_kernelType == KernelType::geodesic)
            systemMat = _systemMatGeodesic;
        switch(_solverType){
        case SolverType::partialPivLU : {
                *_solutionMat = systemMat->partialPivLu().solve(_systDestCtrlPt);
                break;}
        case SolverType::fullPivLU : {
                *_solutionMat = systemMat->fullPivLu().solve(_systDestCtrlPt);
                break;}
           default : {
                *_solutionMat = systemMat->partialPivLu().solve(_systDestCtrlPt);
                break;}

        }
        _solverState = SolverSystemState::systemSolved;
    }
    return true;
}

bool KrigingDeformation::ApplyDeformationDense(std::shared_ptr<MatrixXd > srcMesh, std::shared_ptr< MatrixXd > destMesh){
    if(!srcMesh || !destMesh)
        return false;
    int nbRows = (int)srcMesh->rows();
    return ApplyDeformationDense(std::move(srcMesh),std::move(destMesh),0,0,nbRows);
}

bool KrigingDeformation::ApplyDeformationDense(std::shared_ptr<MatrixXd > srcMesh, std::shared_ptr< MatrixXd > destMesh, int srcOffset, int destOffset, int subsetSize){
    if(_solverState < SolverSystemState::systemSolved)
        return false;
    if(srcMesh->cols() != destMesh->cols() || srcMesh->cols() != _nbDim)
        return false;
    if( srcMesh->rows() < srcOffset+subsetSize || destMesh->rows() < destOffset + subsetSize)
        return false;

    try{
        MatrixXd matTest;
#ifdef _OPENMP
        matTest.resize(omp_get_max_threads(),_nbCtrlPt+_nbHomogeneousDim);
#else
        matTest.resize(1,_nbCtrlPt+_nbHomogeneousDim);
#endif
    }
    catch(std::bad_alloc e)
    {
     // std::string msg="Bad Alloc creating _systDestCtrlPt in "+std::string(__FILE__)+" :: "; //TODOThomasD : rethrow exception avec le nom du fichier et de la fonction
        throw std::runtime_error("Bad Alloc preparing matTemp in ");
    }

    int srcOffsetI;
    // in case of geodesic kernel, we need to compute a transformation matrix T between the euclidean and geodesic deformation matrix
    // such that Ke*T = Kg, where Ke is the deformation matrix for euclidean distance (i.e. NxM matrix where N is number of control points and M number of all
    // points that are being deformed and Ke(i,j) has the euclidean distance between the control points and the points to deform. 
    // Kg(i,j) will than have geodesic distances between the contol points and the points to deform
    if (_kernelType == KernelType::geodesic)
    {
        MatrixXd matTransform = _systemMatEuclid->topLeftCorner(_nbCtrlPt, _nbCtrlPt).partialPivLu().solve(*_systemMatGeodesic);
        MatrixXd matDistanceEuclid;
        matDistanceEuclid.resize(subsetSize, _nbCtrlPt);
        // build the euclidean deformation matrix
        #pragma omp parallel shared(subsetSize,srcMesh, matDistanceEuclid) private(srcOffsetI)
        #pragma omp for nowait schedule(dynamic) 
        for (int i = 0; i < subsetSize; i++){
            srcOffsetI = i + srcOffset;
            for (int j = 0; j < _nbCtrlPt; j++){
                matDistanceEuclid(i, j) = (_srcCtrlPt->row(j) - srcMesh->row(srcOffsetI)).norm();
            }
        }
        // multiply by transformation matrix to get the geodesic deformation matrix
        MatrixXd matDistanceGeodesic;
        matDistanceGeodesic.resize(subsetSize, _nbCtrlPt);
        matDistanceGeodesic = matDistanceEuclid * matTransform;
        // apply geodesic deformation matrix
        for (int i = 0; i < subsetSize; i++){
            destMesh->row(i + destOffset) = matDistanceGeodesic * *_solutionMat;
        }
    }
    else
    {
        MatrixXd matDistanceRow;
        #pragma omp parallel shared(subsetSize,srcMesh,destMesh) private(matDistanceRow,srcOffsetI) 
        #pragma omp for nowait schedule(dynamic) 
        for (int i = 0; i < subsetSize; i++){
            srcOffsetI = i + srcOffset;
            matDistanceRow.resize(1, _nbCtrlPt + _nbHomogeneousDim); //Beware not to forget to resize in parallelized loop //Beware to use row vector 
            matDistanceRow.topRightCorner(1, _nbHomogeneousDim) << 1.0, srcMesh->row(srcOffsetI);
            for (int j = 0; j < _nbCtrlPt; j++){
                matDistanceRow(0, j) = (_srcCtrlPt->row(j) - srcMesh->row(srcOffsetI)).norm(); //TODOThomas : factoriser eventuellement le calcul de distance avec le remplissage de la matrice selon le type de kernel MAIS ne SURTOUT pas faire de switch(kernel)
            }
            destMesh->row(i + destOffset) = matDistanceRow * *_solutionMat; //don't use noalias here !! row+noalias does not bring expected behavior!
        }
    }
    return true;
}

bool KrigingDeformation::ApplyDeformationDense(std::shared_ptr<MatrixXd > meshIO){
    if(!meshIO)
        return false;
    return ApplyDeformationDense(std::move(meshIO),std::move(meshIO));
}


void KrigingDeformation::ClearSystemMatrix(){
    _systemMatEuclid->resize(0,0);
    if(_initState>=InitState::ctrlPtInit)
        _initState=InitState::ctrlPtInit;
    if(_solverState == SolverSystemState::systemSolved)
        _solverState=SolverSystemState::systemCleared;
}


void KrigingDeformation::SetKernelType(KernelType kernelType){
    _kernelType=kernelType;
    if(_initState>=InitState::ctrlPtCleanedInit)
        _initState=InitState::ctrlPtCleanedInit;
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
    if (_kernelType == KernelType::geodesic)
        return  _systemMatGeodesic;
    return _systemMatEuclid;
}

std::shared_ptr<const MatrixXd> KrigingDeformation::GetSolutionMatrix(){
    return _solutionMat;
}

void KrigingDeformation::setCtrlPtWeight(std::shared_ptr<ArrayXd> ctrlPtWeight){
    _ctrlPtWeightArray=ctrlPtWeight;

    if(_initState>=InitState::ctrlPtInit && _initState<InitState::ctrlPtVerifInit && _ctrlPtWeightArray->size()!=_nbCtrlPt)
        *_ctrlPtWeightArray = ArrayXd::Zero(_nbCtrlPt);

    if(_initState>=InitState::ctrlPtCleanedInit && !_identicalCtrlPtId.empty() && ctrlPtWeight->size()!=_nbCtrlPt){
        ArrayXd* newWeights=new ArrayXd();
        newWeights->resize(_nbCtrlPt);

        unsigned int new_lastIt=0, nbElem=0, lastIt=0;
        auto curIt=_identicalCtrlPtId.begin();
        for(;curIt!=_identicalCtrlPtId.end();++curIt){
            nbElem = (*curIt)-lastIt;
            if(lastIt<_ctrlPtWeightArray->size() && nbElem>0){
                newWeights->middleRows(new_lastIt,nbElem) = _ctrlPtWeightArray->middleRows(lastIt,nbElem);
            }
            new_lastIt+=nbElem;
            lastIt=(*curIt)+1;
        }

        if(lastIt<_ctrlPtWeightArray->size()){
            newWeights->bottomRows(_ctrlPtWeightArray->size()-lastIt) = _ctrlPtWeightArray->bottomRows(_ctrlPtWeightArray->size()-lastIt);
        }
        _ctrlPtWeightArray.reset(newWeights);
        delete newWeights;
    }

    if(_initState>=InitState::correlationInit){
        _systemMatEuclid->topLeftCorner(_nbCtrlPt,_nbCtrlPt).diagonal()=*_ctrlPtWeightArray; 
        if (_kernelType == KernelType::geodesic)
            _systemMatGeodesic->topLeftCorner(_nbCtrlPt, _nbCtrlPt).diagonal() = *_ctrlPtWeightArray;
        _solverState=SolverSystemState::notSolved;
    }
}

std::shared_ptr<const ArrayXd> KrigingDeformation::getCtrlPtWeight(){
    return _ctrlPtWeightArray;
}
