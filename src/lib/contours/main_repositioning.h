#ifndef _MainRepositioning_H
#define _MainRepositioning_H


#include <iostream>
#include <unordered_map>
#include <vector>
#include "hbm/Node.h"
#include "hbm/FEModel.h"
//#include "hbm/vectors.h"
#include "vector_func.h"
//#include "hbm/repositioning.h"
//#include "hbm/repoconst.h"
//#include "hbm/PlanePoint.h"
#include "hbm/Contour.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include "hbm/Plane.h"
#include "hbm/ModCoord.h"
//#include "hbm/delaunnay.h"
#include "delaunnay_func.h"
#include "repo_consts.h"
#include "processing_func.h"

using namespace std;
using namespace piper::hbm;

namespace piper {
	namespace contours {
		class MainRepositioning
		{

		public:

//			repositioning repo;
			DelaunnayFunc dmp;
			ProcessingFunc repo;



			void hello(){
				std::cout << "hello" << std::endl;
			}

			


			void Personalization(set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, contour_detail cont_detail, std::vector<double> gebod_value);

			void DelaunayPersonalization(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, bool del_map);

			void Delaunay_Left_Leg_Repositioning(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, bool del_map);

			void Left_Leg_Repositioning(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords);

			void Delaunay_Right_Leg_Repositioning(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, bool del_map);

			void Right_Leg_Repositioning(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords);


			void Delaunay_Right_Leg_Repositioning_child(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, bool del_map);

			void Right_Leg_Repositioning_child(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords);




			/*
			void OnFlexionLeftHip(double angle, std::vector<Node*> vec_spline_new, set<Id> sidnodes, set<Id> tempselector, FEModel const& fem, FEModel& fem1, std::map<Id, ModCoord>* modcords){

				float ratio = 0;
				Node* mid;              // point on spline 
				Node* diff_mid;         // tangent on that spline




				std::vector<Node> all_nodes_initial;
				std::vector<Node> all_nodes_final;

				double max_y = 0;
				// calculate the max_y
				typedef std::set<Id>::iterator it;
				it iter;
				for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++){
					double cordZ = fem.get<Node>(*iter)->getCoordZ();
					if (sqrt(cordZ*cordZ)>sqrt(max_y*max_y))
						max_y = sqrt(cordZ*cordZ);
				}
				// calculte max_y
				int f = 1, k = 1;  //hip


				std::vector<Node> pleft, pright;


				double totallast = 0, xa, ya, za;

				xa = 68.576805;
				ya = -121.11000;
				za = -113.40199;

				Node* newnode = new Node();
				Id id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				Node legnode = *newnode;
				pleft.push_back(legnode);
				newnode = NULL;
				delete newnode;

				xa = 132.28099;
				ya = -82.867203;
				za = 85.281319;
				newnode = new Node();
				id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pleft.push_back(legnode);
				newnode = NULL;
				delete newnode;

				xa = 113.95000;
				ya = -12.376300;
				za = -45.900688;
				newnode = new Node();
				id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pleft.push_back(legnode);
				newnode = NULL;
				delete newnode;



				xa = 95.561104;
				ya = 31.687700;
				za = -94.370689;
				newnode = new Node();
				id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pright.push_back(legnode);
				newnode = NULL;
				delete newnode;

				xa = 129.58899;
				ya = 95.573700;
				za = 84.057014;
				newnode = new Node();
				id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pright.push_back(legnode);
				newnode = NULL;
				delete newnode;

				xa = 67.230209;
				ya = 159.22900;
				za = -95.372795;
				newnode = new Node();
				id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pright.push_back(legnode);
				newnode = NULL;
				delete newnode;






				// tempselector collection of nodeids
				std::vector<Node*> lselector, rselector;

				std::vector<Node> lbase, rbase;
				int o = 0;
				for (auto it = tempselector.begin(); it != tempselector.end(); it++)
				{
					if (fem1.get<Node>(*it)->getCoordY()<0)
						lselector.push_back(fem1.get<Node>(*it));
					else
						rselector.push_back(fem1.get<Node>(*it));
				}
				for (int k = 0; k < lselector.size(); k++)
				{
					int mylocal = 0;
					for (int j = 0; j < k; j++)
					{
						if (lselector[k]->getId() == lselector[j]->getId())
						{
							mylocal = 1;
							std::cout << "found discrepency \n";
							break;
						}
					}
					if (mylocal == 0)
						all_nodes_initial.push_back(*lselector[k]);
				}
				for (int k = 0; k < rselector.size(); k++)
				{
					int mylocal = 0;
					for (int j = 0; j < k; j++)
					{
						if (rselector[k]->getId() == rselector[j]->getId())
						{
							mylocal = 1;
							std::cout << "found discrepency \n";
							break;
						}
					}
					if (mylocal == 0)
						all_nodes_initial.push_back(*rselector[k]);
				}
				for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
				{
					int mylocal = 0;
					for (int j = 0; j < lselector.size(); j++)
					{
						if (lselector[j]->getId() == fem1.get<Node>(*iter)->getId())
						{
							mylocal = 1;
							std::cout << "Found discrepency\n";
							break;
						}
					}
					for (int j = 0; j < rselector.size(); j++)
					{
						if (rselector[j]->getId() == fem1.get<Node>(*iter)->getId())
						{
							mylocal = 1;
							std::cout << "Found discrepency\n";
							break;
						}
					}


					if (mylocal == 0)
						all_nodes_initial.push_back(*fem1.get<Node>(*iter));
				}

				std::vector<int> maprd, mapld;

				for (auto it = lselector.begin(); it != lselector.end(); it++)
				{
					mapld.push_back(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

				};


				for (auto it = rselector.begin(); it != rselector.end(); it++)
				{
					maprd.push_back(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

				};




				double rmin = 100000000, rmax = -100000, lmin = 100000000, lmax = -100000;
				for (int i = 0; i< rselector.size(); i++)
				{
					if (maprd[i]<rmin) rmin = maprd[i];
					if (maprd[i]>rmax) rmax = maprd[i];
				}
				for (int i = 0; i< lselector.size(); i++)
				{
					if (mapld[i]<lmin) lmin = mapld[i];
					if (mapld[i]>lmax) lmax = mapld[i];
				}

				float final;
				double theta;
				set<Id> sidnodes2 = sidnodes;
				std::cout << "Starting transformations\n";


				double plane_disl = 0;
				double plane_disr = 0;

				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* it = fem1.get<Node>(*iter);
					plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
				}
				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* it = fem1.get<Node>(*iter);
					plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
				}
				set<Id> tempnodes3, tempnodes4;
				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* m = fem1.get<Node>(*iter);
					if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
					{
						tempnodes3.insert(*iter);
					}
				}
				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* m = fem1.get<Node>(*iter);
					if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
					{
						tempnodes4.insert(*iter);
					}
				}
				//std::cout << "Distance computed";
				for (int i = 0; i<lselector.size(); i++)
				{
					double xcord, ycord, zcord;
					double dis = 1000000000;
					for (auto iter = tempnodes3.begin(); iter != tempnodes3.end(); iter++)
					{
						Node* m = fem1.get<Node>(*iter);
						double vx, vy, vz, vx1, vy1, vz1;
						vx = m->getCoordX();
						vy = m->getCoordY();
						vz = m->getCoordZ();
						vx1 = lselector[i]->getCoordX();
						vy1 = lselector[i]->getCoordY();
						vz1 = lselector[i]->getCoordZ();
						if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
							dis = vectors(m).operator-(vectors(vx1, vy1, vz1)).mod();
							xcord = m->getCoordX();
							ycord = m->getCoordY();
							zcord = m->getCoordZ();
						}
					}


					ycord = 0;
					ratio = .00625;


					theta = 500;
					final = 0;
					if (mapld[i] < lmax / 6)
					{
						while (ratio < 1){
							mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
							diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
							float temp = -atan((zcord - mid->getCoordZ()) / (xcord - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
							if ((temp - 1.5708)*(temp - 1.5708) < (theta - 1.5708)*(theta - 1.5708)){
								theta = temp;
								final = ratio;
							}

							ratio = ratio + 0.000625;


						}
						///////////////  done  //////////////////


						lselector[i] = repo.perform_rotation(lselector[i], angle*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
						lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / 185)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));
					}
					else
					{
						lselector[i] = repo.perform_rotation(lselector[i], angle, vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
					}
				}// replaced 185 by max_y
				std::cout << "Left Leg Done \n";

				for (int i = 0; i<rselector.size(); i++)
				{
					double dis = 1000000000000000;
					double xcord, ycord, zcord;
					for (auto iter = tempnodes4.begin(); iter != tempnodes4.end(); iter++)
					{
						Node* n = fem1.get<Node>(*iter);
						double vx, vy, vz, vx1, vy1, vz1;
						vx = n->getCoordX();
						vy = n->getCoordY();
						vz = n->getCoordZ();
						vx1 = rselector[i]->getCoordX();
						vy1 = rselector[i]->getCoordY();
						vz1 = rselector[i]->getCoordZ();

						if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
						{
							dis = vectors(n).operator-(vectors(vx1, vy1, vz1)).mod();
							xcord = n->getCoordX();
							ycord = n->getCoordY();
							zcord = n->getCoordZ();
						}

					}
					ycord = 0;
					ratio = 0;


					theta = 500;
					////////////  adding more //////////////
					final = 0;
					if (maprd[i] < rmax / 6)
					{
						while (ratio < 1){
							mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
							diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
							float temp = -atan((zcord - mid->getCoordZ()) / (xcord - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
							if ((temp - 1.5708)*(temp - 1.5708) < (theta - 1.5708)*(theta - 1.5708)){
								theta = temp;
								final = ratio;
							}

							ratio = ratio + 0.000625;
						}
						////////////  done //////////////



						rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
						rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));
					}
					else
					{
						rselector[i] = repo.perform_rotation(rselector[i], angle / 3, vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
					}
				}// replaced 185 by max_y 
				std::cout << "Right Leg Done \n";


				// hip rotation
				for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++){



					//		ratio=0.000625;
					/////////////// Adding more ///////////////
					theta = 500;
					final = 0;
					ratio = 0.000625;
					while (ratio<1){
						mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
						diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
						float temp = -atan((fem1.get<Node>(*iter)->getCoordZ() - mid->getCoordZ()) / (fem1.get<Node>(*iter)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
						if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
							theta = temp;
							final = ratio;
						}

						ratio = ratio + 0.000625;
					}



					/////// Done ///////////////



					Node* a = fem1.get<Node>(*iter);

					int flaggy = 0;
					for (int m = 0; m<rselector.size(); m++)
					{
						if (rselector[m]->getId() == a->getId())
						{
							flaggy = 1;
							break;
						}
					}

					for (int m = 0; m<lselector.size(); m++)
					{
						if (lselector[m]->getId() == a->getId())
						{
							flaggy = 1;
							break;
						}
					}
					if (flaggy == 0)
					{
						if (fem1.get<Node>(*iter)->getCoordY()>0){
							a = repo.perform_rotation(a, (angle)*final / 3, vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));


							a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));

						}
						else{
							a = repo.perform_rotation(a, (angle)*final, vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
							a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));
						}
					}


					f++;
					k++;

				}
				for (int k = 0; k < lselector.size(); k++)
				{
					all_nodes_final.push_back(*lselector[k]);
				}
				for (int k = 0; k < rselector.size(); k++)
				{
					all_nodes_final.push_back(*rselector[k]);
				}
				for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
				{
					all_nodes_final.push_back(*fem1.get<Node>(*iter));
				}


				//				sort(all_nodes_initial.begin(), all_nodes_initial.end());
				//				all_nodes_initial.erase(unique(all_nodes_initial.begin(), all_nodes_initial.end()), all_nodes_initial.end());

				//				sort(all_nodes_initial.begin(), all_nodes_initial.end());
				//				all_nodes_initial.erase(unique(all_nodes_initial.begin(), all_nodes_initial.end()), all_nodes_initial.end());



//				repo.write_delaunay_input_file("Hip_leg_contour.k", true, all_nodes_initial);
//				repo.write_delaunay_input_file_hip("Hip_leg_contour_final_run.k", true, all_nodes_final);


			}
			*/
			/*
			void OnFlexionLeftHipRight(double angle, std::vector<Node*> vec_spline_new, set<Id> sidnodes, set<Id> tempselector, FEModel const& fem, FEModel& fem1, std::map<Id, ModCoord>* modcords, Metadata& meta_ent){

				float ratio = 0;
				Node* mid;              // point on spline 
				Node* diff_mid;         // tangent on that spline


				double max_y = 0;
				// calculate the max_y
				typedef std::set<Id>::iterator it;
				it iter;
				for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++){
					double cordZ = fem.get<Node>(*iter)->getCoordZ();
					if (sqrt(cordZ*cordZ)>sqrt(max_y*max_y))
						max_y = sqrt(cordZ*cordZ);
				}
				// calculte max_y
				int f = 1, k = 1;  //hip


				std::vector<Node> pleft, pright;





				//get landmark
				SId nid_content;
				if (meta_ent.hasLandmark("lhip_thigh_inter_a"))
				{
					SId idgroupe = meta_ent.landmark("lhip_thigh_inter_a").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}

				Node* a = new Node();
				a = fem1.get<Node>(*nid_content.begin());
				Node legnode = *a;
				pleft.push_back(legnode);
				//				std::cout << "x:" << a->getCoordX() << "  y:" << a->getCoordY() << "  z:" << a->getCoordZ() << std::endl;
				a = NULL;
				delete a;


				//get landmark
				nid_content;
				if (meta_ent.hasLandmark("lhip_thigh_inter_b"))
				{
					SId idgroupe = meta_ent.landmark("lhip_thigh_inter_b").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}

				//				Node* a = new Node();
				a = fem1.get<Node>(*nid_content.begin());
				legnode = *a;
				pleft.push_back(legnode);
				//				std::cout << "x:" << a->getCoordX() << "  y:" << a->getCoordY() << "  z:" << a->getCoordZ() << std::endl;
				a = NULL;
				delete a;

				//get landmark
				nid_content;
				if (meta_ent.hasLandmark("lhip_thigh_inter_c"))
				{
					SId idgroupe = meta_ent.landmark("lhip_thigh_inter_c").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}

				//				Node* a = new Node();
				a = fem1.get<Node>(*nid_content.begin());
				legnode = *a;
				pleft.push_back(legnode);
				//				std::cout << "x:" << a->getCoordX() << "  y:" << a->getCoordY() << "  z:" << a->getCoordZ() << std::endl;
				a = NULL;
				delete a;

				//get landmark
				nid_content;
				if (meta_ent.hasLandmark("rhip_thigh_inter_a"))
				{
					SId idgroupe = meta_ent.landmark("rhip_thigh_inter_a").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}

				//				Node* a = new Node();
				a = fem1.get<Node>(*nid_content.begin());
				legnode = *a;
				pright.push_back(legnode);
				//				std::cout << "x:" << a->getCoordX() << "  y:" << a->getCoordY() << "  z:" << a->getCoordZ() << std::endl;
				a = NULL;
				delete a;

				//get landmark
				nid_content;
				if (meta_ent.hasLandmark("rhip_thigh_inter_b"))
				{
					SId idgroupe = meta_ent.landmark("rhip_thigh_inter_b").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}

				//				Node* a = new Node();
				a = fem1.get<Node>(*nid_content.begin());
				legnode = *a;
				pright.push_back(legnode);
				//				std::cout << "x:" << a->getCoordX() << "  y:" << a->getCoordY() << "  z:" << a->getCoordZ() << std::endl;
				a = NULL;
				delete a;

				//get landmark
				nid_content;
				if (meta_ent.hasLandmark("rhip_thigh_inter_c"))
				{
					SId idgroupe = meta_ent.landmark("rhip_thigh_inter_c").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}

				//				Node* a = new Node();
				a = fem1.get<Node>(*nid_content.begin());
				legnode = *a;
				pright.push_back(legnode);
				//				std::cout << "x:" << a->getCoordX() << "  y:" << a->getCoordY() << "  z:" << a->getCoordZ() << std::endl;
				a = NULL;
				delete a;

				double totallast = 0, xa, ya, za;






				// tempselector collection of nodeids
				std::vector<Node*> lselector, rselector;

				std::vector<Node> lbase, rbase;
				int o = 0;
				for (auto it = tempselector.begin(); it != tempselector.end(); it++)
				{
					if (fem1.get<Node>(*it)->getCoordY()<0)
						lselector.push_back(fem1.get<Node>(*it));
					else
						rselector.push_back(fem1.get<Node>(*it));
				}




				std::vector<int> maprd, mapld;

				for (auto it = lselector.begin(); it != lselector.end(); it++)
				{
					mapld.push_back(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

				};


				for (auto it = rselector.begin(); it != rselector.end(); it++)
				{
					maprd.push_back(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

				};




				double rmin = 100000000, rmax = -100000, lmin = 100000000, lmax = -100000;
				for (int i = 0; i< rselector.size(); i++)
				{
					if (maprd[i]<rmin) rmin = maprd[i];
					if (maprd[i]>rmax) rmax = maprd[i];
				}
				for (int i = 0; i< lselector.size(); i++)
				{
					if (mapld[i]<lmin) lmin = mapld[i];
					if (mapld[i]>lmax) lmax = mapld[i];
				}

				float final;
				double theta;
				set<Id> sidnodes2 = sidnodes;


				double plane_disl = 0;
				double plane_disr = 0;

				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* it = fem1.get<Node>(*iter);
					plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
				}
				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* it = fem1.get<Node>(*iter);
					plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
				}
				set<Id> tempnodes3, tempnodes4;
				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* m = fem1.get<Node>(*iter);
					if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
					{
						tempnodes3.insert(*iter);
					}
				}
				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* m = fem1.get<Node>(*iter);
					if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
					{
						tempnodes4.insert(*iter);
					}
				}
				for (int i = 0; i<lselector.size(); i++)
				{
					double xcord, ycord, zcord;
					double dis = 1000000000;
					for (auto iter = tempnodes3.begin(); iter != tempnodes3.end(); iter++)
					{
						Node* m = fem1.get<Node>(*iter);
						double vx, vy, vz, vx1, vy1, vz1;
						vx = m->getCoordX();
						vy = m->getCoordY();
						vz = m->getCoordZ();
						vx1 = lselector[i]->getCoordX();
						vy1 = lselector[i]->getCoordY();
						vz1 = lselector[i]->getCoordZ();
						if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
							dis = vectors(m).operator-(vectors(vx1, vy1, vz1)).mod();
							xcord = m->getCoordX();
							ycord = m->getCoordY();
							zcord = m->getCoordZ();
						}
					}


					ycord = 0;
					ratio = .00625;


					theta = 500;
					final = 0;
					if (mapld[i] < lmax / 6)
					{
						while (ratio < 1){
							mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
							diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
							float temp = -atan((zcord - mid->getCoordZ()) / (xcord - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
							if ((temp - 1.5708)*(temp - 1.5708) < (theta - 1.5708)*(theta - 1.5708)){
								theta = temp;
								final = ratio;
							}

							ratio = ratio + 0.000625;


						}
						///////////////  done  //////////////////


						lselector[i] = repo.perform_rotation(lselector[i], angle*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
						lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / 185)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));
					}
					else
					{
						lselector[i] = repo.perform_rotation(lselector[i], angle, vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
					}
				}// replaced 185 by max_y

				for (int i = 0; i<rselector.size(); i++)
				{
					double dis = 1000000000000000;
					double xcord, ycord, zcord;
					for (auto iter = tempnodes4.begin(); iter != tempnodes4.end(); iter++)
					{
						Node* n = fem1.get<Node>(*iter);
						double vx, vy, vz, vx1, vy1, vz1;
						vx = n->getCoordX();
						vy = n->getCoordY();
						vz = n->getCoordZ();
						vx1 = rselector[i]->getCoordX();
						vy1 = rselector[i]->getCoordY();
						vz1 = rselector[i]->getCoordZ();

						if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
						{
							dis = vectors(n).operator-(vectors(vx1, vy1, vz1)).mod();
							xcord = n->getCoordX();
							ycord = n->getCoordY();
							zcord = n->getCoordZ();
						}

					}
					ycord = 0;
					ratio = 0;


					theta = 500;
					////////////  adding more //////////////
					final = 0;
					if (maprd[i] < rmax / 6)
					{
						while (ratio < 1){
							mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
							diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
							float temp = -atan((zcord - mid->getCoordZ()) / (xcord - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
							if ((temp - 1.5708)*(temp - 1.5708) < (theta - 1.5708)*(theta - 1.5708)){
								theta = temp;
								final = ratio;
							}

							ratio = ratio + 0.000625;
						}
						////////////  done //////////////



						rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
						rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));
					}
					else
					{
						rselector[i] = repo.perform_rotation(rselector[i], angle / 3, vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
					}
				}// replaced 185 by max_y 
				// hip rotation
				for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++){



					//		ratio=0.000625;
					/////////////// Adding more ///////////////
					theta = 500;
					final = 0;
					ratio = 0.000625;
					while (ratio<1){
						mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
						diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
						float temp = -atan((fem1.get<Node>(*iter)->getCoordZ() - mid->getCoordZ()) / (fem1.get<Node>(*iter)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
						if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
							theta = temp;
							final = ratio;
						}

						ratio = ratio + 0.000625;
					}



					/////// Done ///////////////



					Node* a = fem1.get<Node>(*iter);

					int flaggy = 0;
					for (int m = 0; m<rselector.size(); m++)
					{
						if (rselector[m]->getId() == a->getId())
						{
							flaggy = 1;
							break;
						}
					}

					for (int m = 0; m<lselector.size(); m++)
					{
						if (lselector[m]->getId() == a->getId())
						{
							flaggy = 1;
							break;
						}
					}
					if (flaggy == 0)
					{
						if (fem1.get<Node>(*iter)->getCoordY()>0){
							a = repo.perform_rotation(a, (angle)*final / 3, vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));


							a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));

						}
						else{
							a = repo.perform_rotation(a, (angle)*final, vectors(25.86021, 87.9648, -23.32712), vectors(25.8602, -87.9648, -23.32712));
							a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));
						}
					}


					f++;
					k++;

				}


			}
			*/

			void Left_Hip_Repositioning(double angle, std::vector<Node*> vec_spline_new, set<Id> sidnodes, set<Id> tempselector, FEModel const& fem, FEModel& fem1, std::map<Id, ModCoord>* modcords, Metadata& meta_ent){

				float ratio = 0;
				Node* mid;              // point on spline 
				Node* diff_mid;         // tangent on that spline
				std::vector<Node*> lselector, rselector;


				double max_y = 0;
				// calculate the max_y
				typedef std::set<Id>::iterator it;
				it iter;
				for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++){
					double cordZ = fem.get<Node>(*iter)->getCoordZ();
					if (sqrt(cordZ*cordZ)>sqrt(max_y*max_y))
						max_y = sqrt(cordZ*cordZ);
				}
				// calculte max_y
				int f = 1, k = 1;  //hip


				std::vector<Node> pleft, pright;



				//get landmark
				SId nid_content;
				double totallast = 0, xa, ya, za;







				//get landmark
				nid_content;
				if (meta_ent.hasLandmark("flexion_axis_hip_a"))
				{
					SId idgroupe = meta_ent.landmark("flexion_axis_hip_a").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}
				Coord coord = fem.get<Node>(*nid_content.begin())->get();
				vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


				//get landmark
				if (meta_ent.hasLandmark("flexion_axis_hip_b"))
				{
					SId idgroupe = meta_ent.landmark("flexion_axis_hip_b").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);










/*				xa = 68.576805;
				ya = -121.11000;
				za = -113.40199;

				Node* newnode = new Node();
				Id id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				Node legnode = *newnode;
				pleft.push_back(legnode);
				newnode = NULL;
				delete newnode;
				*/
/*				xa = 132.28099;
				ya = -82.867203;
				za = 85.281319;
				Node* newnode = new Node();
				Id id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pleft.push_back(legnode);
				newnode = NULL;
				delete newnode;

				xa = 113.95000;
				ya = -12.376300;
				za = -45.900688;
				newnode = new Node();
				id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pleft.push_back(legnode);
				newnode = NULL;
				delete newnode;



				xa = 95.561104;
				ya = 31.687700;
				za = -94.370689;
				newnode = new Node();
				id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pright.push_back(legnode);
				newnode = NULL;
				delete newnode;

				xa = 129.58899;
				ya = 95.573700;
				za = 84.057014;
				newnode = new Node();
				id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pright.push_back(legnode);
				newnode = NULL;
				delete newnode;

				xa = 67.230209;
				ya = 159.22900;
				za = -95.372795;
				newnode = new Node();
				id = newnode->getId(); //piper id attributed to the new node
				newnode->setCoord(xa, ya, za);
				legnode = *newnode;
				pright.push_back(legnode);
				newnode = NULL;
				delete newnode;
*/




				// tempselector collection of nodeids

				std::vector<Node> lbase, rbase;
				int o = 0;
				for (auto it = tempselector.begin(); it != tempselector.end(); it++)
				{
					if (fem1.get<Node>(*it)->getCoordY()<0)
						lselector.push_back(fem1.get<Node>(*it));
					else
						rselector.push_back(fem1.get<Node>(*it));
				}

				//////////////////////////////////////////////   added ////////////////////////////////////////
				for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
				{
					Node* a = fem1.get<Node>(*iter);
					int leftcount = 0;
					int rightcount = 0;
					for (int m = 0; m<rselector.size(); m++)
					{
						if (rightcount<3)
						{

							if (rselector[m]->getId() == a->getId())
							{
								rightcount++;
								Node* newnode = new Node();
								Id id = newnode->getId(); //piper id attributed to the new node
								newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
								pright.push_back(*newnode);
								newnode = NULL;
								delete newnode;
							}
						}
					}
					for (int m = 0; m<lselector.size(); m++)
					{
						if (leftcount<3)
						{

							if (lselector[m]->getId() == a->getId())
							{
								leftcount++;
								Node* newnode = new Node();
								Id id = newnode->getId(); //piper id attributed to the new node
								newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
								pleft.push_back(*newnode);
								newnode = NULL;
								delete newnode;
							}
						}
					}

				}

				//////////////////////////////////////////////   added ////////////////////////////////////////







				std::vector<int> maprd, mapld;

				for (auto it = lselector.begin(); it != lselector.end(); it++)
				{
					mapld.push_back(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

				};

				for (auto it = rselector.begin(); it != rselector.end(); it++)
				{
					maprd.push_back(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

				};



				double rmin = 100000000, rmax = -100000, lmin = 100000000, lmax = -100000;
				for (int i = 0; i< rselector.size(); i++)
				{
					if (maprd[i]<rmin) rmin = maprd[i];
					if (maprd[i]>rmax) rmax = maprd[i];
				}
				for (int i = 0; i< lselector.size(); i++)
				{
					if (mapld[i]<lmin) lmin = mapld[i];
					if (mapld[i]>lmax) lmax = mapld[i];
				}

				float final;
				double theta;
				set<Id> sidnodes2 = sidnodes;


				double plane_disl = 0;
				double plane_disr = 0;

				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* it = fem1.get<Node>(*iter);
					plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
				}
				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* it = fem1.get<Node>(*iter);
					plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
				}
				set<Id> tempnodes3, tempnodes4;
				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* m = fem1.get<Node>(*iter);
					if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
					{
						tempnodes3.insert(*iter);
					}
				}
				for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
				{
					Node* m = fem1.get<Node>(*iter);
					if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
					{
						tempnodes4.insert(*iter);
					}
				}
				for (int i = 0; i<lselector.size(); i++)
				{
					double xcord, ycord, zcord;
					double dis = 1000000000;
					for (auto iter = tempnodes3.begin(); iter != tempnodes3.end(); iter++)
					{
						Node* m = fem1.get<Node>(*iter);
						double vx, vy, vz, vx1, vy1, vz1;
						vx = m->getCoordX();
						vy = m->getCoordY();
						vz = m->getCoordZ();
						vx1 = lselector[i]->getCoordX();
						vy1 = lselector[i]->getCoordY();
						vz1 = lselector[i]->getCoordZ();
						if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
							dis = vectors(m).operator-(vectors(vx1, vy1, vz1)).mod();
							xcord = m->getCoordX();
							ycord = m->getCoordY();
							zcord = m->getCoordZ();
						}
					}


					ycord = 0;
					ratio = .00625;


					theta = 500;
					final = 0;
					if (mapld[i] < lmax / 6)
					{
						while (ratio < 1){
							mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
							diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
							float temp = -atan((zcord - mid->getCoordZ()) / (xcord - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
							if ((temp - 1.5708)*(temp - 1.5708) < (theta - 1.5708)*(theta - 1.5708)){
								theta = temp;
								final = ratio;
							}

							ratio = ratio + 0.000625;


						}
						///////////////  done  //////////////////


						lselector[i] = repo.perform_rotation(lselector[i], angle*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_a, flexion_axis_hip_b);
						lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / 185)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));
					}
					else
					{
						lselector[i] = repo.perform_rotation(lselector[i], angle, flexion_axis_hip_a, flexion_axis_hip_b);
					}
				}// replaced 185 by max_y

				for (int i = 0; i<rselector.size(); i++)
				{
					double dis = 1000000000000000;
					double xcord, ycord, zcord;
					for (auto iter = tempnodes4.begin(); iter != tempnodes4.end(); iter++)
					{
						Node* n = fem1.get<Node>(*iter);
						double vx, vy, vz, vx1, vy1, vz1;
						vx = n->getCoordX();
						vy = n->getCoordY();
						vz = n->getCoordZ();
						vx1 = rselector[i]->getCoordX();
						vy1 = rselector[i]->getCoordY();
						vz1 = rselector[i]->getCoordZ();

						if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
						{
							dis = vectors(n).operator-(vectors(vx1, vy1, vz1)).mod();
							xcord = n->getCoordX();
							ycord = n->getCoordY();
							zcord = n->getCoordZ();
						}

					}
					ycord = 0;
					ratio = 0;


					theta = 500;
					////////////  adding more //////////////
					final = 0;
					if (maprd[i] < rmax / 6)
					{
						while (ratio < 1){
							mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
							diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
							float temp = -atan((zcord - mid->getCoordZ()) / (xcord - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
							if ((temp - 1.5708)*(temp - 1.5708) < (theta - 1.5708)*(theta - 1.5708)){
								theta = temp;
								final = ratio;
							}

							ratio = ratio + 0.000625;
						}
						////////////  done //////////////



						rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, flexion_axis_hip_b);
						rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));
					}
					else
					{
						rselector[i] = repo.perform_rotation(rselector[i], angle / 3, flexion_axis_hip_a, flexion_axis_hip_b);
					}
				}// replaced 185 by max_y 
				// hip rotation
				for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++){



					//		ratio=0.000625;
					/////////////// Adding more ///////////////
					theta = 500;
					final = 0;
					ratio = 0.000625;
					while (ratio<1){
						mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
						diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
						float temp = -atan((fem1.get<Node>(*iter)->getCoordZ() - mid->getCoordZ()) / (fem1.get<Node>(*iter)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
						if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
							theta = temp;
							final = ratio;
						}

						ratio = ratio + 0.000625;
					}



					/////// Done ///////////////



					Node* a = fem1.get<Node>(*iter);

					int flaggy = 0;
					for (int m = 0; m<rselector.size(); m++)
					{
						if (rselector[m]->getId() == a->getId())
						{
							flaggy = 1;
							break;
						}
					}

					for (int m = 0; m<lselector.size(); m++)
					{
						if (lselector[m]->getId() == a->getId())
						{
							flaggy = 1;
							break;
						}
					}
					if (flaggy == 0)
					{
						if (fem1.get<Node>(*iter)->getCoordY()>0){
							a = repo.perform_rotation(a, (angle)*final / 3, flexion_axis_hip_a, flexion_axis_hip_b);


							a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);

						}
						else{
							a = repo.perform_rotation(a, (angle)*final, flexion_axis_hip_a, flexion_axis_hip_b);
							a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);
						}
					}


					f++;
					k++;

				}


			}
		};


	}

}
#endif

