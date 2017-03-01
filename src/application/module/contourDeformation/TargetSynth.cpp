#include "TargetSynth.h"
#include "hbm/types.h"
#include "anatomyDB/query.h"

using namespace Eigen;
using namespace std;

namespace piper {
    namespace contourdeformation {

    TargetSynth::TargetSynth()
    {

    }

    void TargetSynth::ComputeJointAngleFromTarget()
        {
            ComputeImportantTargets();

        }




    double TargetSynth::GetAxesToPointDistance(Coord a1, Coord a2, Coord l)
    {
        double p[3],lineP0[3],lineP1[3];

        lineP0[0] = a1[0];
        lineP0[1] = a1[1];
        lineP0[2] = a1[2];

        lineP1[0]= a2[0];
        lineP1[1]= a2[1];
        lineP1[2]= a2[2];


        p[0] = l[0];
        p[1] = l[1];
        p[2] = l[2];

        double dist = vtkLine::DistanceToLine(p, lineP0, lineP1);
        return dist;

    }


   double TargetSynth::GetAxesToPointDistance2(Coord a1, Coord a2, Coord l)
    {
         Coord v = a2 - a1;
         Coord w = l - a1;
         Coord d(0,0,0);

         double c1 = w.dot(v);
         double c2;
         if(!(v.isApprox(Coord::Zero())))
         {

            c2 = v.dot(v);
            double b = c1 / c2;
            Coord Pb = a1 + b * v;
            d = l-Pb;

         }
         return d.squaredNorm();
    }

    string TargetSynth::GetFarthestTargetFromAxes(vector <string> axis, vector <string> l_mark_targets)
    {
        FEModel& m_fem = Context::instance().project().model().fem();
        Metadata& m_meta = Context::instance().project().model().metadata();

        Coord a1 = m_meta.landmark(axis[0]).position(m_fem);
        Coord a2 = m_meta.landmark(axis[1]).position(m_fem);


        double old_dist,new_dist;
        old_dist = 0;
        new_dist = 0;
        string fTarget;

        for(auto it = l_mark_targets.begin(); it != l_mark_targets.end(); it++)
        {
           if(*it == "Head_center_of_left_femur" || *it == "Head_center_of_right_femur") //Some issue with distacne computation with this landmark
               continue;
           Coord l = m_meta.landmark(*it).position(m_fem);
           pDebug() << "Landmark  " << *it ;
           new_dist = GetAxesToPointDistance2(a1,a2,l);
           pDebug() << "new_dist  " << new_dist;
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
         /*

         for(auto it = axes.begin(); it != axes.end(); it++)
         {
            NodePtr ftarget = GetFarthestTargetFromAxes(it->first,it->second,imp_targets);
            frameTargets.push_back(ftarget);

         }

         */

        return frameTargets;
     }


     void TargetSynth::ComputeImportantTargets()
     {


        //Get a list of transformed landmarks
        m_trans_lmarks = GetTransformedLandmarks();

        ComputeTargetEntityMap(m_trans_lmarks);
        LogBRTargets(m_bone_targets);

        ComputeBREntityMap();
        LogBRTargets(m_br_bones);

         //LogBRTargets();

         //LevelTraverseContourCL();

         m_resultantAngleBr.first = 0;
         Metadata& m_meta = Context::instance().project().model().metadata();
         traverseCL(m_meta.ctrl_line.root);


     }



     Matrix3d TargetSynth::GetFrame(vector <string> l_mark, bool isTarget)
     {

         FEModel& m_fem = Context::instance().project().model().fem();
         Metadata& m_meta = Context::instance().project().model().metadata();

         //Get Origin
         Coord  nodeorigin ;
        //Get First dir
        Coord  nodefirstdir;

        //Get Second point in plane
        Coord  nodeseconddir;

         if(isTarget)
         {


             TargetList const& targetList = Context::instance().project().target();
             for (hbm::LandmarkTarget const& target : targetList.landmark)
             {
                 if(target.landmark == l_mark[0] )
                 {
                     //Get target coords
                     map<unsigned int, double> t_coord_map = target.value();

                     for(auto it = t_coord_map.begin(); it != t_coord_map.end(); it++)
                         nodeorigin << it->second;
                 }
                 else if(target.landmark == l_mark[1] )
                 {
                     //Get target coords
                     map<unsigned int, double> t_coord_map = target.value();

                     for(auto it = t_coord_map.begin(); it != t_coord_map.end(); it++)
                         nodefirstdir << it->second;
                 }
                 else if(target.landmark == l_mark[2] )
                 {
                     //Get target coords
                     map<unsigned int, double> t_coord_map = target.value();

                     for(auto it = t_coord_map.begin(); it != t_coord_map.end(); it++)
                         nodeseconddir << it->second;
                 }
             }




         }

         else
         {
             //Get Origin
            nodeorigin = m_meta.landmark(l_mark[0]).position(m_fem);

            //Get First dir
            nodefirstdir = m_meta.landmark(l_mark[1]).position(m_fem);

            //Get Second point in plane
            nodeseconddir = m_meta.landmark(l_mark[2]).position(m_fem);


         }



        Vector3d First = nodefirstdir - nodeorigin;
        Vector3d Second = nodeseconddir - nodeorigin;

        //Get Third Direction
        Vector3d Third = First.cross(Second);

        //Get Second Dir
        Second = Third.cross(First);

        //Normalize
        First.normalize();
        Second.normalize();
        Third.normalize();

        Matrix3d coordFrame(3,3);
        coordFrame << First[0],First[1],First[2]
                   , Second[0],Second[1],Second[2]
                   ,Third[0],Third[1],Third[2];

        std::cout << coordFrame;

        return coordFrame;


     }

      //Compute a map of BR and corresponding targets, using AnatomyDB
     void TargetSynth::ComputeTargetEntityMap(std::vector<std::string>& targetList)
     {
         vector<std::string> hierarchy;


         //Populate a map of BR having corresponding targets
        for(auto it = targetList.begin(); it != targetList.end(); it++)
         {
             pDebug() << *it;
             if(anatomydb::isLandmark(*it))
             {

                hierarchy = anatomydb::getLandmarkBoneList(*it);
                //Take immediate parent
                string parent_bony_ent = hierarchy[0];

                //Get all the targets of a BR together
                m_bone_targets[parent_bony_ent].push_back(*it);
                pDebug() << parent_bony_ent;


             }

         }


     }




     void TargetSynth::ComputeBREntityMap()
     {
         vector<std::string> hierarchy;

         for(auto it = m_bone_targets.begin(); it != m_bone_targets.end(); it++)
         {
             //Get BR hierarchy
             hierarchy = anatomydb::getPartOfSubClassList(it->first,"Region");

             if(hierarchy.size() > 0)
             {
                 //Take immediate parent and push it to map, may be this is not corresponding to contourCL ??
                 m_br_bones[hierarchy[0]].push_back(it->first);
             }

         }


     }

     void TargetSynth::LogBRTargets( map<string,vector<string>> mymap)
     {

         for(auto it = mymap.begin(); it != mymap.end(); it++)
         {
             pair< string, vector <string> > currentbr = *it;

             pDebug() << currentbr.first ;
             for(auto it2 = currentbr.second.begin(); it2 != currentbr.second.end(); it2++)
             {
                 pDebug() <<"    " << *it2;

             }


         }

     }

     //API to get Landmarks belonging to a BR
    vector < string > TargetSynth::GetBRLandmarks(string brname)
    {
        std::vector<std::string> bone_list;
        std::vector<std::string> landmark_list;

        bone_list = anatomydb::getSubPartOfList(brname,"Bone");
        pDebug() << "Bones for " << brname;
        LogVec(bone_list);


        for(auto it = bone_list.begin(); it != bone_list.end(); it++)
        {
            //Get list of bones for BR
            std::vector<std::string> l_list = anatomydb::getSubPartOfList(*it,"Landmark");

            //Get list of landmarks for all the bones of BR
            for(auto itr = l_list.begin(); itr != l_list.end(); itr++)
                landmark_list.push_back(*itr);

        }

        return landmark_list;
    }


     void TargetSynth::LogVec(std::vector<std::string>& logvec)
     {

         for(auto it = logvec.begin(); it != logvec.end(); it++)
         {
             pDebug() << *it ;

         }


     }

     string TargetSynth::GetAnatomyBR(string brname)
     {
         string db_name;
        /*
             "pelvis"
        "thorax"
       "neck"
         "head"
              */
             if(brname == "Left_arm")
                 db_name = "Left_arm";
             else if(brname == "Neck")
                 db_name = "Neck";
             else if(brname == "Left_forearm" )
                db_name = "Skeleton_of_left_forearm";
             else if(brname == "Left_hand" )
                db_name = "Skeleton_of_left_hand";
             else if (brname ==  "Right_arm" )
                db_name = "Right_arm";
             else if(brname ==  "Right_forearm" )
                db_name = "Skeleton_of_right_forearm";
             else if(brname == "Right_hand" )
                db_name = "Skeleton_of_right_hand";
             else if(brname == "Left_thigh" )
                db_name = "Left_free_lower_limb";
             else if(brname == "Left_leg" )
                db_name = "Skeleton_of_left_leg";
             else if(brname == "Left_foot" )
                db_name = "Left_foot";
             else if(brname == "Right_thigh" )
                db_name = "Right_free_lower_limb";
             else if(brname == "Right_leg" )
                db_name = "Skeleton_of_right_leg";
             else if(brname == "Right_foot" )
                db_name = "Right_foot";

         return db_name;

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

     int TargetSynth::Process(ContourCLbr* root)
     {
         FEModel& m_fem = Context::instance().project().model().fem();
         Metadata& m_meta = Context::instance().project().model().metadata();
         TargetList const& targetList = Context::instance().project().target();
         piper::contours::ComputeTarget comptargets;
         int absolutefinalangle = 0;

         //Get the landmarks
         string brname = GetAnatomyBR(root->name);
         std::vector < std::string > landmark_list = GetBRLandmarks(brname);
         LogVec(landmark_list);

         pDebug() << " ========================================= ";
         pDebug() << " Get transformed targets for " << root->name;
         //Filter them
         std::vector < std::string > tran_llist = GetTransformedLandmarksofBR(landmark_list);
         LogVec(tran_llist);
         if(!tran_llist.empty())
         {


             //The axes of rotation is located at parent joint
             ContourCLj* p_joint;
             p_joint = m_meta.ctrl_line.findparentJoint(root->name);
             if (p_joint == nullptr){
                 pDebug() << "no joint corresponds to this information";
                 return 0;
             }
             else{
                 pDebug() << p_joint->name;
             }

             //Only one target for this BR
             if(tran_llist.size() == 1)
             {
                 pDebug() << "Its case one";
                 //Compute flexion angle of rotation
                 if(!(p_joint->flexionaxeslandmarks.empty()))
                 {

                     //Get target coords of landmark
                     hbm::LandmarkTarget ftarget;
                     for (hbm::LandmarkTarget const& target : targetList.landmark)
                     {
                         if(target.landmark == tran_llist[0])
                         {
                            ftarget = target;
                         }
                     }

					 target_lanmk = ftarget;
					 joint_pointer = p_joint;

                    pDebug() << "Using " <<  tran_llist[0] << "for angle computation of " << root->name ;
					absolutefinalangle = comptargets.computeSignedTargetAngle(m_meta, m_fem, p_joint->flexionaxeslandmarks,
                                                                              ftarget,tran_llist[0]);
                    pDebug() << "Angle: "<< absolutefinalangle;


                    if(abs(absolutefinalangle) > 1)//atleast 1 degree ??
                    {
                        m_resultantAngleBr = make_pair(absolutefinalangle,root->name);
						
						
                    }


                 }
                 else
                 {
                     pWarning() << "Flexion axes not defined for " << root->name;

                 }


             }
             else if(tran_llist.size() == 2)
             {
                 pDebug() << "Its case two";
                 //Compute  angle of rotation
                 if(!(p_joint->flexionaxeslandmarks.empty()))
                 {
                     string t_landmark = GetFarthestTargetFromAxes(p_joint->flexionaxeslandmarks,tran_llist);
                     //Get target coords of landmark
                     hbm::LandmarkTarget ftarget;
                     for (hbm::LandmarkTarget const& target : targetList.landmark)
                     {
                         if(target.landmark == t_landmark)
                         {
                            ftarget = target;
                         }
                     }

					 target_lanmk = ftarget;
					 joint_pointer = p_joint;


                     pDebug() << "Using " <<  t_landmark << "for angle computation of " << root->name;
					 absolutefinalangle = comptargets.computeSignedTargetAngle(m_meta, m_fem, p_joint->flexionaxeslandmarks,
                                                                               ftarget,t_landmark);
                     pDebug() << "Angle: "<< absolutefinalangle;

                     if(abs(absolutefinalangle) > 1)//atleast 1 degree ??
                     {
                         m_resultantAngleBr = make_pair(absolutefinalangle,root->name);
                     }

                 }
                 else
                 {
                     pWarning() << "Flexion axes not defined for " << root->name;
                 }

             }
             else if(tran_llist.size() >= 3)
             {
                 vector < string > axis;
                 pDebug() << "Its case three ";
                 if(!(p_joint->flexionaxeslandmarks.empty()) ||
                         (root->name == "Neck" && !(root->dof1.empty())))
                 {
                     string t_landmark;
                     if(root->name == "Neck")
                     {
                         axis =root->dof1;
                         t_landmark = GetFarthestTargetFromAxes(axis,tran_llist);
                     }
                     else
                     {
                         axis = p_joint->flexionaxeslandmarks;
                         t_landmark = GetFarthestTargetFromAxes(axis,tran_llist);
                     }

                     //Get target coords of landmark
                     hbm::LandmarkTarget ftarget;
                     for (hbm::LandmarkTarget const& target : targetList.landmark)
                     {
                         if(target.landmark == t_landmark)
                         {
                            ftarget = target;
                         }
                     }
					 target_lanmk = ftarget;
					 joint_pointer = p_joint;


                     pDebug() << "Using " <<  t_landmark << "for angle computation of " << root->name ;
					 absolutefinalangle = comptargets.computeSignedTargetAngle(m_meta, m_fem, axis,
                                                                               ftarget,t_landmark);
                     pDebug() << "Angle: "<< absolutefinalangle;
                     if(abs(absolutefinalangle) > 1)//atleast 1 degree ??
                     {
                         m_resultantAngleBr = make_pair(absolutefinalangle,root->name);
                     }

                 }
                 else
                 {
                     pWarning() << "Flexion axes not defined for " << root->name;

                 }

             }


         }
         else
         {
             pDebug() << " No transformed targets for " << root->name;

         }

         root->Isprocessed = true;
         return absolutefinalangle;

     }


     void TargetSynth::markUnprocessed(ContourCLbr* root)
     {
         if (root)
         {
             pDebug() <<"Marking unprocessed  " << root->name ;
             root->Isprocessed = false;

             // First traverse the left subtree
             if(root->childrenjts.size() >= 1)
             markUnprocessed(root->childrenjts.at(0)->childbodyregion);


             // Traverse middle subtree
             if(root->childrenjts.size() >= 2)
             markUnprocessed(root->childrenjts.at(1)->childbodyregion);

             // Finally Traverse the right subtree
             if(root->childrenjts.size() >= 3)
             markUnprocessed(root->childrenjts.at(2)->childbodyregion);
         }
     }


     // A recursive function to traverse Ternary Search Tree
     void TargetSynth::traverseCL(ContourCLbr* root)
     {
         if (root)
         {
             pDebug() << "Body Region: " << root->name;
             pDebug() << "root->Isprocessed : " << root->Isprocessed ;

             string brname = GetAnatomyBR(root->name);
             //string brname = root->name;
             if(!brname.empty() && brname != "thorax"
                     && brname != "pelvis" && brname != "head"
                     && root->Isprocessed == false)//thorax not supported yet
             {
                 if(abs(Process(root)) > 1)//Dont process further if angle comes
                     return;
             }



             // First traverse the left subtree
             if(root->childrenjts.size() >= 1 && m_resultantAngleBr.first == 0)
             traverseCL(root->childrenjts.at(0)->childbodyregion);


             // Traverse middle subtree
             if(root->childrenjts.size() >= 2 && m_resultantAngleBr.first == 0)
             traverseCL(root->childrenjts.at(1)->childbodyregion);

             // Finally Traverse the right subtree
             if(root->childrenjts.size() >= 3 && m_resultantAngleBr.first == 0)
             traverseCL(root->childrenjts.at(2)->childbodyregion);
         }
     }




     //Get transformed landmarks based o whether they are changes, and also above a threshold
     std::vector<std::string> TargetSynth::GetTransformedLandmarks()
     {
         FEModel& m_fem = Context::instance().project().model().fem();
         Metadata& m_meta = Context::instance().project().model().metadata();
         string l_name;
         std::vector<std::string> transformed_landmarks;

         double threshold = 2.0f;
         string current_unit = units::LengthUnit::unitToStr(Context::instance().project().model().metadata().lengthUnit());
         if(current_unit == "mm") // Add other cases for other units
             threshold = 2.0f;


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

                     Coord cord_diff = i_coord-t_coord;
                     //Check if not equal, then push to transformed target list
                   if (!(cord_diff).isApprox(Coord::Zero()) &&  (cord_diff.norm() > threshold))
                   {
                       transformed_landmarks.push_back(l_name);

                   }

                 }
             }


         }
         else
         {
             pCritical() << "Target List Empty";

         }
         return transformed_landmarks;
     }



     //Check if the landmark is present in the list of transformed-thresholded landmarks
     std::vector<std::string> TargetSynth::GetTransformedLandmarksofBR(std::vector<std::string> landmark_list)
     {
         std::vector<std::string> transformed_BR_landmarks;
         for(auto it = landmark_list.begin(); it != landmark_list.end(); it++)
         {
             for(auto it2 = m_trans_lmarks.begin(); it2 != m_trans_lmarks.end(); it2++)
             {
                 if(*it2 == *it)
                 transformed_BR_landmarks.push_back(*it);
             }

         }

         return transformed_BR_landmarks;
     }


     /// Case when, one landmark is present, we assume it is flexion only
 /*    vector < double > TargetSynth::FindAxesRotationAngle(vector <string> axes1, vector <string> axes2,
                                               vector <string> axes3,vector <string> l_mark)
     {
         Matrix3d frame_i = GetFrame(l_mark,false);
         Matrix3d frame_f = GetFrame(l_mark,true);

         Quaterniond qq = QuaternionRot(frame_i.row(0), frame_i.row(1), frame_i.row(2),
                                        frame_f.row(0), frame_f.row(1), frame_f.row(2));

         Vector3d euler = qq.toRotationMatrix().eulerAngles(2, 1, 0);
          double yaw_abduction = euler[0];
          double pitch_flexion= euler[1];
          double roll_twist = euler[2];

		 return euler;
     }
	 */


     double TargetSynth::FindPrimaryRotationAngle(vector <string> axes_landmark, string l_mark)
     {
          FEModel& m_fem = Context::instance().project().model().fem();
          Metadata& m_meta = Context::instance().project().model().metadata();


          //Get axes coords
          Coord  axes[2];
          axes[0] = m_meta.landmark(axes_landmark[0]).position(m_fem);
          axes[1] = m_meta.landmark(axes_landmark[1]).position(m_fem);

          //std::cout <<" axes[0] " <<  axes[0] << std::endl;
          //std::cout <<"axes[1] " << axes[1] << std::endl;

          Coord origin = (axes[0] + axes[1] )/2;
          Coord normal = axes[1] - axes[0];
          normal.normalize();

          //std::cout <<"origin " << origin << std::endl;
          //std::cout <<"normal " << normal << std::endl;

          //Get initial coord of landmark
          Coord  i_coord = m_meta.landmark(l_mark).position(m_fem);

          //std::cout <<"i_coord " << i_coord << std::endl;



          //Get target coords of landmark
          Coord t_coord;
          TargetList const& targetList = Context::instance().project().target();
          for (hbm::LandmarkTarget const& target : targetList.landmark)
          {
              if(target.landmark == l_mark)
              {
                  //Get target coords
                  map<unsigned int, double> t_coord_map = target.value();

                  for(auto it = t_coord_map.begin(); it != t_coord_map.end(); it++)
                      t_coord << it->second;
              }
          }


          //std::cout <<"t_coord " << t_coord << std::endl;

          vtkSmartPointer<vtkPlane> plane =
                vtkSmartPointer<vtkPlane>::New();
            plane->SetOrigin(origin[0], origin[1], origin[2]);
            plane->SetNormal(normal[0], normal[1], normal[2]);


#if 0

            vtkSmartPointer<vtkPlaneSource> planeSource =
               vtkSmartPointer<vtkPlaneSource>::New();
             planeSource->SetCenter(origin[0], origin[1], origin[2]);
             planeSource->SetNormal(normal[0], normal[1], normal[2]);
             planeSource->Update();

             vtkPolyData* pplane = planeSource->GetOutput();

             // Create a mapper and actor
               vtkSmartPointer<vtkPolyDataMapper> mapper =
                 vtkSmartPointer<vtkPolyDataMapper>::New();

               mapper->SetInputData(pplane);

               vtkSmartPointer<VtkDisplayActor> actor = vtkSmartPointer<VtkDisplayActor>::New();
               //vtkSmartPointer<vtkActor> actor =
                 //vtkSmartPointer<vtkActor>::New();
               actor->SetMapper(mapper);

               //actor->GetProperty()->SetDiffuseColor(r, g, b);
               //actor->SetName(name.str());

               Context::instance().display().AddActor(actor,l_mark, false, DISPLAY_MODE::GEBOD, true, false);

            //Context::instance().display().AddVtkPointSet( planeSource->GetOutput(),l_mark,false,DISPLAY_MODE::GEBOD);
            //Context::instance().display().SetObjectColor(l_mark, 1.0 , 1.0 ,0 ,0.8);
            //Context::instance().display().SetObjectWidth(l_mark,2.0);
#endif

            double initial[3] = {i_coord[0], i_coord[1], i_coord[2]};
            double final[3] = {t_coord[0],t_coord[1],t_coord[2]};

            double d_origin[3] = {origin[0], origin[1], origin[2]};
            double d_normal[3] = {normal[0], normal[1], normal[2]};
            double projected_i[3];
            double projected_f[3];
            double projected_o[3];

            plane->ProjectPoint(initial, d_origin, d_normal, projected_i);
            plane->ProjectPoint(final, d_origin, d_normal, projected_f);
            plane->ProjectPoint(d_origin, d_origin, d_normal, projected_o);

            Coord proj_i,proj_f,proj_o;
            proj_i << projected_i[0],projected_i[1],projected_i[2] ;
            //std::cout <<"proj_i " << proj_i << std::endl;


            proj_f << projected_f[0],projected_f[1],projected_f[2]  ;
            //std::cout <<"proj_f " << proj_f << std::endl;

            proj_o << projected_o[0],projected_o[1],projected_o[2]  ;
            //std::cout <<"proj_o " << proj_o << std::endl;

            Coord vec_i = proj_i - proj_o;
            Coord vec_f = proj_f - proj_o;
            vec_i.normalize();
            vec_f.normalize();

            //std::cout <<"vec_i " << vec_i << std::endl;

            //std::cout <<"vec_f " << vec_f << std::endl;

            //std::cout << "dot prod "<< vec_i.dot(vec_f);


            double angle;
            if(vec_i.isApprox(Coord::Zero()) || vec_i.isApprox(Coord::Zero()))
                    angle = 0;
            else
                angle = acos(vec_i.dot(vec_f));


            return angle*57.29578;//return in degree

     }



     /// Case when, three or more than three landmarks present
     /// Determine rotation quaternion from coordinate system 1 (vectors
     /// x1, y1, z1) to coordinate system 2 (vectors x2, y2, z2)
     /// This code is derived from https://goo.gl/Ezm6Kh
     /// And is based on paper https://goo.gl/cjVWem
     Quaterniond TargetSynth::QuaternionRot(Vector3d x1, Vector3d y1, Vector3d z1,
                               Vector3d x2, Vector3d y2, Vector3d z2) {

         Matrix3d M = x1*x2.transpose() + y1*y2.transpose() + z1*z2.transpose();

         Matrix4d N;
         N << M(0,0)+M(1,1)+M(2,2)   ,M(1,2)-M(2,1)          , M(2,0)-M(0,2)         , M(0,1)-M(1,0),
              M(1,2)-M(2,1)          ,M(0,0)-M(1,1)-M(2,2)   , M(0,1)+M(1,0)         , M(2,0)+M(0,2),
              M(2,0)-M(0,2)          ,M(0,1)+M(1,0)          ,-M(0,0)+M(1,1)-M(2,2)  , M(1,2)+M(2,1),
              M(0,1)-M(1,0)          ,M(2,0)+M(0,2)          , M(1,2)+M(2,1)         ,-M(0,0)-M(1,1)+M(2,2);

         EigenSolver<Matrix4d> N_es(N);
         Vector4d::Index maxIndex;
         N_es.eigenvalues().real().maxCoeff(&maxIndex);

         Vector4d ev_max = N_es.eigenvectors().col(maxIndex).real();

         Quaterniond quat(ev_max(0), ev_max(1), ev_max(2), ev_max(3));
         quat.normalize();

         return quat;
     }


      std::pair<int,std::string> TargetSynth::GetBRandAngle()
      {
            return m_resultantAngleBr;
      }

	  std::vector<double> TargetSynth::getReposParameters(){
		  return reposParameters;
	  }

	  hbm::LandmarkTarget TargetSynth::getLandmarkTargetObject(std::string targetname){
		  LandmarkTarget targetObject;
		  if (!Context::instance().project().target().empty()){
			  TargetList const& targetList = Context::instance().project().target();
			  for (hbm::LandmarkTarget const& target : targetList.landmark)
				  if (target.landmark == targetname){
					  targetObject = target;
					  return targetObject;
				  }
		  }
		  return targetObject;
	  }

	  std::vector<double> TargetSynth::getLandmarkTargetCoordinates(std::string target){
		  std::vector<double> coords = {0,0,0};
		  map<unsigned int, double> t_coord_map = getLandmarkTargetObject(target).value();
		  if (t_coord_map.size() != 3)
			  return coords;
		  coords = { t_coord_map[0], t_coord_map[1], t_coord_map[2] };
		  return coords;
	  }

	  void TargetSynth::init(){
		  currentElementStatus = std::make_pair(0, 0);
		  CLElementVector = { "cervical" };
	  }

	  void TargetSynth::updateElementStatus(int newCurrentElement, int currentDof){
		  currentElementStatus = std::make_pair(newCurrentElement, currentDof);
	  }

	  // Calculates the repos parameters for the current Cl br/joint 
	  void  TargetSynth::calculateReposParameters(){
		  double reposFunc, reposType, reposSide, angle;
		  FEModel& m_fem = Context::instance().project().model().fem();
		  Metadata& m_meta = Context::instance().project().model().metadata();
		  TargetList const& targetList = Context::instance().project().target();
		  piper::contours::ComputeTarget comptargets;
		  
		  int elementIndex = this->currentElementStatus.first;
		  int dofIndex = this->currentElementStatus.second;
		  std::string currentElement = CLElementVector.at(elementIndex);
		  string reference1, reference2, normal1, normal2, target1, target2;
		  std::vector<std::string> landmarkvec;

		  if (currentElement == "cervical"){
			  reposFunc = 4;
			  reposSide = -1;
			  switch (dofIndex){
			  //Flexion
			  case 0:{
				  reposType = 0;
				  target1 = "";
				  reference1 = "";
				  normal1 = "";
				  normal2 = "";
				  landmarkvec = { normal1, normal2 };
				  angle = comptargets.computeSignedTargetAngle(m_meta, m_fem, landmarkvec, getLandmarkTargetObject(target1), reference1);
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
			  //Lateral Flexion OR Abduction 
			  case 1:{
				  reposType = 1;
				  string reference1 = "";
				  string reference2 = "";
				  string normal1 = "";
				  string normal2 = "";
				  string target1 = "";
				  string target2 = "";
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  currentElementStatus.second += 1;
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
			  //Twisting
			  case 2:{
				  reposType = 2;
				  string reference1 = "";
				  string reference2 = "";
				  string normal1 = "";
				  string normal2 = "";
				  string target1 = "";
				  string target2 = "";
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  currentElementStatus.first += 1;
				  currentElementStatus.second = 0;
				  reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
			  }
		  }

		  else if (currentElement == "lumbar"){
			  reposFunc = 8;
			  reposSide = -1;
				  switch (dofIndex){
				  //Flexion
				  case 0:{
					  reposType = 0;
					  target1 = "";
					  reference1 = "";
					  normal1 = "";
					  normal2 = "";
					  landmarkvec = { normal1, normal2 };
					  angle = comptargets.computeSignedTargetAngle(m_meta, m_fem, landmarkvec, getLandmarkTargetObject(target1), reference1);
					  this->currentElementStatus.second += 1;
					  this->reposParameters = { reposFunc, reposType, reposSide, angle };
					  return;
				  }
				  //Lateral Flexion
				  case 1:{
					  reposType = 1;
					  string reference1 = "";
					  string reference2 = "";
					  string normal1 = "";
					  string normal2 = "";
					  string target1 = "";
					  string target2 = "";
					  std::vector<std::string> reference_landmarks = { reference1, reference2 };
					  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
					  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
					  currentElementStatus.second += 1;
					  this->currentElementStatus.second += 1;
					  this->reposParameters = { reposFunc, reposType, reposSide, angle };
					  return;
				  }
				  //Twisting
				  case 2:{
					  reposType = 2;
					  string reference1 = "";
					  string reference2 = "";
					  string normal1 = "";
					  string normal2 = "";
					  string target1 = "";
					  string target2 = "";
					  std::vector<std::string> reference_landmarks = { reference1, reference2 };
					  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
					  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
					  currentElementStatus.first += 1;
					  currentElementStatus.second = 0;
					  reposParameters = { reposFunc, reposType, reposSide, angle };
					  return;
				  }
				  }
		  }
			
		  else if (currentElement == "thorax"){
			  reposFunc = 7;
			  reposSide = -1;
			  switch (dofIndex){
				  //Flexion
			  case 0:{
				  reposType = 0;
				  target1 = "";
				  reference1 = "";
				  normal1 = "";
				  normal2 = "";
				  landmarkvec = { normal1, normal2 };
				  angle = comptargets.computeSignedTargetAngle(m_meta, m_fem, landmarkvec, getLandmarkTargetObject(target1), reference1);
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
					 //Lateral Flexion
			  case 1:{
				  reposType = 1;
				  string reference1 = "";
				  string reference2 = "";
				  string normal1 = "";
				  string normal2 = "";
				  string target1 = "";
				  string target2 = "";
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  currentElementStatus.second += 1;
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
					 //Twisting
			  case 2:{
				  reposType = 2;
				  string reference1 = "";
				  string reference2 = "";
				  string normal1 = "";
				  string normal2 = "";
				  string target1 = "";
				  string target2 = "";
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  currentElementStatus.first += 1;
				  currentElementStatus.second = 0;
				  reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
			  }
		  }

		  else if (currentElement == "hipl" || currentElement == "hipr"){
			  reposFunc = 3;
			  if (currentElement.at(currentElement.size() - 1) == 'l')
				  reposSide = 0;
			  else if (currentElement.at(currentElement.size() - 1) == 'r')
				  reposSide = 1;
			  switch (dofIndex){
				  //Flexion
			  case 0:{
				  reposType = 0;
				  target1 = "";
				  reference1 = "";
				  normal1 = "";
				  normal2 = "";
				  landmarkvec = { normal1, normal2 };
				  angle = comptargets.computeSignedTargetAngle(m_meta, m_fem, landmarkvec, getLandmarkTargetObject(target1), reference1);
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
					 //Lateral Flexion
			  case 1:{
				  reposType = 1;
				  if (currentElement.at(currentElement.size() - 1) == 'l'){
					  reposSide = 0;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  else if (currentElement.at(currentElement.size() - 1) == 'r'){
					  reposSide = 1;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  currentElementStatus.second += 1;
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
					 //Twisting
			  case 2:{
				  reposType = 2;
				  if (currentElement.at(currentElement.size() - 1) == 'l'){
					  reposSide = 0;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  else if (currentElement.at(currentElement.size() - 1) == 'r'){
					  reposSide = 1;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  currentElementStatus.first += 1;
				  currentElementStatus.second = 0;
				  reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
			  }
		  }

		  else if (currentElement == "shoulderl" || currentElement == "shoulderr"){
			  reposFunc = 9;
			  if (currentElement.at(currentElement.size() - 1) == 'l')
				  reposSide = 0;
			  else if (currentElement.at(currentElement.size() - 1) == 'r')
				  reposSide = 1;
			  switch (dofIndex){
				  //Flexion
			  case 0:{
				  reposType = 0;
				  target1 = "";
				  reference1 = "";
				  normal1 = "";
				  normal2 = "";
				  landmarkvec = { normal1, normal2 };
				  angle = comptargets.computeSignedTargetAngle(m_meta, m_fem, landmarkvec, getLandmarkTargetObject(target1), reference1);
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
					 //Lateral Flexion
			  case 1:{
				  reposType = 1;
				  if (currentElement.at(currentElement.size() - 1) == 'l'){
					  reposSide = 0;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  else if (currentElement.at(currentElement.size() - 1) == 'r'){
					  reposSide = 1;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  currentElementStatus.second += 1;
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
					 //Twisting
			  case 2:{
				  reposType = 2;
				  if (currentElement.at(currentElement.size() - 1) == 'l'){
					  reposSide = 0;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  else if (currentElement.at(currentElement.size() - 1) == 'r'){
					  reposSide = 1;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  currentElementStatus.first += 1;
				  currentElementStatus.second = 0;
				  reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
			  }
		  }

		  else if (currentElement == "anklel" || currentElement == "ankler"){
			  reposFunc = 2;
			  if (currentElement.at(currentElement.size() - 1) == 'l')
				  reposSide = 0;
			  else if (currentElement.at(currentElement.size() - 1) == 'r')
				  reposSide = 1;
			  switch (dofIndex){
				  //Flexion
			  case 0:{
				  reposType = 0;
				  target1 = "";
				  reference1 = "";
				  normal1 = "";
				  normal2 = "";
				  landmarkvec = { normal1, normal2 };
				  angle = comptargets.computeSignedTargetAngle(m_meta, m_fem, landmarkvec, getLandmarkTargetObject(target1), reference1);
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
				 //Twisting
			  case 1:{
				  reposType = 2;
				  if (currentElement.at(currentElement.size() - 1) == 'l'){
					  reposSide = 0;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  else if (currentElement.at(currentElement.size() - 1) == 'r'){
					  reposSide = 1;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  this->currentElementStatus.first += 1;
				  this->currentElementStatus.second = 0;
				  reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
			  }
		  }

		  else if (currentElement == "elbowl" || currentElement == "elbowr"){
			  reposFunc = 5;
			  switch (dofIndex){
				  //Flexion
			  case 0:{
				  reposType = 0;
				  if (currentElement.at(currentElement.size() - 1) == 'l'){
					  reposSide = 0;
					  target1 = "";
					  reference1 = "";
					  normal1 = "";
					  normal2 = "";
				  }
				  else if (currentElement.at(currentElement.size() - 1) == 'r'){
					  reposSide = 1;
					  target1 = "";
					  reference1 = "";
					  normal1 = "";
					  normal2 = "";
				  }
				  landmarkvec = { normal1, normal2 };
				  angle = comptargets.computeSignedTargetAngle(m_meta, m_fem, landmarkvec, getLandmarkTargetObject(target1), reference1);
				  this->currentElementStatus.second += 1;
				  this->reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
					 //Twisting
			  case 1:{
				  reposType = 2;
				  if (currentElement.at(currentElement.size() - 1) == 'l'){
					  reposSide = 0;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  else if (currentElement.at(currentElement.size() - 1) == 'r'){
					  reposSide = 1;
					  reference1 = "";
					  reference2 = "";
					  normal1 = "";
					  normal2 = "";
					  target1 = "";
					  target2 = "";
				  }
				  std::vector<std::string> reference_landmarks = { reference1, reference2 };
				  std::vector<std::string> nomral_vector_landmarks = { normal1, normal2 };
				  angle = comptargets.computeTwistAngleForTarget(m_meta, m_fem, getLandmarkTargetCoordinates(target1), getLandmarkTargetCoordinates(target2), reference_landmarks, nomral_vector_landmarks);
				  this->currentElementStatus.first += 1;
				  this->currentElementStatus.second = 0;
				  reposParameters = { reposFunc, reposType, reposSide, angle };
				  return;
			  }
			  }
		  }

		  else if (currentElement == "kneel" || currentElement == "kneer"){
			  reposFunc = 1;
			  if (currentElement.at(currentElement.size() - 1) == 'l'){
				  reposSide = 0;
				  target1 = "";
				  reference1 = "";
				  normal1 = "";
				  normal2 = "";
			  }
			  else if (currentElement.at(currentElement.size() - 1) == 'r'){
				  reposSide = 1;
				  target1 = "";
				  reference1 = "";
				  normal1 = "";
				  normal2 = "";
			  }
			  switch (dofIndex){
				  //Flexion
				  case 0:{
					  reposType = 0;
					  landmarkvec = { normal1, normal2 };
					  angle = comptargets.computeSignedTargetAngle(m_meta, m_fem, landmarkvec, getLandmarkTargetObject(target1), reference1);
					  this->currentElementStatus.first += 1;
					  this->currentElementStatus.second = 0;
					  reposParameters = { reposFunc, reposType, reposSide, angle };
					  return;
				  }
			  }
		  }

		  else if (currentElement == "wristl" || currentElement == "wristr"){
			  reposFunc = 1;
			  if (currentElement.at(currentElement.size() - 1) == 'l'){
				  reposSide = 0;
				  target1 = "";
				  reference1 = "";
				  normal1 = "";
				  normal2 = "";
			  }
			  else if (currentElement.at(currentElement.size() - 1) == 'r'){
				  reposSide = 1;
				  target1 = "";
				  reference1 = "";
				  normal1 = "";
				  normal2 = "";
			  }
			  switch (dofIndex){
				  //Flexion
				  case 0:{
					  reposType = 0;
					  landmarkvec = { normal1, normal2 };
					  angle = comptargets.computeSignedTargetAngle(m_meta, m_fem, landmarkvec, getLandmarkTargetObject(target1), reference1);
					  this->currentElementStatus.first += 1;
					  this->currentElementStatus.second = 0;
					  reposParameters = { reposFunc, reposType, reposSide, angle };
					  return;
				  }
			  }
		  }

	  }

    }

}
