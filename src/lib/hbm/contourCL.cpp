#include "contourCL.h"

using namespace std;
namespace piper {
	namespace hbm {

		ContourCL::ContourCL() {
		}

		ContourCL::~ContourCL()
		{
		}


		void ContourCL::printSkele(ContourCLbr* breg){

			if (breg == nullptr){
				breg = root;
			}
			else{
				breg = breg;
			}
			cout << endl << breg->name << endl;
			for (int i = 0; i < breg->childrenjts.size(); i++){
				ContourCLj* jt = new ContourCLj;
				jt = breg->childrenjts.at(i);
				cout << jt->name << endl;
				ContourCLbr* bri = new ContourCLbr();
				bri = jt->childbodyregion;
				printSkele(bri);
			}
		}


	}
}