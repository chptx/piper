#include "meshOptimizerInterface.h"

#include "meshOptimizer.h"

#include <algorithm>
#include <set>

namespace piper {
    namespace meshoptimizer {
        meshOptimizerInterface::meshOptimizerInterface(): m_isOptimized(false) {}

        meshOptimizerInterface::~meshOptimizerInterface() {};

        void meshOptimizerInterface::initialize(piper::hbm::HumanBodyModel& hbm) {
            m_hbm = &hbm;
            m_groupToOptimize.clear();
            m_isOptimized = false;
            m_quality.reset();
        }

        void meshOptimizerInterface::computeMeshQuality() {
            m_quality.setMesh(m_hbm->fem());
            m_quality.computeQuality();
        }

        void meshOptimizerInterface::identifyLowQualityGroup(double const& threshold, std::vector<hbm::Id>& Vid, std::vector<int>& numbelem) {
            //first find elements 3D with value o scaled jacobian < threshold
            hbm::VId vididentified = m_quality.findmetricsbelow_3D(meshoptimizer::QualityMetrics::SCALED_JACOBIAN, threshold);
            std::sort(vididentified.begin(), vididentified.end());
            // list of part groups 3D with poor quality elements
            hbm::ContGroupElements3D const& g3d = m_hbm->fem().getGroupElements3D();
            hbm::VId vidgpe;
            hbm::SId intersect;
            for (hbm::ContGroupElements3D::const_iterator itg = g3d.begin(); itg != g3d.end(); ++itg){
                if (g3d.curDef(itg)->isPart()) {
                    hbm::SId curid = g3d.curDef(itg)->get();
                    std::set_intersection(curid.begin(), curid.end(), vididentified.begin(), vididentified.end(), std::inserter(intersect, intersect.begin()));
                    std::cout << intersect.size() << std::endl;
                    if (intersect.size() > 0) {
                        numbelem.push_back(intersect.size());
                        Vid.push_back(g3d.curId(itg));
                        intersect.clear();
                    }
                }
            }
            m_groupToOptimize = vidgpe;
        }

        void meshOptimizerInterface::optimizeMeshQuality() {
            if (!isOptimized()) {
                //for each of these group, launch optim
                meshOptimizer myoptimizer;
                for (hbm::VId::const_iterator it = m_groupToOptimize.begin(); it != m_groupToOptimize.end(); ++it){
                    hbm::FEModel femoptim;
                    hbm::SId cur = m_hbm->fem().get<hbm::GroupElements3D>(*it)->get();
                    hbm::VId nid;
                    for (hbm::SId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
                        hbm::ElemDef elem = m_hbm->fem().get<hbm::Element3D>(*ite)->get();
                        nid.insert(nid.end(), elem.begin(), elem.end());
                        femoptim.set<hbm::Element3D>(m_hbm->fem().get<hbm::Element3D>(*ite));
                    }
                    for (hbm::VId::const_iterator itn = nid.begin(); itn != nid.end(); ++itn){
                        femoptim.set<hbm::Node>(m_hbm->fem().get<hbm::Node>(*itn));
                    }
                    myoptimizer.setMesh(femoptim);
                    Mesquite2::MsqError err;
                    myoptimizer.mark_skin_fixed(err);
                    myoptimizer.optmizeMesh_Untangle();
                    myoptimizer.optmizeMesh_ShapeSizeImprover();
                }
                m_isOptimized = true;
            }
        }



    }//meshoptimizer
}//piper