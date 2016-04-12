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

		void HbmSkeleton::insertjoint(string nodename){
			Joint* temp;
			temp->j_name = nodename;
			if (head != NULL) temp->child_body_region = headd;
			head = temp;
		}

		void HbmSkeleton::insertbodyregion(string nodename){
			BodyRegion* temp;
			temp->b_name = nodename;

		}

		void HbmSkeleton::insertFirstNode(std::string nodename){
			BodyRegion* temp;
			temp->b_name = nodename;
			root = temp;
		}

		void HbmSkeleton::printnode(){
			BodyRegion* temp = root;
			Joint* tempo;
			cout << "list is " << endl;
			while (tempo != NULL){
				cout << temp->b_name;
				tempo = temp->child;
			}
		}

	}
}