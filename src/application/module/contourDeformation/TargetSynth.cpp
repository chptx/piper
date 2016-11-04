#include "TargetSynth.h"

using namespace std;

namespace piper {
    namespace contourdeformation {

        void TargetSynth::ComputeJointAngleFromTarget()
        {

            if (!Context::instance().project().target().empty())
            {
                TargetList const& targetList = Context::instance().project().target();
                for (hbm::LandmarkTarget const& target : targetList.landmark)
                {
                    pInfo() << "Landmark Target " << target.landmark;
                    //target.value();


                }
             }

            //Get Initial Landmark Target List


            //Create frame from target F1


            //Get Final Landmark Target List


            //Create frame Landmark Target F2


            //Get Refrence Frame F


            //Compute transformation between F-F1


            //Compute transformation between F-F2


            //Compute resultant transformations



        }

    }

}
