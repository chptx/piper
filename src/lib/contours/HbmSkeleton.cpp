#include "HbmSkeleton.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

		HbmSkeleton::HbmSkeleton() {
		}

		HbmSkeleton::~HbmSkeleton()
		{
		}

		void HbmSkeleton::insertskeleton(string jointname){
			Joint* temp;
			temp->j_name = jointname;
			if (head != NULL) temp->children = head;
			head = temp;
		}

		void HbmSkeleton::printSkeleton(){
			Joint* temp = head;
			cout << "list is: ";
			while (temp != NULL){
				cout << temp->j_name << endl;
				temp = temp->children;
			}
		}



	}
}