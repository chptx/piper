#ifndef TARGETSYNTH_H
#define TARGETSYNTH_H

/** @brief 	A class for determining joint repositioning angles from targets
*
* @author Sukhraj Singh @date 2016
*/

//std includes
#include <vector>


//vtk includes
#include <vtkSmartPointer.h>
#include <vtkPlane.h>
#include <vtkLine.h>
#include <vtkPoints.h>

//eigen includes
#include <Eigen/Dense>
#include <Eigen/Geometry>


//hbm includes
#include "hbm/HumanBodyModel.h"
#include "hbm/Metadata.h"
#include "hbm/EntityJoint.h"
#include "common/Context.h"
#include "common/message.h"
#include "common/logging.h"
#include "contours/ComputeTarget.h"



using namespace piper::hbm;
//using namespace piper::contours;

namespace piper {
    namespace contourdeformation {
        class TargetSynth {

        public:
            void ComputeJointAngleFromTarget();
            std::pair<int,std::string> GetBRandAngle();
            void markUnprocessed(ContourCLbr* root);

            TargetSynth();

			hbm::LandmarkTarget target_lanmk;
			hbm::ContourCLj* joint_pointer;

			// currentElementStatus : the first attribute tells the current position in the vector 
			// the second attribute tell how many degrees of freedom have been processes of the current BR/Joint
			std::pair<int, int> currentElementStatus;
			// 
			std::map<std::string, std::vector<int> > elementStatusMap;

			// This function is used to change the current br/joint and the current degree of freedom
			void updateElementStatus(int, int);

			// This vector holds the order of BR/joints that need to be repositioned 
			std::vector<std::string> CLElementVector;

			// This vector holds the currently calculated values of reposFunc, reposType, reposSide, computedAngle , reposAngle and angleLimit for the current Cl element repositioning
			std::vector<double> reposParameters;

			//std::pair<std::string, std::string> currentJointAndDOF;
			
			// This function calculates 
			void calculateReposParameters();

			// this function initializes values of currentElementStatus, CLElementVector, degreeOfFreedomForElement
			void init();
			void hardcodingStuff();
			void initializeCLElementVector();

			// this functions return the reposFunc, reposType, reposSide, computedAngle and reposAngle for the current Cl element repositioning
			std::vector<double> getReposParameters();

			// Hardcoded maps for reposFunc & side
			std::map<std::string, int> reposFuncMap;
			std::map<std::string, int> reposSideMap;

			std::map<std::string, std::vector<int>> reposOrder;

			hbm::LandmarkTarget getLandmarkTargetObject(std::string target);
			Coord getLandmarkTargetCoordinates(std::string target);

			

			
			double calculateAngle(std::vector<Coord> vector1pts, std::vector<Coord> vector2pts, std::vector<Coord> normalpts);

        private:

            int Process(ContourCLbr *root);

            //Computes distance of a point from a joint axes
            double GetAxesToPointDistance(Coord a1, Coord a2, Coord l);

            double GetAxesToPointDistance2(Coord a1, Coord a2, Coord l);

            //Gets farthest target from current provided axes
            std::string GetFarthestTargetFromAxes( std::vector <std::string> axis, std::vector <std::string> l_mark_targets);

            //Get relevant targets for frames.
            std::vector<NodePtr> ComputeFrameTargets(std::vector<std::pair<double*,double*>> axes,std::vector<NodePtr> imp_targets);

            std::vector<std::string> GetTransformedLandmarks();

            void ComputeTargetEntityMap(std::vector<std::string>& targetList);

            void ComputeBREntityMap();

            Eigen::Matrix3d GetFrame(std::vector < std::string > l_mark, bool isTarget);

            void ComputeImportantTargets();

            void CreateFrameFromTargets();

            std::vector < std::string > GetBRLandmarks(std::string brname);

            std::string GetAnatomyBR(std::string brname);

            void LogBRTargets(std::map<std::string,std::vector<std::string> > mymap);

            void LogVec(std::vector<std::string>& logvec);

            void LevelTraverseContourCL();

           void traverseCL(ContourCLbr* root);

           std::vector<std::string> GetTransformedLandmarksofBR(std::vector<std::string> landmark_list);

           double FindPrimaryRotationAngle(std::vector<std::string> axes, std::string l_mark);

           std::vector < double > FindAxesRotationAngle(std::vector <std::string> axes1, std::vector <std::string> axes2,
                                                     std::vector <std::string> axes3, std::vector<std::string> l_mark);
           Eigen::Quaterniond QuaternionRot(Eigen::Vector3d x1, Eigen::Vector3d y1, Eigen::Vector3d z1,
                                      Eigen::Vector3d x2, Eigen::Vector3d y2, Eigen::Vector3d z2);

		   


        private:
            std::map<std::string,std::vector<std::string>> m_bone_targets;
            std::map<std::string,std::vector<std::string>> m_br_bones;
            std::vector<std::string> m_trans_lmarks;
            std::pair<int,std::string> m_resultantAngleBr;
            std::string m_nextbr;

        };

    }
}











#endif // TARGETSYNTH_H
