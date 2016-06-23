#include "contourCL.h"

using namespace std;
namespace piper {
	namespace hbm {

		ContourCL::ContourCL() {
		}

		ContourCL::~ContourCL()
		{
		}


		void ContourCL::printSkele(){

/*			if (breg == nullptr){
				breg = root;
			}
			
			cout << endl << endl  << breg->name << endl;
			
			for (int i = 0; i < breg->childrenjts.size(); i++){
				ContourCLj* jt = new ContourCLj;
				std::cout << "size" << breg->childrenjts.size() << endl;
				jt = breg->childrenjts.at(i);
				cout << jt->name << endl;
				ContourCLbr* bri = new ContourCLbr();
				bri = jt->childbodyregion;
				printSkele(bri);
			}
	*/
		
			ContourCLbr* temp = root;

			std::queue<ContourCLbr*> local;
			local.push(root);
			while (local.size() != 0){
				ContourCLbr* temp1 = local.front();
				std::cout << endl << temp1->name;
				local.pop();

				for (int i = 0; i < temp1->childrenjts.size(); i++){
					std::cout << temp1->childrenjts.size() << endl;
					std::cout << endl << temp1->childrenjts.at(i)->name << endl;
//					std::cout << endl << temp1->childrenjts.at(i)->childbodyregion->name << endl;
					local.push(temp1->childrenjts.at(i)->childbodyregion);
//					std::cout << temp1->childrenjts.size() << "i" << i <<endl;
				}
			}

		
		}


	}
}