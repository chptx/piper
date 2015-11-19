#ifndef MESHQUALITY_PIPER_H
#define MESHQUALITY_PIPER_H

#include "hbm/HumanBodyModel.h"
#include "hbm/MeshLoaderVTK.h"

#include <Eigen/Dense>
#include <Eigen/Sparse>

#ifdef WIN32
#	ifdef meshoptimizer_EXPORTS
#		define MESHOPTIMIZER_EXPORT __declspec( dllexport )
#	else
#		define MESHOPTIMIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

using namespace Eigen;
namespace piper {
    namespace meshoptimizer {
        class meshOptimizer;


        enum class QualityMetrics {
            SCALED_JACOBIAN,
            SIZE_SHAPE, 
        };

        enum class QualityMetricsLib {
            VTK,
            MESQUITE,
        };

        
        class MESHOPTIMIZER_EXPORT meshQuality {
        public:
            meshQuality();
            meshQuality(QualityMetricsLib qualitylib);
            ~meshQuality();

            void setLib(QualityMetricsLib qualitylib);

            void reset();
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
            piper::hbm::vtkUnstructuredGridPIPER* m_meshVTK;
            meshOptimizer* m_meshMesquite;
            QualityMetricsLib m_qualitylib;
        };



    }//meshoptimizer
}//piper



#endif