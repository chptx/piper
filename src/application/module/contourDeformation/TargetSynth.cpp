#include "TargetSynth.h"
#include "hbm/types.h"
#include "anatomyDB/query.h"


using namespace std;

namespace piper {
    namespace contourdeformation {

    TargetSynth::TargetSynth()
    {

    }

    void TargetSynth::ComputeJointAngleFromTarget()
        {
            ComputeImportantTargets();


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


     void TargetSynth::ComputeImportantTargets()
     {


         //std::vector<std::string> trans_lmarks = GetTransformedLandmarks();

        //ComputeTargetBR(trans_lmarks);

         //LogBRTargets();

         LevelTraverseContourCL();

         Metadata& m_meta = Context::instance().project().model().metadata();
         traverseCL(m_meta.ctrl_line.root);


     }


      //Compute a map of BR and corresponding targets, using AnatomyDB
     void TargetSynth::ComputeTargetBR(std::vector<std::string>& targetList)
     {
         std::map<string,vector<string>> m_br_targets;
         std::vector<std::string> hierarchy;


         //Populate a map of BR having corresponding targets
        for(auto it = targetList.begin(); it != targetList.end(); it++)
         {
             std::cout << *it << std::endl;
             if(anatomydb::isLandmark(*it))
             {

               hierarchy = anatomydb::getLandmarkBoneList(*it);

               //Take immediate parent
               string parent_bony_ent = hierarchy[0];

               //Get all the targets of a BR together
               m_br_targets[parent_bony_ent].push_back(*it);
               std::cout << parent_bony_ent<< std::endl;


             }

         }


     }

     void TargetSynth::LogBRTargets()
     {

         for(auto it = m_br_targets.begin(); it != m_br_targets.end(); it++)
         {
             pair< string, vector <string> > currentbr = *it;

              std::cout << currentbr.first << std::endl;
             for(auto it2 = currentbr.second.begin(); it2 != currentbr.second.end(); it2++)
             {
                 std::cout <<"    " << *it2<< std::endl;

             }


         }


     }

     void TargetSynth::LevelTraverseContourCL()
     {
         Metadata& m_meta = Context::instance().project().model().metadata();
         std::queue<ContourCLbr*> myqueue;
         myqueue.push(m_meta.ctrl_line.root);
         while (myqueue.size() != 0)
         {
             ContourCLbr* current_br = myqueue.front();
             myqueue.pop();
             pDebug() << "Body Region: " << current_br->name ;
             for (int i = 0; i < current_br->childrenjts.size(); i++)
             {
                 //Get the spline type joint skeleton
                 std::string name(current_br->childrenjts.at(i)->name);
                 myqueue.push(current_br->childrenjts.at(i)->childbodyregion);
             }
         }

     }



     // A recursive function to traverse Ternary Search Tree
     void TargetSynth::traverseCL(ContourCLbr* root)
     {
         if (root)
         {
             std::cout << "Body Region: " << root->name << std::endl;

             // First traverse the left subtree
             if(root->childrenjts.size() >= 1)
             traverseCL(root->childrenjts.at(0)->childbodyregion);


             // Traverse middle subtree
             if(root->childrenjts.size() >= 2)
             traverseCL(root->childrenjts.at(1)->childbodyregion);

             // Finally Traverse the right subtree
             if(root->childrenjts.size() >= 3)
             traverseCL(root->childrenjts.at(2)->childbodyregion);
         }
     }




     //Get transformed landmarks
     std::vector<std::string> TargetSynth::GetTransformedLandmarks()
     {
         FEModel& m_fem = Context::instance().project().model().fem();
         Metadata& m_meta = Context::instance().project().model().metadata();
         string l_name;
         std::vector<std::string> transformed_landmarks;


         //Init anatomyDB
         anatomydb::init();

         if (!Context::instance().project().target().empty())
         {

             TargetList const& targetList = Context::instance().project().target();
             for (hbm::LandmarkTarget const& target : targetList.landmark)
             {
                 l_name = target.landmark;

                 if(anatomydb::isLandmark(l_name))
                 {

                     //Get initial coord of landmark
                     Coord  i_coord = m_meta.landmark(l_name).position(m_fem);

                     //Get target coords
                     map<unsigned int, double> t_coord_map = target.value();
                     Coord t_coord;
                     for(auto it = t_coord_map.begin(); it != t_coord_map.end(); it++)
                         t_coord << it->second;

                     //Check if not equal, then push to transformed target list
                    if (!(i_coord-t_coord).isApprox(Coord::Zero()))
                        transformed_landmarks.push_back(l_name);


                 }
             }


         }
         else
         {
             pCritical() << "Target List Empty";

         }

         return transformed_landmarks;


     }





    }

}
