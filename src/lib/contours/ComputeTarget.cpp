#include "ComputeTarget.h"


using namespace std;
using namespace piper::hbm;
using namespace Eigen;
namespace piper {
	namespace contours {

		ComputeTarget::ComputeTarget() {
		}

		ComputeTarget::~ComputeTarget()
		{
		}


		Coord ComputeTarget::computeJoinntCenter(Metadata c_meta, FEModel fem, vector<string> landmarkvec){
			
			Coord coorda, coordb;
			coorda = c_meta.landmark(landmarkvec.at(0)).position(fem);
			coordb = c_meta.landmark(landmarkvec.at(1)).position(fem);

			coorda[0] = (coorda[0] + coordb[0]) / 2;
			coorda[1] = (coorda[1] + coordb[1]) / 2;
			coorda[2] = (coorda[2] + coordb[2]) / 2;

			return coorda;

		}

		vector<double> ComputeTarget::computeNormalFromLandmarks(Metadata c_meta, FEModel fem, vector<string> landmarkvec){
			std::vector<double> normal;
			Coord coorda, coordb;

			coorda = c_meta.landmark(landmarkvec.at(0)).position(fem);
			coordb = c_meta.landmark(landmarkvec.at(1)).position(fem);

			coorda[0] = coorda[0] - coordb[0];
			coorda[1] = coorda[1] - coordb[1];
			coorda[2] = coorda[2] - coordb[2];

			normal.push_back(coorda[0]);
			normal.push_back(coorda[1]);
			normal.push_back(coorda[2]);

			return normal;
		}

		vector<hbm::Coord> ComputeTarget::projPointsOnPlane(Coord jointcenter, vector<string> flexionaxes, LandmarkTarget targetlmk, string lmkname, hbm::Metadata c_meta, FEModel c_fem){
			std::vector<double> normal;
			std::vector<double> pointonplane;
			std::vector<Coord> planepoints;
			pointonplane.push_back(jointcenter[0]);
			pointonplane.push_back(jointcenter[1]);
			pointonplane.push_back(jointcenter[2]);
			
			Coord proja, projb;
			normal = computeNormalFromLandmarks(c_meta, c_fem, flexionaxes);
			proja = conthbm.landmarkProjectionOnPlane(lmkname, c_fem, c_meta, normal, pointonplane);
//			projb = targetlmk.getCoord();
			std::map<unsigned int, double> coordMap = targetlmk.value();
			projb[0] = coordMap[0];
			projb[1] = coordMap[1];
			projb[2] = coordMap[2];
			std::vector<double> projbcord;
			projbcord.push_back(projb[0]);
			projbcord.push_back(projb[1]);
			projbcord.push_back(projb[2]);
			projb = sptrans.pointProjectionOnPlane(normal, projbcord, pointonplane);
			planepoints.push_back(jointcenter);
			planepoints.push_back(proja);
			planepoints.push_back(projb);
			return planepoints;
		}

		vector<hbm::Coord> ComputeTarget::projPointsOnPlane1(Coord jointcenter, vector<string> flexionaxes, std::string landmark_parent, string landmark_child, hbm::Metadata c_meta, FEModel c_fem){
			std::vector<double> normal;
			std::vector<double> pointonplane;
			std::vector<Coord> planepoints;
			pointonplane.push_back(jointcenter[0]);
			pointonplane.push_back(jointcenter[1]);
			pointonplane.push_back(jointcenter[2]);

			Coord proja, projb;
			normal = computeNormalFromLandmarks(c_meta, c_fem, flexionaxes);
			proja = conthbm.landmarkProjectionOnPlane(landmark_child, c_fem, c_meta, normal, pointonplane);
			projb = conthbm.landmarkProjectionOnPlane(landmark_parent, c_fem, c_meta, normal, pointonplane);
			planepoints.push_back(jointcenter);
			planepoints.push_back(proja);
			planepoints.push_back(projb);
			return planepoints;
		}

		double ComputeTarget::angleTargetLandmark(vector<Coord> planepoints){
			Coord a1, a2, a3;

			a1 = planepoints.at(0);
			a2 = planepoints.at(1);
			a3 = planepoints.at(2);
			a2[0] = a2[0] - a1[0];
			a2[1] = a2[1] - a1[1];
			a2[2] = a2[2] - a1[2];
			a3[0] = a3[0] - a1[0];
			a3[1] = a3[1] - a1[1];
			a3[2] = a3[2] - a1[2];


			vectors vec1(a2[0], a2[1], a2[2]);
			vectors vec2(a3[0], a3[1], a3[2]);
			double angle;
/*			angle = a1.dot(a2);
			double d1 = sqrt(a1.a[0] * a1.a[0] + a1.a[1] * a1.a[1] + a1.a[2] * a1.a[2]);
			double d2 = sqrt(a2.a[0] * a2.a[0] + a2.a[1] * a2.a[1] + a2.a[2] * a2.a[2]);
			angle = angle / (d1*d2);
			if (angle > 1 || angle < -1){
				return 1000;
			}
			angle = acos(angle);
	*/		
			angle = vec1.angle(vec2);

			return angle;
		}

		double ComputeTarget::computeTargetAngle(hbm::Metadata c_meta, hbm::FEModel c_fem, std::vector<std::string> landmarkvec, LandmarkTarget targetlmk, string lmkname){
			Coord jointcenter = computeJoinntCenter(c_meta, c_fem, landmarkvec);
			std::vector<Coord> planepoints = projPointsOnPlane(jointcenter, landmarkvec, targetlmk, lmkname, c_meta, c_fem);
			double angle = angleTargetLandmark(planepoints);
			return angle;
		}

		double ComputeTarget::computeJointAngle(hbm::Metadata& c_meta, hbm::FEModel& c_fem, std::vector<std::string> landmarkvec, std::string landmark_parent, std::string landmark_child){
			Coord jointcenter = computeJoinntCenter(c_meta, c_fem, landmarkvec);
			std::vector<Coord> planepoints = projPointsOnPlane1(jointcenter, landmarkvec, landmark_parent, landmark_child, c_meta, c_fem);

			double angle = angleTargetLandmark(planepoints);
			return angle;
		}


        /// Determine rotation quaternion from coordinate system 1 (vectors
        /// x1, y1, z1) to coordinate system 2 (vectors x2, y2, z2)
        /// This code is derived from https://goo.gl/Ezm6Kh
        /// And is based on paper https://goo.gl/cjVWem
        Quaterniond ComputeTarget::QuaternionRot(Vector3d x1, Vector3d y1, Vector3d z1,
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



	}
}
