#ifndef MESHQUALITYABSTRACT_PIPER_H
#define MESHQUALITYABSTRACT_PIPER_H

#include "hbm/types.h"

#include <array>

#ifdef WIN32
#	ifdef meshoptimizer_EXPORTS
#		define MESHOPTIMIZER_EXPORT __declspec( dllexport )
#	else
#		define MESHOPTIMIZER_EXPORT __declspec( dllimport )
#	endif
#else
#	define MESHOPTIMIZER_EXPORT
#endif

namespace piper {
    namespace hbm {
        class FEModel;
    }
    namespace meshoptimizer {
        enum class QualityMetrics {
            VTK_SCALED_JACOBIAN=0,
            VTK_SIZE_SHAPE,
            MESQUITE_UntangleBeta,
            MESQUITE_InverseMeanRatio,
            MESQUITE_ConditionNumber,
            MESQUITE_Inverted,
			MSHDMGDETECTOR_DihedralAngleThreshold,
			MSHDMGDETECTOR_ClusterSizeBoundaryPercentage,
            SIZE,
        };
        static const std::array<std::string, 7> QualityMetrics_str = {
            { "VTK_SCALED_JACOBIAN", "VTK_SIZE_SHAPE",
            "MESQUITE_UntangleBeta", "MESQUITE_InverseMeanRatio", "MESQUITE_ConditionNumber", "MESQUITE_Inverted" }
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
			virtual void setOriginalMesh(hbm::FEModel& fem) {
				m_fem_Orig = &fem;
			};
            virtual void setEntityToProcess(std::string entityName) {
                entityToProcess = entityName;
            };
            virtual void computeQuality()=0;
            virtual void writeQualityResults(std::string const& filename)=0;
            virtual bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue) const=0;
            virtual bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue) const = 0;
            virtual bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) const = 0;
            virtual bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) const = 0;
            virtual bool getQualityMetrics_2D(QualityMetrics const& metric, std::vector<double>& metricvalue) const = 0;
            virtual bool getQualityMetrics_3D(QualityMetrics const& metric, std::vector<double>& metricvalue) const = 0;
            virtual double getMaxValueMetric3D(meshoptimizer::QualityMetrics const& metric) const = 0;
            virtual double getMinValueMetric3D(meshoptimizer::QualityMetrics const& metric) const = 0;
			/// Finds all 3D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
			virtual bool findmetrics_3D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
				std::function<bool(double, double)> compareOperation)  const = 0;

			/// Finds all 2D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
			virtual bool findmetrics_2D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
				std::function<bool(double, double)> compareOperation)  const = 0;

			bool findmetricsbelow_3D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid)  const{
				return findmetrics_3D(metric, threshold, vid, std::less_equal<double>());
			};

			bool findmetricsabove_3D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid)  const{
				return findmetrics_3D(metric, threshold, vid, std::greater_equal<double>());
			};

			bool findmetricsequal_3D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid)  const{
				return findmetrics_3D(metric, threshold, vid, std::equal_to<double>());
			};

			bool findmetricsbelow_2D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid)  const{
				return findmetrics_2D(metric, threshold, vid, std::less_equal<double>());
			};

			bool findmetricsabove_2D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid)  const{
				return findmetrics_2D(metric, threshold, vid, std::greater_equal<double>());
			};

			bool findmetricsequal_2D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid)  const{
				return findmetrics_2D(metric, threshold, vid, std::equal_to<double>());
			};

        protected:
            DIM m_dim;
            hbm::FEModel* m_fem; // the current mesh
			hbm::FEModel* m_fem_Orig; // original mesh, before any deformation
            std::set<QualityMetrics> m_validmetrics;
            std::string entityToProcess; // name of the entity to process if only one should be processed

            bool isValidMetrics(QualityMetrics const& metric) const;
        };



    }//meshoptimizer
}//piper



#endif