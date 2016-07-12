#include "Joint.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

		Joint::Joint() {
			
		}

		Joint::~Joint()
		{
		}

		void Joint::setName(string jtname){
			name = jtname;
		}

		void Joint::setChildBodyRegion(BodyRegion* childbr){
			childbodyregion = childbr;
		}

		void Joint::setParentBodyRegion(BodyRegion* parentbr){
			parentbodyregion = parentbr;
		}

	}
}