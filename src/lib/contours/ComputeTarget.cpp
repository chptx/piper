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
			flexa = conthbm.getLandmarkNodeids(fem, c_meta, landmarkvec.at(0));
			flexb = conthbm.getLandmarkNodeids(fem, c_meta, landmarkvec.at(1));

			flexa = repo.getLandmarks(fem, c_meta, landmarkvec.at(0));
			coorda = fem.get<Node>(*flexa.begin())->get();

			std::cout << std::endl << "flexion axis a " << coorda[0] << " " << coorda[1] << " " << coorda[2];

			flexb = repo.getLandmarks(fem, c_meta, landmarkvec.at(1));
			coordb = fem.get<Node>(*flexb.begin())->get();

			std::cout << std::endl << "flexion axis b " << coordb[0] << " " << coordb[1] << " " << coordb[2];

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

		vector<hbm::Coord> ComputeTarget::projPointsOnPlane(Coord jointcenter, vector<string> flexionaxes, hbm::Metadata c_meta, FEModel c_fem){
			std::vector<double> normal;
			std::vector<double> pointonplane;
			std::vector<Coord> projpointsonplane;
			pointonplane.push_back(jointcenter[0]);
			pointonplane.push_back(jointcenter[1]);
			pointonplane.push_back(jointcenter[2]);
			Coord proja, projb;
			normal = computeNormalFromLandmarks(c_meta, c_fem, flexionaxes);
			proja = conthbm.landmarkProjectionOnPlane(flexionaxes.at(0), c_fem, c_meta, normal, pointonplane);
			projb = conthbm.landmarkProjectionOnPlane(flexionaxes.at(1), c_fem, c_meta, normal, pointonplane);
			projpointsonplane.push_back(jointcenter);
			projpointsonplane.push_back(proja);
			projpointsonplane.push_back(projb);
			return projpointsonplane;
		}


	}
}