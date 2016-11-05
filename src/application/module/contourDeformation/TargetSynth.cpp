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




    double TargetSynth::GetAxesToPointDistance(double lineP0[3],double lineP1[3], NodePtr nodep)
    {
        double p[3];
        p[0] = nodep->getCoordX();
        p[1] = nodep->getCoordY();
        p[2] = nodep->getCoordZ();

        double dist = vtkLine::DistanceToLine(p, lineP0, lineP1);
        return dist;

    }

    NodePtr TargetSynth::GetFarthestTargetFromAxes(double lineP0[3],double lineP1[3], std::vector<NodePtr> targets)
    {
        double old_dist,new_dist;
        old_dist = 0;
        new_dist = 0;
        NodePtr fTarget;

        for(auto it = targets.begin(); it != targets.end(); it++)
        {
           new_dist = GetAxesToPointDistance(lineP0,lineP1,*it);
           if(new_dist > old_dist)
           {
               fTarget = *it;
               old_dist = new_dist;
           }

        }

        return fTarget;

    }

     std::vector<NodePtr> TargetSynth::ComputeFrameTargets(vector<pair<double*,double*>> axes,vector<NodePtr> imp_targets)
     {
         vector<NodePtr> frameTargets;

         for(auto it = axes.begin(); it != axes.end(); it++)
         {
            NodePtr ftarget = GetFarthestTargetFromAxes(it->first,it->second,imp_targets);
            frameTargets.push_back(ftarget);

         }


        return frameTargets;
     }



    }

}
