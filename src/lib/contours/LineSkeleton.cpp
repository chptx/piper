#include "LineSkeleton.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

		LineSkeleton::LineSkeleton() {
		}

		LineSkeleton::~LineSkeleton()
		{
		}


		void LineSkeleton::printSkele(BodyRegion* breg){

			if (breg == nullptr){
				breg = root;
			}
			else{
				breg = breg;
			}

			

			cout << endl << breg->name << endl;
			for (int i = 0; i < breg->childrenjts.size(); i++){
				Joint* jt = new Joint;
				jt = breg->childrenjts.at(i);
				cout << jt->name << endl;
				BodyRegion* bri = new BodyRegion();
				bri = jt->childbodyregion;
				printSkele(bri);
			}
		}


	}
}
