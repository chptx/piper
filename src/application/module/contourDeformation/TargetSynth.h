#ifndef TARGETSYNTH_H
#define TARGETSYNTH_H

/** @brief 	A class for determining joint repositioning angles from targets
*
* @author Sukhraj Singh @date 2016
*/

#include <vector>
#include "hbm/HumanBodyModel.h"
#include "hbm/Metadata.h"
#include "hbm/EntityJoint.h"
#include "common/Context.h"



#include "common/message.h"
#include "common/logging.h"

using namespace piper::hbm;
//using namespace piper::contours;

namespace piper {
    namespace contourdeformation {
        class TargetSynth {

        public:
            void ComputeJointAngleFromTarget();

        private:
            double GetLineToPointDistance();
            void ComputeImportantTargets();
            void CreateFrameFromTargets();

        };

    }
}











#endif // TARGETSYNTH_H
