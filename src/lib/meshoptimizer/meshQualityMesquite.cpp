#include "meshQualityMesquite.h"


#define BOOST_FILESYSTEM_NO_DEPRECATED
#include <boost/filesystem.hpp>

#include <iostream>
#include <fstream>

using namespace Eigen;

namespace piper {
    namespace meshoptimizer {
        using namespace hbm;

        meshQualityMesquite::meshQualityMesquite() : meshQualityAbstract(DIM::only3D), m_mesh(new meshOptimizer()) {
            m_metrics.insert(std::pair<QualityMetrics, std::string>(QualityMetrics::MESQUITE_UntangleBeta, "untangle_metric"));
            m_metrics.insert(std::pair<QualityMetrics, std::string>(QualityMetrics::MESQUITE_InverseMeanRatio, "InverseMeanRatio_metric"));
            m_metrics.insert(std::pair<QualityMetrics, std::string>(QualityMetrics::MESQUITE_ConditionNumber, "ConditionNumber_metric"));            
            m_metrics.insert(std::pair<QualityMetrics, std::string>(QualityMetrics::MESQUITE_Inverted, "Inverted_metric"));
        }

        meshQualityMesquite::~meshQualityMesquite() {
            //delete m_mesh;
        }




        void meshQualityMesquite::reset() {
            delete m_mesh;
            m_mesh = new meshOptimizer();
            m_meshquality2D.resize(0, 0);
            m_meshquality3D.resize(0, 0);
        }

        void meshQualityMesquite::setMesh(piper::hbm::FEModel& fem) {
            meshQualityAbstract::setMesh(fem);
            // piper id elements
            VId vid2D, vid3D;
            m_mesh->setMesh(fem, m_dim);
            Mesquite2::MsqError err;
            //get element handle
            std::vector<Mesquite2::Mesh::ElementHandle> velth;
            m_mesh->get_all_elements(velth, err);
            // get eid tag
            std::vector<int> videlemorder;
            videlemorder.resize(m_mesh->getNumberElements());
            Mesquite2::TagHandle tag_eid = m_mesh->tag_get("eid", err);
            m_mesh->tag_get_element_data(tag_eid, m_mesh->getNumberElements(), &velth[0], &videlemorder[0], err);
            //
            //boost::filesystem::path filePath("F:/Users/Wan/DevCpp/01-PIPER/piper/piper/src/lib/meshoptimizer/test/data/verif.txt");
            //ofstream file(filePath.string(), ios::out | ios::trunc);
            //if (file.is_open()) {
            //    file << "nid size :" << fem.getNbNode() - fem.freenodes().size() << " - " << m_mesh->getNumberVertices() << std::endl;
            //    file << "elts 2D size :" << fem.getNbElement2D() << " - " << vid2D.size() << std::endl;
            //    file << "elts 3D size :" << fem.getNbElement3D() << " - " << vid3D.size() << std::endl;
            //    file << "elts size :" << fem.getNbElement3D() + fem.getNbElement2D() << " - " << m_mesh->getNumberElements() << std::endl;
            //    for (int e = 0; e < m_mesh->getNumberElements(); ++e) {
            //        std::vector<size_t> curelt = m_mesh->element_connectivity(e, err);
            //        hbm::ElemDef curelem;
            //        if (e < vid2D.size())
            //            curelem = fem.get<Element2D>(videlemorder[e])->get();
            //        else
            //            curelem = fem.get<Element3D>(videlemorder[e])->get();
            //        if (curelt.size() != curelem.size())
            //            file << "ERROR ELEMENT" << std::endl;
            //        for (size_t n = 0; n < curelem.size(); n++)
            //            file << curelem[n] << ",";
            //        file << " - ";
            //        for (size_t n = 0; n < curelt.size(); n++)
            //            file << curelt[n] << ",";
            //        file << std::endl;
            //    }
            //    file.close();
            //}
            //

            // resize matrics for quality results
            //2D
            //int count = 0;
            //if (fem.getNbElement2D() > 0) {
            //    m_meshquality2D.resize(vid2D.size(), 2 + m_metrics.size());
            //    for (size_t i = 0; i < vid2D.size(); ++i) {
            //        m_meshquality2D(i, 0) = count;
            //        m_meshquality2D(i, 1) = vid2D[i];
            //    }
            //    count++;
            //}
            ////3D
            //if (fem.getNbElement3D() > 0) {
            //    m_meshquality3D.resize(vid3D.size(), 2 + m_metrics.size());
            //    for (size_t i = 0; i < vid3D.size(); ++i) {
            //        m_meshquality3D(i, 0) = count;
            //        m_meshquality3D(i, 1) = vid3D[i];
            //    }
            //    count++;
            //}
        }

        void meshQualityMesquite::computeQuality() {
            Mesquite2::MsqError err;
            Mesquite2::Settings setting;
            Mesquite2::PlanarDomain myPlanar;
            Mesquite2::MeshDomainAssoc mesh_domain = Mesquite2::MeshDomainAssoc(m_mesh, 0/*&myPlanar*/);
            // first identified Untangle
            Mesquite2::UntangleBetaQualityMetric untangle_metric(1e-8);
            // identified bad shape
            Mesquite2::IdealWeightInverseMeanRatio inverse_mean_ratio;
            inverse_mean_ratio.set_averaging_method(Mesquite2::QualityMetric::LINEAR);
            Mesquite2::AspectRatioGammaQualityMetric ratiogamma;
            Mesquite2::ConditionNumberQualityMetric conditionnumber;

            Mesquite2::QualityAssessor qa(&untangle_metric, 0, 0.0, false, m_metrics[QualityMetrics::MESQUITE_UntangleBeta].c_str(), true, m_metrics[QualityMetrics::MESQUITE_Inverted].c_str());
            qa.add_quality_assessment(&inverse_mean_ratio, 0, 0, m_metrics[QualityMetrics::MESQUITE_InverseMeanRatio].c_str(), 0);
            qa.add_quality_assessment(&conditionnumber, 0, 0, m_metrics[QualityMetrics::MESQUITE_ConditionNumber].c_str(), 0);
            qa.disable_printing_results();
            qa.loop_over_mesh(&mesh_domain, &setting, err);
            //qa.print_summary(std::cout);
            //
        }

        void meshQualityMesquite::writeQualityResults(std::string const& filename) {
            // get metrics for the mesh
            Mesquite2::MsqError err;
            std::vector<Mesquite2::Mesh::ElementHandle> velth;
            m_mesh->get_all_elements(velth, err);
            Mesquite2::TagHandle tag_UntangleBeta = m_mesh->tag_get(m_metrics[QualityMetrics::MESQUITE_UntangleBeta], err);
            Mesquite2::TagHandle tag_InverseMeanRatio = m_mesh->tag_get(m_metrics[QualityMetrics::MESQUITE_InverseMeanRatio], err);
            Mesquite2::TagHandle tag_ConditionNumber = m_mesh->tag_get(m_metrics[QualityMetrics::MESQUITE_ConditionNumber], err);
            Mesquite2::TagHandle tag_eid = m_mesh->tag_get("eid", err);
            Mesquite2::TagHandle tag_inverted = m_mesh->tag_get(m_metrics[QualityMetrics::MESQUITE_Inverted], err);
            std::vector<double> metrics_UntangleBeta, metrics_InverseMeanRatio, metrics_ConditionNumber;
            std::vector<int> eid;
            std::vector<int> inverted;
            metrics_UntangleBeta.resize(m_mesh->getNumberElements());
            metrics_InverseMeanRatio.resize(m_mesh->getNumberElements());
            metrics_ConditionNumber.resize(m_mesh->getNumberElements());
            eid.resize(m_mesh->getNumberElements());
            inverted.resize(m_mesh->getNumberElements());
            m_mesh->tag_get_element_data(tag_UntangleBeta, m_mesh->getNumberElements(), &velth[0], &metrics_UntangleBeta[0], err);
            m_mesh->tag_get_element_data(tag_InverseMeanRatio, m_mesh->getNumberElements(), &velth[0], &metrics_InverseMeanRatio[0], err);
            m_mesh->tag_get_element_data(tag_ConditionNumber, m_mesh->getNumberElements(), &velth[0], &metrics_ConditionNumber[0], err);
            m_mesh->tag_get_element_data(tag_eid, m_mesh->getNumberElements(), &velth[0], &eid[0], err);
            m_mesh->tag_get_element_data(tag_inverted, m_mesh->getNumberElements(), &velth[0], &inverted[0], err);

            boost::filesystem::path filePath(filename);
            ofstream file(filePath.string(), ios::out | ios::trunc);

            if (m_fem->isFEmodel()) {
                if (file.is_open()) {
                    file << "dim ; id piper ; FE keyword ; FE id ; inverted (=1) ; MESQUITE_UntangleBeta ; MESQUITE_InverseMeanRatio ; MESQUITE_ConditionNumber" << std::endl;
                    for (int i = 0; i < m_mesh->getNumberElements(); ++i) {
                        std::string key, idstr;
                        hbm::Id idfe;
                        m_fem->getInfoId<hbm::Element3D>(eid.at(i), key, idfe, idstr);
                        file << "3D ; " << eid[i] << ";" << key << ";";
                        if (idstr == "none")
                            file << idfe << ";";
                        else
                            file << idstr << ";";
                        file << inverted[i] << ";" <<
                            metrics_UntangleBeta[i] << ";" <<
                            metrics_InverseMeanRatio[i] << ";" <<
                            metrics_ConditionNumber[i] << std::endl;
                    }
                    file.close();
                }
            }
            else {
                if (file.is_open()) {
                    file << "dim ; id piper ; inverted (=1) ; MESQUITE_UntangleBeta ; MESQUITE_InverseMeanRatio ; MESQUITE_ConditionNumber" << std::endl;
                    for (int i = 0; i < m_mesh->getNumberElements(); ++i) {
                        file << "3D ; " << eid[i] << ";" ;
                        file << inverted[i] << ";" <<
                            metrics_UntangleBeta[i] << ";" <<
                            metrics_InverseMeanRatio[i] << ";" <<
                            metrics_ConditionNumber[i] << std::endl;
                    }
                    file.close();
                }
            }
        }


        bool meshQualityMesquite::getQualityMetrics_3D(QualityMetrics const metric, Id& id, double& metricvalue) const {
            // 
            if ((metric != QualityMetrics::MESQUITE_ConditionNumber) &&
                (metric != QualityMetrics::MESQUITE_InverseMeanRatio) &&
                (metric != QualityMetrics::MESQUITE_UntangleBeta) &&
                (metric != QualityMetrics::MESQUITE_Inverted))
                return false;
            // get element handle for id
            Mesquite2::MsqError err;
            Mesquite2::TagHandle tag_eid = m_mesh->tag_get("eid", err);
            Mesquite2::Mesh::ElementHandle elementH;
            if (!m_mesh->getElementHandle(elementH, id, err))
                return false;

            // get tag handle
            Mesquite2::TagHandle tag_metric = m_mesh->tag_get(m_metrics.at(metric), err);
            // get value metric
            if (metric == QualityMetrics::MESQUITE_Inverted) {
                int value;
                m_mesh->tag_get_element_data(tag_metric, 1, &elementH, &value, err);
                metricvalue = value;
            }
            else
                m_mesh->tag_get_element_data(tag_metric, 1, &elementH, &metricvalue, err);

            if (!MSQ_CHKERR(err))
                return true;
            else return false;



 
        }

        hbm::VId meshQualityMesquite::findmetricsbelow_3D(QualityMetrics metric, double const& threshold) {
            hbm::VId vid;
            //for (int i = 0; i < m_meshquality3D.rows(); ++i) {
            //    if (m_meshquality3D(i, m_metrics.at(metric)) < threshold) {
            //        vid.push_back(m_meshquality3D(i, 1));
            //    }
            //}
            return vid;
        }


    }//meshoptimizer
}//piper