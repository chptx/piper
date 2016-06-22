#include "contourCLbr.h"

using namespace std;
namespace piper {
	namespace hbm {

		ContourCLbr::ContourCLbr() {
		}

		ContourCLbr::~ContourCLbr()
		{
		}

		void ContourCLbr::setName(string bname){
			name = bname;
		}

		void ContourCLbr::setBodyRegionLandmarks(vector<std::string> brlandmarks){
			for (vector<string>::iterator it = brlandmarks.begin(); it != brlandmarks.end(); ++it){
				cplandmarks.push_back(*it);
			}
		}

		void ContourCLbr::addChildJoint(ContourCLj* tempj){
			childrenjts.push_back(tempj);
		}




	}
}