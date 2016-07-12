#include "contourCLj.h"

using namespace std;
namespace piper {
	namespace hbm {

		ContourCLj::ContourCLj() {
			
		}

		ContourCLj::~ContourCLj()
		{
		}

		void ContourCLj::setName(string jtname){
			name = jtname;
		}

		void ContourCLj::setChildBodyRegion(ContourCLbr* childbr){
			childbodyregion = childbr;
		}

		void ContourCLj::setParentBodyRegion(ContourCLbr* parentbr){
			parentbodyregion = parentbr;
		}

	}
}