#include "meshOptimizerInterface.h"

#include <algorithm>
#include <set>

namespace piper {
    namespace meshoptimizer {
        meshOptimizerInterface::meshOptimizerInterface() {}

        meshOptimizerInterface::~meshOptimizerInterface() {};

        void meshOptimizerInterface::initialize(piper::hbm::HumanBodyModel& hbm) {
            m_hbm = hbm;
        }

        void meshOptimizerInterface::computeMeshQuality() {
            m_quality.setMesh(m_hbm.fem());
            m_quality.computeQuality();
        }

        void meshOptimizerInterface::optimizeMeshQuality(double const& threshold) {
            //first find elements 3D with value o scaled jacobian < threshold
            hbm::VId vid = m_quality.findmetricsbelow_3D(meshoptimizer::QualityMetrics::SCALED_JACOBIAN, threshold);
            std::sort(vid.begin(), vid.end());
            // list of groups 3D with poor quality elements
            hbm::ContGroupElements3D const& g3d = m_hbm.fem().getGroupElements3D();
            hbm::VId vidgpe;
            hbm::SId intersect;
            for (hbm::ContGroupElements3D::const_iterator itg = g3d.begin(); itg != g3d.end(); ++itg){
                if (g3d.curDef(itg)->isPart()) {
                    hbm::SId curid = g3d.curDef(itg)->get();
                    std::set_intersection(vid.begin(), vid.end(), curid.begin(), curid.end(), std::inserter(intersect, intersect.begin()));
                    if (intersect.size() > 0) {
                        vidgpe.push_back(g3d.curId(itg));
                        intersect.clear();
                    }
                }
            }
        }



    }//meshoptimizer
}//piper