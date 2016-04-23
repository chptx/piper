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

		void HbmSkeleton::insertHbmSkelHead(string jname){
			Joint* temp = new Joint;
			temp->j_name = jname;
  			head = temp;
		}

		void HbmSkeleton::printHeadSkele(){
			Joint* temp = head;
			cout << endl << endl << temp->j_name << endl;
		}


		void HbmSkeleton::printwhole(Joint* jnt){
			Joint* temp = head;
			while (temp != NULL){
				cout << "list is " << endl;
				cout << temp->j_name << endl;
				temp = temp->right;
			}
		}

		void HbmSkeleton::printtreeparse(hbm::FEModel& c_fem, hbm::Metadata& c_meta){
			Joint* temp = head;
			cout << "list is " << endl;
			std::queue<Joint*> local;
			local.push(head);
			while (local.size() != 0){
				Joint* temp1 = local.front();
				hbm::SId newnode;
				cout << temp1->j_name << endl;
				cout << temp1->brname << endl;
				if (temp1->sp){
					cout << "joint sppline 1st point" << temp1->joint_spline.u0x << "  " << temp1->joint_spline.u0y << "  " << temp1->joint_spline.u0z << endl;
					cout << "joint sppline 2nd point" << temp1->joint_spline.u1x << "  " << temp1->joint_spline.u1y << "  " << temp1->joint_spline.u1z << endl;
					cout << "joint sppline tangent at p0" << temp1->joint_spline.t1x << "  " << temp1->joint_spline.t1y << "  " << temp1->joint_spline.t1z << endl;
					cout << "joint sppline tangent at p1" << temp1->joint_spline.t2x << "  " << temp1->joint_spline.t2y << "  " << temp1->joint_spline.t2z << endl;
					
					cout << temp->joint_spline.point0;
					cout << temp->joint_spline.point1;

					cout << "point0 spline" << endl;

					//ContoursHbmInterface conthbm;
					hbm::SId gnode = conthbm.getLandmarkNodeids(c_fem, c_meta, temp->joint_spline.point0);
					std::set<Id>::iterator it;
					for (it = gnode.begin(); it != gnode.end(); ++it)
					{
						int x = *it;
						Node* iter = c_fem.get<Node>(*it);
						cout << "  " << x << iter->getCoordX() << "  " << iter->getCoordY() << "  " << iter->getCoordZ() << endl;

					}

					cout << "point 1 spline" << endl;

					//ContoursHbmInterface conthbm;
					gnode = conthbm.getLandmarkNodeids(c_fem, c_meta, temp->joint_spline.point1);
					for (it = gnode.begin(); it != gnode.end(); ++it)
					{
						int x = *it;
						Node* iter = c_fem.get<Node>(*it);
						cout << "  " << x << iter->getCoordX() << "  " << iter->getCoordY() << "  " << iter->getCoordZ() << endl;

					}






					EntityJoint as(temp1->entityjointname);
					std::array<bool, 6> mdof = as.getDof();
//					cout << mdof[0,0] << endl;
//					cout << mdof[1] << endl;
//					cout << mdof[2] << endl;
//					cout << mdof[3] << endl;
					cout << "piperid" << as.getEntity1FrameId() << endl;  
					cout << "piperid" << as.getEntity2FrameId() << endl; //0
				}

				cout << temp1->proximal_landmark;


				//ContoursHbmInterface conthbm;
				newnode = conthbm.getLandmarkNodeids(c_fem,c_meta, temp1->proximal_landmark);
				std::set<Id>::iterator it;
				for (it = newnode.begin(); it != newnode.end(); ++it)
				{
					int x = *it; 
					Node* iter = c_fem.get<Node>(*it);
					cout << "  " << x << iter->getCoordX() << "  "  << iter->getCoordY() << "  " << iter->getCoordZ() << endl;

				}
				cout << temp1->distal_landmark;

				std::set<Id>::iterator it2;
				newnode = conthbm.getLandmarkNodeids(c_fem, c_meta, temp1->distal_landmark);
				for (it = newnode.begin(); it != newnode.end(); ++it)
				{
					int x = *it;
					Node* iter = c_fem.get<Node>(*it);
					cout << "  " << x << iter->getCoordX() << "  " << iter->getCoordY() << "  " << iter->getCoordZ() << endl;
				}

				local.pop();
				if (temp1->left != NULL)
					local.push(temp1->left);
				if (temp1->middle != NULL)
					local.push(temp1->middle);
				if (temp1->right != NULL)
					local.push(temp1->right);
					
			}

		}


		void HbmSkeleton::finalprint(){
			Joint* temp = head;
			Joint* temp1;
			Joint* temp2;
			while (temp != NULL){
				cout << "list is " << endl;
				cout << temp->j_name << endl;
				temp = temp->left;
				if (temp->right != NULL){
					temp1 = temp->right;
					while (temp1 != NULL){
						temp1 = temp1->left;
						cout << temp1->j_name;
					}
				}
				if (temp->middle != NULL){
					temp1 = temp->right;
					while (temp1 != NULL){
						temp1 = temp1->left;
						cout << temp1->j_name;
					}
				}
			}

			

		}


	}
}
