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

			void DelaunayPersonalization(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, bool del_map){




				vector<Node*> list_foot_ini;
				list_foot_ini.clear();



				for (auto it = sidnodes->begin(); it != sidnodes->end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}





				/*******************************************Flesh Nodes*************************************************************************/
				std::vector<point> vec_point;
				vec_point.clear();

				if (del_map == true){
					vec_point = dmp.call_delaunay("foot_initial_contours.node", "foot_final_contours.node", list_foot_ini);
				}
				else{
					vec_point = dmp.call_delaunay_2("foot_initial_contours.node", "foot_final_contours.node", list_foot_ini);
				}
				for (int i = 0; i < vec_point.size(); i++){
					Node* p = fem1.get<Node>(vec_point.at(i).point_id);
					double x = vec_point.at(i).p_x;
					double y = vec_point.at(i).p_y;
					double z = vec_point.at(i).p_z;
					p->setCoord(x, y, z);
				}











			}

			void Delaunay_Left_Leg_Repositioning(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, bool del_map){


				/*******************************************Flesh Nodes*************************************************************************/




				std::vector<Node*> Left_dev_lower_leg_ini;
				std::set<Id> Left_dev_lower_leg_ids;
				std::map<Id, ModCoord> modcordin;
				Entity const& entity2 = meta_ent.entity("full_left_leg_flesh");
				std::map<Id, ModCoord> modify_cord;

				std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
				Left_dev_lower_leg_ids = repo.getnodesbypart(entity2, sidnodes_Left_dev_lower_leg, fem);

				for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
				{
					Left_dev_lower_leg_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modify_cord[*it] = modcord;
				}

				*modcords = modify_cord;
				//				meta_ent.modifiedcord = modify_cord;

				/*******************************************Flesh Nodes*************************************************************************/


				std::vector<point> vec_point;
				vec_point.clear();


				if (del_map == true){
					vec_point = dmp.call_delaunay("Left_knee_contour.node", "Left_knee_contour_final_run.node", Left_dev_lower_leg_ini);
				}
				else{
					vec_point = dmp.call_delaunay_2("Left_knee_contour.node", "Left_knee_contour_final_run.node", Left_dev_lower_leg_ini);
				}

				for (int i = 0; i < vec_point.size(); i++){
					Node* p = fem1.get<Node>(vec_point.at(i).point_id);
					double x = vec_point.at(i).p_x;
					double y = vec_point.at(i).p_y;
					double z = vec_point.at(i).p_z;
					p->setCoord(x, y, z);
				}


				std::ofstream tibia("tibia.k");


				tibia << "*NODE";
				for (std::vector<Node*>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
					Node* a = *it;
					tibia << std::endl << std::setw(8) << a->getId() << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
				}
				tibia << std::endl << "*END";
				*sidnodes = Left_dev_lower_leg_ids;
				Left_dev_lower_leg_ini.clear();
				Left_dev_lower_leg_ids.clear();
				sidnodes_Left_dev_lower_leg.clear();
				vec_point.clear();
				tibia.close();
			}

			void Left_Leg_Repositioning(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){



				/*****************************************Step 1***************************************/

				flexion_angle = 58.328 - flexion_angle;
				std::vector<Node> flexion_lknee_nodes;
				std::vector<Node> flexion_lknee_nodes_final;
				std::vector<Node> all_bones_initial;
				std::vector<Node> all_bones_final;
				int size_t;
				int pid;






				/* using metadata */



				//get landmark
				SId nid_content;
				if (meta_ent.hasLandmark("femur_flexion_axis_a"))
				{
					SId idgroupe = meta_ent.landmark("femur_flexion_axis_a").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}
				Coord coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);


				//get landmark
				if (meta_ent.hasLandmark("femur_flexion_axis_b"))
				{
					SId idgroupe = meta_ent.landmark("femur_flexion_axis_b").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_twist_axis_a"))
				{
					SId idgroupe = meta_ent.landmark("femur_twist_axis_a").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_twist_axis_b"))
				{
					SId idgroupe = meta_ent.landmark("femur_twist_axis_b").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("calf_contours_twist_axis_a"))
				{
					SId idgroupe = meta_ent.landmark("calf_contours_twist_axis_a").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("calf_contours_twist_axis_b"))
				{
					SId idgroupe = meta_ent.landmark("calf_contours_twist_axis_b").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_anatomical_axis_a"))
				{
					SId idgroupe = meta_ent.landmark("femur_anatomical_axis_a").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_anatomical_axis_a(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_anatomical_axis_b"))
				{
					SId idgroupe = meta_ent.landmark("femur_anatomical_axis_b").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_anatomical_axis_b(coord[0], coord[1], coord[2]);


				/* using metadata */







				static vectors patella_flexion_axis_a = femur_flexion_axis_a;
				static vectors patella_flexion_axis_b = femur_flexion_axis_b;


















				/***********************************Step 1*******************************************************/
				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/

				size_t = m_hbm_contours->Left_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){

					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Left_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
					}
					//					cur_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					//					m_hbm_contours->Left_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

				}

				/***********************************Step 1*******************************************************/
				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/




				/***********************************Step 2*******************************************************/
				/******************************* Transform the contours (flexion) Thigh Region ********************************************/

				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->Left_Thigh.size();

				for (int j = 0; j<size_t; j++){
					std::vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					m_hbm_contours->Left_Thigh.at(j)->modified_contour_points = cur_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Left_Thigh.at(j)->initial_contour_points.push_back(**it);
					}


				}

				/***********************************Step 2*******************************************************/
				/******************************* Transform the contours (flexion) Thigh Region ********************************************/



				/***********************************Step 3*******************************************************/
				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/

				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 0; j<2; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;
					m_hbm_contours->Left_Knee_lower.at(j)->modified_contour_points = rotated_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);
					}

					cur_contour = repo.rotate_points(cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					m_hbm_contours->Left_Knee_lower.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171



				}

				/***********************************Step 3*******************************************************/
				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/




				/***********************************Step 5*******************************************************/
				/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/

				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 2; j < size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);

					}

					// Flexion the contour
					//					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				}

				/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/
				/***********************************Step 5*******************************************************/

				/***********************************Step 4*******************************************************/
				/******************************* Transform Left Foot Contours **********************************/

				size_t = m_hbm_contours->Left_Foot.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Foot.at(j)->contour_points;
					m_hbm_contours->Left_Foot.at(j)->modified_contour_points = rotated_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Left_Foot.at(j)->initial_contour_points.push_back(**it);
					}


					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Foot.at(j)->final_contour_points.push_back(**it);
					}

					m_hbm_contours->Left_Foot.at(j)->modified_contour_points = rotated_contour;

				}

				/***********************************Step 4*******************************************************/
				/******************************* Transform Left Foot Contours **********************************/


				/************************NewFemurAnatomicalaxis id defined here*******************************************/
				/********************** Flexion, Femur Anatomical and Thigh Contour Twist Axis **************************/
				

				vectors new_femur_anatomical_axis_a;
				vectors new_femur_anatomical_axis_b;

				vectors contours_flexion_axis_a;
				vectors contours_flexion_axis_b;

				vectors thigh_contours_twist_axis_a;
				vectors thigh_contours_twist_axis_b;

				/* new femur anatomical axes */

				double s, f, h;
				// Node a

				Node* tempp = new Node();
				s = femur_anatomical_axis_a.a[0];
				f = femur_anatomical_axis_a.a[1];
				h = femur_anatomical_axis_a.a[2];
				tempp->setCoord(s, f, h);



				tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				tempp = repo.perform_rotation(tempp,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
					femur_twist_axis_a, femur_twist_axis_b);
				new_femur_anatomical_axis_a = vectors(tempp);
				// x: 151.649  y= -175.747

				// Node b
				s = femur_anatomical_axis_b.a[0];
				f = femur_anatomical_axis_b.a[1];
				h = femur_anatomical_axis_b.a[2];
				tempp->setCoord(s, f, h);



				tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				tempp = repo.perform_rotation(tempp,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
					femur_twist_axis_a, femur_twist_axis_b);
				new_femur_anatomical_axis_b = vectors(tempp);

				

				// x: 309.392 , y: -153.612

				/********************** Flexion, Femur Anatomical and Thigh Contour Twist Axis **************************/
				/************************NewFemurAnatomicalaxis id defined here*******************************************/

				/***********************************Step 8*******************************************************/


				// Number of Femur contours involved in contour parallelization
				double num_femur_cont_parallel = 12.0;
				double angle;





				/***********************************Step 12*******************************************************/
				/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/






				// Femur contours parallelization
				size_t = m_hbm_contours->Left_Thigh.size();

				for (int iterContour = size_t - 1; iterContour>size_t - 1 - num_femur_cont_parallel + 2; iterContour--){

					if (flexion_angle < -16.67){ // for flexion 75degrees
						angle = -(flexion_angle) / 3.0*(1.0 - (size_t - 1 + 2 - iterContour) / num_femur_cont_parallel);
					}
					else{
						angle = -(flexion_angle) / 5.0*(1.0 - (size_t - 1 + 2 - iterContour) / num_femur_cont_parallel);
					}


					int pid = m_hbm_contours->Left_Thigh.at(iterContour)->planeid;
					Plane* plane_t = contour_plane_new[pid];
					vector<Node*> plane_temp;
					plane_temp = plane_t->get_3points();
					vectors CC = vectors();
					for (int i = 0; i < plane_temp.size(); i++){
					}
					CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Thigh.at(iterContour)->contour_points = rotated_contour;



				}


				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Thigh.at(j)->contour_points;
					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Thigh.at(j)->final_contour_points.push_back(**it);
					}
				}



				/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/
				/***********************************Step 12*******************************************************/

				/***********************************Step 13*******************************************************/
				/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/


				size_t = m_hbm_contours->Left_Ankle_to_Calf.size();
				for (int iterContour = 0; iterContour<num_femur_cont_parallel - 3; iterContour++){

					angle = flexion_angle / 3.0*(num_femur_cont_parallel - 3 - iterContour) / num_femur_cont_parallel;





					int pid = m_hbm_contours->Left_Ankle_to_Calf.at(iterContour)->planeid;
					Plane* plane_t = contour_plane_new[pid];
					vector<Node*> plane_temp;
					plane_temp = plane_t->get_3points();
					vectors CC = vectors();
					for (int i = 0; i < plane_temp.size(); i++){
					}
					CC = repo.line_plane_intersect(plane_temp, calf_contours_twist_axis_a, calf_contours_twist_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;



				}


				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points;

					cur_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					m_hbm_contours->Left_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {


						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
					}
				}




				/***********************************Step 13*******************************************************/
				/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/

/*				std::ofstream axis_points("axis_points.txt");
				axis_points << m_hbm_contours->Left_Knee_lower[0]->centroid.getCoordX() << "      " << m_hbm_contours->Left_Knee_lower[0]->centroid.getCoordY() << m_hbm_contours->Left_Knee_lower[0]->centroid.getCoordZ() << std::endl;
				axis_points << m_hbm_contours->Left_Knee_lower[1]->centroid.getCoordX() << "      " << m_hbm_contours->Left_Knee_lower[1]->centroid.getCoordY() << m_hbm_contours->Left_Knee_lower[1]->centroid.getCoordZ() << std::endl;
				axis_points << m_hbm_contours->Left_Knee_lower[2]->centroid.getCoordX() << "      " << m_hbm_contours->Left_Knee_lower[2]->centroid.getCoordY() << m_hbm_contours->Left_Knee_lower[2]->centroid.getCoordZ() << std::endl;
				axis_points << m_hbm_contours->Left_Knee_lower[3]->centroid.getCoordX() << "      " << m_hbm_contours->Left_Knee_lower[3]->centroid.getCoordY() << m_hbm_contours->Left_Knee_lower[3]->centroid.getCoordZ() << std::endl;
				axis_points << m_hbm_contours->Left_Knee_lower[4]->centroid.getCoordX() << "      " << m_hbm_contours->Left_Knee_lower[4]->centroid.getCoordY() << m_hbm_contours->Left_Knee_lower[4]->centroid.getCoordZ() << std::endl;
				*/

				// What axis to chooose

	/*			double c1a1x, c1a1y, c1a1z, c2a1x, c2a1y, c2a1z;
				// z axis negative
				// Knee contours parallelization
				Node* Knee_C1_axis_a1 = new Node;
				c1a1x = 393.898;
				c1a1y = -123.776;
				c1a1z = -58.449;//changed
				//point Knee_C1_axis_b1=point(443.282656,-131.509189,-59.60901);
				Knee_C1_axis_a1->setCoord(c1a1x, c1a1y, c1a1z);

				Node* Knee_C2_axis_a1 = new Node;
				c2a1x = 405.114;
				c2a1y = -128.65;
				c2a1z = -55.5105;//changed
				Knee_C2_axis_a1->setCoord(c2a1x, c2a1y, c2a1z);

				//point Knee_C2_axis_b1=point(355.790399,-121.68021,-59.82144);

				*/

				std::vector<Node*> cur_contour, rotated_contour;






				Node* a1 = &m_hbm_contours->Left_Knee_lower[0]->centroid;
				Node* a2 = &m_hbm_contours->Left_Knee_lower[1]->centroid;
				vectors a3 = m_hbm_contours->Left_Knee_lower[2]->centroid;
				vectors a4 = m_hbm_contours->Left_Knee_lower[3]->centroid;
				vectors a5 = m_hbm_contours->Left_Knee_lower[4]->centroid;





				Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				//Knee_C1_axis_a1_transformed = processor.perform_rotation(Knee_C1_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

				contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

				angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

				cur_contour = m_hbm_contours->Left_Knee_lower[0]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Left_Knee_lower[0]->contour_points = rotated_contour;




				Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(a2, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

				contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

				angle = -(flexion_angle - 8) / 2.0;


				cur_contour = m_hbm_contours->Left_Knee_lower[1]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Left_Knee_lower[1]->contour_points = rotated_contour;





				contours_parallel_axis_a = a3;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;





				angle = flexion_angle / 2.0;


				cur_contour = m_hbm_contours->Left_Knee_lower[2]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Left_Knee_lower[2]->contour_points = rotated_contour;




				contours_parallel_axis_a = a4;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

				angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);

				cur_contour = m_hbm_contours->Left_Knee_lower[3]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Left_Knee_lower[3]->contour_points = rotated_contour;


				contours_parallel_axis_a = a5;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

				angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


				cur_contour = m_hbm_contours->Left_Knee_lower[4]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Left_Knee_lower[4]->contour_points = rotated_contour;






				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;

					// Flexion the contour
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
					}

				}





				repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, m_hbm_contours, all_bones_initial);
				repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, m_hbm_contours, all_bones_final);





				/* clearing of all vectors*/


				flexion_lknee_nodes.clear();
				flexion_lknee_nodes_final.clear();
				all_bones_initial.clear();
				all_bones_final.clear();



				/* clearing of all vectors*/

			}

			void Delaunay_Right_Leg_Repositioning(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, bool del_map){


				/*******************************************Flesh Nodes*************************************************************************/




				std::vector<Node*> Left_dev_lower_leg_ini;
				std::set<Id> Left_dev_lower_leg_ids;
				std::map<Id, ModCoord> modcordin;
				std::map<Id, ModCoord> modify_cord;

				std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
				Left_dev_lower_leg_ids = *sidnodes;

				for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
				{
					Left_dev_lower_leg_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modify_cord[*it] = modcord;
				}

				*modcords = modify_cord;
				//				meta_ent.modifiedcord = modify_cord;

				/*******************************************Flesh Nodes*************************************************************************/


				std::vector<point> vec_point;
				vec_point.clear();


				if (del_map == true){
					vec_point = dmp.call_delaunay("Right_knee_contour.node", "Right_knee_contour_final_run.node", Left_dev_lower_leg_ini);
				}
				else{
					vec_point = dmp.call_delaunay_2("Right_knee_contour.node", "Right_knee_contour_final_run.node", Left_dev_lower_leg_ini);
				}

				for (int i = 0; i < vec_point.size(); i++){
					Node* p = fem1.get<Node>(vec_point.at(i).point_id);
					double x = vec_point.at(i).p_x;
					double y = vec_point.at(i).p_y;
					double z = vec_point.at(i).p_z;
					p->setCoord(x, y, z);
				}


				std::ofstream tibia("tibiar.k");


				tibia << "*NODE";
				for (std::vector<Node*>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
					Node* a = *it;
					tibia << std::endl << std::setw(8) << a->getId() << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
				}
				tibia << std::endl << "*END";
				*sidnodes = Left_dev_lower_leg_ids;
				Left_dev_lower_leg_ini.clear();
				Left_dev_lower_leg_ids.clear();
				sidnodes_Left_dev_lower_leg.clear();
				vec_point.clear();
				tibia.close();
			}

			void Right_Leg_Repositioning(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){



				/*****************************************Step 1***************************************/

				flexion_angle = 58.328 - flexion_angle;
				flexion_angle = -flexion_angle;
				std::vector<Node> flexion_lknee_nodes;
				std::vector<Node> flexion_lknee_nodes_final;
				std::vector<Node> all_bones_initial;
				std::vector<Node> all_bones_final;
				int size_t;
				int pid;






				/* using metadata */



				//get landmark
				SId nid_content;
				if (meta_ent.hasLandmark("femur_flexion_axis_a_right"))
				{
					std::cout << "1" << std::endl;
					SId idgroupe = meta_ent.landmark("femur_flexion_axis_a_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}
				Coord coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_flexion_axis_a_right(coord[0], coord[1], coord[2]);


				//get landmark
				if (meta_ent.hasLandmark("femur_flexion_axis_b_right"))
				{
					std::cout << "2" << std::endl;
					SId idgroupe = meta_ent.landmark("femur_flexion_axis_b_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_flexion_axis_b_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_twist_axis_a_right"))
				{
					std::cout << "3" << std::endl;
					SId idgroupe = meta_ent.landmark("femur_twist_axis_a_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_twist_axis_a_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_twist_axis_b_right"))
				{
					std::cout << "4" << std::endl;
					SId idgroupe = meta_ent.landmark("femur_twist_axis_b_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_twist_axis_b_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("calf_contours_twist_axis_a_right"))
				{
					std::cout << "5" << std::endl;
					SId idgroupe = meta_ent.landmark("calf_contours_twist_axis_a_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors calf_contours_twist_axis_a_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("calf_contours_twist_axis_b_right"))
				{
					std::cout << "6" << std::endl;
					SId idgroupe = meta_ent.landmark("calf_contours_twist_axis_b_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors calf_contours_twist_axis_b_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_anatomical_axis_a_right"))
				{
					std::cout << "7" << std::endl;
					SId idgroupe = meta_ent.landmark("femur_anatomical_axis_a_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_anatomical_axis_a_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_anatomical_axis_b_right"))
				{
					std::cout << "8" << std::endl;
					SId idgroupe = meta_ent.landmark("femur_anatomical_axis_b_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_anatomical_axis_b_right(coord[0], coord[1], coord[2]);


				/* using metadata */







				static vectors patella_flexion_axis_a = femur_flexion_axis_a_right;
				static vectors patella_flexion_axis_b = femur_flexion_axis_b_right;








				// Number of Femur contours involved in contour parallelization
				double num_femur_cont_parallel = 12.0;
				double angle;










				/***********************************Step 1*******************************************************/
				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/

				size_t = m_hbm_contours->Right_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){

					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
					}

				}





				/***********************************Step 13*******************************************************/
				/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/


				size_t = m_hbm_contours->Right_Ankle_to_Calf.size();

				for (int iterContour = 0; iterContour<num_femur_cont_parallel - 3; iterContour++){

					angle = flexion_angle / 3.0*(num_femur_cont_parallel - 3 - iterContour) / num_femur_cont_parallel;





					int pid = m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->planeid;
					Plane* plane_t = contour_plane_new[pid];
					vector<Node*> plane_temp;
					plane_temp = plane_t->get_3points();
					vectors CC = vectors();
					for (int i = 0; i < plane_temp.size(); i++){
					}
					CC = repo.line_plane_intersect(plane_temp, calf_contours_twist_axis_a_right, calf_contours_twist_axis_b_right);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b_right - femur_flexion_axis_a_right;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;



				}
				


				size_t = m_hbm_contours->Right_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points;

					cur_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
//					m_hbm_contours->Right_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {


						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Right_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
					}
				}




				/***********************************Step 13*******************************************************/
				/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/





				/***********************************Step 4*******************************************************/
				/******************************* Transform Right Foot Contours **********************************/

				size_t = m_hbm_contours->Right_Foot.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Foot.at(j)->contour_points;
					m_hbm_contours->Right_Foot.at(j)->modified_contour_points = rotated_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Foot.at(j)->initial_contour_points.push_back(**it);
					}


					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Right_Foot.at(j)->final_contour_points.push_back(**it);
					}

					m_hbm_contours->Right_Foot.at(j)->modified_contour_points = rotated_contour;

				}

				/***********************************Step 4*******************************************************/
				/******************************* Transform Right Foot Contours **********************************/









				/***********************************Step 2*******************************************************/
				/******************************* Transform the contours (flexion) Thigh Region ********************************************/

				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->Right_Thigh.size();

				for (int j = 0; j<size_t; j++){
					std::vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					m_hbm_contours->Right_Thigh.at(j)->modified_contour_points = cur_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Thigh.at(j)->initial_contour_points.push_back(**it);
					}


				}

				/***********************************Step 2*******************************************************/
				/******************************* Transform the contours (flexion) Thigh Region ********************************************/








				/***********************************Step 12*******************************************************/
				/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/






				// Femur contours parallelization
				size_t = m_hbm_contours->Right_Thigh.size();

				for (int iterContour = size_t - 1; iterContour>size_t - 1 - num_femur_cont_parallel + 2; iterContour--){

					if (flexion_angle < -16.67){ // for flexion 75degrees
						angle = -(flexion_angle) / 3.0*(1.0 - (size_t - 1 + 2 - iterContour) / num_femur_cont_parallel);
					}
					else{
						angle = -(flexion_angle) / 5.0*(1.0 - (size_t - 1 + 2 - iterContour) / num_femur_cont_parallel);
					}


					int pid = m_hbm_contours->Right_Thigh.at(iterContour)->planeid;
					Plane* plane_t = contour_plane_new[pid];
					vector<Node*> plane_temp;
					plane_temp = plane_t->get_3points();
					vectors CC = vectors();
					for (int i = 0; i < plane_temp.size(); i++){
					}
					CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a_right, femur_anatomical_axis_b_right);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b_right - femur_flexion_axis_a_right;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Right_Thigh.at(iterContour)->contour_points = rotated_contour;



				}


				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Thigh.at(j)->contour_points;
					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Right_Thigh.at(j)->final_contour_points.push_back(**it);
					}
				}



				/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/
				/***********************************Step 12*******************************************************/










				/***********************************Step 3*******************************************************/
				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/

				size_t = m_hbm_contours->Right_Knee_lower.size();

				for (int j = 0; j<2; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;
					m_hbm_contours->Right_Knee_lower.at(j)->modified_contour_points = rotated_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Knee_lower.at(j)->initial_contour_points.push_back(**it);
					}

//					cur_contour = repo.rotate_points(cur_contour, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
//					m_hbm_contours->Right_Knee_lower.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171



				}

				/***********************************Step 3*******************************************************/
				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/




				/***********************************Step 5*******************************************************/
				/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/

				size_t = m_hbm_contours->Right_Knee_lower.size();

				for (int j = 2; j < size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Knee_lower.at(j)->initial_contour_points.push_back(**it);

					}


				}

				/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/
				/***********************************Step 5*******************************************************/













				std::vector<Node*> cur_contour, rotated_contour;






				Node* a1 = &m_hbm_contours->Right_Knee_lower[0]->centroid;
				Node* a2 = &m_hbm_contours->Right_Knee_lower[1]->centroid;
				vectors a3 = m_hbm_contours->Right_Knee_lower[2]->centroid;
				vectors a4 = m_hbm_contours->Right_Knee_lower[3]->centroid;
				vectors a5 = m_hbm_contours->Right_Knee_lower[4]->centroid;


				vectors Knee_C2_axis_a1_transformed = vectors(a2->getCoordX(), a2->getCoordY(), a2->getCoordZ());
				vectors Knee_C1_axis_a1_transformed = vectors(a1->getCoordX(), a1->getCoordY(), a1->getCoordZ());

//				vectors Knee_C1_axis_a1 = point(-393.898, 123.776, 58.449);
				//point Knee_C1_axis_b1=point(443.282656,-131.509189,-59.60901);

//				point Knee_C2_axis_a1 = point(-405.114, 128.65, 55.5105);
				//point Knee_C2_axis_b1=point(355.790399,-121.68021,-59.82144);


//				Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(a1, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
				//Knee_C1_axis_a1_transformed = processor.perform_rotation(Knee_C1_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

				contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

				angle = (-flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

				cur_contour = m_hbm_contours->Right_Knee_lower[0]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[0]->contour_points = rotated_contour;



//				Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(a2, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
				//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

				contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

				angle = (-flexion_angle - 8) / 2.0;


				cur_contour = m_hbm_contours->Right_Knee_lower[1]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[1]->contour_points = rotated_contour;





				contours_parallel_axis_a = a3;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;





				angle = flexion_angle / 2.0;


				cur_contour = m_hbm_contours->Right_Knee_lower[2]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[2]->contour_points = rotated_contour;




				contours_parallel_axis_a = a4;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

				angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);

				cur_contour = m_hbm_contours->Right_Knee_lower[3]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[3]->contour_points = rotated_contour;


				contours_parallel_axis_a = a5;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

				angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


				cur_contour = m_hbm_contours->Right_Knee_lower[4]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[4]->contour_points = rotated_contour;
























				size_t = m_hbm_contours->Right_Knee_lower.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;

					// Flexion the contour
					if (j >= 2){
						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
					}
					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Right_Knee_lower.at(j)->final_contour_points.push_back(**it);
					}

				}











				repo.write_delaunay_input_file_2("Right_knee_contour.k", true, false, m_hbm_contours, all_bones_initial);
				repo.write_delaunay_input_file_2("Right_knee_contour_final_run.k", true, true, m_hbm_contours, all_bones_final);





				/* clearing of all vectors*/

				flexion_lknee_nodes.clear();
				flexion_lknee_nodes_final.clear();
				all_bones_initial.clear();
				all_bones_final.clear();



				/* clearing of all vectors*/

			}


			void Delaunay_Right_Leg_Repositioning_child(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, bool del_map){


				/*******************************************Flesh Nodes*************************************************************************/




				std::vector<Node*> Left_dev_lower_leg_ini;
				std::set<Id> Left_dev_lower_leg_ids;
				std::map<Id, ModCoord> modcordin;
				std::map<Id, ModCoord> modify_cord;

				std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
				Left_dev_lower_leg_ids = *sidnodes;

				for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
				{
					Left_dev_lower_leg_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modify_cord[*it] = modcord;
				}

				*modcords = modify_cord;
				//				meta_ent.modifiedcord = modify_cord;

				/*******************************************Flesh Nodes*************************************************************************/


				std::vector<point> vec_point;
				vec_point.clear();


				if (del_map == true){
					vec_point = dmp.call_delaunay("Right_knee_contour.node", "Right_knee_contour_final_run.node", Left_dev_lower_leg_ini);
				}
				else{
					vec_point = dmp.call_delaunay_2("Right_knee_contour.node", "Right_knee_contour_final_run.node", Left_dev_lower_leg_ini);
				}

				for (int i = 0; i < vec_point.size(); i++){
					Node* p = fem1.get<Node>(vec_point.at(i).point_id);
					double x = vec_point.at(i).p_x;
					double y = vec_point.at(i).p_y;
					double z = vec_point.at(i).p_z;
					p->setCoord(x, y, z);
				}


				std::ofstream tibia("tibiar.k");


				tibia << "*NODE";
				for (std::vector<Node*>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
					Node* a = *it;
					tibia << std::endl << std::setw(8) << a->getId() << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
				}
				tibia << std::endl << "*END";
				*sidnodes = Left_dev_lower_leg_ids;
				Left_dev_lower_leg_ini.clear();
				Left_dev_lower_leg_ids.clear();
				sidnodes_Left_dev_lower_leg.clear();
				vec_point.clear();
				tibia.close();
			}

			void Right_Leg_Repositioning_child(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){



				/*****************************************Step 1***************************************/

				flexion_angle = 58.86 - flexion_angle;
				flexion_angle = -flexion_angle;
				std::vector<Node> flexion_lknee_nodes;
				std::vector<Node> flexion_lknee_nodes_final;
				std::vector<Node> all_bones_initial;
				std::vector<Node> all_bones_final;
				int size_t;
				int pid;






				/* using metadata */



				//get landmark
				SId nid_content;
				if (meta_ent.hasLandmark("femur_flexion_axis_a_right"))
				{
					SId idgroupe = meta_ent.landmark("femur_flexion_axis_a_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();
				}
				Coord coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_flexion_axis_a_right(coord[0], coord[1], coord[2]);


				//get landmark
				if (meta_ent.hasLandmark("femur_flexion_axis_b_right"))
				{
					SId idgroupe = meta_ent.landmark("femur_flexion_axis_b_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_flexion_axis_b_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_twist_axis_a_right"))
				{
					SId idgroupe = meta_ent.landmark("femur_twist_axis_a_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_twist_axis_a_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_twist_axis_b_right"))
				{
					SId idgroupe = meta_ent.landmark("femur_twist_axis_b_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_twist_axis_b_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("calf_contours_twist_axis_a_right"))
				{
					SId idgroupe = meta_ent.landmark("calf_contours_twist_axis_a_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors calf_contours_twist_axis_a_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("calf_contours_twist_axis_b_right"))
				{
					SId idgroupe = meta_ent.landmark("calf_contours_twist_axis_b_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors calf_contours_twist_axis_b_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_anatomical_axis_a_right"))
				{
					SId idgroupe = meta_ent.landmark("femur_anatomical_axis_a_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_anatomical_axis_a_right(coord[0], coord[1], coord[2]);

				//get landmark
				if (meta_ent.hasLandmark("femur_anatomical_axis_b_right"))
				{
					SId idgroupe = meta_ent.landmark("femur_anatomical_axis_b_right").groupNode;
					//meta_ent.landmark("femur_flexion_axis_a").groupNode;
					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
						nid_content = fem.get<GroupNode>(*it)->get();

				}
				coord = fem.get<Node>(*nid_content.begin())->get();
				vectors femur_anatomical_axis_b_right(coord[0], coord[1], coord[2]);


				/* using metadata */







				static vectors patella_flexion_axis_a = femur_flexion_axis_a_right;
				static vectors patella_flexion_axis_b = femur_flexion_axis_b_right;








				// Number of Femur contours involved in contour parallelization
				int num_femur_cont_parallel = m_hbm_contours->Right_Thigh.size() / 2;
				std::cout << num_femur_cont_parallel;
				double angle;










				/***********************************Step 1*******************************************************/
				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/

				size_t = m_hbm_contours->Right_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){

					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
					}

				}





				/***********************************Step 13*******************************************************/
				/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/


/*				size_t = m_hbm_contours->Right_Ankle_to_Calf.size();

				for (int iterContour = 0; iterContour<num_femur_cont_parallel - 3; iterContour++){

					angle = flexion_angle / 3.0*(num_femur_cont_parallel - 3 - iterContour) / num_femur_cont_parallel;





					int pid = m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->planeid;
					Plane* plane_t = contour_plane_new[pid];
					vector<Node*> plane_temp;
					plane_temp = plane_t->get_3points();
					vectors CC = vectors();
					for (int i = 0; i < plane_temp.size(); i++){
					}
					CC = repo.line_plane_intersect(plane_temp, calf_contours_twist_axis_a_right, calf_contours_twist_axis_b_right);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b_right - femur_flexion_axis_a_right;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;



				}
			*/


				size_t = m_hbm_contours->Right_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points;

					cur_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					//					m_hbm_contours->Right_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {


						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Right_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
					}
				}




				/***********************************Step 13*******************************************************/
				/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/





				/***********************************Step 4*******************************************************/
				/******************************* Transform Right Foot Contours **********************************/

				size_t = m_hbm_contours->Right_Foot.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Foot.at(j)->contour_points;
					m_hbm_contours->Right_Foot.at(j)->modified_contour_points = rotated_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Foot.at(j)->initial_contour_points.push_back(**it);
					}


					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Right_Foot.at(j)->final_contour_points.push_back(**it);
					}

					m_hbm_contours->Right_Foot.at(j)->modified_contour_points = rotated_contour;

				}

				/***********************************Step 4*******************************************************/
				/******************************* Transform Right Foot Contours **********************************/









				/***********************************Step 2*******************************************************/
				/******************************* Transform the contours (flexion) Thigh Region ********************************************/

				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->Right_Thigh.size();

				for (int j = 0; j<size_t; j++){
					std::vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					m_hbm_contours->Right_Thigh.at(j)->modified_contour_points = cur_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Thigh.at(j)->initial_contour_points.push_back(**it);
					}


				}

				/***********************************Step 2*******************************************************/
				/******************************* Transform the contours (flexion) Thigh Region ********************************************/








				/***********************************Step 12*******************************************************/
				/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/






				// Femur contours parallelization
/*				size_t = m_hbm_contours->Right_Thigh.size();

				for (int iterContour = size_t - 1; iterContour>size_t - 1 - num_femur_cont_parallel + 2; iterContour--){

					if (flexion_angle < -16.67){ // for flexion 75degrees
						angle = -(flexion_angle) / 3.0*(1.0 - (size_t - 1 + 2 - iterContour) / num_femur_cont_parallel);
					}
					else{
						angle = -(flexion_angle) / 5.0*(1.0 - (size_t - 1 + 2 - iterContour) / num_femur_cont_parallel);
					}


					int pid = m_hbm_contours->Right_Thigh.at(iterContour)->planeid;
					Plane* plane_t = contour_plane_new[pid];
					vector<Node*> plane_temp;
					plane_temp = plane_t->get_3points();
					vectors CC = vectors();
					for (int i = 0; i < plane_temp.size(); i++){
					}
					CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a_right, femur_anatomical_axis_b_right);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b_right - femur_flexion_axis_a_right;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Right_Thigh.at(iterContour)->contour_points = rotated_contour;



				}

*/
				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Thigh.at(j)->contour_points;
					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Right_Thigh.at(j)->final_contour_points.push_back(**it);
					}
				}



				/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/
				/***********************************Step 12*******************************************************/










				/***********************************Step 3*******************************************************/
				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/

				size_t = m_hbm_contours->Right_Knee_lower.size();

				for (int j = 0; j<2; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;
					m_hbm_contours->Right_Knee_lower.at(j)->modified_contour_points = rotated_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Knee_lower.at(j)->initial_contour_points.push_back(**it);
					}

					//					cur_contour = repo.rotate_points(cur_contour, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					//					m_hbm_contours->Right_Knee_lower.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171



				}

				/***********************************Step 3*******************************************************/
				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/




				/***********************************Step 5*******************************************************/
				/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/

				size_t = m_hbm_contours->Right_Knee_lower.size();

				for (int j = 2; j < size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Right_Knee_lower.at(j)->initial_contour_points.push_back(**it);

					}


				}

				/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/
				/***********************************Step 5*******************************************************/













				std::vector<Node*> cur_contour, rotated_contour;






				Node* a1 = &m_hbm_contours->Right_Knee_lower[0]->centroid;
				Node* a2 = &m_hbm_contours->Right_Knee_lower[1]->centroid;
				vectors a3 = m_hbm_contours->Right_Knee_lower[2]->centroid;
				vectors a4 = m_hbm_contours->Right_Knee_lower[3]->centroid;
				vectors a5 = m_hbm_contours->Right_Knee_lower[4]->centroid;


				vectors Knee_C2_axis_a1_transformed = vectors(a2->getCoordX(), a2->getCoordY(), a2->getCoordZ());
				vectors Knee_C1_axis_a1_transformed = vectors(a1->getCoordX(), a1->getCoordY(), a1->getCoordZ());

				//				vectors Knee_C1_axis_a1 = point(-393.898, 123.776, 58.449);
				//point Knee_C1_axis_b1=point(443.282656,-131.509189,-59.60901);

				//				point Knee_C2_axis_a1 = point(-405.114, 128.65, 55.5105);
				//point Knee_C2_axis_b1=point(355.790399,-121.68021,-59.82144);


				//				Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(a1, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
				//Knee_C1_axis_a1_transformed = processor.perform_rotation(Knee_C1_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

				contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

				angle = (-flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

				cur_contour = m_hbm_contours->Right_Knee_lower[0]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[0]->contour_points = rotated_contour;



				//				Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(a2, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
				//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

				contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

				angle = (-flexion_angle - 8) / 2.0;


				cur_contour = m_hbm_contours->Right_Knee_lower[1]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[1]->contour_points = rotated_contour;





				contours_parallel_axis_a = a3;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;





				angle = flexion_angle / 2.0;


				cur_contour = m_hbm_contours->Right_Knee_lower[2]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[2]->contour_points = rotated_contour;




				contours_parallel_axis_a = a4;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

				angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);

				cur_contour = m_hbm_contours->Right_Knee_lower[3]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[3]->contour_points = rotated_contour;


				contours_parallel_axis_a = a5;
				contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

				angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


				cur_contour = m_hbm_contours->Right_Knee_lower[4]->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Knee_lower[4]->contour_points = rotated_contour;
























				size_t = m_hbm_contours->Right_Knee_lower.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;

					// Flexion the contour
					if (j >= 2){
						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
					}
					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Right_Knee_lower.at(j)->final_contour_points.push_back(**it);
					}

				}











				repo.write_delaunay_input_file_2("Right_knee_contour.k", true, false, m_hbm_contours, all_bones_initial);
				repo.write_delaunay_input_file_2("Right_knee_contour_final_run.k", true, true, m_hbm_contours, all_bones_final);





				/* clearing of all vectors*/

				flexion_lknee_nodes.clear();
				flexion_lknee_nodes_final.clear();
				all_bones_initial.clear();
				all_bones_final.clear();



				/* clearing of all vectors*/

			}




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

