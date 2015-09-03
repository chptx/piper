#include "bodyDimPersPiperInterface.h"
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <memory>


#ifdef _OPENMP
#include "omp.h"
#endif

#ifdef WIN32
#ifndef __func__
#define __func__ __FUNCTION__
#endif
#endif

BodyDimPersPiperInterface::BodyDimPersPiperInterface()//:krigingDeformer(nullptr)
{
    srcCtrlPt = std::make_shared<MatrixXd>();//<double,Dynamic,Dynamic,ColMajor> >();
    destCtrlPt = std::make_shared<MatrixXd>();
    srcMesh = std::make_shared<MatrixXd>();
    destMesh = std::make_shared<MatrixXd>();
    ctrlPtWeight = std::make_shared<ArrayXd>();
}

BodyDimPersPiperInterface::~BodyDimPersPiperInterface()
{
    srcCtrlPt->resize(0,0); 
    destCtrlPt->resize(0,0);
    srcMesh->resize(0,0);
    destMesh->resize(0,0); 
    ctrlPtWeight->resize(0);
}


void BodyDimPersPiperInterface::setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight)
{
    try{
        if(piperSrcCtrlPt.size()!=0 && piperTargetCtrlPt.size()!=0 ){
            srcCtrlPt->resize(piperSrcCtrlPt.size(),3);
            destCtrlPt->resize(piperTargetCtrlPt.size(),3);
            if(piperCtrlPtWeight.size()!=0)
                ctrlPtWeight->resize(piperCtrlPtWeight.size());

            #pragma omp parallel
            {
                #pragma omp for schedule(dynamic)
                for(int i = 0 ; i < piperSrcCtrlPt.size() ; ++i){
                    (*srcCtrlPt)(i,0) = piperSrcCtrlPt[i][0];
					(*srcCtrlPt)(i,1) = piperSrcCtrlPt[i][1];
                    (*srcCtrlPt)(i,2) = piperSrcCtrlPt[i][2];
                }
                #pragma omp for schedule(dynamic)
                for(int i = 0; i < piperTargetCtrlPt.size() ; ++i){
                    (*destCtrlPt)(i,0) = piperTargetCtrlPt[i][0];
                    (*destCtrlPt)(i,1) = piperTargetCtrlPt[i][1];
                    (*destCtrlPt)(i,2) = piperTargetCtrlPt[i][2];
                }
                #pragma omp for schedule(dynamic)
                for(int i = 0; i < piperCtrlPtWeight.size() ; ++i){
                    (*ctrlPtWeight)(i) = piperCtrlPtWeight[i];
                }                
            }

        }

    }
    catch(std::bad_alloc e)
    {
            std::string msg("Bad Alloc creating srcCtrlPt / destCtrlPt in function "+std::string(__func__)+" in "+std::string(__FILE__)); 
            throw std::runtime_error(msg.c_str());
    }
    
}

void BodyDimPersPiperInterface::setControlPoints(piper::hbm::FEModel const& model, piper::hbm::SId const& piperSrcCtrlPt, piper::hbm::SId const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight)
{
    try{
        if(piperSrcCtrlPt.size()!=0 && piperTargetCtrlPt.size()!=0 && piperSrcCtrlPt.size() == piperTargetCtrlPt.size()){
            srcCtrlPt->resize(piperSrcCtrlPt.size(),3);
            destCtrlPt->resize(piperTargetCtrlPt.size(),3);
            if(piperCtrlPtWeight.size()!=0)
                ctrlPtWeight->resize(piperCtrlPtWeight.size());

#ifdef _OPENMP 
            int max_threads = omp_get_max_threads();
#else
            int max_threads = 1;
#endif
            
            std::vector<std::pair<piper::hbm::SId::iterator, piper::hbm::SId::iterator> > chunkSrcCtrlPts;
            std::vector<std::pair<piper::hbm::SId::iterator, piper::hbm::SId::iterator> > chunkTargetCtrlPts;
            std::vector<int> chunkId;
            chunkSrcCtrlPts.reserve(max_threads); 
            chunkTargetCtrlPts.reserve(max_threads); 

            size_t chunk_size= piperSrcCtrlPt.size() / max_threads;

            auto cur_iter_srcCtrlPt = piperSrcCtrlPt.begin();
            auto cur_iter_targetCtrlPt = piperTargetCtrlPt.begin();
            int id=0;
            for(int i = 0; i < max_threads - 1; ++i)
            {
               auto last_iter_srcCtrlPt = cur_iter_srcCtrlPt;
               auto last_iter_targetCtrlPt = cur_iter_targetCtrlPt;
               std::advance(cur_iter_srcCtrlPt, chunk_size);
               std::advance(cur_iter_targetCtrlPt, chunk_size);
               chunkSrcCtrlPts.push_back(std::make_pair(last_iter_srcCtrlPt, cur_iter_srcCtrlPt));
               chunkTargetCtrlPts.push_back(std::make_pair(last_iter_targetCtrlPt, cur_iter_targetCtrlPt));
               chunkId.push_back(id);
               id+=chunk_size;
            }
            chunkSrcCtrlPts.push_back(std::make_pair(cur_iter_srcCtrlPt, piperSrcCtrlPt.end()));
            chunkTargetCtrlPts.push_back(std::make_pair(cur_iter_targetCtrlPt, piperTargetCtrlPt.end()));
            chunkId.push_back(id);


            #pragma omp parallel shared(chunkSrcCtrlPts,chunkTargetCtrlPts)
            {
                #pragma omp for schedule(dynamic) 
                for(int k=0; k < max_threads; ++k){
                    int i=chunkId[k];
                    for(auto it = chunkSrcCtrlPts[k].first; it != chunkSrcCtrlPts[k].second ; ++i, ++it){
                        (*srcCtrlPt)(i,0) = model.getNode(*it).getCoordX();
                        (*srcCtrlPt)(i,1) = model.getNode(*it).getCoordY();
                        (*srcCtrlPt)(i,2) = model.getNode(*it).getCoordZ();
                    }
                }
                #pragma omp for schedule(dynamic) 
                for(int k=0; k < max_threads; ++k){
                    int i=chunkId[k];
                    for(auto it = chunkTargetCtrlPts[k].first; it!=chunkTargetCtrlPts[k].second ; ++i,++it){
                        (*destCtrlPt)(i,0) = model.getNode(*it).getCoordX();
                        (*destCtrlPt)(i,1) = model.getNode(*it).getCoordY();
                        (*destCtrlPt)(i,2) = model.getNode(*it).getCoordZ();
                    }
                }
                #pragma omp for schedule(dynamic)
                for(int i = 0; i < piperCtrlPtWeight.size() ; ++i){
                    (*ctrlPtWeight)(i) = piperCtrlPtWeight[i];
                }                
            }

        }

    }
    catch(std::bad_alloc e)
    {
            std::string msg("Bad Alloc creating srcCtrlPt / destCtrlPt in function "+std::string(__func__)+" in "+std::string(__FILE__)); 
            throw std::runtime_error(msg.c_str());
    }
    
}


void BodyDimPersPiperInterface::compute(bool autoRemoveCtrlPtDuplication, double minDuplicationDist)
{
    if(srcCtrlPt->size() != destCtrlPt->size() || srcCtrlPt->size()==0){
        std::string msg("Error, Source and Target ControlPoints number do not match or are empty, in function "+std::string(__func__)+" in "+std::string(__FILE__)); 
        throw std::runtime_error(msg.c_str());
    }
    try
    {
      /*  if(ctrlPtWeight->size()==0)
            krigingDeformer.reset(new KrigingDeformation(srcCtrlPt,destCtrlPt));
        else
            krigingDeformer.reset(new KrigingDeformation(srcCtrlPt,destCtrlPt,ctrlPtWeight));
        //krigingDeformer->SetSolverType(KrigingDeformation::partialPivLU);
        krigingDeformer->FillSystemMatrixDense(autoRemoveCtrlPtDuplication,minDuplicationDist);
        krigingDeformer->SolveSystemMatrixDense();*/
    }
    catch(std::exception &e){
        throw ;
    }
}

void BodyDimPersPiperInterface::reCompute()
{
    try
    {
       /* if(!krigingDeformer->SolveSystemMatrixDense())
        {        
            std::string msg("Error, run compute first - system not initialised."+std::string(__func__)+" in "+std::string(__FILE__)); 
            throw std::runtime_error(msg.c_str());
        }*/
    }
    catch(std::exception &e){
        throw ;
    }
}

void BodyDimPersPiperInterface::applyDeformation(Nodes& srcNodes, Nodes* outputNodes)
{
   /* if(srcNodes.size()==0 || krigingDeformer==nullptr)
        throw std::runtime_error("Error, srcNodes matrix is empty or compute was not performed");
        */
    try{
        srcMesh->resize(srcNodes.size(),3);
        destMesh->resize(srcNodes.size(),3);
    }
    catch(std::bad_alloc e)
    {
        std::string msg("Bad Alloc creating srcMesh destMesh in function "+std::string(__func__)+" in "+std::string(__FILE__)); 
        throw std::runtime_error(msg.c_str());
    }

#ifdef _OPENMP //parallel loop over std::map since VStudio 2012/2013 does not handle OPENMP3.0 and TASK construct 
    int max_threads = omp_get_max_threads();
    std::vector<std::tuple<Nodes::const_iterator,Nodes::const_iterator,int> > chunks;
    chunks.reserve(max_threads); 
    size_t chunk_size= srcNodes.size() / max_threads;
    auto cur_iter = srcNodes.begin();
    for(int i = 0; i < max_threads - 1; ++i)
    {
        auto last_iter = cur_iter;
        std::advance(cur_iter, chunk_size);
        chunks.push_back(std::make_tuple(last_iter, cur_iter,i*chunk_size));
    }
    chunks.push_back(std::make_tuple(cur_iter, srcNodes.end(),(max_threads - 1)*chunk_size));

    #pragma omp parallel shared(chunks)
    {
        #pragma omp for
        for(int i = 0; i < max_threads; ++i){
            int j = std::get<2>(chunks[i]);
            for(auto it = std::get<0>(chunks[i]); it != std::get<1>(chunks[i]); ++it,++j){
                (*srcMesh)(j,0) = (*it).second->getCoordX();
                (*srcMesh)(j,1) = (*it).second->getCoordY();
                (*srcMesh)(j,2) = (*it).second->getCoordZ();
            }
        }
    }
#else
    int i=0;
    for(Nodes::const_iterator it = srcNodes.begin() ; it!= srcNodes.end() ; ++it,++i){
        (*srcMesh)(i,0) = (*it).second->getCoordX();
        (*srcMesh)(i,1) = (*it).second->getCoordY();
        (*srcMesh)(i,2) = (*it).second->getCoordZ();
    }
#endif

   /* if(!krigingDeformer->ApplyDeformationDense(srcMesh,destMesh))
           throw std::runtime_error("Error, one or more matrix is empty (srcCtrlPt, destCtrlPt, srcMesh) or compute was not performed");
           */

#ifdef _OPENMP //parallel loop over std::map since VStudio 2012/2013 does not handle OPENMP3.0 and TASK construct 
    chunks.clear();
    chunks.reserve(max_threads); 
    chunk_size= outputNodes->size() / max_threads;
    cur_iter = outputNodes->begin();
    for(int i = 0; i < max_threads - 1; ++i)
    {
        auto last_iter = cur_iter;
        std::advance(cur_iter, chunk_size);
        chunks.push_back(std::make_tuple(last_iter, cur_iter,i*chunk_size));
    }
    chunks.push_back(std::make_tuple(cur_iter, outputNodes->end(),(max_threads - 1)*chunk_size));

    #pragma omp parallel shared(chunks)
    {
        #pragma omp for
        for(int i = 0; i < max_threads; ++i){
            int j = std::get<2>(chunks[i]);
            for(auto it = std::get<0>(chunks[i]); it != std::get<1>(chunks[i]); ++it,++j)
                (*it).second->setCoord((*destMesh)(j,0),(*destMesh)(j,1),(*destMesh)(j,2)) ;
        }
    }
#else
    i=0;
    for(Nodes::const_iterator it = outputNodes->begin() ; it!= outputNodes->end() ; ++it,++i){
        (*it).second->setCoord((*destMesh)(i,0),(*destMesh)(i,1),(*destMesh)(i,2)) ;
    }
#endif

}

