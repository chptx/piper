#include "ComputeTarget.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

		ComputeTarget::ComputeTarget() {
		}

		ComputeTarget::~ComputeTarget()
		{
		}


		Coord ComputeTarget::computeJoinntCenter(Metadata c_meta, FEModel fem, vector<string> landmarkvec){
			
			SId flexa, flexb;
			Coord coorda, coordb;
//			flexa = conthbm.getLandmarkNodeids(fem, c_meta, landmarkvec.at(0));
//			flexb = conthbm.getLandmarkNodeids(fem, c_meta, landmarkvec.at(1));

			flexa = repo.getLandmarks(fem, c_meta, landmarkvec.at(0));
			
			coorda = fem.get<Node>(*flexa.begin())->get();

			std::cout << flexa.size() << std::endl;
			std::cout << "exp: " <<  fem.get<Node>(*flexa.begin())->getCoordX() << "  " << fem.get<Node>(*flexa.begin())->getCoordY() << "  " << fem.get<Node>(*flexa.begin())->getCoordZ() << std::endl;

			std::cout << std::endl << "flexion axis a " << coorda[0] << " " << coorda[1] << " " << coorda[2];
			std::cout << std::endl << landmarkvec.at(0) << coorda[0] << " " << coorda[1] << " " << coorda[2];

			flexb = repo.getLandmarks(fem, c_meta, landmarkvec.at(1));
			coordb = fem.get<Node>(*flexb.begin())->get();

			std::cout << std::endl << landmarkvec.at(1) << coordb[0] << " " << coordb[1] << " " << coordb[2];

			coorda[0] = (coorda[0] + coordb[0]) / 2;
			coorda[1] = (coorda[1] + coordb[1]) / 2;
			coorda[2] = (coorda[2] + coordb[2]) / 2;

			std::cout << std::endl << "flexion axis a " << coorda[0] << " " << coorda[1] << " " << coorda[2];


			return coorda;

		}

		vector<double> ComputeTarget::computeNormalFromLandmarks(Metadata c_meta, FEModel fem, vector<string> landmarkvec){
			std::vector<double> normal;
			SId flexa, flexb;
			Coord coorda, coordb;
			flexa = conthbm.getLandmarkNodeids(fem, c_meta, landmarkvec.at(0));
			flexb = conthbm.getLandmarkNodeids(fem, c_meta, landmarkvec.at(1));

			flexa = repo.getLandmarks(fem, c_meta, landmarkvec.at(0));
			coorda = fem.get<Node>(*flexa.begin())->get();

			std::cout << std::endl << "flexion axis a " << coorda[0] << " " << coorda[1] << " " << coorda[2];

			flexb = repo.getLandmarks(fem, c_meta, landmarkvec.at(1));
			coordb = fem.get<Node>(*flexb.begin())->get();


			std::cout << std::endl << "flexion axis b " << coordb[0] << " " << coordb[1] << " " << coordb[2];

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
			//			projb = targetlmk.getCoord();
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

	}
}