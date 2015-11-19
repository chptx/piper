#ifndef MESHOPTIMIZER_PIPER_INTERFACE_H
#define MESHOPTIMIZER_PIPER_INTERFACE_H

#include "hbm/HumanBodyModel.h"
#include "meshQuality.h"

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
        class meshQuality;

        class MESHOPTIMIZER_EXPORT meshOptimizerInterface {
        public:
            meshOptimizerInterface();
            meshOptimizerInterface(QualityMetricsLib qualitylib);
            ~meshOptimizerInterface();

            void reset();
            void initialize(piper::hbm::HumanBodyModel& hbm);
            void computeMeshQuality();
            void identifyLowQualityGroup(double const& threshold, std::vector<hbm::Id>& Vid, std::vector<int>& numbelem);
            void optimizeMeshQuality();
            void optimizeMeshQuality(hbm::Id const id);
            void optimizeMeshQuality(std::vector<hbm::ElemDef>& elemdef, hbm::Nodes& nd);

            bool isOptimized() {return m_isOptimized; };

        private:
            piper::hbm::HumanBodyModel* m_hbm;
            meshQuality* m_quality;
            bool m_isOptimized;
            hbm::VId m_groupToOptimize;

            QualityMetricsLib my_qualitylib;
        };

    }//meshoptimizer
}//piper



#endif