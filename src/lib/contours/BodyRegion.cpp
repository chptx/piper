#include "BodyRegion.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

		BodyRegion::BodyRegion() {
		}

		BodyRegion::~BodyRegion()
		{
		}

		void BodyRegion::setName(string bname){
			name = bname;
		}


		void BodyRegion::addChildJoint(Joint* tempj){
			childrenjts.push_back(tempj);
		}




	}
}