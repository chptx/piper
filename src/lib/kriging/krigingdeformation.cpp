#include "krigingdeformation.h"
#include <vtkPointData.h>

#include <vtkDoubleArray.h> // to delete, just debugging
#include <vtkXMLUnstructuredGridWriter.h>
#include <vtkXMLPolyDataWriter.h>
#include <vtkCellData.h>

#include <iostream>
#include <exception>

#ifdef WIN32
#ifndef __func__
#define __func__ __FUNCTION__
#endif
#endif


KrigingDeformation::KrigingDeformation(std::shared_ptr< MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd> destCtrlPt)
    :_srcCtrlPt(srcCtrlPt),_destCtrlPt(destCtrlPt), _solverState(SolverSystemState::systemCleared),_kernelType(KernelType::euclidian), _solverType(SolverType::partialPivLU),
    _systemMatEuclid(NULL), _systemMatGeodesic(NULL), _solutionMat(NULL), _srcSurface(NULL)
{
    _ctrlPtWeightArray=std::make_shared<ArrayXd>(ArrayXd::Zero(_srcCtrlPt->rows()));
    initCtrlPt();
}

KrigingDeformation::KrigingDeformation(std::shared_ptr<MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt, std::shared_ptr< ArrayXd > ctrlPtWeight)
    :_srcCtrlPt(srcCtrlPt),_destCtrlPt(destCtrlPt),_ctrlPtWeightArray(ctrlPtWeight),
    _solverState(SolverSystemState::systemCleared),_kernelType(KernelType::euclidian), _solverType(SolverType::partialPivLU),
    _systemMatEuclid(NULL), _systemMatGeodesic(NULL), _solutionMat(NULL), _srcSurface(NULL)
{
    initCtrlPt();
}

KrigingDeformation::KrigingDeformation(std::shared_ptr<MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt,
        std::shared_ptr< ArrayXd > ctrlPtWeight, vtkSmartPointer<vtkPolyData> geodesicSurface)
    :_srcCtrlPt(srcCtrlPt), _destCtrlPt(destCtrlPt), _ctrlPtWeightArray(ctrlPtWeight), 
    _solverState(SolverSystemState::systemCleared), _kernelType(KernelType::geodesic), _solverType(SolverType::partialPivLU),
    _systemMatEuclid(NULL), _systemMatGeodesic(NULL), _solutionMat(NULL), _srcSurface(geodesicSurface)
{
    initCtrlPt();
    _geoDistCorrelation = vtkSmartPointer<vtkSurfaceDistance>::New();
    _geoDistCorrelation->SetComputeForSource(false);
    _geoDistCorrelation->SetInputData(_srcSurface);
}

KrigingDeformation::KrigingDeformation(std::shared_ptr<MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt, vtkSmartPointer<vtkPolyData> geodesicSurface)
    :_srcCtrlPt(srcCtrlPt), _destCtrlPt(destCtrlPt), _solverState(SolverSystemState::systemCleared), _kernelType(KernelType::geodesic), _solverType(SolverType::partialPivLU),
    _systemMatEuclid(NULL), _systemMatGeodesic(NULL), _solutionMat(NULL), _srcSurface(geodesicSurface)
{
    _ctrlPtWeightArray = std::make_shared<ArrayXd>(ArrayXd::Zero(_srcCtrlPt->rows()));
    initCtrlPt();
    _geoDistCorrelation = vtkSmartPointer<vtkSurfaceDistance>::New();
    _geoDistCorrelation->SetComputeForSource(false);
    _geoDistCorrelation->SetInputData(_srcSurface);
}

bool KrigingDeformation::FillSystemMatrixDense(std::shared_ptr< MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt)
{
    _srcCtrlPt = srcCtrlPt ;
    _destCtrlPt = destCtrlPt ;
    
    initCtrlPt();

    return FillSystemMatrixDense();
}

bool KrigingDeformation::FillSystemMatrixDense(std::shared_ptr< MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt, vtkSmartPointer<vtkPolyData> geodesicSurface)
{
    _srcCtrlPt = srcCtrlPt;
    _destCtrlPt = destCtrlPt;

    if (_srcSurface != geodesicSurface)
    {
        _lastGeoCorrelationTime = 0;
        _srcSurface = geodesicSurface;
        _geoDistCorrelation->SetInputData(_srcSurface);
    }

    initCtrlPt();
    return FillSystemMatrixDense();
}

bool KrigingDeformation::FillSystemMatrixDense(std::shared_ptr< MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt, std::shared_ptr< ArrayXd > ctrlPtWeight)
{
    _srcCtrlPt = srcCtrlPt;
    _destCtrlPt = destCtrlPt;
    _ctrlPtWeightArray = ctrlPtWeight;

    initCtrlPt();

    return FillSystemMatrixDense();
}

bool KrigingDeformation::FillSystemMatrixDense(std::shared_ptr< MatrixXd > srcCtrlPt, std::shared_ptr< MatrixXd > destCtrlPt,
    std::shared_ptr< ArrayXd > ctrlPtWeight, vtkSmartPointer<vtkPolyData> geodesicSurface)
{
    _srcCtrlPt = srcCtrlPt;
    _destCtrlPt = destCtrlPt;
    _ctrlPtWeightArray = ctrlPtWeight;
    if (_srcSurface != geodesicSurface)
    {
        _lastGeoCorrelationTime = 0;
        _srcSurface = geodesicSurface;
        _geoDistCorrelation->SetInputData(_srcSurface);
    }

    initCtrlPt();
    return FillSystemMatrixDense();
}

bool KrigingDeformation::FillSystemMatrixDense()
{
    initSystem();
    if (!computeCorrelationMatrix())
        return false;
    if(!verifyCtrlPtAreDistinct())
        return false;
    if(!autoRemoveIdenticalCtrlPt())
        return false;
    fillSystemWithCtrlPt();
    return true;
}

void KrigingDeformation::initSystem()
{
    try{
        if (_kernelType == KernelType::euclidian) // use dual kriging when using euclidean distance
            _systDestCtrlPt.resize(_nbCtrlPt+_nbHomogeneousDim,_nbDim);
        else if (_kernelType == KernelType::geodesic) // don't use drift part when using geodesic
            _systDestCtrlPt.resize(_nbCtrlPt, _nbDim);
    }
    catch(std::bad_alloc e)
    {
        std::stringstream s;
        size_t requestedSize = _nbCtrlPt * _nbDim;
        if (_kernelType != KernelType::geodesic)
            requestedSize += _nbHomogeneousDim * _nbDim;
        requestedSize *= sizeof(double); // convert to how many bytes
        requestedSize /= (1024 * 1024); // convert to MB
        s << "Failed to allocate enough memory for control points vector in kriging, number of control points: " 
            << _nbCtrlPt << ", required memory at least: " << requestedSize << " MB.";
        throw std::runtime_error(s.str());
    }

    try{
        _solutionMat = std::make_shared<MatrixXd>();
        if (_kernelType == KernelType::euclidian) // use dual kriging when using euclidean distance
            _solutionMat->resize(_nbCtrlPt+_nbHomogeneousDim,_nbDim); 
        else if (_kernelType == KernelType::geodesic) // don't use drift part when using geodesic
            _solutionMat->resize(_nbCtrlPt, _nbDim);
    }
    catch(std::bad_alloc e)
    {
        std::stringstream s;
        size_t requestedSize = _nbCtrlPt * _nbDim;
        if (_kernelType != KernelType::geodesic)
            requestedSize += _nbHomogeneousDim * _nbDim;
        requestedSize *= sizeof(double); // convert to how many bytes
        requestedSize /= (1024 * 1024); // convert to MB
        s << "Failed to allocate enough memory for solution matrix, number of control points: "
            << _nbCtrlPt << ", required memory at least: " << requestedSize << " MB.";
        throw std::runtime_error(s.str());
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
    }
    catch(std::bad_alloc e)
    {
        std::stringstream s;
        size_t requestedSize = (_nbCtrlPt + _nbHomogeneousDim) * (_nbCtrlPt + _nbHomogeneousDim) * 2; // we need two of these matrices
        if (_kernelType == KernelType::geodesic)
            requestedSize += _nbCtrlPt * _nbCtrlPt;
        requestedSize *= sizeof(double); // convert to how many bytes
        requestedSize /= (1024 * 1024); // convert to MB
        s << "Failed to allocate enough memory for kriging matrix, number of control points: " 
            << _nbCtrlPt << ", required memory at least: " << requestedSize << " MB.";
        throw std::runtime_error(s.str());
    }
    _systDestCtrlPt.topRows(_nbCtrlPt) = *_destCtrlPt;
    if (_kernelType == KernelType::euclidian)
        _systDestCtrlPt.bottomRows(_nbHomogeneousDim) = MatrixXd::Zero(_nbHomogeneousDim,_nbDim);
    _solverState = SolverSystemState::systemCleared;
}

bool KrigingDeformation::initCtrlPt()
{
    if(_srcCtrlPt->rows() == _destCtrlPt->rows() && _srcCtrlPt->cols() == _destCtrlPt->cols() )
    {
        _nbCtrlPt = _srcCtrlPt->rows();
        _nbDim = _srcCtrlPt->cols();
        _nbHomogeneousDim = _nbDim + 1;
        _solverState = SolverSystemState::systemCleared;
        if(_ctrlPtWeightArray->size() != _nbCtrlPt)
            *_ctrlPtWeightArray = ArrayXd::Zero(_nbCtrlPt);

        return true;
    }
    else return false;
}

bool KrigingDeformation::verifyCtrlPtAreDistinct()
{    
    if (_kernelType != KernelType::euclidian && _kernelType != KernelType::geodesic) // if it's not euclidean kernel, euclidean matrix was not yet computed -> compute it
        computeEuclidianDistCorrelationMatrix();

    _identicalCtrlPtId.clear();

#ifdef _OPENMP
    std::vector<std::vector<unsigned int> > identicalCtrlPtIdChunks;
    identicalCtrlPtIdChunks.resize(omp_get_max_threads());
    #pragma omp parallel
    {
        #pragma omp for nowait schedule(dynamic)
        for(int i=0;i<_nbCtrlPt;i++){
            for(int j=i+1;j<_nbCtrlPt;j++){
                if((*_systemMatEuclid)(i,j)<= minDuplicationDist)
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
     return true;//_identicalCtrlPtId.empty();
}

bool KrigingDeformation::autoRemoveIdenticalCtrlPt()
{
    if (!_identicalCtrlPtId.empty())
    {
        if (!autoRemoveCtrlPtDuplicates){
            std::string msg("Error, the Source Control-Point set provided contains one or more duplication. Remove duplication or use autoRemoveCtrlPtDuplication option. "
                + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
            return false;
        }
        // unmark the duplicate control points in the chosen_points array
        if (_kernelType == KernelType::geodesic)
        {    
            vtkSmartPointer<vtkBitArray> chosen = vtkBitArray::SafeDownCast(_srcSurface->GetPointData()->GetArray(_GEODESIC_CHOSENPOINTS));
            for (unsigned int dupl : _identicalCtrlPtId)
            {
                int chosenC = 0;
                for (int i = 0; i < chosen->GetNumberOfTuples(); i++)
                {
                    if (chosen->GetValue(i))
                    {
                        if (chosenC == dupl) // find the dupl-th control point in the chosen points array
                        {
                            chosen->SetValue(i, 0);
                            break;
                        }
                        chosenC++;
                    }
                }
            }
        }

        std::shared_ptr<MatrixXd> newCtrlPtSrc = std::make_shared<MatrixXd>();
        std::shared_ptr<MatrixXd> newCtrlPtDest = std::make_shared<MatrixXd>();
        std::shared_ptr<ArrayXd> newWeights = std::make_shared<ArrayXd>();
        std::shared_ptr<MatrixXd> newSystemMatEuclid = std::make_shared<MatrixXd>();
        std::shared_ptr<MatrixXd> newSystemMatGeodesic;
        if (_kernelType == KernelType::geodesic)
            newSystemMatGeodesic = std::make_shared<MatrixXd>();

        try{
            newCtrlPtSrc->resize(_nbCtrlPt - _identicalCtrlPtId.size(), _nbDim);
            newCtrlPtDest->resize(_nbCtrlPt - _identicalCtrlPtId.size(), _nbDim);
            newWeights->resize(_nbCtrlPt - _identicalCtrlPtId.size());
            if (_kernelType == KernelType::euclidian || _kernelType == KernelType::geodesic)
                newSystemMatEuclid->resize(_nbCtrlPt - _identicalCtrlPtId.size() + _nbHomogeneousDim, _nbCtrlPt - _identicalCtrlPtId.size() + _nbHomogeneousDim);
            if (_kernelType == KernelType::geodesic)
                newSystemMatGeodesic->resize(_nbCtrlPt - _identicalCtrlPtId.size(), _nbCtrlPt - _identicalCtrlPtId.size());
        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating matrices in " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }

        unsigned int new_lastIt = 0, nbElem = 0, lastIt = 0;
        auto curIt = _identicalCtrlPtId.begin();
        std::vector<int> lastItVec, nbElemVec, new_lastItVec;
        for (; curIt != _identicalCtrlPtId.end(); ++curIt){
            nbElem = (*curIt) - lastIt;
            if (lastIt<_nbCtrlPt && nbElem>0){
                newCtrlPtSrc->middleRows(new_lastIt, nbElem).noalias() = _srcCtrlPt->middleRows(lastIt, nbElem);
                newCtrlPtDest->middleRows(new_lastIt, nbElem).noalias() = _destCtrlPt->middleRows(lastIt, nbElem);
                newWeights->middleRows(new_lastIt, nbElem) = _ctrlPtWeightArray->middleRows(lastIt, nbElem);
                if (_kernelType == KernelType::euclidian || _kernelType == KernelType::geodesic){
                    newSystemMatEuclid->block(new_lastIt, new_lastIt, nbElem, nbElem).noalias() = _systemMatEuclid->block(lastIt, lastIt, nbElem, nbElem);
                    for (int i = 0; i < lastItVec.size(); i++){
                        newSystemMatEuclid->block(new_lastItVec[i], new_lastIt, nbElemVec[i], nbElem).noalias() = _systemMatEuclid->block(lastItVec[i], lastIt, nbElemVec[i], nbElem);
                        newSystemMatEuclid->block(new_lastIt, new_lastItVec[i], nbElem, nbElemVec[i]).noalias() = _systemMatEuclid->block(lastIt, lastItVec[i], nbElem, nbElemVec[i]);
                    }
                }
                if (_kernelType == KernelType::geodesic){
                    newSystemMatGeodesic->block(new_lastIt, new_lastIt, nbElem, nbElem).noalias() = _systemMatGeodesic->block(lastIt, lastIt, nbElem, nbElem);
                    for (int i = 0; i < lastItVec.size(); i++){
                        newSystemMatGeodesic->block(new_lastItVec[i], new_lastIt, nbElemVec[i], nbElem).noalias() = _systemMatGeodesic->block(lastItVec[i], lastIt, nbElemVec[i], nbElem);
                        newSystemMatGeodesic->block(new_lastIt, new_lastItVec[i], nbElem, nbElemVec[i]).noalias() = _systemMatGeodesic->block(lastIt, lastItVec[i], nbElem, nbElemVec[i]);
                    }
                }
                lastItVec.push_back(lastIt);
                nbElemVec.push_back(nbElem);
                new_lastItVec.push_back(new_lastIt);
            }

            new_lastIt += nbElem;
            lastIt = (*curIt) + 1;
        }

        if (lastIt < _nbCtrlPt){
            newCtrlPtSrc->bottomRows(_nbCtrlPt - lastIt).noalias() = _srcCtrlPt->bottomRows(_nbCtrlPt - lastIt);
            newCtrlPtDest->bottomRows(_nbCtrlPt - lastIt).noalias() = _destCtrlPt->bottomRows(_nbCtrlPt - lastIt);
            newWeights->bottomRows(_nbCtrlPt - lastIt) = _ctrlPtWeightArray->bottomRows(_nbCtrlPt - lastIt);
            if (_kernelType == KernelType::euclidian || _kernelType == KernelType::geodesic){
                newSystemMatEuclid->bottomRightCorner(_nbCtrlPt - lastIt + _nbHomogeneousDim, _nbCtrlPt - lastIt + _nbHomogeneousDim).noalias()
                    = _systemMatEuclid->bottomRightCorner(_nbCtrlPt - lastIt + _nbHomogeneousDim, _nbCtrlPt - lastIt + _nbHomogeneousDim);
                for (int i = 0; i < lastItVec.size(); i++){
                    newSystemMatEuclid->block(new_lastItVec[i], new_lastIt, nbElemVec[i], _nbCtrlPt - lastIt + _nbHomogeneousDim).noalias()
                        = _systemMatEuclid->block(lastItVec[i], lastIt, nbElemVec[i], _nbCtrlPt - lastIt + _nbHomogeneousDim);
                    newSystemMatEuclid->block(new_lastIt, new_lastItVec[i], _nbCtrlPt - lastIt + _nbHomogeneousDim, nbElemVec[i]).noalias()
                        = _systemMatEuclid->block(lastIt, lastItVec[i], _nbCtrlPt - lastIt + _nbHomogeneousDim, nbElemVec[i]);
                }
            }
            if (_kernelType == KernelType::geodesic){
                newSystemMatGeodesic->bottomRightCorner(_nbCtrlPt - lastIt, _nbCtrlPt - lastIt).noalias()
                    = _systemMatGeodesic->bottomRightCorner(_nbCtrlPt - lastIt, _nbCtrlPt - lastIt);
                for (int i = 0; i < lastItVec.size(); i++){
                    newSystemMatGeodesic->block(new_lastItVec[i], new_lastIt, nbElemVec[i], _nbCtrlPt - lastIt).noalias()
                        = _systemMatGeodesic->block(lastItVec[i], lastIt, nbElemVec[i], _nbCtrlPt - lastIt);
                    newSystemMatGeodesic->block(new_lastIt, new_lastItVec[i], _nbCtrlPt - lastIt, nbElemVec[i]).noalias()
                        = _systemMatGeodesic->block(lastIt, lastItVec[i], _nbCtrlPt - lastIt, nbElemVec[i]);
                }
            }
        }

        _nbCtrlPt -= _identicalCtrlPtId.size();

        _srcCtrlPt = newCtrlPtSrc;
        _destCtrlPt = newCtrlPtDest;
        _ctrlPtWeightArray = newWeights;

        if (_kernelType == KernelType::geodesic)
            _systDestCtrlPt.resize(_nbCtrlPt, _nbDim);
        else
        {
            _systDestCtrlPt.resize(_nbCtrlPt + _nbHomogeneousDim, _nbDim);
            _systDestCtrlPt.bottomRows(_nbHomogeneousDim) = MatrixXd::Zero(_nbHomogeneousDim, _nbDim);
        }
        _systDestCtrlPt.topRows(_nbCtrlPt) = *_destCtrlPt;

        if (_kernelType == KernelType::euclidian || _kernelType == KernelType::geodesic)
        {
            _systemMatEuclid = newSystemMatEuclid;
            if (_kernelType == KernelType::geodesic)
                _systemMatGeodesic = newSystemMatGeodesic;
        }
    }
    return true;
}



bool KrigingDeformation::computeCorrelationMatrix(){
    switch(_kernelType)
    {
        case KernelType::euclidian : {
            computeEuclidianDistCorrelationMatrix();
            break;
        }
        case KernelType::geodesic : {
            return computeGeodesicDistCorrelationMatrix();
            break;
        }
    }
    return true;
}

    
void KrigingDeformation::computeEuclidianDistCorrelationMatrix(){ //TODOThomas : changer ce nom et extraire seulement le kernel de calcul de distance ? a voir si tous les calculs de distance rentrent dans le cadre d'un kernel s'appliquant sur les meme donnees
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
    for(int i = 0; i < _nbCtrlPt; i++){
        coordTemp.resize(1,_nbDim); //Beware not to forget to resize in parallelized loop //Beware to use matrix as row vector and not vector which are column vector
        dist=0;/*
        int threadNum ;
        #ifdef _OPENMP
        threadNum=omp_get_thread_num();
        #else
        threadNum=0;
        #endif*/
        coordTemp.row(0) = (*_srcCtrlPt).row(i);
        for(int j = i + 1; j < _nbCtrlPt; j++){
            dist = ((*_srcCtrlPt).row(j) - coordTemp.row(0)).norm();
			(*_systemMatEuclid)(i,j)=dist;
			(*_systemMatEuclid)(j,i)=dist;
        }
	}
        
    _systemMatEuclid->topLeftCorner(_nbCtrlPt,_nbCtrlPt).diagonal() = *_ctrlPtWeightArray; 
}

bool KrigingDeformation::computeGeodesicDistCorrelationMatrix()
{
    if (_srcSurface == NULL)
        return false;
    // compute geodesic distance based on the provided surface mesh

    if (_srcSurface->GetPointData()->HasArray(_GEODESIC_CHOSENPOINTS)) // if some control points are specified, use only those
        _geoDistCorrelation->SetComputeOnlySubset(true);
    else if (_srcSurface->GetNumberOfPoints() != _nbCtrlPt) // else use all mesh points as control points
        return false;
    // compute the distance, but only if it hasn't been computed for the same mesh before
    if (_lastGeoCorrelationTime < _srcSurface->GetMTime())
    {
        _geoDistCorrelation->Update();
        _lastGeoCorrelationTime = _srcSurface->GetMTime();
    }
    std::shared_ptr<Eigen::MatrixXd> geoDis = _geoDistCorrelation->GetDistanceMatrix();
    // copy the result (the _systemMat also has additional rows and columns - keep them)
    for (int i = 0; i < _nbCtrlPt; i++)
    {
        for (int j = i + 1; j < _nbCtrlPt; j++)
        {
            double dist = (*geoDis)(i, j);
            (*_systemMatGeodesic)(i, j) = dist;
            (*_systemMatGeodesic)(j, i) = dist;
        }
    }  
    _systemMatGeodesic->diagonal() = *_ctrlPtWeightArray; // put nuggets
    computeEuclidianDistCorrelationMatrix(); // euclidean matrix is needed when computing the final deformation -> compute it too. it will also switch the _initState
    return true;
}

void KrigingDeformation::fillSystemWithCtrlPt()
{
    _systemMatEuclid->topRightCorner(_nbCtrlPt,_nbHomogeneousDim)<<MatrixXd::Ones(_nbCtrlPt,1),(*_srcCtrlPt);
	_systemMatEuclid->bottomLeftCorner(_nbHomogeneousDim,_nbCtrlPt)<<MatrixXd::Ones(1,_nbCtrlPt),(*_srcCtrlPt).transpose();
	_systemMatEuclid->bottomRightCorner(_nbHomogeneousDim,_nbHomogeneousDim)<<MatrixXd::Zero(_nbHomogeneousDim,_nbHomogeneousDim);
    _solverState = SolverSystemState::initializedNotSolved;
}

bool KrigingDeformation::SolveSystemMatrixDense(){

    if(_solverState == SolverSystemState::initializedNotSolved)
    {
        std::shared_ptr<MatrixXd> systemMat = _systemMatEuclid;
        if (_kernelType == KernelType::geodesic)
        {
            systemMat = _systemMatGeodesic;
            // for geodesic, transform displacement rather than actual position
            for (int i = 0; i < _nbCtrlPt; i++)
                _systDestCtrlPt.row(i) = (_systDestCtrlPt.row(i) - (*_srcCtrlPt).row(i));
        }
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
    return _solverState == SolverSystemState::systemSolved;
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
  /*      MatrixXd matDistanceGeodesic;
        matDistanceGeodesic.resize(subsetSize, _nbCtrlPt);
        matDistanceGeodesic = matDistanceEuclid * matTransform;*/


  /*      std::vector<std::string> toRemove;
        for (vtkIdType i = 0; i < modelDebug->GetPointData()->GetNumberOfArrays(); i++)
        {
            if (vtkBitArray::SafeDownCast(modelDebug->GetPointData()->GetArray(i)))
                toRemove.push_back(modelDebug->GetPointData()->GetArray(i)->GetName());
        }
        for (std::string tor : toRemove)
            modelDebug->GetPointData()->RemoveArray(tor.c_str());
        toRemove.clear();
        for (vtkIdType i = 0; i < modelDebug->GetCellData()->GetNumberOfArrays(); i++)
        {
            if (vtkBitArray::SafeDownCast(modelDebug->GetCellData()->GetArray(i)))
                toRemove.push_back(modelDebug->GetCellData()->GetArray(i)->GetName());
        }
        for (std::string tor : toRemove)
            modelDebug->GetCellData()->RemoveArray(tor.c_str());

        for (int k = 0; k < _nbCtrlPt; k++)
        {
            vtkSmartPointer<vtkDoubleArray> bih = vtkSmartPointer<vtkDoubleArray>::New();
            bih->SetNumberOfValues(modelDebug->GetNumberOfPoints());
            vtkSmartPointer<vtkDoubleArray> euclid = vtkSmartPointer<vtkDoubleArray>::New();
            euclid->SetNumberOfValues(modelDebug->GetNumberOfPoints());
            std::stringstream s;
            s << "biharmonic" << k;
            bih->SetName(s.str().c_str());
            s.clear();
            s.str("");
            s << "euclid" << k;
            euclid->SetName(s.str().c_str());
            for (vtkIdType i = 0; i < bih->GetNumberOfTuples(); i++)
            {
                bih->SetValue(i, matDistanceGeodesic(i, k));
                euclid->SetValue(i, matDistanceEuclid(i, k));
            }
            modelDebug->GetPointData()->AddArray(bih);
            modelDebug->GetPointData()->AddArray(euclid);
        }

        vtkSmartPointer<vtkXMLUnstructuredGridWriter> wr = vtkSmartPointer<vtkXMLUnstructuredGridWriter>::New();
        wr->SetInputData(modelDebug);
        wr->SetFileName("d:\\child.vtu");
        wr->Write();*/

        MatrixXd matDistanceGeodesicSkinOnly;
        matDistanceGeodesicSkinOnly.resize(subsetSize, _nbCtrlPt);
        vtkSmartPointer<vtkSurfaceDistance> geo = vtkSmartPointer<vtkSurfaceDistance>::New();
        geo->SetInputData(_srcSurface);
        geo->SetComputeForSource(false);
        geo->SetComputeOnlySubset(false);
        geo->Update();
        std::shared_ptr<MatrixXd> matGeo = geo->GetDistanceMatrix();
        vtkSmartPointer<vtkBitArray> chosen = vtkBitArray::SafeDownCast(_srcSurface->GetPointData()->GetArray(_GEODESIC_CHOSENPOINTS));
        for (int i = 0; i < subsetSize; i++){
            srcOffsetI = i + srcOffset;
            int chosenC = 0;
            for (int j = 0; j < chosen->GetNumberOfTuples(); j++)
            {
                if (chosen->GetValue(j))
                    matDistanceGeodesicSkinOnly(i, chosenC++) = (*matGeo)(srcOffsetI, j);
            }
        }

  /*      toRemove.clear();
        for (vtkIdType i = 0; i < _srcSurface->GetPointData()->GetNumberOfArrays(); i++)
        {
            if (vtkBitArray::SafeDownCast(_srcSurface->GetPointData()->GetArray(i)))
                toRemove.push_back(_srcSurface->GetPointData()->GetArray(i)->GetName());
        }
        for (std::string tor : toRemove)
            _srcSurface->GetPointData()->RemoveArray(tor.c_str());
        toRemove.clear();
        for (vtkIdType i = 0; i < _srcSurface->GetCellData()->GetNumberOfArrays(); i++)
        {
            if (vtkBitArray::SafeDownCast(_srcSurface->GetCellData()->GetArray(i)))
                toRemove.push_back(_srcSurface->GetCellData()->GetArray(i)->GetName());
        }
        for (std::string tor : toRemove)
            _srcSurface->GetCellData()->RemoveArray(tor.c_str());

        for (int k = 0; k < _nbCtrlPt; k++)
        {
            vtkSmartPointer<vtkDoubleArray> bih = vtkSmartPointer<vtkDoubleArray>::New();
            bih->SetNumberOfValues(_srcSurface->GetNumberOfPoints());
            std::stringstream s;
            s << "biharmonic" << k;
            bih->SetName(s.str().c_str());
            for (vtkIdType i = 0; i < bih->GetNumberOfTuples(); i++)
            {
                bih->SetValue(i, matDistanceGeodesicSkinOnly(i, k));
            }
            _srcSurface->GetPointData()->AddArray(bih);
        }

        vtkSmartPointer<vtkXMLPolyDataWriter> wrp = vtkSmartPointer<vtkXMLPolyDataWriter>::New();
        wrp->SetInputData(_srcSurface);
        wrp->SetFileName("d:\\child.vtp");
        wrp->Write();*/

        // apply geodesic deformation matrix
        (*destMesh).bottomLeftCorner((destMesh->rows() - destOffset), destMesh->cols()) = matDistanceGeodesicSkinOnly * *_solutionMat;
        // the solution is only displacement -> add it to the source
        (*destMesh).bottomLeftCorner((destMesh->rows() - destOffset), destMesh->cols()) = 
            (*srcMesh).bottomLeftCorner((srcMesh->rows() - srcOffset), srcMesh->cols()) + (*destMesh).bottomLeftCorner((destMesh->rows() - destOffset), destMesh->cols());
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
    if (_systemMatGeodesic)
        _systemMatGeodesic->resize(0, 0);
    _solverState=SolverSystemState::systemCleared;
}


void KrigingDeformation::SetKernelType(KernelType kernelType){
    _kernelType = kernelType;
    _solverState = SolverSystemState::systemCleared;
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

void KrigingDeformation::setCtrlPtWeight(std::shared_ptr<ArrayXd> ctrlPtWeight)
{
    ArrayXd* newWeights=new ArrayXd();
    newWeights->resize(_nbCtrlPt);

    unsigned int new_lastIt=0, nbElem=0, lastIt=0;
    auto curIt=_identicalCtrlPtId.begin();
    for(;curIt!=_identicalCtrlPtId.end();++curIt){
        nbElem = (*curIt)-lastIt;
        if (lastIt < ctrlPtWeight->size() && nbElem>0){
            newWeights->middleRows(new_lastIt, nbElem) = ctrlPtWeight->middleRows(lastIt, nbElem);
        }
        new_lastIt+=nbElem;
        lastIt=(*curIt)+1;
    }

    if (lastIt < ctrlPtWeight->size()){
        newWeights->bottomRows(ctrlPtWeight->size() - lastIt) = ctrlPtWeight->bottomRows(ctrlPtWeight->size() - lastIt);
    }
    _ctrlPtWeightArray.reset(newWeights);
    delete newWeights;

    if (_solverState >= SolverSystemState::initializedNotSolved){
        _systemMatEuclid->topLeftCorner(_nbCtrlPt, _nbCtrlPt).diagonal() = *_ctrlPtWeightArray;
        if (_kernelType == KernelType::geodesic)
            _systemMatGeodesic->topLeftCorner(_nbCtrlPt, _nbCtrlPt).diagonal() = *_ctrlPtWeightArray;
        _solverState = SolverSystemState::initializedNotSolved;
    }
}

std::shared_ptr<const ArrayXd> KrigingDeformation::getCtrlPtWeight(){
    return _ctrlPtWeightArray;
}
