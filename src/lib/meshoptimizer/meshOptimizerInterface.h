#ifndef MESHOPTIMIZER_PIPER_INTERFACE_H
#define MESHOPTIMIZER_PIPER_INTERFACE_H

#include "hbm/HumanBodyModel.h"
#include "meshQuality.h"

namespace piper {
    namespace meshoptimizer {
        class meshOptimizerInterface {
        public:
            meshOptimizerInterface();
            ~meshOptimizerInterface();

            void initialize(piper::hbm::HumanBodyModel& hbm);
            void computeMeshQuality();
            void optimizeMeshQuality(double const& threshold);

        private:
            piper::hbm::HumanBodyModel m_hbm;
            meshQuality m_quality;

        };

    }//meshoptimizer
}//piper



#endif