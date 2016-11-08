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


#include <vtkLine.h>
#include <vtkPoints.h>

#include "common/message.h"
#include "common/logging.h"

using namespace piper::hbm;
//using namespace piper::contours;

namespace piper {
    namespace contourdeformation {
        class TargetSynth {

        public:
            void ComputeJointAngleFromTarget();
            TargetSynth();

        private:
            //Computes distance of a point from a joint axes
            double GetAxesToPointDistance(double lineP0[3],double lineP1[3], NodePtr nodep);

            //Gets farthest target from current provided axes
            NodePtr GetFarthestTargetFromAxes(double lineP0[3],double lineP1[3], std::vector<NodePtr> targets);

            //Get relevant targets for frames.
            std::vector<NodePtr> ComputeFrameTargets(std::vector<std::pair<double*,double*>> axes,std::vector<NodePtr> imp_targets);

            std::vector<std::string> GetTransformedLandmarks();

            void ComputeTargetBR(std::vector<std::string>& targetList);

            void ComputeImportantTargets();

            void CreateFrameFromTargets();

            void LogBRTargets();

            void LevelTraverseContourCL();

           void traverseCL(ContourCLbr* root);

        private:
            std::map<std::string,std::vector<std::string>> m_br_targets;

        };

    }
}











#endif // TARGETSYNTH_H
