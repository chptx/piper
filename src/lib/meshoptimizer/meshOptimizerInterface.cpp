#include "meshOptimizerInterface.h"

#include "meshOptimizer.h"

#include <algorithm>
#include <set>

namespace piper {
    namespace meshoptimizer {
        meshOptimizerInterface::meshOptimizerInterface() :
            m_isOptimized(false), 
            m_hbm(nullptr), 
            my_qualitylib(QualityMetricsLib::VTK),
            m_quality(new meshQuality(my_qualitylib))  {}

        meshOptimizerInterface::meshOptimizerInterface(QualityMetricsLib qualitylib) :
            m_isOptimized(false), m_hbm(nullptr), m_quality(new meshQuality(qualitylib)){}

        meshOptimizerInterface::~meshOptimizerInterface() {
            if (m_quality != nullptr)
                delete m_quality;
        }

        void meshOptimizerInterface::initialize(piper::hbm::HumanBodyModel& hbm) {
            m_hbm = &hbm;
            m_groupToOptimize.clear();
            m_isOptimized = false;
            if (m_quality != nullptr)
                delete m_quality;
            m_quality = new meshQuality(my_qualitylib);
            //m_quality->setMesh(m_hbm->fem());
        }

        void meshOptimizerInterface::reset() {
            m_hbm = nullptr;
            m_groupToOptimize.clear();
            m_isOptimized = false;
            if (m_quality != nullptr)
                delete m_quality;  
            m_quality = new meshQuality();
        }
        
        void meshOptimizerInterface::computeMeshQuality() {
            m_quality->reset();
            m_quality->setMesh(m_hbm->fem());
            m_quality->computeQuality();
        }

        void meshOptimizerInterface::identifyLowQualityGroup(double const& threshold, std::vector<hbm::Id>& Vid, std::vector<int>& numbelem) {
            //first find elements 3D with value o scaled jacobian < threshold
            hbm::VId vididentified = m_quality->findmetricsbelow_3D(meshoptimizer::QualityMetrics::SCALED_JACOBIAN, threshold);
            std::sort(vididentified.begin(), vididentified.end());
            // list of part groups 3D with poor quality elements
            hbm::ContGroupElements3D const& g3d = m_hbm->fem().getGroupElements3D();
            hbm::SId intersect;
            for (hbm::ContGroupElements3D::const_iterator itg = g3d.begin(); itg != g3d.end(); ++itg){
                if (g3d.curDef(itg)->isPart()) {
                    hbm::SId curid = g3d.curDef(itg)->get();
                    std::set_intersection(curid.begin(), curid.end(), vididentified.begin(), vididentified.end(), std::inserter(intersect, intersect.begin()));
                    if (intersect.size() > 0) {
                        numbelem.push_back(intersect.size());
                        Vid.push_back(g3d.curId(itg));
                        intersect.clear();
                    }
                }
            }
            m_groupToOptimize = Vid;
        }

        void meshOptimizerInterface::optimizeMeshQuality(std::vector<hbm::ElemDef>& elemdef, hbm::Nodes& nd) {
            meshOptimizer myoptimizer;
            myoptimizer.setMesh(elemdef, nd);
            Mesquite2::MsqError err;
            myoptimizer.mark_skin_fixed(err);
            myoptimizer.optmizeMesh_Untangle();
            myoptimizer.optmizeMesh_ShapeSizeImprover();
        }
        
        void meshOptimizerInterface::optimizeMeshQuality(hbm::Id const id) {
            //if (!isOptimized()) {
                meshOptimizer myoptimizer;
                hbm::FEModel femoptim;
                hbm::SId cur = m_hbm->fem().get<hbm::GroupElements3D>(id)->get();
                hbm::VId nid;
                for (hbm::SId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
                    hbm::ElemDef& elem = m_hbm->fem().get<hbm::Element3D>(*ite)->get();
                    nid.insert(nid.end(), elem.begin(), elem.end());
                    femoptim.set<hbm::Element3D>(m_hbm->fem().get<hbm::Element3D>(*ite));
                }
                std::sort(nid.begin(), nid.end());
                hbm::VId::iterator it;
                it = std::unique(nid.begin(), nid.end());
                nid.resize(std::distance(nid.begin(), it));
                for (hbm::VId::const_iterator itn = nid.begin(); itn != nid.end(); ++itn){
                    //if (!femoptim.idExist<hbm::Node>(*itn)) {
                        femoptim.set<hbm::Node>(m_hbm->fem().get<hbm::Node>(*itn));
                    //}
                }
                myoptimizer.setMesh(femoptim);
                Mesquite2::MsqError err;
                myoptimizer.mark_skin_fixed(err);
                myoptimizer.optmizeMesh_Untangle();
                myoptimizer.optmizeMesh_ShapeSizeImprover();
            //}


        }

        void meshOptimizerInterface::optimizeMeshQuality() {
            if (!isOptimized()) {
                //for each of these group, launch optim
                //m_hbm->fem().setMeshDef_NID();
                for (hbm::VId::const_iterator it = m_groupToOptimize.begin(); it != m_groupToOptimize.end(); ++it){
                    optimizeMeshQuality(*it);
                    //meshOptimizer myoptimizer;
                    //hbm::FEModel femoptim;
                    //hbm::SId cur = m_hbm->fem().get<hbm::GroupElements3D>(*it)->get();
                    //hbm::VId nid;
                    //for (hbm::SId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
                    //    hbm::ElemDef elem = m_hbm->fem().get<hbm::Element3D>(*ite)->get();
                    //    nid.insert(nid.end(), elem.begin(), elem.end());
                    //    femoptim.set<hbm::Element3D>(m_hbm->fem().get<hbm::Element3D>(*ite));
                    //}
                    //std::sort(nid.begin(), nid.end());
                    //hbm::VId::iterator it;
                    //it = std::unique(nid.begin(), nid.end());
                    //nid.resize(std::distance(nid.begin(), it));
                    //for (hbm::VId::const_iterator itn = nid.begin(); itn != nid.end(); ++itn){
                    //    if (!femoptim.idExist<hbm::Node>(*itn)) {
                    //        femoptim.set<hbm::Node>(m_hbm->fem().get<hbm::Node>(*itn));
                    //    }
                    //}
                    //myoptimizer.setMesh(femoptim);
                    //Mesquite2::MsqError err;
                    //myoptimizer.mark_skin_fixed(err);
                    //myoptimizer.optmizeMesh_Untangle();
                    //myoptimizer.optmizeMesh_ShapeSizeImprover();
                }
                //m_hbm->fem().setMeshDef_NID();
                m_isOptimized = true;
            }
        }



    }//meshoptimizer
}//piper