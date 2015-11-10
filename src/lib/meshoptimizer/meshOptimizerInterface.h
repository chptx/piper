#ifndef MESHOPTIMIZER_PIPER_INTERFACE_H
#define MESHOPTIMIZER_PIPER_INTERFACE_H

#include "hbm/HumanBodyModel.h"
#include "meshQuality.h"

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

namespace piper {
    namespace meshoptimizer {
        class HBM_EXPORT meshOptimizerInterface {
        public:
            meshOptimizerInterface();
            ~meshOptimizerInterface();

            void initialize(piper::hbm::HumanBodyModel& hbm);
            void computeMeshQuality();
            void optimizeMeshQuality(double const& threshold);

            bool isOptimized() {return m_isOptimized; };

        private:
            piper::hbm::HumanBodyModel m_hbm;
            meshQuality m_quality;
            bool m_isOptimized;

        };

    }//meshoptimizer
}//piper



#endif