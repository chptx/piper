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





	}
}