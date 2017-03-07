#include "KrigingPiperInterface.h"
#include "hbm/VtkSelectionTools.h"
#include "vtkSurfaceDistance/vtkSurfaceDistance.h"

#include <vtkPointData.h>
#include <vtkKdTreePointLocator.h>
#include <vtkMath.h>


#include <fstream>

#ifdef WIN32
#ifndef __func__
#define __func__ __FUNCTION__
#endif
#endif

using namespace piper::hbm;
using namespace Eigen;

namespace piper
{
    double const KrigingPiperInterface::krigingDuplPointLimit = 0.01;

    // for each chosen node in the geodesic mesh, this array contains the nid of the point the chosen node represents 
    // which does not necessarily have to be the same node - for control points that do not lie on the surface, the closest node on the surface represents them
#define _PIPER_NID_MAP_CLOSESTNODES "nids_of_CP_repreByClosestNodes"

    KrigingPiperInterface::KrigingPiperInterface() :krigingDeformer(nullptr)
    {
        srcCtrlPt = std::make_shared<MatrixXd>();//<double,Dynamic,Dynamic,ColMajor> >();
        destCtrlPt = std::make_shared<MatrixXd>();
        srcMesh = std::make_shared<MatrixXd>();
        destMesh = std::make_shared<MatrixXd>();
        ctrlPtWeight = std::make_shared<ArrayXd>();
        _surfaceGeodesicMesh = NULL;
    }

    KrigingPiperInterface::~KrigingPiperInterface()
    {
        srcCtrlPt->resize(0, 0);
        destCtrlPt->resize(0, 0);
        srcMesh->resize(0, 0);
        destMesh->resize(0, 0);
        ctrlPtWeight->resize(0);
    }

    void KrigingPiperInterface::testWithRandomValues(int nbCtrlPt, int nbDim)
    {
        srand((unsigned int)time(0));
        try{
            // std::cout <<std::endl<<"Random generation selected : " << nbCtrlPt << " ctrlPt, "<< nbNodes <<" node" <<std::endl; 
            srcCtrlPt->resize(nbCtrlPt, nbDim);
            destCtrlPt->resize(nbCtrlPt, nbDim);
            srcCtrlPt->noalias() = MatrixXd::Random(nbCtrlPt, nbDim);
            destCtrlPt->noalias() = MatrixXd::Random(nbCtrlPt, nbDim) * 10;
        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating srcCtrlPt / destCtrlPt / srcMesh in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }
        compute();
    }

    void KrigingPiperInterface::setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt, double nuggetForAllPoints)
    {
        if (nuggetForAllPoints != 0)
        {
            ctrlPtWeight->resize(piperSrcCtrlPt.size());
            for (int i = 0; i < piperSrcCtrlPt.size(); ++i)
                (*ctrlPtWeight)(i) = nuggetForAllPoints;
        }
        setControlPoints(piperSrcCtrlPt, piperTargetCtrlPt, std::vector<double>());
    }

    void KrigingPiperInterface::setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt,
        double nuggetForAllPoints, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic)
    {
        if (nuggetForAllPoints != 0)
        {
            ctrlPtWeight->resize(piperSrcCtrlPt.size());
            for (int i = 0; i < piperSrcCtrlPt.size(); ++i)
                (*ctrlPtWeight)(i) = nuggetForAllPoints;
        }
        setControlPoints(piperSrcCtrlPt, piperTargetCtrlPt, std::vector<double>(), surfaceMeshGeodesic);
    }

    void KrigingPiperInterface::setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt,
        std::vector<double> const& piperCtrlPtWeight, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic)
    {
        try{
            if (piperSrcCtrlPt.size() != 0 && piperTargetCtrlPt.size() != 0)
            {
                std::vector<Coord> reorderedSrcCtrlPt;
                std::vector<Coord> reorderedTargetCtrlPt;
                std::vector<double> reorderedCtrlPtWeight;
                preprocessGeodesicMesh(surfaceMeshGeodesic, piperSrcCtrlPt, piperTargetCtrlPt, piperCtrlPtWeight,
                    &reorderedSrcCtrlPt, &reorderedTargetCtrlPt, &reorderedCtrlPtWeight);

                srcCtrlPt->resize(reorderedSrcCtrlPt.size(), 3);
                destCtrlPt->resize(reorderedTargetCtrlPt.size(), 3);
                if (reorderedCtrlPtWeight.size() != 0)
                    ctrlPtWeight->resize(reorderedCtrlPtWeight.size());

#pragma omp parallel
                {
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < reorderedSrcCtrlPt.size(); ++i){
                        (*srcCtrlPt)(i, 0) = reorderedSrcCtrlPt[i][0];
                        (*srcCtrlPt)(i, 1) = reorderedSrcCtrlPt[i][1];
                        (*srcCtrlPt)(i, 2) = reorderedSrcCtrlPt[i][2];
                    }
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < reorderedTargetCtrlPt.size(); ++i){
                        (*destCtrlPt)(i, 0) = reorderedTargetCtrlPt[i][0];
                        (*destCtrlPt)(i, 1) = reorderedTargetCtrlPt[i][1];
                        (*destCtrlPt)(i, 2) = reorderedTargetCtrlPt[i][2];
                    }
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < reorderedCtrlPtWeight.size(); ++i){
                        (*ctrlPtWeight)(i) = reorderedCtrlPtWeight[i];
                    }
                }
            }
        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating srcCtrlPt / destCtrlPt in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }

    }


    void KrigingPiperInterface::setControlPoints(std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight)
    {
        try{
            if (piperSrcCtrlPt.size() != 0 && piperTargetCtrlPt.size() != 0){
                srcCtrlPt->resize(piperSrcCtrlPt.size(), 3);
                destCtrlPt->resize(piperTargetCtrlPt.size(), 3);
                if (piperCtrlPtWeight.size() != 0)
                    ctrlPtWeight->resize(piperCtrlPtWeight.size());

#pragma omp parallel
                {
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < piperSrcCtrlPt.size(); ++i){
                        (*srcCtrlPt)(i, 0) = piperSrcCtrlPt[i][0];
                        (*srcCtrlPt)(i, 1) = piperSrcCtrlPt[i][1];
                        (*srcCtrlPt)(i, 2) = piperSrcCtrlPt[i][2];
                    }
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < piperTargetCtrlPt.size(); ++i){
                        (*destCtrlPt)(i, 0) = piperTargetCtrlPt[i][0];
                        (*destCtrlPt)(i, 1) = piperTargetCtrlPt[i][1];
                        (*destCtrlPt)(i, 2) = piperTargetCtrlPt[i][2];
                    }
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < piperCtrlPtWeight.size(); ++i){
                        (*ctrlPtWeight)(i) = piperCtrlPtWeight[i];
                    }
                }
            }
            this->_surfaceGeodesicMesh = NULL;
        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating srcCtrlPt / destCtrlPt in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }

    }

    void KrigingPiperInterface::setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt,
        std::vector<Coord> const& piperTargetCtrlPt, double nuggetForAllPoints, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic)
    {
        if (nuggetForAllPoints)
        {
            ctrlPtWeight->resize(piperSrcCtrlPt.size());
            for (int i = 0; i < piperSrcCtrlPt.size(); ++i)
                (*ctrlPtWeight)(i) = nuggetForAllPoints;
        }
        setControlPoints(model, piperSrcCtrlPt, piperTargetCtrlPt, std::vector<double>(), surfaceMeshGeodesic);
    }

    void KrigingPiperInterface::setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt,
        std::vector<Coord> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic)
    {
        try{
            size_t npts = piperSrcCtrlPt.size();
            if (npts != 0 && piperTargetCtrlPt.size() != 0 && npts == piperTargetCtrlPt.size())
            {
                piper::hbm::VId reorderedSrcCtrlPt;
                std::vector<Coord> reorderedTargetCtrlPt;
                std::vector<double> reorderedCtrlPtWeight;
                preprocessGeodesicMesh(model, surfaceMeshGeodesic, piperSrcCtrlPt, piperTargetCtrlPt, piperCtrlPtWeight,
                    &reorderedSrcCtrlPt, &reorderedTargetCtrlPt, &reorderedCtrlPtWeight);

                srcCtrlPt->resize(reorderedSrcCtrlPt.size(), 3);
                destCtrlPt->resize(reorderedTargetCtrlPt.size(), 3);
                if (reorderedCtrlPtWeight.size() != 0)
                    ctrlPtWeight->resize(reorderedCtrlPtWeight.size());

#ifdef _OPENMP 
                int max_threads = omp_get_max_threads();
#else
                int max_threads = 1;
#endif

                std::vector<std::pair<piper::hbm::VId::const_iterator, piper::hbm::VId::const_iterator> > chunkSrcCtrlPts;
                std::vector<size_t> chunkId;
                chunkSrcCtrlPts.reserve(max_threads);

                size_t chunk_size = reorderedSrcCtrlPt.size() / max_threads;

                auto cur_iter_srcCtrlPt = reorderedSrcCtrlPt.begin();
                size_t id = 0;
                for (int i = 0; i < max_threads - 1; ++i)
                {
                    auto last_iter_srcCtrlPt = cur_iter_srcCtrlPt;
                    std::advance(cur_iter_srcCtrlPt, chunk_size);
                    chunkSrcCtrlPts.push_back(std::make_pair(last_iter_srcCtrlPt, cur_iter_srcCtrlPt));
                    chunkId.push_back(id);
                    id += chunk_size;
                }
                chunkSrcCtrlPts.push_back(std::make_pair(cur_iter_srcCtrlPt, reorderedSrcCtrlPt.end()));
                chunkId.push_back(id);

#pragma omp parallel
                {
#pragma omp for schedule(dynamic) 
                    for (int k = 0; k < max_threads; ++k){
                        size_t i = chunkId[k];
                        for (auto it = chunkSrcCtrlPts[k].first; it != chunkSrcCtrlPts[k].second; ++i, ++it)
                        {
                            Node n = model.getNode(*it);
                            (*srcCtrlPt)(i, 0) = n.getCoordX();
                            (*srcCtrlPt)(i, 1) = n.getCoordY();
                            (*srcCtrlPt)(i, 2) = n.getCoordZ();
                        }
                    }
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < reorderedTargetCtrlPt.size(); ++i){
                        (*destCtrlPt)(i, 0) = reorderedTargetCtrlPt[i][0];
                        (*destCtrlPt)(i, 1) = reorderedTargetCtrlPt[i][1];
                        (*destCtrlPt)(i, 2) = reorderedTargetCtrlPt[i][2];
                    }
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < reorderedCtrlPtWeight.size(); ++i){
                        (*ctrlPtWeight)(i) = reorderedCtrlPtWeight[i];
                    }
                }
            }
        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating srcCtrlPt / destCtrlPt in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }
    }

    void KrigingPiperInterface::setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt,
        piper::hbm::VId const& piperTargetCtrlPt, double nuggetForAllPoints, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic)
    {
        if (nuggetForAllPoints)
        {
            ctrlPtWeight->resize(piperSrcCtrlPt.size());
            for (int i = 0; i < piperSrcCtrlPt.size(); ++i)
                (*ctrlPtWeight)(i) = nuggetForAllPoints;
        }
        setControlPoints(model, piperSrcCtrlPt, piperTargetCtrlPt, std::vector<double>(), surfaceMeshGeodesic);
    }

    void KrigingPiperInterface::setControlPoints(piper::hbm::FEModel const& model, piper::hbm::VId const& piperSrcCtrlPt,
        piper::hbm::VId const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic)
    {
        try{
            size_t npts = piperSrcCtrlPt.size();
            if (npts != 0 && piperTargetCtrlPt.size() != 0 && npts == piperTargetCtrlPt.size())
            {
                piper::hbm::VId reorderedSrcCtrlPt;
                piper::hbm::VId reorderedTargetCtrlPt;
                std::vector<double> reorderedCtrlPtWeight;
                preprocessGeodesicMesh(model, surfaceMeshGeodesic, piperSrcCtrlPt, piperTargetCtrlPt, piperCtrlPtWeight,
                    &reorderedSrcCtrlPt, &reorderedTargetCtrlPt, &reorderedCtrlPtWeight);

                srcCtrlPt->resize(reorderedSrcCtrlPt.size(), 3);
                destCtrlPt->resize(reorderedTargetCtrlPt.size(), 3);

                if (reorderedCtrlPtWeight.size() != 0)
                    ctrlPtWeight->resize(reorderedCtrlPtWeight.size());

#ifdef _OPENMP 
                int max_threads = omp_get_max_threads();
#else
                int max_threads = 1;
#endif

                std::vector<std::pair<piper::hbm::VId::const_iterator, piper::hbm::VId::const_iterator> > chunkSrcCtrlPts;
                std::vector<std::pair<piper::hbm::VId::const_iterator, piper::hbm::VId::const_iterator> > chunkTargetCtrlPts;
                std::vector<size_t> chunkId;
                chunkSrcCtrlPts.reserve(max_threads);
                chunkTargetCtrlPts.reserve(max_threads);

                size_t chunk_size = reorderedSrcCtrlPt.size() / max_threads;

                auto cur_iter_srcCtrlPt = reorderedSrcCtrlPt.begin();
                auto cur_iter_targetCtrlPt = reorderedTargetCtrlPt.begin();
                size_t id = 0;
                for (int i = 0; i < max_threads - 1; ++i)
                {
                    auto last_iter_srcCtrlPt = cur_iter_srcCtrlPt;
                    auto last_iter_targetCtrlPt = cur_iter_targetCtrlPt;
                    std::advance(cur_iter_srcCtrlPt, chunk_size);
                    std::advance(cur_iter_targetCtrlPt, chunk_size);
                    chunkSrcCtrlPts.push_back(std::make_pair(last_iter_srcCtrlPt, cur_iter_srcCtrlPt));
                    chunkTargetCtrlPts.push_back(std::make_pair(last_iter_targetCtrlPt, cur_iter_targetCtrlPt));
                    chunkId.push_back(id);
                    id += chunk_size;
                }
                chunkSrcCtrlPts.push_back(std::make_pair(cur_iter_srcCtrlPt, reorderedSrcCtrlPt.end()));
                chunkTargetCtrlPts.push_back(std::make_pair(cur_iter_targetCtrlPt, reorderedTargetCtrlPt.end()));
                chunkId.push_back(id);


#pragma omp parallel shared(chunkSrcCtrlPts,chunkTargetCtrlPts)
                {
#pragma omp for schedule(dynamic) 
                    for (int k = 0; k < max_threads; ++k){
                        size_t i = chunkId[k];
                        for (auto it = chunkSrcCtrlPts[k].first; it != chunkSrcCtrlPts[k].second; ++i, ++it)
                        {
                            Node n = model.getNode(*it);
                            (*srcCtrlPt)(i, 0) = n.getCoordX();
                            (*srcCtrlPt)(i, 1) = n.getCoordY();
                            (*srcCtrlPt)(i, 2) = n.getCoordZ();
                        }
                    }
#pragma omp for schedule(dynamic) 
                    for (int k = 0; k < max_threads; ++k){
                        size_t i = chunkId[k];
                        for (auto it = chunkTargetCtrlPts[k].first; it != chunkTargetCtrlPts[k].second; ++i, ++it)
                        {
                            Node n = model.getNode(*it);
                            (*destCtrlPt)(i, 0) = n.getCoordX();
                            (*destCtrlPt)(i, 1) = n.getCoordY();
                            (*destCtrlPt)(i, 2) = n.getCoordZ();
                        }
                    }
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < reorderedCtrlPtWeight.size(); ++i){
                        (*ctrlPtWeight)(i) = reorderedCtrlPtWeight[i];
                    }
                }

            }

        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating srcCtrlPt / destCtrlPt in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }

    }


    void KrigingPiperInterface::preprocessGeodesicMesh(vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic,
        std::vector<Coord> const& piperSrcCtrlPt, std::vector<Coord> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight,
        std::vector<Coord> *reorderedSrcCtrlPt, std::vector<Coord> *reorderedTargetCtrlPt, std::vector<double> *reorderedCtrlPtWeight)
    {
        if (surfaceMeshGeodesic
            && ((size_t)surfaceMeshGeodesic->GetNumberOfPoints() >= piperSrcCtrlPt.size())) // necessarry, but not sufficient condition - but relatively easy to test and should get rid of simple errors like empty mesh specified etc.
        {
            // mark nodes chosen as control points
            vtkSmartPointer<vtkBitArray> chosenNodes = vtkSmartPointer<vtkBitArray>::New();
            chosenNodes->SetNumberOfValues(surfaceMeshGeodesic->GetNumberOfPoints());
            chosenNodes->SetName(_GEODESIC_CHOSENPOINTS);
            chosenNodes->FillComponent(0, 0); // first unmark all
            surfaceMeshGeodesic->GetPointData()->AddArray(chosenNodes);

            // for each control point, find the closest point on the mesh
            vtkSmartPointer<vtkKdTreePointLocator> ctrlPointsLocator = vtkSmartPointer<vtkKdTreePointLocator>::New();
            ctrlPointsLocator->SetDataSet(surfaceMeshGeodesic);
            ctrlPointsLocator->BuildLocator();

            std::map<vtkIdType, size_t> srcCtrlMap; // for i-th chosen point in the mesh returns its index in the piperCtrlPtSrc array
            double nodeCoord[3];
            vtkSmartPointer<vtkIdList> closest10Points = vtkSmartPointer<vtkIdList>::New();
            for (size_t i = 0; i < piperSrcCtrlPt.size(); i++) // mark control points
            {
                Coord curNode = piperSrcCtrlPt[i];
                nodeCoord[0] = curNode(0);
                nodeCoord[1] = curNode(1);
                nodeCoord[2] = curNode(2);
                vtkIdType vtkID = ctrlPointsLocator->FindClosestPoint(nodeCoord);
                if (chosenNodes->GetValue(vtkID)) // if this node was already chosen by other node, we have to do something to avoid having duplicated control points
                {
                    // try to find some other close-ish point, if none is found, discard this CP
                    closest10Points->Reset();
                    ctrlPointsLocator->FindClosestNPoints(10, nodeCoord, closest10Points); // find ten nearest points
                    for (vtkIdType j = 1; j < closest10Points->GetNumberOfIds(); j++)
                    {
                        vtkID = closest10Points->GetId(j);
                        if (chosenNodes->GetValue(vtkID) == 0) // was not chosen yet, use it
                        {
                            chosenNodes->SetValue(vtkID, 1);
                            srcCtrlMap[vtkID] = i;
                            break;
                        }
                    }
                }
                else
                {
                    chosenNodes->SetValue(vtkID, 1);
                    srcCtrlMap[vtkID] = i;
                }
            }
            double temp[3], candidate[3], point[3];
            // store the mesh to later pass it in the compute function
            this->_surfaceGeodesicMesh = surfaceMeshGeodesic;

            for (vtkIdType i = 0; i < chosenNodes->GetNumberOfTuples(); i++)
            {
                if (chosenNodes->GetValue(i))
                {
                    size_t id = srcCtrlMap[i];
                    point[0] = piperSrcCtrlPt[id](0);
                    point[1] = piperSrcCtrlPt[id](1);
                    point[2] = piperSrcCtrlPt[id](2);

                    // check it is not duplicated
                    for (vtkIdType j = i + 1; j < chosenNodes->GetNumberOfTuples(); j++)
                    {
                        if (chosenNodes->GetValue(j))
                        {
                            size_t idCan = srcCtrlMap[j];
                            candidate[0] = piperSrcCtrlPt[idCan](0);
                            candidate[1] = piperSrcCtrlPt[idCan](1);
                            candidate[2] = piperSrcCtrlPt[idCan](2);
                            vtkMath::Subtract(point, candidate, temp);
                            if (vtkMath::Norm(temp) < krigingDuplPointLimit)
                            {
                                chosenNodes->SetValue(i, 0);
                                break;
                            }
                        }
                    }
                    if (chosenNodes->GetValue(i)) // if it is still marked, even after removing duplicities, push it to the result
                    {
                        (*reorderedSrcCtrlPt).push_back(piperSrcCtrlPt[id]);
                        (*reorderedTargetCtrlPt).push_back(piperTargetCtrlPt[id]);
                        if (piperCtrlPtWeight.size() == piperSrcCtrlPt.size())
                        {
                            (*reorderedCtrlPtWeight).push_back(piperCtrlPtWeight[id]);
                        }
                    }
                }
            }


            /*    ofstream source, target;
                source.open("D:\\source.txt");
                target.open("D:\\target.txt");
                for (Coord c : *reorderedSrcCtrlPt)
                source << c[0] << " " << c[1] << " " << c[2] << std::endl;
                for (Coord c : *reorderedTargetCtrlPt)
                target << c[0] << " " << c[1] << " " << c[2] << std::endl;
                source.close();
                target.close();*/
        }
        else
        {
            this->_surfaceGeodesicMesh = NULL; // make sure to turn off geodesic if the mesh was not specified
            (*reorderedSrcCtrlPt) = piperSrcCtrlPt;
            (*reorderedTargetCtrlPt) = piperTargetCtrlPt;
            (*reorderedCtrlPtWeight) = piperCtrlPtWeight;
        }
    }

    template <typename T>
    void KrigingPiperInterface::preprocessGeodesicMesh(piper::hbm::FEModel const& model, vtkSmartPointer<vtkPolyData> surfaceMeshGeodesic,
        piper::hbm::VId const& piperSrcCtrlPt, std::vector<T> const& piperTargetCtrlPt, std::vector<double> const& piperCtrlPtWeight,
        piper::hbm::VId *reorderedSrcCtrlPt, std::vector<T> *reorderedTargetCtrlPt, std::vector<double> *reorderedCtrlPtWeight)
    {
        if (surfaceMeshGeodesic
            && ((size_t)surfaceMeshGeodesic->GetNumberOfPoints() >= piperSrcCtrlPt.size())) // necessarry, but not sufficient condition - but relatively easy to test and should get rid of simple errors like empty mesh specified etc.
        {
            // mark nodes chosen as control points
            vtkSmartPointer<vtkBitArray> chosenNodes = vtkSmartPointer<vtkBitArray>::New();
            chosenNodes->SetNumberOfValues(surfaceMeshGeodesic->GetNumberOfPoints());
            chosenNodes->SetName(_GEODESIC_CHOSENPOINTS);
            chosenNodes->FillComponent(0, 0); // first unmark all
            surfaceMeshGeodesic->GetPointData()->AddArray(chosenNodes);

            // the chosen nodes do not have to be nodes of the mesh - for each chosen node, find the closest one on the mesh
            vtkSmartPointer<vtkKdTreePointLocator> ctrlPointsLocator = vtkSmartPointer<vtkKdTreePointLocator>::New();
            ctrlPointsLocator->SetDataSet(surfaceMeshGeodesic);
            ctrlPointsLocator->BuildLocator();
            // map of nid the chosen points represent, i.e. if the point is chosen, it is closest to some of the CP - the nid of the CP is marked here
            vtkSmartPointer<vtkIdTypeArray> origNodes = vtkSmartPointer<vtkIdTypeArray>::New();
            origNodes->SetNumberOfValues(surfaceMeshGeodesic->GetNumberOfPoints());
            origNodes->SetName(_PIPER_NID_MAP_CLOSESTNODES);
            surfaceMeshGeodesic->GetPointData()->AddArray(origNodes);


            std::map<Id, size_t> srcCtrlMap; // for a given ID, gives its index in piperSrcCtrlPt
            double nodeCoord[3];
            vtkSmartPointer<vtkIdList> closest10Points = vtkSmartPointer<vtkIdList>::New();
            size_t counter = 0;
            for (Id id : piperSrcCtrlPt) // mark control points
            {
                Coord curNode = model.getNode(id).get();
                nodeCoord[0] = curNode(0);
                nodeCoord[1] = curNode(1);
                nodeCoord[2] = curNode(2);
                vtkIdType vtkID = ctrlPointsLocator->FindClosestPoint(nodeCoord);
                bool reg = true;
                if (chosenNodes->GetValue(vtkID)) // if this node was already chosen by other node, we have to do something to avoid having duplicated control points
                {
                    // try to find some other close-ish point, if none is found, discard this CP
                    closest10Points->Reset();
                    ctrlPointsLocator->FindClosestNPoints(10, nodeCoord, closest10Points); // find ten nearest points
                    reg = false;
                    for (vtkIdType j = 1; j < closest10Points->GetNumberOfIds(); j++)
                    {
                        vtkID = closest10Points->GetId(j);
                        if (chosenNodes->GetValue(vtkID) == 0) // was not chosen yet, use it
                        {
                            chosenNodes->SetValue(vtkID, 1);
                            origNodes->SetValue(vtkID, id);
                            reg = true;
                            break;
                        }
                    }
                }
                else
                {
                    chosenNodes->SetValue(vtkID, 1);
                    origNodes->SetValue(vtkID, id);
                }
                if (reg)
                    srcCtrlMap[id] = counter;
                counter++; // move the counter even if the node was not registered - the srcCtrlMap must contain the index in the original vector, so unused indices must be skipped
            }
            // store the mesh to later pass it in the compute function
            this->_surfaceGeodesicMesh = surfaceMeshGeodesic;


            size_t npts = srcCtrlMap.size();
            reorderedSrcCtrlPt->resize(npts);
            reorderedTargetCtrlPt->resize(npts);
            int CPcount = 0;
            if (piperCtrlPtWeight.size() == piperSrcCtrlPt.size())
                reorderedCtrlPtWeight->resize(npts);

            for (vtkIdType i = 0; i < chosenNodes->GetNumberOfTuples(); i++)
            {
                if (chosenNodes->GetValue(i))
                {
                    vtkIdType id = origNodes->GetValue(i);
                    (*reorderedSrcCtrlPt)[CPcount] = id; // piperSrcCtrlPt[srcCtrlMap[id]], which should equal to "id"
                    (*reorderedTargetCtrlPt)[CPcount++] = piperTargetCtrlPt[srcCtrlMap[id]];
                }
            }
            if (piperCtrlPtWeight.size() == npts)
            {
                CPcount = 0;
                for (vtkIdType i = 0; i < chosenNodes->GetNumberOfTuples(); i++)
                {
                    if (chosenNodes->GetValue(i))
                        (*reorderedCtrlPtWeight)[CPcount++] = piperCtrlPtWeight[srcCtrlMap[origNodes->GetValue(i)]];
                }
            }
        }
        else
        {
            this->_surfaceGeodesicMesh = NULL; // make sure to turn off geodesic if the mesh was not specified
            (*reorderedSrcCtrlPt) = piperSrcCtrlPt;
            (*reorderedTargetCtrlPt) = piperTargetCtrlPt;
            (*reorderedCtrlPtWeight) = piperCtrlPtWeight;
        }
    }

    void KrigingPiperInterface::setControlPointsWeight(std::vector<double> const& piperCtrlPtWeight)
    {
        try{
            if (piperCtrlPtWeight.size() != 0){
                ctrlPtWeight->resize(piperCtrlPtWeight.size());

#pragma omp parallel
                {
#pragma omp for schedule(dynamic)
                    for (int i = 0; i < piperCtrlPtWeight.size(); ++i){
                        (*ctrlPtWeight)(i) = piperCtrlPtWeight[i];
                    }
                }

            }

        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating ctrlPtWeights in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }

        if (krigingDeformer != nullptr)
        {
            krigingDeformer->setCtrlPtWeight(ctrlPtWeight);
        }

    }

    void KrigingPiperInterface::compute(bool autoRemoveCtrlPtDuplication, double minDuplicationDist)
    {
        if (srcCtrlPt->size() != destCtrlPt->size() || srcCtrlPt->size() == 0){
            std::string msg("Error, Source and Target ControlPoints number do not match or are empty, in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }
        try
        {
            if (ctrlPtWeight->size() == 0)
            {
                if (_surfaceGeodesicMesh)
                    krigingDeformer.reset(new KrigingDeformation(srcCtrlPt, destCtrlPt, _surfaceGeodesicMesh));
                else
                    krigingDeformer.reset(new KrigingDeformation(srcCtrlPt, destCtrlPt));
            }
            else
            {
                if (_surfaceGeodesicMesh)
                    krigingDeformer.reset(new KrigingDeformation(srcCtrlPt, destCtrlPt, ctrlPtWeight, _surfaceGeodesicMesh));
                else
                    krigingDeformer.reset(new KrigingDeformation(srcCtrlPt, destCtrlPt, ctrlPtWeight));
            }
            //krigingDeformer->SetSolverType(KrigingDeformation::partialPivLU);
            krigingDeformer->FillSystemMatrixDense(autoRemoveCtrlPtDuplication, minDuplicationDist);
            krigingDeformer->SolveSystemMatrixDense();
        }
        catch (std::exception e){
            throw e;
        }
    }

    void KrigingPiperInterface::reCompute()
    {
        try
        {
            if (!krigingDeformer->SolveSystemMatrixDense())
            {
                std::string msg("Error, run compute first - system not initialised." + std::string(__func__) + " in " + std::string(__FILE__));
                throw std::runtime_error(msg.c_str());
            }
        }
        catch (std::exception e){
            throw e;
        }
    }

    void KrigingPiperInterface::clearSystemMatrix()
    {
        if (krigingDeformer != nullptr)
            krigingDeformer->ClearSystemMatrix();
    }


    bool KrigingPiperInterface::applyDeformationSelectedOnly(vtkSmartPointer<vtkPoints> originalMeshPoints,
        vtkSmartPointer<vtkPoints> targetMeshPoints, vtkSmartPointer<vtkPoints> resultCummulative, vtkSmartPointer<vtkBitArray> selectedIDs,
        vtkSmartPointer<vtkBitArray> controlIDs, boost::container::vector<double> ctrlPtWeight)
    {
        std::vector<Coord> srcControlPoints;
        std::vector<Coord> targetControlPoints;
        std::vector<double> ctrlPtWeightFiltered; // a vector for keeping only weights relevant for the current control points
        Nodes nodes;
        Node n;
        Coord c;
        // prepare data
        for (int i = 0; i < selectedIDs->GetNumberOfTuples(); i++)
        {
            // if it is selected for kriging, add it to the srcNodes
            // if it is a control point, it will be added as well as a regular point and will be kriged - if nugget is used, it might get to other position than its current one
            if (selectedIDs->GetValue(i) == 1)
            {
                NodePtr node = std::make_shared<Node>();
                node->setId(i);
                double *point = originalMeshPoints->GetPoint(i);
                node->setCoord(point[0], point[1], point[2]);
                nodes.setEntity(node);
            }
            if (controlIDs->GetValue(i) == 1) // if it is a control point, create coordinates for target and source
            {
                n.setId(i);
                double *point = originalMeshPoints->GetPoint(i);
                n.setCoord(point[0], point[1], point[2]);
                c = n.get();
                srcControlPoints.push_back(c);

                point = targetMeshPoints->GetPoint(i);
                n.setCoord(point[0], point[1], point[2]);
                c = n.get();
                targetControlPoints.push_back(c);

                ctrlPtWeightFiltered.push_back(ctrlPtWeight[i]);
            }
        }

        if (srcControlPoints.size() < 5 || nodes.size() < 60)
            return false; // no point in processing if there is no usable data
#if PIPER_KRIGING_PROFILING

        std::cout << "number of control nodes: " << targetControlPoints.size()
            << " number of nodes: " << nodes.size() << std::endl;
        time_t start = clock();
#endif
        setControlPoints(srcControlPoints, targetControlPoints, ctrlPtWeightFiltered);
        compute(true);
#if PIPER_KRIGING_PROFILING
        time_t end = clock();
        krigMatrixTime += end - start;
        start = clock();
#endif
        applyDeformation(nodes, &nodes);
#if PIPER_KRIGING_PROFILING
        end = clock();
        krigDeformTime += end - start;
#endif
        // write output nodes
        for (auto it = nodes.begin(); it != nodes.end(); it++)
        {
            //if (controlIDs->GetValue((*it)->getId()) != 1) // if it is not a control point, update its coordinates
            //	targetMeshPoints->SetPoint((*it)->getId(), (*it)->getCoordX(), (*it)->getCoordY(), (*it)->getCoordZ());
            double *origPoint = resultCummulative->GetPoint((*it)->getId());
            resultCummulative->SetPoint((*it)->getId(), (*it)->getCoordX() + origPoint[0], (*it)->getCoordY() + origPoint[1], (*it)->getCoordZ() + origPoint[2]);
        }
        return true;
    }

    void KrigingPiperInterface::applyDeformation(Nodes& srcNodes, Nodes* outputNodes)
    {
        if (srcNodes.size() == 0 || krigingDeformer == nullptr)
            throw std::runtime_error("Error, srcNodes matrix is empty or compute was not performed");

        try{
            srcMesh->resize(srcNodes.size(), 3);
            destMesh->resize(srcNodes.size(), 3);
        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating srcMesh destMesh in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }

#ifdef _OPENMP //parallel loop over std::map since VStudio 2012/2013 does not handle OPENMP3.0 and TASK construct 
        int max_threads = omp_get_max_threads();
        std::vector<std::tuple<Nodes::const_iterator, Nodes::const_iterator, int> > chunks;
        chunks.reserve(max_threads);
        int chunk_size = (int)(srcNodes.size() / max_threads); // chunk size cant be over the size of int anyway
        auto cur_iter = srcNodes.begin();
        for (int i = 0; i < max_threads - 1; ++i)
        {
            auto last_iter = cur_iter;
            std::advance(cur_iter, chunk_size);
            chunks.push_back(std::make_tuple(last_iter, cur_iter, i*chunk_size));
        }
        chunks.push_back(std::make_tuple(cur_iter, srcNodes.end(), (max_threads - 1)*chunk_size));

#pragma omp parallel shared(chunks)
        {
#pragma omp for
            for (int i = 0; i < max_threads; ++i){
                int j = std::get<2>(chunks[i]);
                for (auto it = std::get<0>(chunks[i]); it != std::get<1>(chunks[i]); ++it, ++j){
                    (*srcMesh)(j, 0) = (*it)->getCoordX();
                    (*srcMesh)(j, 1) = (*it)->getCoordY();
                    (*srcMesh)(j, 2) = (*it)->getCoordZ();
                }
            }
        }
#else
        int i=0;
        for(Nodes::const_iterator it = srcNodes.begin() ; it!= srcNodes.end() ; ++it,++i){
            (*srcMesh)(i,0) = (*it)->getCoordX();
            (*srcMesh)(i,1) = (*it)->getCoordY();
            (*srcMesh)(i,2) = (*it)->getCoordZ();
        }
#endif

        if (!krigingDeformer->ApplyDeformationDense(srcMesh, destMesh))
            throw std::runtime_error("Error, one or more matrix is empty (srcCtrlPt, destCtrlPt, srcMesh) or compute was not performed");


#ifdef _OPENMP //parallel loop over std::map since VStudio 2012/2013 does not handle OPENMP3.0 and TASK construct 
        chunks.clear();
        chunks.reserve(max_threads);
        chunk_size = (int)(outputNodes->size() / max_threads);
        cur_iter = outputNodes->begin();
        for (int i = 0; i < max_threads - 1; ++i)
        {
            auto last_iter = cur_iter;
            std::advance(cur_iter, chunk_size);
            chunks.push_back(std::make_tuple(last_iter, cur_iter, i*chunk_size));
        }
        chunks.push_back(std::make_tuple(cur_iter, outputNodes->end(), (max_threads - 1)*chunk_size));

#pragma omp parallel shared(chunks)
        {
#pragma omp for
            for (int i = 0; i < max_threads; ++i){
                int j = std::get<2>(chunks[i]);
                for (auto it = std::get<0>(chunks[i]); it != std::get<1>(chunks[i]); ++it, ++j)
                    (*it)->setCoord((*destMesh)(j, 0), (*destMesh)(j, 1), (*destMesh)(j, 2));
            }
        }
#else
        i=0;
        for(Nodes::const_iterator it = outputNodes->begin() ; it!= outputNodes->end() ; ++it,++i){
            (*it)->setCoord((*destMesh)(i,0),(*destMesh)(i,1),(*destMesh)(i,2)) ;
        }
#endif

    }

    double KrigingPiperInterface::getReprojectionRelativeError(){
        if (srcCtrlPt->size() != destCtrlPt->size() || srcCtrlPt->size() == 0 || krigingDeformer == nullptr)
            throw std::runtime_error("Error, one or more matrix is empty (srcCtrlPt, destCtrlPt) or compute was not performed");

        std::shared_ptr<Eigen::MatrixXd> transformedSrcCtrlPt(std::make_shared<Eigen::MatrixXd>());
        try{
            transformedSrcCtrlPt->resize(srcCtrlPt->size() / 3, 3);
        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating tmp transformedSrcCtrlPt in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }

        krigingDeformer->ApplyDeformationDense(srcCtrlPt, transformedSrcCtrlPt);
        double relativeError = (*transformedSrcCtrlPt - *destCtrlPt).norm() / destCtrlPt->norm();
        double maxRelativeError = ((*transformedSrcCtrlPt - *destCtrlPt).rowwise().norm()).cwiseQuotient(destCtrlPt->rowwise().norm()).maxCoeff();
        return std::max(relativeError, maxRelativeError);
    }


    double KrigingPiperInterface::getRelativeError(Nodes& nodesToCompareWith){
        if (destMesh->size() == 0 || nodesToCompareWith.size() != destMesh->size() / 3)
            throw std::runtime_error("Error, applyDeformation was not performed or meshes size do not match");
        Eigen::MatrixXd tmpMeshToCompareWith;
        try{
            tmpMeshToCompareWith.resize(destMesh->size() / 3, 3);
        }
        catch (std::bad_alloc e)
        {
            std::string msg("Bad Alloc creating srcMesh tmpMeshToCompareWith in function " + std::string(__func__) + " in " + std::string(__FILE__));
            throw std::runtime_error(msg.c_str());
        }

#ifdef _OPENMP //parallel loop over std::map since VStudio 2012/2013 does not handle OPENMP3.0 and TASK construct 
        int max_threads = omp_get_max_threads();
        std::vector<std::tuple<Nodes::const_iterator, Nodes::const_iterator, int> > chunks;
        chunks.reserve(max_threads);
        int chunk_size = (int)(nodesToCompareWith.size() / max_threads); // chunk size cant be over the size of int anyway
        auto cur_iter = nodesToCompareWith.begin();
        for (int i = 0; i < max_threads - 1; ++i)
        {
            auto last_iter = cur_iter;
            std::advance(cur_iter, chunk_size);
            chunks.push_back(std::make_tuple(last_iter, cur_iter, i*chunk_size));
        }
        chunks.push_back(std::make_tuple(cur_iter, nodesToCompareWith.end(), (max_threads - 1)*chunk_size));

#pragma omp parallel shared(chunks)
        {
#pragma omp for
            for (int i = 0; i < max_threads; ++i){
                int j = std::get<2>(chunks[i]);
                for (auto it = std::get<0>(chunks[i]); it != std::get<1>(chunks[i]); ++it, ++j){
                    (tmpMeshToCompareWith)(j, 0) = (*it)->getCoordX();
                    (tmpMeshToCompareWith)(j, 1) = (*it)->getCoordY();
                    (tmpMeshToCompareWith)(j, 2) = (*it)->getCoordZ();
                }
            }
        }
#else
        int i=0;
        for(Nodes::const_iterator it = nodesToCompareWith.begin() ; it!= nodesToCompareWith.end() ; ++it,++i){
            (tmpMeshToCompareWith)(i,0) = (*it)->getCoordX();
            (tmpMeshToCompareWith)(i,1) = (*it)->getCoordY();
            (tmpMeshToCompareWith)(i,2) = (*it)->getCoordZ();
        }
#endif

        double relativeError = (*destMesh - tmpMeshToCompareWith).norm() / tmpMeshToCompareWith.norm();
        MatrixXf::Index maxRow, maxCol;
        double maxRelativeError = ((*destMesh - tmpMeshToCompareWith).rowwise().norm()).cwiseQuotient(tmpMeshToCompareWith.rowwise().norm()).maxCoeff(&maxRow, &maxCol);
        return std::max(relativeError, maxRelativeError);
    }
}

