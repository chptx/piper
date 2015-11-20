#ifndef MESHOPTIMIZER_PIPER_INTERFACE_H
#define MESHOPTIMIZER_PIPER_INTERFACE_H

#include "hbm/HumanBodyModel.h"
#include "meshQualityAbstract.h"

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
        enum class METRIC_TYPE {
            VTK,
            MESQUITE,
        };

        class MESHOPTIMIZER_EXPORT meshOptimizerInterface {
        public:
            meshOptimizerInterface();
            ~meshOptimizerInterface();

            void reset();
            void setMetric(METRIC_TYPE metric);
            void initialize(piper::hbm::FEModel& hbm);
            void computeMeshQuality();
            void identifyLowQualityGroup(double const& threshold, std::vector<hbm::Id>& Vid, std::vector<int>& numbelem);
            void optimizeMeshQuality();

            bool isOptimized() {return m_isOptimized; };

        private:
            piper::hbm::FEModel* m_fem;
            meshQualityAbstract* m_quality;
            bool m_isOptimized;
            hbm::VId m_groupToOptimize;
            METRIC_TYPE m_metricType;

            void optimizeMeshQuality(hbm::Id const id);
            void optimizeMeshQuality(std::vector<hbm::ElemDef>& elemdef, hbm::Nodes& nd);
        };

    }//meshoptimizer
}//piper



#endif