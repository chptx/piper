#ifndef MESHQUALITYMESQUITE_PIPER_H
#define MESHQUALITYMESQUITE_PIPER_H

#include "meshQualityAbstract.h"

#include <map>
#include <string>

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
    namespace meshoptimizer {
        class meshOptimizer;



        class MESHOPTIMIZER_EXPORT meshQualityMesquite : public meshQualityAbstract {
        public:

            meshQualityMesquite();
            ~meshQualityMesquite();

            //implemente pure vitual function
            void reset();
            void setMesh(hbm::FEModel& fem);
            void computeQuality();
            void writeQualityResults(std::string const& filename);
            bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue) const { return false; };
            bool getQualityMetrics_2D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) const { return false; };
			bool getQualityMetrics_2D(QualityMetrics const& metric, std::vector<double>& metricvalue) const { return false; };

            bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::VId& id, std::vector<double>& metricvalue) const;
			bool getQualityMetrics_3D(QualityMetrics const& metric, std::vector<double>& metricvalue) const;
			bool getQualityMetrics_3D(QualityMetrics const& metric, hbm::Id& id, double& metricvalue) const;
            
            double getMaxValueMetric3D(QualityMetrics const& metric) const;
            double getMinValueMetric3D(QualityMetrics const& metric) const;

        protected:
            //std::map<QualityMetrics, std::string> m_metrics;
			meshOptimizer* m_mesh;
			/// Finds all 3D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
			bool findmetrics_3D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
				std::function<bool(double, double)> compareOperation)  const;

			/// Finds all 2D elements E for which [(E.metric (compareOperation) threshold) == true]. used by the user functions findmetricbelow/equal/above etc.
			bool findmetrics_2D(QualityMetrics const& metric, double const& threshold, hbm::VId& vid,
				std::function<bool(double, double)> compareOperation)  const {return false;};
        };



    }//meshoptimizer
}//piper



#endif