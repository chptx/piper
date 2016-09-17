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



	}
}