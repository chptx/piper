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

#include "meshOptimizer.h"

#include "hbm/FEModelVTK.h"
#include "hbm/HumanBodyModel.h"

#include <algorithm>
#include <set>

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


        void meshOptimizerInterface::initialize(piper::hbm::FEModel& fem) {
            reset();
            m_fem = &fem;
            m_quality->setMesh(*m_fem);
        }

		void meshOptimizerInterface::setModelBeforeDeformation(piper::hbm::FEModel& fem)
		{
			m_quality->setOriginalMesh(fem);
		}

        void meshOptimizerInterface::computeMeshQuality() {
            m_quality->computeQuality();
            m_isQualityComputed = true;
        }

		std::map<hbm::Id, std::map<meshoptimizer::QualityMetrics, hbm::VId>> *meshOptimizerInterface::getLowQualityElements() {
			return &m_lowQualityElements; 
		}

        void meshOptimizerInterface::identifyLowQualityGroup(std::map<meshoptimizer::QualityMetrics, double> const& threshold, std::vector<hbm::Id>& Vid, std::vector<std::vector<int>>& numbelem, hbm::VId & vid_ignore) {
            // 
            std::sort(vid_ignore.begin(), vid_ignore.end());
            //list of for part of 3D elements
            std::list<hbm::Id> vid3D;
            std::list<hbm::VId*> groupcontent;
            hbm::ContGroupElements3D const& g3d = m_fem->getGroupElements3D();
            for (hbm::ContGroupElements3D::const_iterator itg = g3d.begin(); itg != g3d.end(); ++itg){
                if (g3d.curDef(itg)->isPart()) {
                    // check if this group has to be ignore
                    vid3D.push_back(g3d.curId(itg));
                    groupcontent.push_back(&(g3d.curDef(itg)->get()));
                }
            }
            //
            // identified id of elements with quality does not respect threshold for each quality metrics
            hbm::VId vididentified;
            std::map<hbm::Id,std::vector<int>> vgroupeId;
            std::map<meshoptimizer::QualityMetrics, double>::const_iterator it;
            int count = 0;
            for (it = threshold.begin(); it != threshold.end(); ++it) {
                //identify element with poor quality
                hbm::VId vididentified;
                if (it->first == QualityMetrics::MESQUITE_Inverted)
                    m_quality->findmetricsequal_3D(it->first, it->second, vididentified);
                else
                    m_quality->findmetricsbelow_3D(it->first, it->second, vididentified);

                std::sort(vididentified.begin(), vididentified.end());
                // remove elements from bones etities (vid_ignore)
                if (vid_ignore.size() > 0) {
                    hbm::VId::iterator it_diff;
                    it_diff = std::set_difference(vididentified.begin(), vididentified.end(),
                        vid_ignore.begin(), vid_ignore.end(), vididentified.begin());
                    vididentified.resize(it_diff - vididentified.begin());
                }


                //get group
				std::list<hbm::VId*>::iterator itc = groupcontent.begin();
                hbm::SId intersect;
                
                for (std::list<hbm::Id>::iterator itg = vid3D.begin(); itg != vid3D.end(); ++itg){
                    std::set_intersection((*itc)->begin(), (*itc)->end(), vididentified.begin(), vididentified.end(), std::inserter(intersect, intersect.begin()));
                    //
                    if (intersect.size() > 0) {
                        // check if already groupid exist
                        if (vgroupeId.find(*itg) == vgroupeId.end()) {
                            std::vector<int> newv(threshold.size(), 0);
                            vgroupeId[*itg] = newv;
                        }
                        vgroupeId[*itg][count] = intersect.size();
                        hbm::VId vintersect(intersect.begin(), intersect.end());
                        m_lowQualityElements[*itg][it->first] = vintersect;
                        intersect.clear();
                    }
                    itc++;
                }
                count++;
            }
            for (std::map<hbm::Id, std::vector<int>>::const_iterator it = vgroupeId.begin(); it != vgroupeId.end(); ++it) {
                Vid.push_back(it->first);
                numbelem.push_back(it->second);
            }
            m_groupToOptimize = Vid;

        }

        //void meshOptimizerInterface::optimizeMeshQuality(std::vector<hbm::ElemDef>& elemdef, hbm::Nodes& nd) {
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
		void meshOptimizerInterface::smoothMeshSurface(SURFSMOOTH_ALG alg, hbm::HumanBodyModel *hbm) {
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
					boost::container::vector<vtkSmartPointer<vtkUnstructuredGrid>> damagedClusterMeshes = mdd->CreateDamagedClustersAsUnstrGrids();
					std::cout << "number of damaged clusters: " << damagedClusterMeshes.size() << std::endl;
					if (damagedClusterMeshes.empty()) return;
					boost::container::vector<vtkOBBNode *> OBBNodes = hbm::vtkSelectionTools::GenerateOBBs(damagedClusterMeshes, true);
					std::cout << "number of damaged clusters: " << damagedClusterMeshes.size() 
						<< ", number of non-overlapping BBoxes:" << OBBNodes.size() << std::endl;
					// selected points will be kriged - obtain the sel_prim array
					vtkSmartPointer<vtkSignedCharArray> sel_nodes = vtkSignedCharArray::SafeDownCast(wholeMesh->GetPointData()->GetArray(SELECTED_PRIMITIVES));
					if (!sel_nodes) // if it does not have anything selected, initialize the selection array
					{
						sel_nodes = vtkSmartPointer<vtkSignedCharArray>::New();
						sel_nodes->SetNumberOfValues(wholeMesh->GetNumberOfPoints());
						sel_nodes->SetName(SELECTED_PRIMITIVES);
						for (int i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
							sel_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
						wholeMesh->GetPointData()->AddArray(sel_nodes);
					}
					// make a backup of the selection and revert to the previously selected nodes after the kriging
					vtkSmartPointer<vtkSignedCharArray> sel_nodesBackup = vtkSmartPointer<vtkSignedCharArray>::New();
					sel_nodesBackup->SetNumberOfValues(sel_nodes->GetNumberOfTuples());
					sel_nodesBackup->DeepCopy(sel_nodes);
					sel_nodesBackup->SetName(SELECTED_PRIMITIVES);

					// we want to fix all nodes that are on the bones - remove them from the selection -> obtain IDs of nodes on bones
					hbm::VId vid_ignore = hbm->findBoneNodes();
					// get nodes on skin - use only those as control points
					hbm::VId skinNodes = hbm->metadata().entity("Skin").getEntityNodesIds(*m_fem);
					std::cout << "number of skin nodes: " << skinNodes.size() << std::endl;

					vtkSmartPointer<vtkSignedCharArray> control_nodes = vtkSmartPointer<vtkSignedCharArray>::New();
					control_nodes->SetNumberOfValues(sel_nodesBackup->GetNumberOfTuples());

					vtkSmartPointer<hbm::vtkSelectionTools> st = vtkSmartPointer<hbm::vtkSelectionTools>::New();
					st->AddInputData(wholeMesh); // set the data on which to perform the selection
					st->SetSelectionTargetType(hbm::SELECTION_TARGET::NODES);
					for (auto it = OBBNodes.begin(); it != OBBNodes.end(); it++) // for each OBB, do separate kriging
					{
						// reset selection
						for (int i = 0; i < sel_nodes->GetNumberOfTuples(); i++)
							sel_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);

						st->SelectByOrientedBox((*it)->Corner, (*it)->Axes); // perform selection by OBB

						for (auto it = vid_ignore.begin(); it != vid_ignore.end(); it++)
							sel_nodes->SetValue(*it, IS_NOT_PRIMITIVE_SELECTED); // fix bones by removing them from selection

						// copy the selection to control nodes, then remove all non-skin nodes from it
						control_nodes->DeepCopy(sel_nodes);
						// the skinNodes list is sorted, use that to combine the two arrays
						int i = 0;
						for (auto it = skinNodes.begin(); it != skinNodes.end(); it++, i++)
						{
							for (; i < *it; i++)
								control_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED); // deselect all nodes until the next skin node
							// now i == *it, the index of the skin node - leave it unchanged - if it is selected, keep it selected, if it is not, keep it that way
						}
						// deselect the remaining nodes after the last skin node
						for (; i < control_nodes->GetNumberOfTuples(); i++)
							control_nodes->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);

						myoptimizer.optimizeMesh_KrigingSelectedOnly(originalWholeMesh, wholeMesh, sel_nodes, control_nodes);

						delete (*it); // we dont need the OBB anymore, so dont forget to delete it
					}
					wholeMesh->GetPointData()->AddArray(sel_nodesBackup); // return the original selection
					break;
			}

			// propagate the changes back to the FE model
			mdd->GetDeformedModel()->updateFEmodelNodes(m_fem);
		}

        void meshOptimizerInterface::optimizeMeshQuality(hbm::Id const id) {
            meshOptimizer myoptimizer;
            hbm::FEModel femoptim;
            const hbm::VId cur = m_fem->get<hbm::GroupElements3D>(id)->get();
            hbm::VId nid;
			for (hbm::VId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
                hbm::ElemDef& elem = m_fem->get<hbm::Element3D>(*ite)->get();
                nid.insert(nid.end(), elem.begin(), elem.end());
                femoptim.set<hbm::Element3D>(m_fem->get<hbm::Element3D>(*ite));
            }
            std::sort(nid.begin(), nid.end());
            hbm::VId::iterator it;
            it = std::unique(nid.begin(), nid.end());
            nid.resize(std::distance(nid.begin(), it));
            for (hbm::VId::const_iterator itn = nid.begin(); itn != nid.end(); ++itn){
                femoptim.set<hbm::Node>(m_fem->get<hbm::Node>(*itn));
            }
            myoptimizer.setMesh(femoptim);
            Mesquite2::MsqError err;
            myoptimizer.mark_skin_fixed(err);
            myoptimizer.optimizeMesh_Untangle();
            myoptimizer.optimizeMesh_ShapeSizeImprover();
        }

        void meshOptimizerInterface::optimizeMeshQuality(hbm::Id const id, hbm::VId const& vidSkin, std::vector<meshoptimizer::QualityMetrics> const& metrics) {
            //get nodes of elemets with poor quality
            hbm::VId vidn;
            for (auto it = metrics.begin(); it != metrics.end(); ++it) {
                vidn.clear();
                hbm::VId videlemets = m_lowQualityElements[id][*it];
                for (auto itt = videlemets.begin(); itt != videlemets.end(); ++itt) {
                    vidn.insert(vidn.end(), m_fem->get<hbm::Element3D>(*itt)->get().begin(), m_fem->get<hbm::Element3D>(*itt)->get().end());
                }

                //std::cout << "vidn size : " << vidn.size() <<std::endl;
                std::sort(vidn.begin(), vidn.end());
                hbm::VId::iterator itt;
                itt = std::unique(vidn.begin(), vidn.end());
                vidn.resize(std::distance(vidn.begin(), itt));
                // 
                //
                meshOptimizer myoptimizer;
                hbm::FEModel femoptim;
				hbm::VId cur = m_fem->get<hbm::GroupElements3D>(id)->get();
                hbm::VId nid;
                for (hbm::VId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
                    hbm::ElemDef& elem = m_fem->get<hbm::Element3D>(*ite)->get();
                    nid.insert(nid.end(), elem.begin(), elem.end());
                    femoptim.set<hbm::Element3D>(m_fem->get<hbm::Element3D>(*ite));
                }
                std::sort(nid.begin(), nid.end());
                hbm::VId::iterator itn;
                itn = std::unique(nid.begin(), nid.end());
                nid.resize(std::distance(nid.begin(), itn));
                for (hbm::VId::const_iterator itn = nid.begin(); itn != nid.end(); ++itn){
                    femoptim.set<hbm::Node>(m_fem->get<hbm::Node>(*itn));
                }
                myoptimizer.setMesh(femoptim);
                //
                Mesquite2::MsqError err;
                // apply untangle ir required
                int nbinverted = 0;
                if (*it == meshoptimizer::QualityMetrics::MESQUITE_Inverted) {
                    //std::cout << "apply untangler" << std::endl;
                    myoptimizer.mark_skin_fixed(err);
                    hbm::SId intersect;
                    std::set_intersection(vidSkin.begin(), vidSkin.end(), vidn.begin(), vidn.end(), std::inserter(intersect, intersect.begin()));
                    // add ddl for nodes on skin for inverted elements
                    if (intersect.size() > 0) {
                        hbm::VId vintersect(intersect.begin(), intersect.end());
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
                for (hbm::VId::const_iterator it = m_groupToOptimize.begin(); it != m_groupToOptimize.end(); ++it){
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
