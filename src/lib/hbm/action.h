#ifndef PIPER_HBM_action_H
#define PIPER_HBM_action_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include <iostream>
#include <unordered_map>
#include <vector>
#include "Node.h"
#include "FEModel.h"
#include "vectors.h"
#include "repositioning.h"
#include "repoconst.h"
#include "Plane.h"
#include "PlanePoint.h"
#include "Contour.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include "Plane.h"
#include "ModCoord.h"

using namespace std;


namespace piper {
	namespace hbm {

	class action
		{

		public:
			repositioning repo;

			void OnFlexionLeftKneeMy(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){



				std::map<Id, ModCoord> modifiedcord;
				int pid;
				/**
				* @desc To see whether to transform femur or not will be used below in if statement
				*/
				bool transform_femur = false;
				transform_femur = true;

				/** @desc Twisting of patella
				*	vector of pointer to the patella nodes , initial and final
				*/
				vector<Node*> list_patella_ini, list_patella_final;
				list_patella_ini.clear(); list_patella_final.clear();
				set<Id> list_patella_ini_ids, list_patella_final_ids;

				/**
				* @desc Twisting angle for patella
				*
				*
				*/
				double twist_angle;                                                                   // find out what the parameters of the function are and where they are defined; this function would take two arrays
				/**
				* @desc Return an interpolated value for a given parameter
				* @param array[7]
				* @param array[7]
				* @paramint size 7;
				* @paramangle(degree)
				*/
				twist_angle = repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle); // Returns a twist angle an interpolated value
				if (transform_femur){
				}


				/*********************** Rotate Patella ***************************/


				/**
				* @desc get the reference to an entity in fem
				* @param string
				*/
				Entity const& entity1 = meta_ent.entity("Left_patella");
				std::set<Id> sidnodes_left_patella; //stores node ids in a set
				/**
				* @desc returns a set of ids of al patella nodes
				* @param reference to patella entity,fem and an emtypy set of ids
				*
				*/
				list_patella_ini_ids = repo.getnodesbypart(entity1, sidnodes_left_patella, fem);

				int o = 0;
				for (auto it = list_patella_ini_ids.begin(); it != list_patella_ini_ids.end(); it++)
				{
					list_patella_ini.push_back(fem1.get<Node>(*it)); //list_patella_+ini is filled with pointer to the nodes of patella

					/**
					* @desc save the original coordinates in modcord object
					*/
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;

					sidnodes->insert(*it);
					o++;
				}

				list_patella_ini = repo.rotate_points(list_patella_ini,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_patella[0], interp_flexion_patella[1], interp_flexion_patella_SIZE, flexion_angle),
					patella_flexion_axis_a, patella_flexion_axis_b);



				/*********************** Rotate Patella ***************************/




				/*********************** Fibula_Tibia ***************************/



				vector<Node*> list_fibula_tibia_ini, list_fibula_tibia_final;
				std::set<Id> list_fibula_tibia_ids;
				Entity const& entity2 = meta_ent.entity("Left_Fibula_Tibia");
				std::set<Id> sidnodes_fibula_tibia; //stores node ids in a set
				list_fibula_tibia_ids = repo.getnodesbypart(entity1, sidnodes_fibula_tibia, fem);

				std::ofstream initial("initial.txt");
				std::ofstream final("final.txt");
				std::ofstream orgcord("orgcord.txt");
				o = 0;
				for (auto it = list_fibula_tibia_ids.begin(); it != list_fibula_tibia_ids.end(); it++)
				{
					list_fibula_tibia_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;

					sidnodes->insert(*it);
					orgcord << "x: " << modifiedcord[*it].modx << "y: " << modifiedcord[*it].mody << "z: " << modifiedcord[*it].modz << std::endl;
					initial << list_patella_ini[o]->getCoordX() << std::endl;
					o++;

				}

				list_fibula_tibia_ini = repo.rotate_points(list_fibula_tibia_ini, flexion_angle, patella_flexion_axis_a, patella_flexion_axis_b);
				o = 0;
				for (auto it = list_fibula_tibia_ids.begin(); it != list_fibula_tibia_ids.end(); it++)
				{
					final << list_fibula_tibia_ini[o]->getCoordX() << std::endl;
					o++;
				}


				/*********************** Fibula_Tibia ***************************/




				/********************** Flexion, Femur Anatomical and Thigh Contour Twist Axis **************************/


				vectors new_femur_anatomical_axis_a;
				vectors new_femur_anatomical_axis_b;

				vectors contours_flexion_axis_a;
				vectors contours_flexion_axis_b;

				vectors thigh_contours_twist_axis_a;
				vectors thigh_contours_twist_axis_b;


				/* new femur anatomical axes */


				// Node a
				Node* tempp = new Node();
				tempp->getCoordX() = femur_anatomical_axis_a.a[0];
				tempp->getCoordY() = femur_anatomical_axis_a.a[1];
				tempp->getCoordZ() = femur_anatomical_axis_a.a[2];
				tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				tempp = repo.perform_rotation(tempp,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
					femur_twist_axis_a, femur_twist_axis_b);
				new_femur_anatomical_axis_a = vectors(tempp);
				// x: 151.649  y= -175.747

				// Node b
				tempp->getCoordX() = femur_anatomical_axis_b.a[0];
				tempp->getCoordY() = femur_anatomical_axis_b.a[1];
				tempp->getCoordZ() = femur_anatomical_axis_b.a[2];
				tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				tempp = repo.perform_rotation(tempp,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
					femur_twist_axis_a, femur_twist_axis_b);
				new_femur_anatomical_axis_b = vectors(tempp);
				// x: 309.392 , y: -153.612


				/********************** Flexion, Femur Anatomical and Thigh Contour Twist Axis **************************/



				/********************** Knee Contour Reference Axis ***************************************/


				// Add one more contour at the begining to avoid the skip nodes during the delaunay process

				vectors femur_contours_ref_axis, forearm_contours_ref_axis_unit;

				//femur_contours_ref_axis = femur_anatomical_axis_a - femur_anatomical_axis_b;
				//forearm_contours_ref_axis_unit = femur_contours_ref_axis.unit();
				//point p;


				// Knee contour reference axes
				static vectors Knee_C1_axis_a = vectors(-393.898, -123.776, -58.449);
				static vectors Knee_C1_axis_b = vectors(-443.283, -131.509, -59.609);

				static vectors Knee_C2_axis_a = vectors(-405.114, -128.65, -55.5105);
				static vectors Knee_C2_axis_b = vectors(-355.79, -121.68, -59.8214);

				static vectors Knee_C3_axis_a = vectors(-417.886, -133.647, -50.3376);
				static vectors Knee_C3_axis_b = vectors(-369.532, -128.112, -61.7972);

				static vectors Knee_C4_axis_a = vectors(-429.382, -132.411, -41.3301);
				static vectors Knee_C4_axis_b = vectors(-382.791, -128.337, -59.0152);

				static vectors Knee_C5_axis_a = vectors(-437.471, -135.845, -26.2288);
				static vectors Knee_C5_axis_b = vectors(-481.096, -137.789, -1.875);

				/********************** Knee Contour Reference Axis ***************************************/



				/********************************** Left Thigh Femur *******************************/

				for (int i = 0; i<m_hbm_contours->Left_Thigh.size(); i++)
				{
					Contour*  temp = m_hbm_contours->Left_Thigh[i];
					m_hbm_contours->left_leg_femur.push_back(temp);             // Left thigh femur filled in left leg femur vector
				}//left_leg_femur_size : 26
				// size of left thigh contour : 26
				// Add one more contour at the begining to avoid the skip nodes during the delaunay process


				/********************************** Left Thigh Femur *******************************/





				/******************************* Left Knee upper and lower contour and left ankle to calf contour *********************/

				for (int i = 0; i<m_hbm_contours->Left_Knee_upper.size(); i++)
				{
					Contour * temp = m_hbm_contours->Left_Knee_upper[i];
					m_hbm_contours->left_leg_knee.push_back(temp);
				} // size of m_hbm_contours->Left_Knee_upper.size() : 0
				for (int i = 0; i<m_hbm_contours->Left_Knee_lower.size(); i++)
				{
					Contour* temp = m_hbm_contours->Left_Knee_lower[i];
					m_hbm_contours->left_leg_knee.push_back(temp);
				} // size of m_hbm_contours->Left_Knee_lower.size() : 5
				// left_leg_knee_size : 5
				for (int i = 0; i<m_hbm_contours->Left_Ankle_to_Calf.size(); i++)
				{
					Contour * temp = m_hbm_contours->Left_Ankle_to_Calf[i];
					m_hbm_contours->left_leg_tibia.push_back(temp);
				}// left_leg_tibia_size = 62   : m_hbm_contours->Left_Ankle_to_Calf size : 62


				/******************************* Left Knee upper and lower contour and left ankle to calf contour *********************/




				/******************************* prepare CONTOUR_FLEXION_AXIS, CONTOUR_TWIST_AXIS *************************************/
				//CIRCUMCENTRE



				//processor.m1->contours.contour_list = contours_list_sorted;
				int ele_count = 0;


				/* prepare CONTOUR_FLEXION_AXIS, CONTOUR_TWIST_AXIS */
				//CIRCUMCENTRE
				/*Dynamic casting will be slower, because it needs to access the RTTI (run-time type information) table for the object, and check that the cast is valid.
				Then, in order to use it properly, you will need to add error-handling code that checks whether the returned pointer is NULL. All of this takes up cycles.*/

				int size_t = m_hbm_contours->left_leg_femur.size();
				Contour* temp_t = new Contour();
				temp_t = m_hbm_contours->left_leg_femur[size_t - 1];

				vector<Node*> nthcontour = temp_t->contour_points;
				cout << "circum_before" << std::endl;
				cout << nthcontour.size(); // 46

				//					Node* a = nthcontour.at(nthcontour.size()/3); // x : -395.6 , y: -71.73 , z: 22.38
				//					Node* b = nthcontour.at(0); // x:-377, y:-177, z: 31.78
				//					Node* c = nthcontour.at(2*nthcontour.size()/3); //x:-372.3 , y:-116.3,z:136.3



				vectors P = repo.circumcentre(vectors(nthcontour[nthcontour.size() / 3], nthcontour[0]), vectors(nthcontour[2 * nthcontour.size() / 3], nthcontour[0]));

				cout << "circum_after" << std::endl;



				std::ofstream writefile_temp("Temp_data.k");
				writefile_temp << "*KEYWORD" << endl;

				writefile_temp << P.a[0] << "," << P.a[1] << "," << P.a[2] << endl;

				P = P + vectors(nthcontour[0]);



				//contour flexion axis
				contours_flexion_axis_a = P;
				contours_flexion_axis_b = P + femur_flexion_axis_b - femur_flexion_axis_a;
				//thigh contour twist axis
				thigh_contours_twist_axis_a = P;
				thigh_contours_twist_axis_b = P + femur_twist_axis_b - femur_twist_axis_a;



				writefile_temp << contours_flexion_axis_a.a[0] << "," << contours_flexion_axis_a.a[1] << "," << contours_flexion_axis_a.a[2] << endl;
				writefile_temp << contours_flexion_axis_b.a[0] << "," << contours_flexion_axis_b.a[1] << "," << contours_flexion_axis_b.a[2] << endl;

				writefile_temp << thigh_contours_twist_axis_a.a[0] << "," << thigh_contours_twist_axis_a.a[1] << "," << thigh_contours_twist_axis_a.a[2] << endl;
				writefile_temp << thigh_contours_twist_axis_b.a[0] << "," << thigh_contours_twist_axis_b.a[1] << "," << thigh_contours_twist_axis_b.a[2] << endl;

				writefile_temp.close();

				int node_count = 10000;


				/******************************* prepare CONTOUR_FLEXION_AXIS, CONTOUR_TWIST_AXIS *************************************/





				/******************************* Transform the contours (flexion) ********************************************/

				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->left_leg_femur.size();

				for (int j = 0; j<size_t; j++){

					Contour* temp_t = new Contour();

					temp_t = m_hbm_contours->left_leg_femur[j];

					vector<Node*> cur_contour, rotated_contour, twisted_contour;

					cur_contour = temp_t->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					// Flexion the contour
					rotated_contour = repo.rotate_this_contour(cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					//temp_t->p_modified.Pi = twisted_contour;
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;
				}


				/******************************* Transform the contours (flexion) ********************************************/


				orgcord << "map size: " << modifiedcord.size() << std::endl;
				*modcords = modifiedcord;




				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/
				for (int j = 0; j<2; j++){

					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[j];

					vector<Node*> cur_contour, rotated_contour, twisted_contour;
					cur_contour = temp_t->contour_points;
					// Flexion the contour
					rotated_contour = repo.rotate_this_contour(cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					//temp_t->p_modified.Pi = twisted_contour;
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;
				}

				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/


				vectors contours_parallel_axis_a, contours_parallel_axis_b;
				vector<Node*> cur_contour, rotated_contour;


				/******************************* Update modified tibia contours (in this case they are same as initial) ***********************************/



				// Update modified tibia contours (in this case they are same as initial)
				size_t = m_hbm_contours->left_leg_tibia.size();

				for (int j = 0; j<size_t; j++){

					Contour * temp_t = new Contour();

					temp_t = m_hbm_contours->left_leg_tibia[j];

					vector<Node*> cur_contour;
					cur_contour = temp_t->contour_points;

					temp_t->contour_points = cur_contour;
					temp_t->modified_contour_points = temp_t->contour_points;
				}


				/******************************* Update modified tibia contours (in this case they are same as initial) ***********************************/

				/******************************* Get all femur contour planes **************************************************/
				vector<vector<Node*>> femur_contour_planes;

				size_t = m_hbm_contours->left_leg_femur.size();
				for (int j = 0; j<size_t; j++){

					Contour*  temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_femur[j];

					pid = temp_t->planeid;

					Plane* plane_t = contour_plane_new[pid];


					vector<Node*> plane_temp;
					plane_temp = plane_t->get_3points();


					femur_contour_planes.push_back(plane_temp);

				}

				/******************************* Get all femur contour planes **************************************************/


				/******************************** Transform the femur planes *************************************************/
				int size_tt = femur_contour_planes.size();
				//				cout << "before: " << femur_contour_planes.at(1).at(0)->getCoordX(); -> -98.91

				repo.rotate_contours(femur_contour_planes.begin(), femur_contour_planes.begin() + size_tt - 1,
					-flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				//				cout << "after: " << femur_contour_planes.at(1).at(0)->getCoordX(); -> -66.766

				/******************************** Transform the femur planes *************************************************/


				/****************************** Get knee contour planes (only first two) **************************************/
				vector<vector<Node*>> knee_contour_planes;

				size_t = m_hbm_contours->left_leg_knee.size();
				for (int j = 0; j<2; j++){

					Contour*  temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[j];

					pid = temp_t->planeid;


					Plane* plane_t = contour_plane_new[pid];


					vector<Node*> plane_temp;
					plane_temp = plane_t->get_3points();



					knee_contour_planes.push_back(plane_temp);

				}

				/****************************** Get knee contour planes (only first two) **************************************/



				/******************************* Transform the knee planes **************************************************/
				size_tt = knee_contour_planes.size();

				repo.rotate_contours(knee_contour_planes.begin(), knee_contour_planes.begin() + size_tt - 1,
					-flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				/******************************* Transform the knee planes **************************************************/




				/******************************* Get all tibia contour planes ***********************************************/

				vector<vector<Node*>> tibia_contour_planes;

				size_t = m_hbm_contours->left_leg_tibia.size();
				for (int j = 0; j<size_t; j++){
					Contour*  temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_tibia[j];

					pid = temp_t->planeid;


					Plane* plane_t = contour_plane_new[pid];


					vector<Node*> plane_temp;
					plane_temp = plane_t->get_3points();

					tibia_contour_planes.push_back(plane_temp);

				}

				/******************************* Get all tibia contour planes ***********************************************/

				/********************************* Rest Contour Part *********************************************/


				// Femur contours parallelization (back rotation) to remove penetrations

				// Number of Femur contours involved in contour parallelization
				double num_femur_cont_parallel = 12.0;
				double angle;

				// Femur contours parallelization
				size_t = m_hbm_contours->left_leg_femur.size();

				for (int iterContour = size_t - 1; iterContour>size_t - 1 - num_femur_cont_parallel + 2; iterContour--){

					if (flexion_angle < -16.67){ // for flexion 75degrees
						angle = -(flexion_angle) / 3.0*(1.0 - (size_t - 1 + 2 - iterContour) / num_femur_cont_parallel);
					}
					else{
						angle = -(flexion_angle) / 5.0*(1.0 - (size_t - 1 + 2 - iterContour) / num_femur_cont_parallel);
					}


					vector<Node*> thisPlane; thisPlane.clear();
					vectors CC = vectors();

					thisPlane = femur_contour_planes[iterContour];

					CC = repo.line_plane_intersect(thisPlane, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
					Contour*  temp_t1 = new Contour();
					temp_t1 = m_hbm_contours->left_leg_femur[iterContour];



					vector<Node*> cur_contour, rotated_contour;
					cur_contour = temp_t1->contour_points;
					std::cout << "before: " << temp_t1->contour_points.at(0)->getCoordX() << std::endl;
					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					std::cout << "after: " << temp_t1->contour_points.at(0)->getCoordX() << std::endl;
					temp_t1->contour_points = rotated_contour;
					std::cout << "after2: " << rotated_contour.at(0)->getCoordX() << std::endl;
					temp_t1->modified_contour_points = temp_t1->contour_points;


				}






				// What axis to chooose


				// z axis negative
				// Knee contours parallelization
				Node* Knee_C1_axis_a1 = new Node;
				Knee_C1_axis_a1->getCoordX() = -393.898;
				Knee_C1_axis_a1->getCoordY() = -123.776;
				Knee_C1_axis_a1->getCoordZ() = -58.449;//changed
				//point Knee_C1_axis_b1=point(443.282656,-131.509189,-59.60901);


				Node* Knee_C2_axis_a1 = new Node;
				Knee_C2_axis_a1->getCoordX() = -405.114;
				Knee_C2_axis_a1->getCoordY() = -128.65;
				Knee_C2_axis_a1->getCoordZ() = -55.5105;//changed

				//point Knee_C2_axis_b1=point(355.790399,-121.68021,-59.82144);










				if (flexion_angle > 43.32){ // for flexion 15 degrees
					Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(Knee_C1_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C1_axis_a1_transformed = processor.perform_rotation(Knee_C1_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);


					contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[0];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;

					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;



					temp_t = m_hbm_contours->left_leg_knee[1];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;





					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;





					angle = flexion_angle / 2.0;


					//					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[2];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;


					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);

					//					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[3];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;


					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


					//					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[4];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;

				}
				else if (flexion_angle > 28.32){ // for flexion 30 degrees

					Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(Knee_C1_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);



					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[0];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;


					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;


					//					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[1];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;



					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0;



					//					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[2];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;


					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);


					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[3];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;



					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[4];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;


				}
				else if (flexion_angle < -16.67){ // for flexion 75 degrees

					Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(Knee_C1_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[0];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;


					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;


					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[1];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;



					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0;

					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[2];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;

					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);


					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[3];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;

					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);

					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[4];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;

				}



				// Tibia contours parallelization

				size_t = m_hbm_contours->left_leg_tibia.size();
				for (int iterContour = 0; iterContour<num_femur_cont_parallel - 3; iterContour++){

					angle = flexion_angle / 3.0*(num_femur_cont_parallel - 3 - iterContour) / num_femur_cont_parallel;

					vector<Node*> thisPlane; thisPlane.clear();
					vectors CC = vectors();

					thisPlane = tibia_contour_planes[iterContour];

					CC = repo.line_plane_intersect(thisPlane, calf_contours_twist_axis_a, calf_contours_twist_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;



					Contour* temp_t1 = new Contour();
					temp_t1 = m_hbm_contours->left_leg_tibia[iterContour];
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = temp_t1->contour_points;
					rotated_contour = repo.rotate_this_contour(cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t1->contour_points = rotated_contour;
					temp_t1->modified_contour_points = temp_t1->contour_points;



				}


				/********************************* Rest Contour Part  *********************************************************************/



			}


			//Hip Repositioning
		void OnFlexionLeftHip(double angle,std::vector<Node*> vec_spline_new, set<Id> sidnodes , set<Id> tempselector , FEModel const& fem , FEModel& fem1 ){
//			void OnFlexionLeftHip(double angle, std::vector<Node*> vec_spline_new, set<Id> sidnodes, FEModel const& fem, FEModel& fem1){
		std::ofstream aditya("aditya.txt");
		std::ofstream aditya1("aditya1.txt");
		std::ofstream aditya2("aditya2.txt");
		std::ofstream aditya3("aditya3.txt");
		std::ofstream aditya4("aditya4.txt");

		aditya << "I entered into the function" << std::endl;
		float ratio=0;
		Node* mid;              // point on spline 
		Node* diff_mid;         // tangent on that spline


	    double max_y=0;
		aditya << "I am calculating the max y" << std::endl;
	// calculate the max_y
	typedef std::set<Id>::iterator it;
	it iter;
	for(iter = sidnodes.begin() ; iter != sidnodes.end() ; iter++){
		double cordZ = fem.get<Node>(*iter)->getCoordZ();
		if(sqrt(cordZ*cordZ)>sqrt(max_y*max_y))
			max_y=sqrt(cordZ*cordZ);
	}
	// calculte max_y
	int f =1 ,k = 1;  //hip






		aditya << "Lower leg repositioning starts" << std::endl;

	

	
		std::vector<Node> pleft,pright;

		Node leg_node;
		
		double totallast = 0;
		
		leg_node.getCoordX() = -68.576805 ;
		leg_node.getCoordY() = -121.11000;
		leg_node.getCoordZ() = 113.40199;
		pleft.push_back(leg_node);

		leg_node.getCoordX() = -132.28099;
		leg_node.getCoordY() = -82.867203;
		leg_node.getCoordZ() = -85.281319;
		pleft.push_back(leg_node);

		leg_node.getCoordX() = -113.95000;
		leg_node.getCoordY() = -12.376300;
		leg_node.getCoordZ() = 45.900688;
		pleft.push_back(leg_node);



		leg_node.getCoordX() = -95.561104;
		leg_node.getCoordY() = 31.687700;
		leg_node.getCoordZ() = 94.370689;
		pright.push_back(leg_node);

		leg_node.getCoordX() = -129.58899;
		leg_node.getCoordY() = 95.573700;
		leg_node.getCoordZ() = -84.057014;
		pright.push_back(leg_node);

		leg_node.getCoordX() = -67.230209;
		leg_node.getCoordY() = 159.22900;
		leg_node.getCoordZ() = 95.372795;
		pright.push_back(leg_node);


			


		// tempselector collection of nodeids
		std::vector<Node*> lselector,rselector;
		int o=0;
		for(auto it=tempselector.begin(); it!= tempselector.end(); it++)
		{
			if( fem1.get<Node>(*it)->getCoordY()<0)
				lselector.push_back(fem1.get<Node>(*it));
			else 
				rselector.push_back(fem1.get<Node>(*it));
		}
		std::vector<int> maprd,mapld;
		for(auto it=lselector.begin(); it!=lselector.end(); it++)
		{
			mapld.push_back(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot((  (vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0])) ).unit())));
			//mapld.push_back()   vector operation
			
		};
		for(auto it=rselector.begin(); it!=rselector.end(); it++)
		{
 			maprd.push_back(abs((vectors(*it).operator-(vectors(&pright[0]))).dot((  (vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0])) ).unit())));

		};
	double rmin=100000000,rmax=-100000,lmin=100000000,lmax=-100000;
	for(int i=0;i< rselector.size();i++)
	{
		if(maprd[i]<rmin) rmin= maprd[i];
		if(maprd[i]>rmax) rmax= maprd[i];
	}
	for(int i=0;i< lselector.size();i++)
	{ 
		if(mapld[i]<lmin) lmin= mapld[i];
		if(mapld[i]>lmax) lmax= mapld[i];
	}
	set<Id> sidnodes2 = sidnodes;
		for(int i =0;i<lselector.size();i++)
		{
			double xcord,ycord,zcord;
			double dis = 1000000000;
			for(auto iter = sidnodes2.begin() ; iter != sidnodes2.end() ; iter++)
			{
							Node* m = fem1.get<Node>(*iter);
							double vx,vy,vz,vx1,vy1,vz1;
							vx = m->getCoordX();
							vy = m->getCoordY();
							vz = m->getCoordZ();
							vx1 = lselector[i]->getCoordX();
							vy1 = lselector[i]->getCoordY();
							vz1 = lselector[i]->getCoordZ();
					if(vectors(vx,vy,vz).operator-(vectors(vx1,vy1,vz1)).mod()<dis){
							dis=vectors(m).operator-(vectors(vx1,vy1,vz1)).mod();
							xcord = m->getCoordX();
							ycord = m->getCoordY();
							zcord = m->getCoordZ();
				}

			}

			
			ycord = 0;
			ratio = 0;
			mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,1);
			diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,1);
			float theta = -1*std::atan((zcord-mid->getCoordZ())/(xcord-mid->getCoordX())) + std::atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
			ratio = 0.000625;
			float final = 0;


/*			while(ratio<1)
			{
				mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,1);
				diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,1);
				float temp = -1*std::atan((zcord-mid->getCoordZ())/(xcord-mid->getCoordX())) + std::atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
				if((temp - 1.5708)*(temp - 1.5708) < (theta-1.5708)*(theta-1.5708))
				{
					theta = temp;
					final = ratio;
					totallast = std::max(totallast,double(final));

				}
				ratio = ratio + 0.000625;
			 } 

*/
			final = 1;
		lselector[i] = repo.perform_rotation(lselector[i],angle*final,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));
			lselector[i] = repo.perform_rotation(lselector[i],(angle/3)*(1-(mapld[i]-lmin)/(lmax-mapld[0]))*final*(1+lselector[i]->getCoordY()/185)*(1+lselector[i]->getCoordY()/185)*(1+lselector[i]->getCoordY()/185), vectors(25.86021,-87.9648,-23.32712),vectors(25.8602,87.9648,-23.32712));
		}


		for(int i =0;i<rselector.size();i++)
		{
			aditya4 << "ratio " << std::endl;
			double dis = 1000000000000000;
			double xcord,ycord,zcord;
			for(auto iter = sidnodes2.begin() ; iter != sidnodes2.end() ; iter++)
			{
						Node* n = fem1.get<Node>(*iter);
							double vx,vy,vz,vx1,vy1,vz1;
							vx = n->getCoordX();
							vy = n->getCoordY();
							vz = n->getCoordZ();
							vx1 = rselector[i]->getCoordX();
							vy1 = rselector[i]->getCoordY();
							vz1 = rselector[i]->getCoordZ();

						if(vectors(vx,vy,vz).operator-(vectors(vx1,vy1,vz1)).mod()<dis){
							dis=vectors(n).operator-(vectors(vx1,vy1,vz1)).mod();
							xcord = n->getCoordX();
							ycord = n->getCoordY();
							zcord = n->getCoordZ();

			}
			}
			ycord = 0;
			ratio = 0;
			mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,1);
			diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,1);
			float theta = -1*std::atan((zcord-mid->getCoordZ())/(xcord-mid->getCoordX())) + std::atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
			ratio = 0.000625;
			float final = 0;
			

/*			while(ratio<1)
			{
				cout << "ratio";
				mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,1);
				diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,1);
				float temp = -1*std::atan((zcord-mid->getCoordZ())/(xcord-mid->getCoordX())) + std::atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
				if((temp - 1.5708)*(temp - 1.5708) < (theta-1.5708)*(theta-1.5708))
				{
					theta = temp;
					final = ratio;
					totallast = std::max(totallast,double(final));

				}
				ratio = ratio + 0.000625;
			}
*/
			final = 1;
		
			rselector[i] = repo.perform_rotation(rselector[i],angle*final/3,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));
			rselector[i] = repo.perform_rotation(rselector[i],(angle/3)*(1-(maprd[i]-rmin)/(rmax-maprd[0]))*final*(1-rselector[i]->getCoordY()/185)*(1-rselector[i]->getCoordY()/185)*(1-rselector[i]->getCoordY()/185), vectors(25.8602,87.9648,-23.32712),vectors(25.86021,-87.9648,-23.32712));
		}




		
		

		



		cout << "entered hip repo" << std::endl;
	// hip rotation
	for(iter = sidnodes.begin() ; iter != sidnodes.end() ; iter++){
		mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,f);
		diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,k);
		double cordiZ = fem.get<Node>(*iter)->getCoordZ();
		double cordiX = fem.get<Node>(*iter)->getCoordX();
		double cordiY = fem.get<Node>(*iter)->getCoordY();

		float theta=-atan((cordiZ-mid->getCoordZ())/(cordiX-mid->getCoordX()))+atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
	    
		

//		ratio=0.000625;
        float final=0;


		int r = 0;
/*		        while(ratio<1){
					cout << r++ << std::endl;
				mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,f);
				diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,k);
				float temp=-atan((cordiZ-mid->getCoordZ())/(cordiX-mid->getCoordX()))+atan(diff_mid->getCoordZ()/diff_mid->getCoordX());
				if((temp-1.5708)*(temp-1.5708)<(theta-1.5708)*(theta-1.5708)){
				theta=temp;
				final=ratio;
		}
		
			ratio=ratio+0.000625;

		        
		}  
*/
		aditya << "x : " << fem1.get<Node>(*iter)->getCoordX() << "y : " << fem1.get<Node>(*iter)->getCoordY() << "z : " << fem1.get<Node>(*iter)->getCoordZ() << std::endl;
		ratio = 1;
		final = ratio;
		Node* a = fem1.get<Node>(*iter);

		//	a =  perform_rotation(a,(angle)*final,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));

				if( fem1.get<Node>(*iter)->getCoordY()>0 ){
					cout << "hey";
								a =  repo.perform_rotation(a,(angle)*final/3,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));
		
						a = repo.perform_rotation(a,(angle/3)*final*(1-a->getCoordY()/max_y)*(1-a->getCoordY()/max_y)*(1-a->getCoordY()/max_y),  vectors(25.8602,87.9648,-23.32712),vectors(25.86021,-87.9648,-23.32712));
						aditya1 << "x : " << fem1.get<Node>(*iter)->getCoordX() << "y : " << fem1.get<Node>(*iter)->getCoordY() << "z : " << fem1.get<Node>(*iter)->getCoordZ() << std::endl;

				}
				else{
					cout << "hi";
							a = repo.perform_rotation(a,(angle)*final,vectors(25.86021,87.9648,-23.32712),vectors(25.8602,-87.9648,-23.32712));
							a  = repo.perform_rotation(a,(angle/3)*final*(1+a->getCoordY()/max_y)*(1+a->getCoordY()/max_y)*(1+a->getCoordY()/max_y), vectors(25.86021,-87.9648,-23.32712),vectors(25.8602,87.9648,-23.32712));
							aditya1 << "x : " << fem1.get<Node>(*iter)->getCoordX() << "y : " << fem1.get<Node>(*iter)->getCoordY() << "z : " << fem1.get<Node>(*iter)->getCoordZ() << std::endl;

				}

		





				
	



		/*old style
				Node* a = fem1.get<Node>(*iter);

	
		a =  perform_rotation1(a,(angle)*final);

						if( fem1.get<Node>(*iter)->getCoordY()>0 ){
								a =  perform_rotation1(a,(angle)*final);

		
						a = perform_rotation1(a,(angle/3)*final*(1-a->getCoordY()/max_y)*(1-a->getCoordY()/max_y)*(1-a->getCoordY()/max_y));
				
				}
				else{
							a = perform_rotation1(a,(angle/3)*final);
							a  = perform_rotation1(a,(angle/3)*final*(1+a->getCoordY()/max_y)*(1+a->getCoordY()/max_y)*(1+a->getCoordY()/max_y));
				
				}
	old style*/

		
	f++;
		k++;

	}	


	cout << "repo over";
	}
		};

	
	}

}
#endif

