#include "meshOptimizerInterface.h"


namespace piper {
    namespace meshoptimizer {
        meshOptimizerInterface::meshOptimizerInterface() {}

        meshOptimizerInterface::~meshOptimizerInterface() {};

        void meshOptimizerInterface::initialize(piper::hbm::HumanBodyModel& hbm) {
            m_hbm = hbm;
        }

    }//meshoptimizer
}//piper