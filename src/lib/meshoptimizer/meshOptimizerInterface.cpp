#include "meshOptimizerInterface.h"

#include "meshQualityMesquite.h"
#include "meshQualityVTK.h"
#include "meshDamageDetector.h"
#include "hbm/vtkSelectionTools.h"
#include "vtkPolyData.h"
#include "vtkUnstructuredGrid.h"
#include "vtkCellData.h"
#include "vtkCharArray.h"
#include "vtkOBBTree.h"
#include "vtkPointData.h"
#include "vtkIdList.h"
#include "vtkCell.h"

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
            m_isOptimized = false;
            m_isQualityComputed = false;
            if (m_quality != nullptr)
                delete m_quality;
            if (m_metricType == METRIC_TYPE::MESQUITE)
                m_quality = new meshQualityMesquite();
			else if (m_metricType == METRIC_TYPE::VTK)
                m_quality = new meshQualityVTK();
			else if (m_metricType == METRIC_TYPE::SURFSMOOTH)
				m_quality = new meshDamageDetector();
        }

		void meshOptimizerInterface::updateThresholds(std::map<meshoptimizer::QualityMetrics, double>& thresholds)
		{
			switch (m_metricType)
			{
				case METRIC_TYPE::SURFSMOOTH :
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
			m_isQualityComputed = false;
		}
        
        
        METRIC_TYPE meshOptimizerInterface::getMetric() const {
            return m_metricType;
        }


        void meshOptimizerInterface::initialize(FEModel& fem) {
            reset();
            m_fem = &fem;
            m_quality->setMesh(*m_fem);
        }

		void meshOptimizerInterface::setModelBeforeDeformation(FEModel& fem)
		{
			m_quality->setOriginalMesh(fem);
		}

        void meshOptimizerInterface::computeMeshQuality() {
            m_quality->computeQuality();
            m_isQualityComputed = true;
        }

		std::map<Id, std::map<meshoptimizer::QualityMetrics, VId>> *meshOptimizerInterface::getLowQualityElements() {
			return &m_lowQualityElements; 
		}

        void meshOptimizerInterface::identifyLowQualityGroup(std::map<meshoptimizer::QualityMetrics, double> const& threshold,
			std::vector<Id>& Vid, std::vector<std::vector<int>>& numbelem, VId & vid_ignore) {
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
                        vgroupeId[*itg][count] = intersect.size();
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


		/// <summary>
		/// Smoothes the mesh based on its surface.
		/// </summary>
		/// <param name="alg">The algorithm to use for the smoothing.</param>
		/// <param name="hbm">The HBM that is being smoothed.</param>
		void meshOptimizerInterface::smoothMeshSurface(SURFSMOOTH_ALG alg, HumanBodyModel *hbm) {
			meshOptimizer myoptimizer;
			meshDamageDetector *mdd = ((meshDamageDetector*)m_quality);
			
			vtkPolyData *surfaceMesh = mdd->GetDeformedModelPolys();
			vtkUnstructuredGrid *wholeMesh = mdd->GetDeformedModel()->getVTKMesh();
			vtkUnstructuredGrid *originalWholeMesh = mdd->GetOriginalModel()->getVTKMesh();

			switch(alg)
			{
				case SURFSMOOTH_ALG::LAPLACE:
					myoptimizer.optimizeMesh_SurfaceLaplaceSmooth(surfaceMesh); // assumes meshDamageDetector is used as the metric, if there are other modules developed have to change this
					break;
				case SURFSMOOTH_ALG::TAUBIN_FIR:
					myoptimizer.optimizeMesh_SurfaceTaubinSmooth(surfaceMesh, true);
					break;
				case SURFSMOOTH_ALG::KRIG_BOX:
					// for each damaged cluster, compute its bounding box
					vector<vtkSmartPointer<vtkUnstructuredGrid>> damagedClusterMeshes = mdd->CreateDamagedClustersAsUnstrGrids();
					std::cout << "number of damaged clusters: " << damagedClusterMeshes.size() << std::endl;
					if (damagedClusterMeshes.empty()) return;
					vector<vtkOBBNode *> OBBNodes = vtkSelectionTools::GenerateOBBs(damagedClusterMeshes, true);
					std::cout << "number of damaged clusters: " << damagedClusterMeshes.size() 
						<< ", number of non-overlapping BBoxes:" << OBBNodes.size() << std::endl;
					// selected points will be kriged - obtain the sel_prim array
					vtkSmartPointer<vtkSignedCharArray> sel_nodes = vtkSelectionTools::ObtainSelectionArrayPoints(wholeMesh, false);

					// make a backup of the selection and revert to the previously selected nodes after the kriging
					vtkSmartPointer<vtkSignedCharArray> sel_nodesBackup = vtkSmartPointer<vtkSignedCharArray>::New();
					sel_nodesBackup->DeepCopy(sel_nodes); // copies coordinates, name, everything

					vtkSmartPointer<vtkSignedCharArray> control_nodes = vtkSmartPointer<vtkSignedCharArray>::New();
					control_nodes->SetNumberOfValues(sel_nodesBackup->GetNumberOfTuples());

					// get nodes on skin and bone surface - use only those as control points
					VId surfaceBoneNodes = hbm->findBoneNodes(true, false, true);
					VId controlNodesCandidates = hbm->metadata().entity("Skin").getEntityNodesIds(*m_fem);
					std::cout << "number of skin nodes: " << controlNodesCandidates.size() << ", number of surface bone nodes: " << surfaceBoneNodes.size();
					// nuggets
					std::vector<double> ctrlPtWeight;
					ctrlPtWeight.resize(control_nodes->GetNumberOfTuples());
					// set the nuggets for all points as if they were internal flesh
					for (int i = 0; i < control_nodes->GetNumberOfTuples(); i++)
						ctrlPtWeight[i] = -100;
					// now rewrite nugget values for nodes that belong to bones to 0 and skin nodes the right skin value
					for (auto it = surfaceBoneNodes.begin(); it != surfaceBoneNodes.end(); it++)
						ctrlPtWeight[*it] = 0;
					for (auto it = controlNodesCandidates.begin(); it != controlNodesCandidates.end(); it++) // controlNodesCandidates right now has only skin nodes
						ctrlPtWeight[*it] = -100; 

					// combine both skin and bones list to make a list of control points candidates
					controlNodesCandidates.insert(controlNodesCandidates.end(), surfaceBoneNodes.begin(), surfaceBoneNodes.end());
					std::sort(controlNodesCandidates.begin(), controlNodesCandidates.end());
					auto it = std::unique(controlNodesCandidates.begin(), controlNodesCandidates.end());
					controlNodesCandidates.resize(std::distance(controlNodesCandidates.begin(), it));
					std::cout << ", combined: " << controlNodesCandidates.size() << std::endl;


					// get all nodes on the bones - do not want to apply kriging to those
					VId boneNodes = hbm->findBoneNodes();

					vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();
					st->AddInputData(wholeMesh); // set the data on which to perform the selection
					st->SetSelectionTargetType(SELECTION_TARGET::NODES);
					
					for (auto it = OBBNodes.begin(); it != OBBNodes.end(); it++) // for each OBB, do separate kriging
					{
						// reset selection
						for (int i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
							sel_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);

						st->SelectByOrientedBox((*it)->Corner, (*it)->Axes); // perform selection by OBB
						
						// copy the selection to control nodes, then remove all non-skin nodes from it
						control_nodes->DeepCopy(sel_nodes);

						for (auto it = boneNodes.begin(); it != boneNodes.end(); it++)
							sel_nodes->SetValue(*it, IS_NOT_PRIMITIVE_SELECTED); // remove bones from the selection
						
						// the controlNodesCandidates list is sorted, use that to combine it with the selection array
						unsigned int i = 0;
						for (auto it = controlNodesCandidates.begin(); it != controlNodesCandidates.end(); it++, i++)
						{
							for (; i < *it; i++)
								control_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED); // deselect all nodes until the next skin node
							// now i == *it, the index of the candidate node - leave it unchanged - if it is selected, keep it selected, if it is not, keep it that way
						}
						// deselect the remaining nodes after the last candidate node
						for (; i < control_nodes->GetNumberOfTuples(); i++)
							control_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);

						int addedControlNodes = 0;
						// select nodes on the boundary of the box as control points even if they are neither skin nor bones
						// do it by checking if they have a neighbour outside the box
						vtkSmartPointer<vtkIdList> cellIds = vtkSmartPointer<vtkIdList>::New();
						for (i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
						{
							if (sel_nodes->GetValue(i) == IS_PRIMITIVE_SELECTED // if it is selected...
								&& control_nodes->GetValue(i) == IS_NOT_PRIMITIVE_SELECTED)// ...and is not a control node already, it is a candidate to be a control node
							{
								wholeMesh->GetPointCells(i, cellIds);
								for (int j = 0; j < cellIds->GetNumberOfIds(); j++) // for each cell connected to the candidate node
								{
									vtkCell *cell = wholeMesh->GetCell(cellIds->GetId(j));
									for (int k = 0; k < cell->GetNumberOfPoints(); k++)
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
											addedControlNodes++;
											break; // break this loop
										}
									}
								}
							}
						}
						std::cout << "number of flesh nodes added on the boundary of box: " << addedControlNodes << std::endl;

						// split box into smaller one if there are too many control points / other nodes inside of it
						// first "squeeze" the control points and selected points array, i.e. create an array that has only the indices of the selected nodes
						vtkSmartPointer<vtkIntArray> controlNodesSqueezed = vtkSmartPointer<vtkIntArray>::New();
						controlNodesSqueezed->SetNumberOfComponents(1);
						vtkSmartPointer<vtkIntArray> selNodesSqueezed = vtkSmartPointer<vtkIntArray>::New();
						selNodesSqueezed->SetNumberOfComponents(1);
						for (int i = 0; i < control_nodes->GetNumberOfTuples(); i++)
						{
							if (control_nodes->GetValue(i) == IS_PRIMITIVE_SELECTED) controlNodesSqueezed->InsertNextValue(i);
							if (sel_nodes->GetValue(i) == IS_PRIMITIVE_SELECTED) selNodesSqueezed->InsertNextValue(i);
						}

						vector < std::pair<vtkSmartPointer<vtkIntArray>, int>> nodesAndLimits;
						nodesAndLimits.push_back(std::pair<vtkSmartPointer<vtkIntArray>, int>(controlNodesSqueezed, 4000));
						nodesAndLimits.push_back(std::pair<vtkSmartPointer<vtkIntArray>, int>(selNodesSqueezed, 10000));
						boost::container::vector<std::pair<vtkOBBNode *, vector<vtkSmartPointer<vtkIntArray>>>> splittedBoxes =
							st->SplitOBBRecursivelyByPoints((*it), wholeMesh->GetPoints(), nodesAndLimits, 0.2);

						for (auto iter = splittedBoxes.begin(); iter != splittedBoxes.end(); iter++)
						{
							//first fill back the sel_nodes and control_nodes arrays - have to erase it and the fill
							for (i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
							{
								sel_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
								control_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
							}
							for (int ctrlIter = 0; ctrlIter < (*iter).second[0]->GetNumberOfTuples(); ctrlIter++)
								control_nodes->SetValue((*iter).second[0]->GetValue(ctrlIter), IS_PRIMITIVE_SELECTED);
							for (int ctrlIter = 0; ctrlIter < (*iter).second[1]->GetNumberOfTuples(); ctrlIter++)
								sel_nodes->SetValue((*iter).second[1]->GetValue(ctrlIter), IS_PRIMITIVE_SELECTED);

							// add boundary control nodes to each splitted bounding box
							for (i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
							{
								if (sel_nodes->GetValue(i) == IS_PRIMITIVE_SELECTED // if it is selected...
									&& control_nodes->GetValue(i) == IS_NOT_PRIMITIVE_SELECTED)// ...and is not a control node already, it is a candidate to be a control node
								{
									wholeMesh->GetPointCells(i, cellIds);
									for (int j = 0; j < cellIds->GetNumberOfIds(); j++) // for each cell connected to the candidate node
									{
										vtkCell *cell = wholeMesh->GetCell(cellIds->GetId(j));
										for (int k = 0; k < cell->GetNumberOfPoints(); k++)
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
							// now perform the kriging
							myoptimizer.optimizeMesh_KrigingSelectedOnly(originalWholeMesh->GetPoints(), wholeMesh->GetPoints(),
								sel_nodes, control_nodes, ctrlPtWeight); // the squeezed nodes are in the second vector, squeezed control nodes in the first
							delete (*iter).first; // we dont need the OBB anymore, so dont forget to delete it
						}
					}
					wholeMesh->GetPointData()->AddArray(sel_nodesBackup); // return the original selection
					break;
			}

			// propagate the changes back to the FE model
			mdd->GetDeformedModel()->updateFEmodelNodes(m_fem);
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
