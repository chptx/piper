#include "contourCLbr.h"

using namespace std;
namespace piper {
	namespace hbm {

		contourCLbr::contourCLbr() {
		}

		contourCLbr::~contourCLbr()
		{
		}

		void contourCLbr::setName(string bname){
			name = bname;
		}

		void contourCLbr::setBodyRegionLandmarks(vector<std::string> brlandmarks){
			for (vector<string>::iterator it = brlandmarks.begin(); it != brlandmarks.end(); ++it){
				cplandmarks.push_back(*it);
			}
		}

//		void BodyRegion::addChildJoint(Joint* tempj){
//			childrenjts.push_back(tempj);
//		}




	}
}