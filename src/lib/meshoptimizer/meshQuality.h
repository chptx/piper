#ifndef MESHQUALITY_PIPER_H
#define MESHQUALITY_PIPER_H

#include "hbm/HumanBodyModel.h"
#include "hbm/MeshLoaderVTK.h"

#include <Eigen/Dense>
#include <Eigen/Sparse>

using namespace Eigen;
namespace piper {
    namespace meshoptimizer {
        enum class QualityMetrics {
            SCALED_JACOBIAN,
            SIZE_SHAPE, 
        };

        class meshQuality {
        public:
            meshQuality();
            ~meshQuality() {};

            void setMesh(hbm::FEModel& fem);
            void computeQuality();
            void writeQualityResults(std::string const& filename);
            bool getQualityMetrics_2D(QualityMetrics metric, hbm::Id& id, double& metricvalue) const;
            bool getQualityMetrics_3D(QualityMetrics metric, hbm::Id& id, double& metricvalue) const;
            hbm::VId findmetricsbelow_3D(QualityMetrics metric, double const& threshold);

        private:
            std::map<QualityMetrics,int> m_metrics;
            MatrixXd m_meshquality2D;
            MatrixXd m_meshquality3D;
            piper::hbm::vtkUnstructuredGridPIPER m_mesh;
        };



    }//meshoptimizer
}//piper



#endif