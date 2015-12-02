#include "meshOptimizerInterface.h"

#include "meshQualityMesquite.h"
#include "meshQualityVTK.h"
#include "meshOptimizer.h"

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
            else
                m_quality = new meshQualityVTK();
        }

        void meshOptimizerInterface::setMetric(METRIC_TYPE metric) {
            m_metricType = metric;
            if (m_fem!=nullptr)
                initialize(*m_fem);
        }

        METRIC_TYPE meshOptimizerInterface::getMetric() const {
            return m_metricType;
        }


        void meshOptimizerInterface::initialize(piper::hbm::FEModel& fem) {
            reset();
            m_fem = &fem;
            m_quality->setMesh(*m_fem);
        }



        void meshOptimizerInterface::computeMeshQuality() {
            m_quality->computeQuality();
            m_isQualityComputed = true;
        }

        void meshOptimizerInterface::identifyLowQualityGroup(std::map<meshoptimizer::QualityMetrics, double> const& threshold, std::vector<hbm::Id>& Vid, std::vector<std::vector<int>>& numbelem, hbm::VId & vid_ignore) {
            // 
            std::sort(vid_ignore.begin(), vid_ignore.end());
            //list of for part of 3D elements
            std::list<hbm::Id> vid3D;
            std::list<hbm::SId*> groupcontent;
            hbm::ContGroupElements3D const& g3d = m_fem->getGroupElements3D();
            for (hbm::ContGroupElements3D::const_iterator itg = g3d.begin(); itg != g3d.end(); ++itg){
                if (g3d.curDef(itg)->isPart()) {
                    //// check if this group has to be ignore
                    //hbm::VId::const_iterator itig;
                    //itig = std::find(vid_ignore.begin(), vid_ignore.end(), g3d.curId(itg));
                    //if (itig == vid_ignore.end()) {
                        vid3D.push_back(g3d.curId(itg));
                        groupcontent.push_back(&(g3d.curDef(itg)->get()));
                    //}
                }
            }
            std::cout << "groupcontent size : " << groupcontent.size() << std::endl;
            std::cout << "vid3D size : " << vid3D.size() << std::endl;
            //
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

                std::cout << "vididentified size : " << vididentified.size() << std::endl;
                std::sort(vididentified.begin(), vididentified.end());
                // remove elements from bones etities (vid_ignore)
                //hbm::VId vidkeep;
                if (vid_ignore.size() > 0) {
                    hbm::VId::iterator it_diff;
                    it_diff = std::set_difference(vididentified.begin(), vididentified.end(),
                        vid_ignore.begin(), vid_ignore.end(), vididentified.begin());
                    vididentified.resize(it_diff - vididentified.begin());
                    std::cout << "vididentified size1 : " << vididentified.size() << std::endl;

                }
                //else {
                //    vidkeep = vididentified;
                //    vididentified.clear();
                //}
                std::cout << "vididentified size2 : " << vididentified.size() << std::endl;

                //get group
                std::list<hbm::SId*>::iterator itc = groupcontent.begin();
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
        //    myoptimizer.optmizeMesh_Untangle();
        //    myoptimizer.optmizeMesh_ShapeSizeImprover();
        //}

        void meshOptimizerInterface::optimizeMeshQuality(hbm::Id const id) {
            meshOptimizer myoptimizer;
            hbm::FEModel femoptim;
            hbm::SId cur = m_fem->get<hbm::GroupElements3D>(id)->get();
            hbm::VId nid;
            for (hbm::SId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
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
            myoptimizer.optmizeMesh_Untangle();
            myoptimizer.optmizeMesh_ShapeSizeImprover();
        }

        void meshOptimizerInterface::optimizeMeshQuality(hbm::Id const id, hbm::VId const& vidSkin, std::vector<meshoptimizer::QualityMetrics> const& metrics) {
            //get nodes of elemets with poor quality
            hbm::VId vidn;
            for (auto it = metrics.begin(); it != metrics.end(); ++it) {
                hbm::VId videlemets = m_lowQualityElements[id][*it];
                for (auto it = videlemets.begin(); it != videlemets.end(); ++it) {
                    vidn.insert(vidn.end(), m_fem->get<hbm::Element3D>(*it)->get().begin(), m_fem->get<hbm::Element3D>(*it)->get().end());
                }
            }
            //std::cout << "vidn size : " << vidn.size() <<std::endl;
            std::sort(vidn.begin(), vidn.end());
            hbm::VId::iterator itt;
            itt = std::unique(vidn.begin(), vidn.end());
            vidn.resize(std::distance(vidn.begin(), itt));
            // 
            hbm::SId intersect;
            std::set_intersection(vidSkin.begin(), vidSkin.end(), vidn.begin(), vidn.end(), std::inserter(intersect, intersect.begin()));
            //
            meshOptimizer myoptimizer;
            hbm::FEModel femoptim;
            hbm::SId cur = m_fem->get<hbm::GroupElements3D>(id)->get();
            hbm::VId nid;
            for (hbm::SId::const_iterator ite = cur.begin(); ite != cur.end(); ++ite) {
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

            // release skn fixed tag for node of elements with a face on the skin
            if (intersect.size() > 0) {
                hbm::VId vintersect(intersect.begin(), intersect.end());
                myoptimizer.release_skin_fixed(vintersect);
            }
            myoptimizer.optmizeMesh_Untangle();
            //myoptimizer.optmizeMesh_ShapeSizeImprover();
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