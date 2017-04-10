#include "meshOptimizerInterface.h"
#include "meshQualityMesquite.h"
#include "hbm/VtkSelectionTools.h"
#include "anatomyDB/query.h"

#include <vtkUnstructuredGrid.h>
#include <vtkCellData.h>
#include <vtkCharArray.h>
#include <vtkPointData.h>
#include <vtkIdList.h>
#include <vtkCell.h>
#include <vtkCellQuality.h>
#include <vtkDoubleArray.h>
#include <vtkKdTreePointLocator.h>
#include <vtkMath.h>

#include "meshOptimizer.h"

#include "hbm/FEModelVTK.h"
#include "hbm/HumanBodyModel.h"

#include <algorithm>
#include <set>

using namespace piper::hbm;
using namespace boost::container;

namespace piper {
    namespace meshoptimizer {
        meshOptimizerInterface::meshOptimizerInterface() :
            m_isOptimized(false),
            m_fem(nullptr),
            m_metricType(METRIC_TYPE::MESQUITE),
            m_quality(nullptr),
            m_isQualityComputed(false) {}

        meshOptimizerInterface::~meshOptimizerInterface() {
            if (m_quality != nullptr)
                delete m_quality;
        }

        void meshOptimizerInterface::reset() {
            m_fem = nullptr;
            m_groupToOptimize.clear();
            m_lowQualityElements.clear();
            m_isOptimized = false;
            m_isQualityComputed = false;
            if (m_quality != nullptr)
                delete m_quality;
            if (m_metricType == METRIC_TYPE::MESQUITE)
                m_quality = new meshQualityMesquite();
            else if (m_metricType == METRIC_TYPE::CREASEDET || m_metricType == METRIC_TYPE::SURFSMOOTH)
				m_quality = new meshDamageDetector();
        }

		void meshOptimizerInterface::updateThresholds(std::map<meshoptimizer::QualityMetrics, double>& thresholds)
		{
			switch (m_metricType)
			{
				case METRIC_TYPE::CREASEDET :
					((meshDamageDetector *)m_quality)->SetDamageSizeDef
						(thresholds.at(meshoptimizer::QualityMetrics::MSHDMGDETECTOR_ClusterSizeBoundaryPercentage));
					((meshDamageDetector *)m_quality)->SetDihedralAngleDifThreshold
						(thresholds.at(meshoptimizer::QualityMetrics::MSHDMGDETECTOR_DihedralAngleThreshold));
					break;
			}
		}

        void meshOptimizerInterface::setMetric(METRIC_TYPE metric) {
            m_metricType = metric;
            if (m_fem!=nullptr)
                initialize(*m_fem);
        }

        void meshOptimizerInterface::setOptimized(bool truefalse) {
			m_isOptimized = truefalse;
        }

		void meshOptimizerInterface::setIsQualityComputed(bool truefalse) {
            m_isQualityComputed = truefalse;
            if (!truefalse)
                m_lowQualityElements.clear();
		}
        
        
        METRIC_TYPE meshOptimizerInterface::getMetric() const {
            return m_metricType;
        }


        void meshOptimizerInterface::initialize(FEModel& fem) {
            reset();
            m_fem = &fem;
            m_quality->setMesh(*m_fem);
        }

        void meshOptimizerInterface::processBaselineMesh(FEModel& fem)
		{
			m_quality->processBaselineMesh(fem);
		}

        void meshOptimizerInterface::setQualityUseBaselineModel(bool compareToBaseline)
        {
            m_quality->setQualityUseBaselineModel(compareToBaseline);
        }

        void meshOptimizerInterface::setEntitiesToProcess(std::list<std::string> entityNames)
        {
            m_quality->setEntitiesToProcess(entityNames);
        }

        void meshOptimizerInterface::computeMeshQuality() {
            m_quality->computeQuality();
            m_isQualityComputed = true;
        }


        boost::container::vector<vtkOBBNodePtr> meshOptimizerInterface::generateSelectionBoxes(bool mergeOverlapping)
        {
            if (m_isQualityComputed)
            {
                return m_quality->generateSelectionBoxes(mergeOverlapping);
            }
            return boost::container::vector<vtkOBBNodePtr>();
        }

		std::map<Id, std::map<meshoptimizer::QualityMetrics, VId>> *meshOptimizerInterface::getLowQualityElements() {
			return &m_lowQualityElements; 
		}

        void meshOptimizerInterface::identifyLowQualityGroup(std::map<meshoptimizer::QualityMetrics, double> const& threshold,
			std::vector<Id>& Vid, std::vector<std::vector<int>>& numbelem, VId & vid_ignore) {
            m_lowQualityElements.clear();
            // 
            std::sort(vid_ignore.begin(), vid_ignore.end());
            //list of for part of 3D elements
            std::list<Id> vid3D;
            std::list<VId*> groupcontent;
            ContGroupElements3D const& g3d = m_fem->getGroupElements3D();
            for (ContGroupElements3D::const_iterator itg = g3d.begin(); itg != g3d.end(); ++itg){
                if (g3d.curDef(itg)->isPart()) {
                    // check if this group has to be ignore
                    vid3D.push_back(g3d.curId(itg));
                    groupcontent.push_back(&(g3d.curDef(itg)->get()));
                }
            }
            //
            // identified id of elements with quality does not respect threshold for each quality metrics
            VId vididentified;
            std::map<Id,std::vector<int>> vgroupeId;
            std::map<meshoptimizer::QualityMetrics, double>::const_iterator it;
            int count = 0;
            for (it = threshold.begin(); it != threshold.end(); ++it) {
                //identify element with poor quality
                VId vididentified;
                if (it->first == QualityMetrics::MESQUITE_Inverted)
                    m_quality->findmetricsequal_3D(it->first, it->second, vididentified);
                else
                    m_quality->findmetricsbelow_3D(it->first, it->second, vididentified);

                std::sort(vididentified.begin(), vididentified.end());
                // remove elements from bones etities (vid_ignore)
                if (vid_ignore.size() > 0) {
                    VId::iterator it_diff;
                    it_diff = std::set_difference(vididentified.begin(), vididentified.end(),
                        vid_ignore.begin(), vid_ignore.end(), vididentified.begin());
                    vididentified.resize(it_diff - vididentified.begin());
                }


                //get group
				std::list<VId*>::iterator itc = groupcontent.begin();
                SId intersect;
                
                for (std::list<Id>::iterator itg = vid3D.begin(); itg != vid3D.end(); ++itg){
                    std::set_intersection((*itc)->begin(), (*itc)->end(), vididentified.begin(), vididentified.end(), std::inserter(intersect, intersect.begin()));
                    //
                    if (intersect.size() > 0) {
                        // check if already groupid exist
                        if (vgroupeId.find(*itg) == vgroupeId.end()) {
                            std::vector<int> newv(threshold.size(), 0);
                            vgroupeId[*itg] = newv;
                        }
                        vgroupeId[*itg][count] = (int)intersect.size();
                        VId vintersect(intersect.begin(), intersect.end());
                        m_lowQualityElements[*itg][it->first] = vintersect;
                        intersect.clear();
                    }
                    itc++;
                }
                count++;
            }
            for (std::map<Id, std::vector<int>>::const_iterator it = vgroupeId.begin(); it != vgroupeId.end(); ++it) {
                Vid.push_back(it->first);
                numbelem.push_back(it->second);
            }
            m_groupToOptimize = Vid;

        }

        //void meshOptimizerInterface::optimizeMeshQuality(std::vector<ElemDef>& elemdef, Nodes& nd) {
        //    meshOptimizer myoptimizer;
        //    //myoptimizer.setMesh(elemdef, nd);
        //    Mesquite2::MsqError err;
        //    myoptimizer.mark_skin_fixed(err);
        //    myoptimizer.optimizeMesh_Untangle();
        //    myoptimizer.optimizeMesh_ShapeSizeImprover();
        //}

        void meshOptimizerInterface::doKrigingInABox(vtkUnstructuredGrid *deformedMesh, vtkSmartPointer<vtkPoints> referencePoints,
            VId &controlNodesCandidates, std::vector<bool> fixedNodes, vector<double> &ctrlPtWeight, vector<vtkOBBNodePtr> &OBBNodes,
            bool useProgressiveKriging, bool decimateControlPoints, int splitBoxThresholdCP, int splitBoxThresholdTP, double splitBoxOverlap)
        {
            std::sort(controlNodesCandidates.begin(), controlNodesCandidates.end());
            // selected points will be kriged - obtain the sel_prim array
            vtkSmartPointer<vtkBitArray> sel_nodes = vtkSelectionTools::ObtainSelectionArrayPoints(deformedMesh, false);

            // make a backup of the selection and revert to the previously selected nodes after the kriging
            vtkSmartPointer<vtkBitArray> sel_nodesBackup = vtkSmartPointer<vtkBitArray>::New();
            sel_nodesBackup->DeepCopy(sel_nodes); // copies coordinates, name, everything

            vtkSmartPointer<vtkBitArray> control_nodes = vtkSmartPointer<vtkBitArray>::New();
            control_nodes->SetNumberOfValues(sel_nodesBackup->GetNumberOfTuples());

            meshOptimizer myoptimizer;
            vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();
            st->AddInputData(deformedMesh); // set the data on which to perform the selection
            st->SetSelectionTargetType(SELECTION_TARGET::NODES);

            // an array to contain the cummulative results of the kriging - each time a per-part kriging is invoked,
            // the results are cummulated (added) to this array. the timesModified then holds the count of how many times was a certain point
            // modified so that an average of the cummulated values can be made in the end
            vtkSmartPointer<vtkPoints> result = vtkSmartPointer<vtkPoints>::New();
            result->SetNumberOfPoints(deformedMesh->GetNumberOfPoints());
            vtkSmartPointer<vtkIntArray> timesModified = vtkSmartPointer<vtkIntArray>::New();
            timesModified->SetNumberOfComponents(1);
            timesModified->SetNumberOfValues(deformedMesh->GetNumberOfPoints());
            for (int i = 0; i < deformedMesh->GetNumberOfPoints(); i++)
            {
                // average will be made as result[i] / timesModified[i], but if there is no change - timesModified[i] == 0 - the original value will be used
                timesModified->SetValue(i, 0);
                result->SetPoint(i, 0, 0, 0);
            }
            for (auto it = OBBNodes.begin(); it != OBBNodes.end(); it++) // for each OBB, do separate kriging
            {
#if PIPER_MESHOPTIM_PROFILING
                time_t start = clock();
#endif
                // reset selection
                for (int i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
                    sel_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);

                st->UseSelectByOrientedBox((*it)->Corner, (*it)->Axes); // perform selection by OBB
                st->Update();
                // copy the selection to control nodes, then remove all non-skin nodes from it
                control_nodes->DeepCopy(sel_nodes);

                // the controlNodesCandidates list is sorted, use that to combine it with the selection array
                vtkIdType i = 0;
                for (auto iter = controlNodesCandidates.begin(); iter != controlNodesCandidates.end(); iter++, i++)
                {
                    for (; i < *iter; i++)
                        control_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED); // deselect all nodes until the next candidate node
                    // now i == *it, the index of the candidate node - leave it unchanged - if it is selected, keep it selected, if it is not, keep it that way
                }
                // deselect the remaining nodes after the last candidate node
                for (; i < control_nodes->GetNumberOfTuples(); i++)
                    control_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);

                // select nodes on the boundary of the box as control points
                // do it by checking if they have a neighbour outside the box
                vtkSmartPointer<vtkIdList> cellIds = vtkSmartPointer<vtkIdList>::New();
                for (i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
                {
                    if (sel_nodes->GetValue(i) == IS_PRIMITIVE_SELECTED // if it is selected...
                        && control_nodes->GetValue(i) == IS_NOT_PRIMITIVE_SELECTED)// ...and is not a control node already, it is a candidate to be a control node
                    {
                        deformedMesh->GetPointCells(i, cellIds);
                        for (vtkIdType j = 0; j < cellIds->GetNumberOfIds(); j++) // for each cell connected to the candidate node
                        {
                            vtkCell *cell = deformedMesh->GetCell(cellIds->GetId(j));
                            for (vtkIdType k = 0; k < cell->GetNumberOfPoints(); k++)
                            {
                                // if one of the points connected to node "i" is not a bone and is not part of the selection,
                                // it is outside the box -> "i" is on the boundary, use it as a control point
                                // all bones have been removed from the selection -> there should be no bony neighbour unless a node
                                // of a soft tissue shares a node with a bone - should not be happening...and if it is, it is probably not a big deal
                                // that we will get one few more control points
                                if (cell->GetPointId(k) != i &&
                                    sel_nodes->GetValue(cell->GetPointId(k)) == IS_NOT_PRIMITIVE_SELECTED)
                                {
                                    control_nodes->SetValue(i, IS_PRIMITIVE_SELECTED);
                                    j = cellIds->GetNumberOfIds(); // break the outer loop
                                    break; // break this loop
                                }
                            }
                        }
                    }
                }

                // split box into smaller one if there are too many control points / other nodes inside of it
                // first "squeeze" the control points and selected points array, i.e. create an array that has only the indices of the selected nodes
                vtkSmartPointer<vtkIntArray> controlNodesSqueezed = vtkSmartPointer<vtkIntArray>::New();
                controlNodesSqueezed->SetNumberOfComponents(1);
                vtkSmartPointer<vtkIntArray> selNodesSqueezed = vtkSmartPointer<vtkIntArray>::New();
                selNodesSqueezed->SetNumberOfComponents(1);
                for (vtkIdType i = 0; i < control_nodes->GetNumberOfTuples(); i++)
                {
                    if (control_nodes->GetValue(i) == IS_PRIMITIVE_SELECTED) controlNodesSqueezed->InsertNextValue(i);
                    if (sel_nodes->GetValue(i) == IS_PRIMITIVE_SELECTED) selNodesSqueezed->InsertNextValue(i);
                }

                vector < std::pair<vtkSmartPointer<vtkIntArray>, int>> nodesAndLimits;
                nodesAndLimits.push_back(std::pair<vtkSmartPointer<vtkIntArray>, int>(controlNodesSqueezed, splitBoxThresholdCP));
                nodesAndLimits.push_back(std::pair<vtkSmartPointer<vtkIntArray>, int>(selNodesSqueezed, splitBoxThresholdTP));
                boost::container::vector<std::pair<vtkOBBNodePtr, vector<vtkSmartPointer<vtkIntArray>>>> splittedBoxes =
                    st->SplitOBBRecursivelyByPoints((*it), deformedMesh->GetPoints(), nodesAndLimits, splitBoxOverlap);

#if PIPER_MESHOPTIM_PROFILING
                time_t end = clock();

                std::cout << "number of boxes after splitting: " << splittedBoxes.size() << std::endl;
                std::cout << "split time: " << ((end - start) / (double)CLOCKS_PER_SEC) << "s" << std::endl;

                time_t preprocTime = 0;
                time_t krigingTime = 0;
                myoptimizer.krigDeformTime = 0;
                myoptimizer.krigMatrixTime = 0;
#endif

                for (auto iter = splittedBoxes.begin(); iter != splittedBoxes.end(); iter++)
                {
#if PIPER_MESHOPTIM_PROFILING
                    start = clock();
                    int addedBoundaryCtrlNds = 0;
#endif
                    //first fill back the sel_nodes and control_nodes arrays - have to erase it and fill
                    for (i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
                    {
                        sel_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
                        control_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
                    }
                    for (vtkIdType ctrlIter = 0; ctrlIter < (*iter).second[0]->GetNumberOfTuples(); ctrlIter++)
                        control_nodes->SetValue((*iter).second[0]->GetValue(ctrlIter), IS_PRIMITIVE_SELECTED);
                    for (vtkIdType ctrlIter = 0; ctrlIter < (*iter).second[1]->GetNumberOfTuples(); ctrlIter++)
                        sel_nodes->SetValue((*iter).second[1]->GetValue(ctrlIter), IS_PRIMITIVE_SELECTED);

                    // add boundary control nodes to each splitted bounding box
                    for (i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
                    {
                        if (sel_nodes->GetValue(i) == IS_PRIMITIVE_SELECTED // if it is selected...
                            && control_nodes->GetValue(i) == IS_NOT_PRIMITIVE_SELECTED)// ...and is not a control node already, it is a candidate to be a control node
                        {
                            deformedMesh->GetPointCells(i, cellIds);
                            for (vtkIdType j = 0; j < cellIds->GetNumberOfIds(); j++) // for each cell connected to the candidate node
                            {
                                vtkCell *cell = deformedMesh->GetCell(cellIds->GetId(j));
                                for (vtkIdType k = 0; k < cell->GetNumberOfPoints(); k++)
                                {
                                    if (cell->GetPointId(k) != i &&
                                        sel_nodes->GetValue(cell->GetPointId(k)) == IS_NOT_PRIMITIVE_SELECTED)
                                    {
#if PIPER_MESHOPTIM_PROFILING
                                        if (control_nodes->GetValue(i) == IS_NOT_PRIMITIVE_SELECTED)
                                            addedBoundaryCtrlNds++;
#endif
                                        control_nodes->SetValue(i, IS_PRIMITIVE_SELECTED);
                                        j = cellIds->GetNumberOfIds(); // break the outer loop
                                        break; // break this loop
                                    }
                                }
                            }
                        }
                    }
                    if (decimateControlPoints)
                    {
                        // decimate control points
                        for (i = 0; i < control_nodes->GetNumberOfTuples(); i++)
                        {
                            if (control_nodes->GetValue(i) == IS_PRIMITIVE_SELECTED)
                            {
                                deformedMesh->GetPointCells(i, cellIds);
                                for (vtkIdType j = 0; j < cellIds->GetNumberOfIds(); j++) // for each cell connected to the candidate node
                                {
                                    vtkCell *cell = deformedMesh->GetCell(cellIds->GetId(j));
                                    for (vtkIdType k = 0; k < cell->GetNumberOfPoints(); k++) // for each node of the cell, set it as not control point
                                    {
                                        if (cell->GetPointId(k) != i)
                                            control_nodes->SetValue(cell->GetPointId(k), IS_NOT_PRIMITIVE_SELECTED);
                                    }
                                }
                            }
                        }
                    }
                    // de-select fixed nodes
                    for (i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
                    {
                        if (fixedNodes[i])
                            sel_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
                    }

#if PIPER_MESHOPTIM_PROFILING
                    end = clock();
                    preprocTime += end - start;
                    std::cout << "Added to boundary: " << addedBoundaryCtrlNds << ", ";
                    start = clock();
#endif
                    // now perform the kriging
                    if (myoptimizer.optimizeMesh_KrigingSelectedOnly(referencePoints, deformedMesh->GetPoints(), result,
                        sel_nodes, control_nodes, ctrlPtWeight))
                    {
                        // if it was performed (there were enough points/control nodes), increment the times the selected points were modified
                        // or write the new points to the mesh in case of progressive smoothing being active
                        for (vtkIdType ctrlIter = 0; ctrlIter < (*iter).second[1]->GetNumberOfTuples(); ctrlIter++)
                        {
                            if (useProgressiveKriging)
                            {
                                // write the results now - progressive smoothing
                                deformedMesh->GetPoints()->SetPoint((*iter).second[1]->GetValue(ctrlIter),
                                    result->GetPoint((*iter).second[1]->GetValue(ctrlIter))[0],
                                    result->GetPoint((*iter).second[1]->GetValue(ctrlIter))[1],
                                    result->GetPoint((*iter).second[1]->GetValue(ctrlIter))[2]);
                                result->SetPoint((*iter).second[1]->GetValue(ctrlIter), 0, 0, 0);
                            }
                            else
                            {
                                timesModified->SetValue((*iter).second[1]->GetValue(ctrlIter), //(*iter).second[1]->GetValue(ctrlIter) = index of a selected point
                                    timesModified->GetValue((*iter).second[1]->GetValue(ctrlIter)) + 1);
                            }
                        }
                    }
#if PIPER_MESHOPTIM_PROFILING
                    end = clock();
                    krigingTime += end - start;
                    start = clock();
#endif
                }
#if PIPER_MESHOPTIM_PROFILING
                std::cout << "Preprocessing: " << (preprocTime / (double)CLOCKS_PER_SEC) << "s" << std::endl
                    << "Kriging matrix: " << (myoptimizer.krigMatrixTime / (double)CLOCKS_PER_SEC) << "s" << std::endl
                    << "Kriging deform: " << (myoptimizer.krigDeformTime / (double)CLOCKS_PER_SEC) << "s" << std::endl
                    << "Kriging total: " << (krigingTime / (double)CLOCKS_PER_SEC) << "s" << std::endl;
#endif
            }
            if (!useProgressiveKriging)
            {
                // write the cummulative results
                for (vtkIdType i = 0; i < deformedMesh->GetNumberOfPoints(); i++)
                {
                    if (timesModified->GetValue(i)) // in case of non-zero timesModified, make an average of the new values, otherwise keep the original ones
                    {
                        deformedMesh->GetPoints()->SetPoint(i,
                            result->GetPoint(i)[0] / timesModified->GetValue(i),
                            result->GetPoint(i)[1] / timesModified->GetValue(i),
                            result->GetPoint(i)[2] / timesModified->GetValue(i));
                    }
                }
            }

            sel_nodes->DeepCopy(sel_nodesBackup); // return the original selection
        }



        bool meshOptimizerInterface::smoothMeshSurface(SURFSMOOTH_ALG alg, HumanBodyModel *hbm, 
            std::map<std::string, int> &paramInt, std::map<std::string, double> &paramDouble, std::map<std::string, bool> &paramBool,
            boost::container::vector<vtkOBBNodePtr> &selectionBoxes, vtkSmartPointer<vtkPoints> referencePoints)
        {
            meshOptimizer myoptimizer;
            std::list<std::string> controlEnts = m_quality->getEntitiesToProcess();
            // create the surface mesh as a aggregation of 2D elements of all entities that were selected
            vtkSmartPointer<vtkPolyData> surfaceMesh = vtkPolyData::New();
            surfaceMesh->SetPoints(m_fem->getFEModelVTK()->getVTKMesh()->GetPoints()); // the points are the same across all entities
            surfaceMesh->GetPointData()->AddArray(m_fem->getFEModelVTK()->getVTKMesh()->GetPointData()->GetArray(SELECTED_PRIMITIVES)); // copy the pointer to selection array
            surfaceMesh->Allocate();
            for (auto it = controlEnts.begin(); it != controlEnts.end(); it++)
            {
                vtkSmartPointer<vtkPolyData> ent = m_fem->getFEModelVTK()->getEntity2DElements(*it);
                if (ent != NULL)
                {
                    // push back the cells of the entity to "deformed"
                    for (vtkIdType i = 0; i < ent->GetNumberOfCells(); i++)
                    {
                        vtkCell *cell = ent->GetCell(i);
                        surfaceMesh->InsertNextCell(cell->GetCellType(), cell->GetPointIds());
                    }
                }
            }
            vtkSmartPointer<vtkUnstructuredGrid> wholeMesh = m_fem->getFEModelVTK()->getVTKMesh();

			switch (alg)
			{
			{
			case SURFSMOOTH_ALG::LAPLACE:
				myoptimizer.optimizeMesh_SurfaceLaplaceSmooth(surfaceMesh); // assumes meshDamageDetector is used as the metric, if there are other modules developed have to change this
				break;
			}
			case SURFSMOOTH_ALG::TAUBIN_FIR:
			{
                if (paramBool.find(SMOOTH_OPT_SELECTED_ONLY) == paramBool.end() ||
                    paramInt.find(SMOOTH_OPT_NO_OF_ITERATIONS) == paramInt.end() ||
                    paramDouble.find(SMOOTH_OPT_TAUBIN_PASS_BAND_VALUE) == paramDouble.end())
                    return false;
				myoptimizer.optimizeMesh_SurfaceTaubinSmooth(surfaceMesh, paramBool[SMOOTH_OPT_SELECTED_ONLY],
                    paramInt[SMOOTH_OPT_NO_OF_ITERATIONS] , paramDouble[SMOOTH_OPT_TAUBIN_PASS_BAND_VALUE]);
				break;
			}
			case SURFSMOOTH_ALG::KRIG_BOX:
			{
                if (paramBool.find(SMOOTH_OPT_KRIG_NUGGET_BY_DISTANCE_TO_BONE) == paramBool.end() ||
                    paramBool.find(SMOOTH_OPT_KRIG_SKIN_NUGGET_BY_DISTANCE_TO_BONE) == paramBool.end() ||
                    paramBool.find(SMOOTH_OPT_KRIG_PROGRESSIVE) == paramBool.end() ||
                    paramBool.find(SMOOTH_OPT_KRIG_DECIMATE_CP) == paramBool.end() ||
                    paramInt.find(SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_CP) == paramInt.end() ||
                    paramInt.find(SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_TP) == paramInt.end() ||
                    paramDouble.find(SMOOTH_OPT_KRIG_NUGGET_INTERNALP) == paramDouble.end() ||
                    paramDouble.find(SMOOTH_OPT_KRIG_NUGGET_BONES) == paramDouble.end() ||
                    paramDouble.find(SMOOTH_OPT_KRIG_NUGGET_SKIN) == paramDouble.end() ||
                    paramDouble.find(SMOOTH_OPT_KRIG_SPLITBOX_OVERLAP) == paramDouble.end() ||
                    selectionBoxes.empty()) 
                    return false;

#if PIPER_MESHOPTIM_PROFILING
                time_t start = clock();
#endif
                // ==== set up control nodes and nuggets ====
                bool spy = hbm->fem().setMeshDef_INDEX();
                // create a list of control node candidates by concatenating node IDs of entities that were selected as "target" entites
				VId controlNodesCandidatesSkin;
                VId controlNodesCandidatesBones;
                std::vector<bool> fixedNodes = std::vector<bool>(wholeMesh->GetNumberOfPoints(), false);
                vtkSmartPointer<vtkIdTypeArray> nid = vtkIdTypeArray::SafeDownCast(wholeMesh->GetPointData()->GetArray("nid"));
                std::map<vtkIdType, vtkIdType> inverseNid;
                for (vtkIdType i = 0; i < nid->GetNumberOfTuples(); i++)
                    inverseNid[nid->GetValue(i)] = i;
                for (auto it = controlEnts.begin(); it != controlEnts.end(); it++)
                {
                    VId temp;
                    if (anatomydb::isBone(*it))
                    {
                        // use only surface nodes as control points
                        temp = hbm->metadata().entity(*it).getEnvelopNodes(*m_fem);
                        if (paramDouble[SMOOTH_OPT_KRIG_NUGGET_BONES] == 0) // if nugget is zero, use only surface nodes as control points
                        {
                            // fix all bone nodes
                            for (Id nodeId : temp)
                                fixedNodes[inverseNid[nodeId]] = true;
                        }
                        controlNodesCandidatesBones.insert(controlNodesCandidatesBones.end(), temp.begin(), temp.end());
                    }
                    else // treat everything that is not a bone as skin
                    {
                        temp = hbm->metadata().entity(*it).getEntityNodesIds(*m_fem);
                        controlNodesCandidatesSkin.insert(controlNodesCandidatesSkin.end(), temp.begin(), temp.end());
                    }
                }
#if PIPER_MESHOPTIM_PROFILING
                time_t end = clock();
                std::cout << "Control node candidates selection done: " << ((end - start) / (double)CLOCKS_PER_SEC) << "s" << std::endl;
                start = clock();
#endif
				// nuggets
				vector<double> ctrlPtWeight;
                ctrlPtWeight.resize(wholeMesh->GetNumberOfPoints());
                // if either skin or flesh nodes are to have nuggets based on distance, we need to compute the distances
                if (controlNodesCandidatesBones.size() > 0 &&
                    (paramBool[SMOOTH_OPT_KRIG_NUGGET_BY_DISTANCE_TO_BONE] ||
                    (paramBool[SMOOTH_OPT_KRIG_SKIN_NUGGET_BY_DISTANCE_TO_BONE] && controlNodesCandidatesSkin.size() > 0))
                    )
                {
                    // create a point locator for bone control points - we will set nuggets based on distance to them
                    vtkSmartPointer<vtkPoints> controlPoints = vtkSmartPointer<vtkPoints>::New();
                    controlPoints->Initialize();
                    double point[3];
                    for (Id boneId : controlNodesCandidatesBones)
                    {
                        referencePoints->GetPoint(boneId, point);
                        controlPoints->InsertNextPoint(point);
                    }
                    vtkSmartPointer<vtkKdTreePointLocator> ctrlPointsLocator = vtkSmartPointer<vtkKdTreePointLocator>::New();
                    vtkSmartPointer<vtkPolyData> ctrlPointsHolder = vtkSmartPointer<vtkPolyData>::New();
                    ctrlPointsHolder->SetPoints(controlPoints);
                    ctrlPointsLocator->SetDataSet(ctrlPointsHolder);
                    ctrlPointsLocator->BuildLocator();
                    // set the nuggets for all points as if they were internal flesh. set it equal to the squared distance to the closest control point
                    if (paramBool[SMOOTH_OPT_KRIG_NUGGET_BY_DISTANCE_TO_BONE])
                    {
                        for (int i = 0; i < wholeMesh->GetNumberOfPoints(); i++)
                            ctrlPtWeight[i] = -1 * sqrt(vtkMath::Distance2BetweenPoints(referencePoints->GetPoint(i),
                                ctrlPointsHolder->GetPoint(ctrlPointsLocator->FindClosestPoint(referencePoints->GetPoint(i)))));
                    }
                    // set the nuggets of skin control points equal to the distance if that was selected
                    if (paramBool[SMOOTH_OPT_KRIG_SKIN_NUGGET_BY_DISTANCE_TO_BONE])
                    {                        
                        for (Id skinId : controlNodesCandidatesSkin)
                            ctrlPtWeight[skinId] = -1 * sqrt(vtkMath::Distance2BetweenPoints(referencePoints->GetPoint(skinId),
                                ctrlPointsHolder->GetPoint(ctrlPointsLocator->FindClosestPoint(referencePoints->GetPoint(skinId)))));
                    }
                }
                else if (!paramBool[SMOOTH_OPT_KRIG_NUGGET_BY_DISTANCE_TO_BONE]) // if internal flesh is to be set by absolute number, set it to all nodes (will be later rewritten for bones and skin)
                {
                    for (int i = 0; i < wholeMesh->GetNumberOfPoints(); i++)
                        ctrlPtWeight[i] = paramDouble[SMOOTH_OPT_KRIG_NUGGET_INTERNALP];
                }
                if (!paramBool[SMOOTH_OPT_KRIG_SKIN_NUGGET_BY_DISTANCE_TO_BONE]) // if skin nuggets are set by number, set it
                {
                    for (Id skinId : controlNodesCandidatesSkin)
                        ctrlPtWeight[skinId] = paramDouble[SMOOTH_OPT_KRIG_NUGGET_SKIN];
                }
                // set bone nuggets
                for (Id boneId : controlNodesCandidatesBones)
                    ctrlPtWeight[boneId] = paramDouble[SMOOTH_OPT_KRIG_NUGGET_BONES];
                // concatenate skin and bone control nodes
                controlNodesCandidatesBones.insert(controlNodesCandidatesBones.end(), controlNodesCandidatesSkin.begin(), controlNodesCandidatesSkin.end());

#if PIPER_MESHOPTIM_PROFILING
                end = clock();
                std::cout << "Nuggets set: " << ((end - start) / (double)CLOCKS_PER_SEC) << "s" << std::endl;
                start = clock();
#endif
                // ==== perform the actual kriging ====
                doKrigingInABox(wholeMesh, referencePoints, controlNodesCandidatesBones, fixedNodes, ctrlPtWeight, selectionBoxes,
                    paramBool[SMOOTH_OPT_KRIG_PROGRESSIVE], paramBool[SMOOTH_OPT_KRIG_DECIMATE_CP], paramInt[SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_CP],
                    paramInt[SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_TP], paramDouble[SMOOTH_OPT_KRIG_SPLITBOX_OVERLAP]);

                if (spy) hbm->fem().setMeshDef_NID();
				break;
			}
			case SURFSMOOTH_ALG::ELE_INV_KRIG:
            {
            /*    bool spy = hbm->fem().setMeshDef_INDEX();
                if (paramBool.find(SMOOTH_OPT_KRIG_NUGGET_BY_DISTANCE_TO_BONE) == paramBool.end() ||
                    paramBool.find(SMOOTH_OPT_KRIG_PROGRESSIVE) == paramBool.end() ||
                    paramBool.find(SMOOTH_OPT_KRIG_DECIMATE_CP) == paramBool.end() ||
                    paramInt.find(SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_CP) == paramInt.end() ||
                    paramInt.find(SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_TP) == paramInt.end() ||
                    paramDouble.find(SMOOTH_OPT_KRIG_NUGGET_INTERNALP) == paramDouble.end() ||
                    paramDouble.find(SMOOTH_OPT_KRIG_SPLITBOX_OVERLAP) == paramDouble.end() ||
                    selectionBoxes.empty())
                    return false;
				// first detect inverted elements using VTK

				vtkSmartPointer<vtkCellQuality> cellQuality = vtkSmartPointer<vtkCellQuality>::New();
				cellQuality->SetQualityMeasureToVolume();
				cellQuality->SetInputData(wholeMesh);
				cellQuality->Update();

				vtkSmartPointer<vtkDoubleArray> quality = vtkDoubleArray::SafeDownCast(cellQuality->GetOutput()->GetCellData()->GetArray("CellQuality"));
				wholeMesh->GetCellData()->AddArray(quality);

				int numberOfInvEle = 0;
				for (int i = 0; i < wholeMesh->GetNumberOfCells(); i++)
				{
					// check negative volume only for volumetric cells
					if ((wholeMesh->GetCell(i)->GetCellType() == VTKCellType::VTK_HEXAHEDRON ||
						wholeMesh->GetCell(i)->GetCellType() == VTKCellType::VTK_TETRA) && quality->GetValue(i) < 0)
						numberOfInvEle++;
				}

				std::cout << "inverted elements: " << numberOfInvEle << std::endl;

				// build an axis aligned box of the size 20x length of the element (diagonal of bounding box) around each element with negative value
				vector<vtkOBBNodePtr> OBBs;
				for (int i = 0; i < wholeMesh->GetNumberOfCells(); i++)
				{
					// check negative volume only for volumetric cells
					if ((wholeMesh->GetCell(i)->GetCellType() == VTKCellType::VTK_HEXAHEDRON ||
						wholeMesh->GetCell(i)->GetCellType() == VTKCellType::VTK_TETRA) && quality->GetValue(i) < 0)
					{
						vtkCell *cell = wholeMesh->GetCell(i);
						
						double bboxSize = 2 * sqrt(cell->GetLength2());// get length of the cell
						std::cout << "box size: " << bboxSize / 2 << std::endl;
						vtkOBBNodePtr node = std::make_shared<vtkOBBNode>();
						// take the 0-th point of the cell as a reference point around which to build the box 
						// taking barycenter would be more precise but should not matter too much
						double *refPoint = wholeMesh->GetPoint(cell->GetPointId(0));
						for (int j = 0; j < 3; j++)
						{
							node->Corner[j] = refPoint[j] - bboxSize / 2; // make it so that the reference point is in the middle of the box
							// set the axes to the bbox size in the direction of the main axis, 0 otherwise - we create an axis aligned bounding cube
							node->Axes[j][0] = j == 0 ? bboxSize : 0;
							node->Axes[j][1] = j == 1 ? bboxSize : 0;
							node->Axes[j][2] = j == 2 ? bboxSize : 0;
						}
						OBBs.push_back(node);
					}
				}
				std::cout << "number of boxes before merge : " << OBBs.size();
				// merge the boxes
				vtkSelectionTools::MergeOverlappingBoxes(OBBs);
				std::cout << ", number of boxes after merge : " << OBBs.size() << std::endl;


				// get all nodes on the bones - do not want to apply kriging to those
				VId boneNodes = hbm->findBoneNodes();
				vtkSmartPointer<vtkIdList> cellIds = vtkSmartPointer<vtkIdList>::New();

				// nuggets
				VId surfaceBoneNodes = hbm->findBoneNodes(true, false, true);
				boost::container::vector<double> ctrlPtWeight;
				ctrlPtWeight.resize(wholeMesh->GetNumberOfPoints());
				// create a point locator for bones - we will set nuggets based on distance to bones
				vtkSmartPointer<vtkPoints> bonePoints = vtkSmartPointer<vtkPoints>::New();
				bonePoints->Initialize();
				for (auto it = surfaceBoneNodes.begin(); it < surfaceBoneNodes.end(); it++)
                {
                    double point[3];
                    referencePoints->GetPoint(*it, point);
                    bonePoints->InsertNextPoint(point);
                }
				vtkSmartPointer<vtkKdTreePointLocator> bonePointsLocator = vtkSmartPointer<vtkKdTreePointLocator>::New();
				vtkSmartPointer<vtkPolyData> bonePointsHolder = vtkSmartPointer<vtkPolyData>::New();
				bonePointsHolder->SetPoints(bonePoints);
				bonePointsLocator->SetDataSet(bonePointsHolder);
				bonePointsLocator->BuildLocator();
				// set the nuggets for all points as if they were internal flesh. set it equal to the squared distance to the closest surface bone node
				for (int i = 0; i < wholeMesh->GetNumberOfPoints(); i++)
                    ctrlPtWeight[i] = -1 * sqrt(vtkMath::Distance2BetweenPoints(referencePoints->GetPoint(i),
						bonePointsHolder->GetPoint(bonePointsLocator->FindClosestPoint(referencePoints->GetPoint(i)))));
				// now rewrite nugget values for nodes that belong to bones to 0 and skin nodes the right skin value
				for (auto it = boneNodes.begin(); it != boneNodes.end(); it++)
					ctrlPtWeight[*it] = 0;

                doKrigingInABox(wholeMesh, referencePoints, boneNodes, ctrlPtWeight, OBBs,
                    paramBool[SMOOTH_OPT_KRIG_PROGRESSIVE], paramBool[SMOOTH_OPT_KRIG_DECIMATE_CP], paramInt[SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_CP],
                    paramInt[SMOOTH_OPT_KRIG_SPLITBOX_THRESHOLD_TP], paramDouble[SMOOTH_OPT_KRIG_SPLITBOX_OVERLAP]);

                if (spy) hbm->fem().setMeshDef_NID();*/
				break;
			}
			}

			// propagate the changes back to the FE model
			m_fem->getFEModelVTK()->updateFEmodelNodes(m_fem);
            m_isQualityComputed = false; // invalidate quality
            return true;
		}

        void meshOptimizerInterface::optimizeMeshQuality(Id const id) {
            meshOptimizer myoptimizer;
            FEModel femoptim;
            const VId cur = m_fem->get<GroupElements3D>(id)->get();
            VId nid;
			for (VId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
                ElemDef& elem = m_fem->get<Element3D>(*ite)->get();
                nid.insert(nid.end(), elem.begin(), elem.end());
                femoptim.set<Element3D>(m_fem->get<Element3D>(*ite));
            }
            std::sort(nid.begin(), nid.end());
            VId::iterator it;
            it = std::unique(nid.begin(), nid.end());
            nid.resize(std::distance(nid.begin(), it));
            for (VId::const_iterator itn = nid.begin(); itn != nid.end(); ++itn){
                femoptim.set<Node>(m_fem->get<Node>(*itn));
            }
            myoptimizer.setMesh(femoptim);
            Mesquite2::MsqError err;
            myoptimizer.mark_skin_fixed(err);
            myoptimizer.optimizeMesh_Untangle();
            myoptimizer.optimizeMesh_ShapeSizeImprover();
        }

        void meshOptimizerInterface::optimizeMeshQuality(Id const id, VId const& vidSkin, std::vector<meshoptimizer::QualityMetrics> const& metrics) {
            //get nodes of elemets with poor quality
            VId vidn;
            for (auto it = metrics.begin(); it != metrics.end(); ++it) {
                vidn.clear();
                VId videlemets = m_lowQualityElements[id][*it];
                for (auto itt = videlemets.begin(); itt != videlemets.end(); ++itt) {
                    vidn.insert(vidn.end(), m_fem->get<Element3D>(*itt)->get().begin(), m_fem->get<Element3D>(*itt)->get().end());
                }

                //std::cout << "vidn size : " << vidn.size() <<std::endl;
                std::sort(vidn.begin(), vidn.end());
                VId::iterator itt;
                itt = std::unique(vidn.begin(), vidn.end());
                vidn.resize(std::distance(vidn.begin(), itt));
                // 
                //
                meshOptimizer myoptimizer;
                FEModel femoptim;
				VId cur = m_fem->get<GroupElements3D>(id)->get();
                VId nid;
                for (VId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
                    ElemDef& elem = m_fem->get<Element3D>(*ite)->get();
                    nid.insert(nid.end(), elem.begin(), elem.end());
                    femoptim.set<Element3D>(m_fem->get<Element3D>(*ite));
                }
                std::sort(nid.begin(), nid.end());
                VId::iterator itn;
                itn = std::unique(nid.begin(), nid.end());
                nid.resize(std::distance(nid.begin(), itn));
                for (VId::const_iterator itn = nid.begin(); itn != nid.end(); ++itn){
                    femoptim.set<Node>(m_fem->get<Node>(*itn));
                }
                myoptimizer.setMesh(femoptim);
                //
                Mesquite2::MsqError err;
                // apply untangle ir required
                int nbinverted = 0;
                if (*it == meshoptimizer::QualityMetrics::MESQUITE_Inverted) {
                    //std::cout << "apply untangler" << std::endl;
                    myoptimizer.mark_skin_fixed(err);
                    SId intersect;
                    std::set_intersection(vidSkin.begin(), vidSkin.end(), vidn.begin(), vidn.end(), std::inserter(intersect, intersect.begin()));
                    // add ddl for nodes on skin for inverted elements
                    if (intersect.size() > 0) {
                        VId vintersect(intersect.begin(), intersect.end());
                        myoptimizer.release_skin_fixed(vintersect);
                    }
                    nbinverted = myoptimizer.optimizeMesh_Untangle();
                }
                if ((*it == meshoptimizer::QualityMetrics::MESQUITE_InverseMeanRatio) && (nbinverted<=0)) {
                    //std::cout << "apply shape improver" << std::endl;
                    // fix all nodes at mesh boundaries
                    myoptimizer.set_all_fixed_flags(false, err);
                    myoptimizer.mark_skin_fixed(err);
                    //myoptimizer.optimizeMesh_ShapeSizeImprover();
                }
            }
            m_isOptimized = true;

        }

        void meshOptimizerInterface::optimizeMeshQuality() {
            if (!isOptimized() && m_metricType == METRIC_TYPE::MESQUITE) {
                //for each of these group, launch optim
                for (VId::const_iterator it = m_groupToOptimize.begin(); it != m_groupToOptimize.end(); ++it){
                    optimizeMeshQuality(*it);
                }
                m_isOptimized = true;
            }
        }

        double meshOptimizerInterface::getMaxValueMetric3D(meshoptimizer::QualityMetrics const& metric) const{
            return m_quality->getMaxValueMetric3D(metric);
        }

        double meshOptimizerInterface::getMinValueMetric3D(meshoptimizer::QualityMetrics const& metric) const{
            return m_quality->getMinValueMetric3D(metric);
        }

        void meshOptimizerInterface::exportQuality(std::string const& filename) const {
            m_quality->writeQualityResults(filename);
        }

    }//meshoptimizer
}//piper
