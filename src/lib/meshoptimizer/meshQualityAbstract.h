#ifndef MESHQUALITYABSTRACT_PIPER_H
#define MESHQUALITYABSTRACT_PIPER_H

#include "hbm/types.h"
//#include "meshOptimizer.h"

#ifdef WIN32
#	ifdef meshoptimizer_EXPORTS
#		define MESHOPTIMIZER_EXPORT __declspec( dllexport )
#	else
#		define MESHOPTIMIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

namespace piper {
    namespace hbm {
        class FEModel;
    }
    namespace meshoptimizer {
        enum class QualityMetrics {
            VTK_SCALED_JACOBIAN,
            VTK_SIZE_SHAPE,
            MESQUITE_UntangleBeta,
            MESQUITE_InverseMeanRatio,
            MESQUITE_ConditionNumber,
            MESQUITE_Inverted,
        };
        enum class DIM;
        class MESHOPTIMIZER_EXPORT meshQualityAbstract {
        public:

            meshQualityAbstract();
            meshQualityAbstract(DIM dim) : m_dim(dim) {};
            virtual ~meshQualityAbstract() {
                int a = 1;

            };

            virtual void setDim(DIM dim) { m_dim = dim; };
            virtual void reset() = 0;
            virtual void setMesh(hbm::FEModel& fem) {
                m_fem = &fem;
            };
            virtual void computeQuality()=0;
            virtual void writeQualityResults(std::string const& filename)=0;
            virtual bool getQualityMetrics_2D(QualityMetrics const metric, hbm::Id& id, double& metricvalue) const=0;
            virtual bool getQualityMetrics_3D(QualityMetrics const metric, hbm::Id& id, double& metricvalue) const = 0;
            virtual bool getQualityMetrics_2D(QualityMetrics const metric, hbm::VId& id, std::vector<double>& metricvalue) const = 0;
            virtual bool getQualityMetrics_3D(QualityMetrics const metric, hbm::VId& id, std::vector<double>& metricvalue) const = 0;
            virtual bool getQualityMetrics_2D(QualityMetrics const metric, std::vector<double>& metricvalue) const = 0;
            virtual bool getQualityMetrics_3D(QualityMetrics const metric, std::vector<double>& metricvalue) const = 0;
            virtual hbm::VId findmetricsbelow_3D(QualityMetrics metric, double const& threshold) const = 0;
            virtual hbm::VId findmetricsabove_3D(QualityMetrics metric, double const& threshold) const = 0;
            virtual hbm::VId findmetricsequal_3D(QualityMetrics metric, double const& threshold) const = 0;
            virtual double getMaxValueMetric3D(meshoptimizer::QualityMetrics const& metric) const = 0;
            virtual double getMinValueMetric3D(meshoptimizer::QualityMetrics const& metric) const = 0;

        protected:
            DIM m_dim;
            hbm::FEModel* m_fem;
        };



    }//meshoptimizer
}//piper



#endif