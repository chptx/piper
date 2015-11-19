#include "meshQuality.h"

#include "meshOptimizer.h"

#include "vtkSmartPointer.h"
#include "vtkMeshQuality.h"
#include "vtkDoubleArray.h"
#include "vtkCellIterator.h"
#include "vtkCellType.h"
#include "vtkArray.h"
#include "vtkCellData.h"
#include "vtkIdList.h"

#define BOOST_FILESYSTEM_NO_DEPRECATED
#include <boost/filesystem.hpp>

#include <iostream>
#include <fstream>

using namespace Eigen;

namespace piper {
    namespace meshoptimizer {
        using namespace hbm;

        meshQuality::meshQuality() : m_meshVTK(nullptr), m_meshMesquite(nullptr) {
            m_metrics.insert(std::pair<QualityMetrics, int>(QualityMetrics::SCALED_JACOBIAN, 2));
            m_metrics.insert(std::pair<QualityMetrics, int>(QualityMetrics::SIZE_SHAPE, 3));
        }

        meshQuality::~meshQuality() {
            //delete m_mesh;
        }

        meshQuality::meshQuality(QualityMetricsLib qualitylib) : m_meshVTK(nullptr), m_meshMesquite(nullptr), m_qualitylib(qualitylib) {}

        
        void meshQuality::setLib(QualityMetricsLib qualitylib) {
            m_qualitylib = qualitylib;
            reset();
        }


        void meshQuality::reset() {
            delete m_meshVTK;
            delete m_meshMesquite;
            if (m_qualitylib == QualityMetricsLib::VTK)
                m_meshVTK = new vtkUnstructuredGridPIPER();
            else
                m_meshMesquite = new meshOptimizer();
            m_meshquality2D.resize(0, 0);
            m_meshquality3D.resize(0, 0);
        }

        void meshQuality::setMesh(piper::hbm::FEModel& fem) {
            // piper id elements
            VId vid2D, vid3D;
            if (m_qualitylib == QualityMetricsLib::VTK) {
                m_meshVTK->setMesh(fem);
                std::cout << "VTK mesh :" << m_meshVTK->getVTKMesh()->GetNumberOfPoints() << " - " << m_meshVTK->getVTKMesh()->GetNumberOfCells() << std::endl;
                //cell iterator
                vtkCellIterator *iter = m_meshVTK->getVTKMesh()->vtkDataSet::NewCellIterator();
                iter = m_meshVTK->getVTKMesh()->vtkUnstructuredGrid::NewCellIterator();
                iter->InitTraversal();
                vtkIdType cellId = 0;
                vtkSmartPointer<vtkIdList> cellId_2D = vtkSmartPointer<vtkIdList>::New();
                vtkSmartPointer<vtkIdList> cellId_3D = vtkSmartPointer<vtkIdList>::New();
                while (!iter->IsDoneWithTraversal()) {
                    if (iter->GetCellType() != VTK_LINE) {// no quality metrocs for 1 elements
                        if ((iter->GetCellType() == VTK_TRIANGLE) || (iter->GetCellType() == VTK_QUAD)) {
                            cellId_2D->InsertNextId(cellId);
                            vid2D.push_back(m_meshVTK->getVTKMesh()->GetCellData()->GetArray("eid")->GetComponent(cellId, 0));
                        }
                        else if ((iter->GetCellType() == VTK_HEXAHEDRON) || (iter->GetCellType() == VTK_TETRA)) {
                            cellId_3D->InsertNextId(cellId);
                            vid3D.push_back(m_meshVTK->getVTKMesh()->GetCellData()->GetArray("eid")->GetComponent(cellId, 0));
                        }
                    }
                    iter->GoToNextCell();
                    ++cellId;
                }
                // resize matrics for quality results
                //2D
                if (fem.getNbElement2D() > 0) {
                    m_meshquality2D.resize(vid2D.size(), 2 + m_metrics.size());
                    for (size_t i = 0; i < vid2D.size(); ++i) {
                        m_meshquality2D(i, 0) = cellId_2D->GetId(i);
                        m_meshquality2D(i, 1) = vid2D[i];
                    }
                }
                //3D
                if (fem.getNbElement3D() > 0) {
                    m_meshquality3D.resize(vid3D.size(), 2 + m_metrics.size());
                    for (size_t i = 0; i < vid3D.size(); ++i) {
                        m_meshquality3D(i, 0) = cellId_3D->GetId(i);
                        m_meshquality3D(i, 1) = vid3D[i];
                    }
                }
            }
            else {
                m_meshMesquite->setMesh(fem);
            //    vid2D = m_meshMesquite->getElement2DOrder();
            //    vid3D = m_meshMesquite->getElement3DOrder();
            //    VId videlemorder(vid2D);
            //    videlemorder.insert(videlemorder.end(), vid3D.begin(), vid3D.end());
            //    //
            //    Mesquite2::MsqError err;
            //    boost::filesystem::path filePath("F:/Users/Wan/DevCpp/01-PIPER/piper/piper/src/lib/meshoptimizer/test/data/verif.txt");
            //    ofstream file(filePath.string(), ios::out | ios::trunc);
            //    if (file.is_open()) {
            //        file << "nid size :" << fem.getNbNode() - fem.freenodes().size() << " - " << m_meshMesquite->getNumberVertices() << std::endl;
            //        file << "elts 2D size :" << fem.getNbElement2D() << " - " << vid2D.size() << std::endl;
            //        file << "elts 3D size :" << fem.getNbElement3D() << " - " << vid3D.size() << std::endl;
            //        file << "elts size :" << fem.getNbElement3D() + fem.getNbElement2D() << " - " << m_meshMesquite->getNumberElements() << std::endl;


            //        for (int e = 0; e < m_meshMesquite->getNumberElements(); ++e) {
            //            std::vector<size_t> curelt = m_meshMesquite->element_connectivity(e, err);
            //            hbm::ElemDef curelem;
            //            if (e < vid2D.size())
            //                curelem = fem.get<Element2D>(videlemorder[e])->get();
            //            else
            //                curelem = fem.get<Element3D>(videlemorder[e])->get();
            //            if (curelt.size() != curelem.size())
            //                file << "ERROR ELEMENT" << std::endl;

            //            for (size_t n = 0; n < curelem.size(); n++)
            //                file << curelem[n] << ",";
            //            file << " - ";
            //            for (size_t n = 0; n < curelt.size(); n++)
            //                file << curelt[n] << ",";
            //            file << std::endl;
            //        }

            //        file.close();
            //    }
            //    //
            //    // resize matrics for quality results
            //    //2D
            //    int count = 0;
            //    if (fem.getNbElement2D() > 0) {
            //        m_meshquality2D.resize(vid2D.size(), 2 + m_metrics.size());
            //        for (size_t i = 0; i < vid2D.size(); ++i) {
            //            m_meshquality2D(i, 0) = count;
            //            m_meshquality2D(i, 1) = vid2D[i];
            //        }
            //        count++;
            //    }
            //    //3D
            //    if (fem.getNbElement3D() > 0) {
            //        m_meshquality3D.resize(vid3D.size(), 2 + m_metrics.size());
            //        for (size_t i = 0; i < vid3D.size(); ++i) {
            //            m_meshquality3D(i, 0) = count;
            //            m_meshquality3D(i, 1) = vid3D[i];
            //        }
            //        count++;
            //    }
            }


        }

        void meshQuality::computeQuality() {
            if (m_qualitylib == QualityMetricsLib::VTK) {

                vtkSmartPointer<vtkMeshQuality> qualityFilter = vtkSmartPointer<vtkMeshQuality>::New();
                qualityFilter->SetInputData(m_meshVTK->getVTKMesh());
                // ScaledJacobian
                qualityFilter->SetTriangleQualityMeasureToScaledJacobian();
                qualityFilter->SetQuadQualityMeasureToScaledJacobian();
                qualityFilter->SetHexQualityMeasureToScaledJacobian();
                qualityFilter->SetTetQualityMeasureToScaledJacobian();
                qualityFilter->Update();
                //
                vtkSmartPointer<vtkDoubleArray> scaledJacobian = vtkDoubleArray::SafeDownCast(qualityFilter->GetOutput()->GetCellData()->GetArray("Quality"));
                // fill  m_meshquality2D with ScaledJacobian alues
                for (int i = 0; i < m_meshquality2D.rows(); ++i)
                    m_meshquality2D(i, m_metrics[QualityMetrics::SCALED_JACOBIAN]) = scaledJacobian->GetValue(m_meshquality2D(i, 0));
                // fill  m_meshquality3D with ScaledJacobian alues
                for (int i = 0; i < m_meshquality3D.rows(); ++i)
                    m_meshquality3D(i, m_metrics[QualityMetrics::SCALED_JACOBIAN]) = scaledJacobian->GetValue(m_meshquality3D(i, 0));

                // ScaledJacobian
                qualityFilter->SetTriangleQualityMeasureToShapeAndSize();
                qualityFilter->SetQuadQualityMeasureToShapeAndSize();
                qualityFilter->SetHexQualityMeasureToShapeAndSize();
                qualityFilter->SetTetQualityMeasureToShapeAndSize();
                qualityFilter->Update();
                //
                vtkSmartPointer<vtkDoubleArray> ShapeSize = vtkDoubleArray::SafeDownCast(qualityFilter->GetOutput()->GetCellData()->GetArray("Quality"));
                // fill  m_meshquality2D with ScaledJacobian alues
                for (int i = 0; i < m_meshquality2D.rows(); ++i)
                    m_meshquality2D(i, m_metrics[QualityMetrics::SIZE_SHAPE]) = ShapeSize->GetValue(m_meshquality2D(i, 0));
                // fill  m_meshquality3D with ScaledJacobian alues
                for (int i = 0; i < m_meshquality3D.rows(); ++i)
                    m_meshquality3D(i, m_metrics[QualityMetrics::SIZE_SHAPE]) = ShapeSize->GetValue(m_meshquality3D(i, 0));
            }
            else { 
                Mesquite2::MsqError err;
                Mesquite2::Settings setting;
                Mesquite2::PlanarDomain dom;
                Mesquite2::ConditionNumberQualityMetric metric;
                std::string tagnamemetric = "test";
                Mesquite2::QualityAssessor qa(&metric, 0, 0.0, false, tagnamemetric.c_str(), true, "inverted_test", "testassessor");
                //qa.disable_printing_results();
                //qa.measure_free_samples_only(false);

                Mesquite2::MeshDomainAssoc mesh_domain = Mesquite2::MeshDomainAssoc(m_meshMesquite, nullptr);
                qa.print_summary(std::cout);
                Mesquite2::InstructionQueue qualityQueue;
                qualityQueue.add_quality_assessor(&qa, err);
                qualityQueue.run_instructions(m_meshMesquite, err);
                //qa.loop_over_mesh(&mesh_domain, &setting, err);
                qa.print_summary(std::cout);
                // check tag exist
                //Mesquite2::TagHandle tagmetric= m_meshMesquite->tag_get(tagnamemetric, err);
                //Mesquite2::TagHandle tagmetric2 = m_meshMesquite->tag_get("tutu", err);


                // get metric results for all elements
                //for (int n = 0; n < m_meshMesquite->getNumberElements(); n++) {
                //    // get tag 
                //    m_meshMesquite->tag_get_element_data()

                //}

                Mesquite2::UntangleWrapper myUntangle;
                myUntangle.set_untangle_metric(Mesquite2::UntangleWrapper::UntangleMetric::SHAPESIZE);
                myUntangle.run_instructions(m_meshMesquite, err);
                Mesquite2::QualityAssessor quality2 = myUntangle.quality_asssessor();
                quality2.print_summary(std::cout);

                //Mesquite2::QualityAssessor quality = myUntangle.quality_asssessor();
                //Mesquite2::InstructionQueue qualityQueue2;

                //qualityQueue2.add_quality_assessor(&quality, err);
                //qualityQueue2.run_instructions(m_meshMesquite, err);
                //quality.print_summary(std::cout);
                int a = 1;
                //quality
                    //Mesquite2::QualityMetric* qualityresults = quality.get_results(Mesquite2::UntangleWrapper::UntangleMetric::SHAPESIZE);
            }
        }

        void meshQuality::writeQualityResults(std::string const& filename) {
            boost::filesystem::path filePath(filename);
            ofstream file(filePath.string(), ios::out | ios::trunc);
            if (file.is_open()) {
                file << "dim ; eid ; scaledJacobian ; Shape&Size " << std::endl;
                for (int i = 0; i < m_meshquality2D.rows(); ++i)
                    file << "2D ; " << m_meshquality2D(i, 1) << "; " << m_meshquality2D(i, m_metrics[QualityMetrics::SCALED_JACOBIAN]) << "; " <<
                    m_meshquality2D(i, m_metrics[QualityMetrics::SIZE_SHAPE]) << std::endl;
                for (int i = 0; i < m_meshquality3D.rows(); ++i)
                    file << "3D ; " << m_meshquality3D(i, 1) << ";" << m_meshquality3D(i, m_metrics[QualityMetrics::SCALED_JACOBIAN]) << ";" <<
                    m_meshquality3D(i, m_metrics[QualityMetrics::SIZE_SHAPE]) << std::endl;
                file.close();
            }
        }


        bool meshQuality::getQualityMetrics_2D(QualityMetrics metric, Id& id, double& metricvalue) const {
            for (int i = 0; i < m_meshquality2D.rows(); ++i) {
                if (m_meshquality2D(i, 1) == id) {
                    metricvalue= m_meshquality2D(i, m_metrics.at(metric));
                    return true;
                }
            }
            return false;
        }

        bool meshQuality::getQualityMetrics_3D(QualityMetrics metric, Id& id, double& metricvalue) const {
            for (int i = 0; i < m_meshquality3D.rows(); ++i) {
                if (m_meshquality3D(i, 1) == id) {
                    metricvalue = m_meshquality3D(i, m_metrics.at(metric));
                    return true;
                }
            }
            return false;
        }

        hbm::VId meshQuality::findmetricsbelow_3D(QualityMetrics metric, double const& threshold) {
            hbm::VId vid;
            for (int i = 0; i < m_meshquality3D.rows(); ++i) {
                if (m_meshquality3D(i, m_metrics.at(metric)) < threshold) {
                    vid.push_back(m_meshquality3D(i, 1));
                }
            }
            return vid;
        }


    }//meshoptimizer
}//piper