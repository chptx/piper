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
#include "delaunnay.h"
using namespace std;


namespace piper {
	namespace hbm {

	class action
		{

		public:
			repositioning repo;
			delaunay_mapping dmp;





			void Personalization2(set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, contour_detail cont_detail){




				std::ofstream testing("testing.txt");
				const int MAXLEN = 512;
				char line[MAXLEN];
				double value;
				vector<double> body_value, gebod_value, ratios;
				int ankle_id = 4;
				int calf_id = 144;

				std::map<int, Contour*> contm = cont_detail.contour_map;
				testing << "contour_map size" << contm.size() << std::endl;


				ifstream body_data("BodyData.txt");

				while (!body_data.eof())
				{
					body_data.getline(line, MAXLEN, '\n');
					istringstream iss_line(line);
					iss_line >> value;
					body_value.push_back(value);
				}
				body_data.close();


				body_data.open("GEBOD_Dimensions.txt");

				body_data.getline(line, MAXLEN, '\n');
				while (!body_data.eof())
				{
					body_data.getline(line, MAXLEN, '\n');
					istringstream iss_line(line);
					iss_line >> value;
					gebod_value.push_back(value);
				}
				body_data.close();

				for (int i = 0; i<gebod_value.size(); i++)
				{
					ratios.push_back(gebod_value[i] / body_value[i]);
					testing << "ratio:" << gebod_value[i] << "/" << body_value[i] << "   " << ratios.at(i) << std::endl;
				}

				// FOOT




				vector<double> centroid_distance1, cumulative_distance1, centroid_distance2, cumulative_distance2;

				double dist = 0, c_dist1 = 0, c_dist2 = 0;




				/******************saving all contour points of foot**********************************/

				std::vector<Node> all_contours_initial;
				for (int i = 1; i < m_hbm_contours->Right_Foot.size(); i++){
					for (int k = 0; k < m_hbm_contours->Right_Foot.at(i)->contour_points.size(); k++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Foot.at(i)->contour_points.at(k));
					}
				}


				for (int i = 1; i < m_hbm_contours->Left_Foot.size(); i++){
					for (int k = 0; k < m_hbm_contours->Left_Foot.at(i)->contour_points.size(); k++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Foot.at(i)->contour_points.at(k));
					}
				}


				/******************saving all contour points of foot**********************************/



				/*******************************Right Foot Distance Between Two Contours*****************************************************/

				for (int i = 1; i<m_hbm_contours->Right_Foot.size(); i++)
				{

					dist = repo.distance(m_hbm_contours->Right_Foot[i - 1]->centroid, m_hbm_contours->Right_Foot[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);

					dist = repo.distance(m_hbm_contours->Left_Foot[i - 1]->centroid, m_hbm_contours->Left_Foot[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);

				}



				/*******************************Right Foot Distance Between Two Contours*****************************************************/

				double dist1 = 0, dist2 = 0, dist3 = 0, dist4 = 0, dist5 = 0, dist6 = 0;

				Node a = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->centroid;
				Node b = m_hbm_contours->Right_Ankle_to_Calf[0]->centroid;
				Node c = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->centroid;
				Node d = m_hbm_contours->Left_Ankle_to_Calf[0]->centroid;



				std::vector<Node*> con_pts1 = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points;
				testing << con_pts1.size() << "size rf" << std::endl;
				std::vector<Node*> con_pts2 = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->contour_points;
				testing << con_pts2.size() << "size lf" << std::endl;

				std::ofstream cont_points("cont_points.k");
				cont_points << "*NODE";

				for (int i = 1; i < con_pts1.size(); i++){
					cont_points << std::endl << std::setw(8) << i << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordX() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordY() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordZ();
				}
				cont_points << std::endl << "*END";

				m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->enlarge_contour(con_pts1, ratios[28]);


				std::ofstream cont_points1("cont_points1.k");
				cont_points1 << "*NODE";
				for (int i = 0; i < con_pts1.size(); i++){
					cont_points1 << std::endl << std::setw(8) << i << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordX() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordY() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordZ();
				}
				cont_points1 << std::endl << "*END";



				m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->contour_points = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->enlarge_contour(con_pts2, ratios[28]);




				std::ofstream changed_contour("changed_contour.k");
				changed_contour << "*Node";
				std::ofstream changed_contour1("changed_contour1.k");
				changed_contour1 << "*Node";
				int q = 0;


				for (int i = 0; i < m_hbm_contours->Right_Foot.size(); i++){
					int id1 = m_hbm_contours->Right_Foot.at(i)->contid;
					dist1 = (cumulative_distance1[i - 1] - cumulative_distance1[10])*ratios[29] - (cumulative_distance1[i - 1] - cumulative_distance1[10]);
					//dist1 = rfd1.at(i-4);
					repo.translate_contour(contm, id1, dist1, a, b);
					m_hbm_contours->Right_Foot.at(i)->modified_centroid = m_hbm_contours->Right_Foot.at(i)->centroid_calculation();

					int id2 = m_hbm_contours->Left_Foot.at(i)->contid;
					//					dist2 = lfd1.at(i-4);
					dist2 = (cumulative_distance2[i - 1] - cumulative_distance2[10])*ratios[29] - (cumulative_distance2[i - 1] - cumulative_distance2[10]);
					repo.translate_contour(contm, id2, dist2, c, d);
					m_hbm_contours->Left_Foot.at(i)->modified_centroid = m_hbm_contours->Left_Foot.at(i)->centroid_calculation();
				}




				std::vector<Node> all_contours_final;
				for (int i = 1; i < m_hbm_contours->Right_Foot.size(); i++){
					for (int k = 0; k < m_hbm_contours->Right_Foot.at(i)->contour_points.size(); k++){
						all_contours_final.push_back(*m_hbm_contours->Right_Foot.at(i)->contour_points.at(k));
					}
				}


				for (int i = 1; i < m_hbm_contours->Left_Foot.size(); i++){
					for (int k = 0; k < m_hbm_contours->Left_Foot.at(i)->contour_points.size(); k++){
						all_contours_final.push_back(*m_hbm_contours->Left_Foot.at(i)->contour_points.at(k));
					}
				}








				c_dist1 = c_dist2 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();
				centroid_distance2.clear();
				cumulative_distance2.clear();

				double del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;

				del1 = (ratios[27] - ratios[28]) / 144;   // last no of foot contour

				del2 = (ratios[26] - ratios[27]) / (m_hbm_contours->Right_Ankle_to_Calf.size() - 144 - m_hbm_contours->Right_Knee_lower.size());

				sum1 = ratios[28] + del1;

				sum2 = ratios[27] + del2;

				Node e = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->modified_centroid;
				Node f = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->modified_centroid;

				dist1 = repo.distance(a, e);
				dist2 = repo.distance(c, f);
				cout << "dist1" << dist1 << std::endl;
				cout << "dist2" << dist2 << std::endl;


				/*******************************Lower Leg***************************************/

				dist = repo.distance(a, b);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);

				dist = repo.distance(c, d);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);






				for (int i = 1; i<m_hbm_contours->Right_Ankle_to_Calf.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Ankle_to_Calf.at(i - 1)->centroid, m_hbm_contours->Right_Ankle_to_Calf[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);

					dist = repo.distance(m_hbm_contours->Left_Ankle_to_Calf.at(i - 1)->centroid, m_hbm_contours->Left_Ankle_to_Calf[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}



				Node g = m_hbm_contours->Right_Ankle_to_Calf[m_hbm_contours->Right_Ankle_to_Calf.size() - 1]->centroid;
				Node h = m_hbm_contours->Right_Knee_lower[0]->centroid;
				Node l = m_hbm_contours->Left_Ankle_to_Calf[m_hbm_contours->Right_Ankle_to_Calf.size() - 1]->centroid;
				Node m = m_hbm_contours->Left_Knee_lower[0]->centroid;


				dist = repo.distance(g, h);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);

				dist = repo.distance(l, m);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);



				for (int i = 1; i<m_hbm_contours->Right_Knee_lower.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Knee_lower[i - 1]->centroid, m_hbm_contours->Right_Knee_lower[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);

					dist = repo.distance(m_hbm_contours->Left_Knee_lower[i - 1]->centroid, m_hbm_contours->Left_Knee_lower[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}






				int next;
				// m_hbm_contours->Right_Ankle_to_Calf.size()




				for (int i = 0; i < m_hbm_contours->Right_Ankle_to_Calf.size(); i++)
				{

					for (int w = 0; w < m_hbm_contours->Right_Ankle_to_Calf.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Ankle_to_Calf.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Ankle_to_Calf.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Ankle_to_Calf.at(i)->contour_points.at(w));
					}




					if (i < 144)            // no of last foot contour
					{

						std::vector<Node*> fu = m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points;
						std::vector<Node*> fu1 = m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points;

						m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Right_Ankle_to_Calf[i]->enlarge_contour(fu, sum1);
						m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Left_Ankle_to_Calf[i]->enlarge_contour(fu1, sum1);
						sum1 = sum1 + del1;
					}
					else
					{
						std::vector<Node*> fu = m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points;
						std::vector<Node*> fu1 = m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points;

						m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Right_Ankle_to_Calf[i]->enlarge_contour(fu, sum2);
						m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Left_Ankle_to_Calf[i]->enlarge_contour(fu1, sum2);
						sum2 = sum2 + del2;
					}



					dist3 = cumulative_distance1[i] * (gebod_value[23] - gebod_value[29]) / (body_value[23] - body_value[29]) - cumulative_distance1[i];
					int id3 = m_hbm_contours->Right_Ankle_to_Calf.at(i)->contid;
					if (i != 0){
						repo.translate_contour(contm, id3, dist3, m_hbm_contours->Right_Ankle_to_Calf[i - 1]->centroid, m_hbm_contours->Right_Ankle_to_Calf[i]->centroid);
					}
					else{
						repo.translate_contour(contm, id3, dist3, a, b);
					}
					repo.translate_contour(contm, id3, dist1, a, e);

					//					m_hbm_contours->Right_Ankle_to_Calf.at(i)->modified_centroid = m_hbm_contours->Right_Ankle_to_Calf.at(i)->centroid_calculation();


					for (int w = 0; w < m_hbm_contours->Right_Ankle_to_Calf.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Ankle_to_Calf.at(i)->contour_points.at(w));
					}



					dist4 = cumulative_distance2[i] * (gebod_value[23] - gebod_value[29]) / (body_value[23] - body_value[29]) - cumulative_distance2[i];
					int id4 = m_hbm_contours->Left_Ankle_to_Calf.at(i)->contid;

					int coid = contm[id4]->contid;
					if (i != 0){
						if (coid != 542 && coid && 543){
							repo.translate_contour(contm, id4, dist4, m_hbm_contours->Left_Ankle_to_Calf[i - 1]->centroid, m_hbm_contours->Left_Ankle_to_Calf[i]->centroid);
							//						repo.translate_contour(contm, id4, dist4, g,b);
						}
						else{
							repo.translate_contour(contm, id4, dist4, g, b);
						}
					}
					else{
						repo.translate_contour(contm, id4, dist4, c, d);
					}


					repo.translate_contour(contm, id4, dist2, c, f);

					//					m_hbm_contours->Left_Ankle_to_Calf.at(i)->modified_centroid = m_hbm_contours->Left_Ankle_to_Calf.at(i)->centroid_calculation();

					next = i;


					for (int w = 0; w < m_hbm_contours->Left_Ankle_to_Calf.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Ankle_to_Calf.at(i)->contour_points.at(w));
					}

				}





				for (int i = 0; i<m_hbm_contours->Right_Knee_lower.size(); i++)
				{

					for (int w = 0; w < m_hbm_contours->Right_Knee_lower.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Knee_lower.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Knee_lower.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Knee_lower.at(i)->contour_points.at(w));
					}

					std::vector<Node*> gu1 = m_hbm_contours->Right_Knee_lower[i]->contour_points;
					std::vector<Node*> gu2 = m_hbm_contours->Left_Knee_lower[i]->contour_points;

					m_hbm_contours->Right_Knee_lower[i]->contour_points = m_hbm_contours->Right_Knee_lower[i]->enlarge_contour(gu1, sum2);
					m_hbm_contours->Left_Knee_lower[i]->contour_points = m_hbm_contours->Left_Knee_lower[i]->enlarge_contour(gu2, sum2);
					sum2 = sum2 + del2;


					dist3 = cumulative_distance1[next] * (gebod_value[23] - gebod_value[29]) / (body_value[23] - body_value[29]) - cumulative_distance1[next];
					int id5 = m_hbm_contours->Right_Knee_lower.at(i)->contid;
					if (i != 0){
						repo.translate_contour(contm, id5, dist3, m_hbm_contours->Right_Knee_lower[i - 1]->centroid, m_hbm_contours->Right_Knee_lower[i]->centroid);
					}
					else{
						repo.translate_contour(contm, id5, dist3, g, h);
					}
					repo.translate_contour(contm, id5, dist2, a, e);

//					m_hbm_contours->Right_Knee_lower.at(i)->modified_centroid = m_hbm_contours->Right_Knee_lower.at(i)->centroid_calculation();

					dist4 = cumulative_distance2[next] * (gebod_value[23] - gebod_value[29]) / (body_value[23] - body_value[29]) - cumulative_distance2[next];
					int id6 = m_hbm_contours->Left_Knee_lower.at(i)->contid;
					if (i != 0){
						repo.translate_contour(contm, id6, dist4, m_hbm_contours->Left_Knee_lower[i - 1]->centroid, m_hbm_contours->Left_Knee_lower[i]->centroid);
					}
					else{
						repo.translate_contour(contm, id6, dist4, l, m);
					}
					repo.translate_contour(contm, id6, dist2, c, f);

//					m_hbm_contours->Left_Knee_lower.at(i)->modified_centroid = m_hbm_contours->Left_Knee_lower.at(i)->centroid_calculation();

					for (int w = 0; w < m_hbm_contours->Right_Knee_lower.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Knee_lower.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Knee_lower.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Knee_lower.at(i)->contour_points.at(w));
					}

				}


				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = c_dist2 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();
				centroid_distance2.clear();
				cumulative_distance2.clear();





				/***************************************Upper Leg**************************************************************/





				del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;
				int division = m_hbm_contours->Right_Knee_upper.size() + m_hbm_contours->Right_Thigh.size();
				del1 = (ratios[24] - ratios[26]) / (division);

				sum1 = ratios[26] + del1;

				a = m_hbm_contours->Right_Knee_lower[m_hbm_contours->Right_Knee_lower.size() - 1]->centroid;

				b = m_hbm_contours->Right_Knee_lower[m_hbm_contours->Right_Knee_lower.size() - 1]->centroid_calculation();
				m_hbm_contours->Right_Knee_lower[m_hbm_contours->Right_Knee_lower.size() - 1]->modified_centroid = b;
				
				c = m_hbm_contours->Left_Knee_lower[m_hbm_contours->Left_Knee_lower.size() - 1]->centroid;
				
				d = m_hbm_contours->Left_Knee_lower[m_hbm_contours->Left_Knee_lower.size() - 1]->centroid_calculation();
				m_hbm_contours->Left_Knee_lower[m_hbm_contours->Left_Knee_lower.size() - 1]->modified_centroid = d;
				
				e = m_hbm_contours->Right_Knee_upper[0]->centroid;
				f = m_hbm_contours->Left_Knee_upper[0]->centroid;
				g = m_hbm_contours->Right_Thigh[0]->centroid;
				h = m_hbm_contours->Left_Thigh[0]->centroid;


				dist = repo.distance(a, e);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);
				dist = repo.distance(c, f);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);

				for (int i = 1; i<m_hbm_contours->Right_Knee_upper.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Knee_upper[i - 1]->centroid, m_hbm_contours->Right_Knee_upper[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
					dist = repo.distance(m_hbm_contours->Left_Knee_upper[i - 1]->centroid, m_hbm_contours->Left_Knee_upper[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}



				l = m_hbm_contours->Right_Knee_upper[m_hbm_contours->Right_Knee_upper.size() - 1]->centroid;
				m = m_hbm_contours->Left_Knee_upper[m_hbm_contours->Left_Knee_upper.size() - 1]->centroid;

				dist = repo.distance(l, g);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);
				dist = repo.distance(m, h);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);



				for (int i = 1; i<m_hbm_contours->Right_Thigh.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Thigh[i - 1]->centroid, m_hbm_contours->Right_Thigh[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
					dist = repo.distance(m_hbm_contours->Left_Thigh[i - 1]->centroid, m_hbm_contours->Left_Thigh[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}
				dist1 = repo.distance(a, b);
				dist2 = repo.distance(c, d);


				
				
				for (int i = 0; i<m_hbm_contours->Right_Knee_upper.size(); i++)
				{


					for (int w = 0; w < m_hbm_contours->Right_Knee_upper.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Knee_upper.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Knee_upper.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Knee_upper.at(i)->contour_points.at(w));
					}
					


					// enlargement of contours
					std::vector<Node*> conptsrk = m_hbm_contours->Right_Knee_upper[i]->contour_points;
					m_hbm_contours->Right_Knee_upper[i]->contour_points = m_hbm_contours->Right_Knee_upper[i]->enlarge_contour(conptsrk, sum1);
					std::vector<Node*> conptslk = m_hbm_contours->Left_Knee_upper[i]->contour_points;
					m_hbm_contours->Left_Knee_upper[i]->contour_points = m_hbm_contours->Left_Knee_upper[i]->enlarge_contour(conptslk, sum1);
					sum1 = sum1 + del1;
					// enlargement of contours






					int idrk = m_hbm_contours->Right_Knee_upper[i]->contid;

					repo.translate_contour(contm, idrk,  dist1, a, b);

					dist3 = cumulative_distance1[i] * (gebod_value[4] - gebod_value[23]) / (body_value[4] - body_value[23]) - cumulative_distance1[i];

					if (i != 0)
						repo.translate_contour(contm, idrk,  dist3, m_hbm_contours->Right_Knee_upper[i - 1]->centroid, m_hbm_contours->Right_Knee_upper[i]->centroid);
					else
						repo.translate_contour(contm, idrk, dist3, a, e);


					
					int idlk = m_hbm_contours->Left_Knee_upper[i]->contid;

					repo.translate_contour(contm, idlk , dist2, c, d);

					dist4 = cumulative_distance2[i] * (gebod_value[4] - gebod_value[23]) / (body_value[4] - body_value[23]) - cumulative_distance2[i];
					
					if (i != 0)
						repo.translate_contour(contm, idlk, dist4, m_hbm_contours->Left_Knee_upper[i - 1]->centroid, m_hbm_contours->Left_Knee_upper[i]->centroid);
					else
						repo.translate_contour(contm,idlk, dist4, c, f);


					next = i;


					for (int w = 0; w < m_hbm_contours->Right_Knee_upper.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Knee_upper.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Knee_upper.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Knee_upper.at(i)->contour_points.at(w));
					}


				}

				
				
				
				
				for (int i = 0; i<m_hbm_contours->Right_Thigh.size(); i++)
				{



					for (int w = 0; w < m_hbm_contours->Right_Thigh.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Thigh.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Thigh.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Thigh.at(i)->contour_points.at(w));
					}




					// enlarge contours
					std::vector<Node*> conptsrt = m_hbm_contours->Right_Thigh[i]->contour_points;
					m_hbm_contours->Right_Thigh[i]->contour_points = m_hbm_contours->Right_Thigh[i]->enlarge_contour(conptsrt, sum1);
					std::vector<Node*> conptslt = m_hbm_contours->Left_Thigh[i]->contour_points;
					m_hbm_contours->Left_Thigh[i]->contour_points = m_hbm_contours->Left_Thigh[i]->enlarge_contour(conptslt, sum1);
					sum1 = sum1 + del1;
					// enlarge contours


					int idrt = m_hbm_contours->Right_Thigh[i]->contid;

					repo.translate_contour(contm, idrt, dist1, a, b);

					dist3 = cumulative_distance1[next] * (gebod_value[4] - gebod_value[23]) / (body_value[4] - body_value[23]) - cumulative_distance1[next];
					
					if (i != 0)
						repo.translate_contour(contm,idrt, dist3, m_hbm_contours->Right_Thigh[i - 1]->centroid, m_hbm_contours->Right_Thigh[i]->centroid);
					else
						repo.translate_contour(contm, idrt, dist3, l, g);

					
					int idlt = m_hbm_contours->Left_Thigh[i]->contid;
					repo.translate_contour(contm, idlt, dist2, c, d);

					dist4 = cumulative_distance2[next] * (gebod_value[4] - gebod_value[23]) / (body_value[4] - body_value[23]) - cumulative_distance2[next];
					if (i != 0)
						repo.translate_contour(contm, idlt, dist4, m_hbm_contours->Left_Thigh[i - 1]->centroid, m_hbm_contours->Left_Thigh[i]->centroid);
					else
						repo.translate_contour(contm, idlt , dist4, m, h);



					for (int w = 0; w < m_hbm_contours->Right_Thigh.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Thigh.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Thigh.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Thigh.at(i)->contour_points.at(w));
					}




				}

				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = c_dist2 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();
				centroid_distance2.clear();
				cumulative_distance2.clear();

				
				
				
				
				/***********************************Hip*********************************/
				
				//---------------Hip----------------------
				Node mid1;
				double mid1x, mid1y, mid1z;
				mid1x = (m_hbm_contours->Right_Thigh[m_hbm_contours->Right_Thigh.size() - 1]->centroid.getCoordX() + m_hbm_contours->Left_Thigh[m_hbm_contours->Left_Thigh.size() - 1]->centroid.getCoordX()) / 2;
//				yhip = (m_hbm_contours->Right_Thigh[m_hbm_contours->Right_Thigh.size() - 1]->centroid.getCoordY() + m_hbm_contours->Left_Thigh[m_hbm_contours->Left_Thigh.size() - 1]->centroid.getCoordY()) / 2;
				mid1y = 0;
				mid1z = (m_hbm_contours->Right_Thigh[m_hbm_contours->Right_Thigh.size() - 1]->centroid.getCoordZ() + m_hbm_contours->Left_Thigh[m_hbm_contours->Left_Thigh.size() - 1]->centroid.getCoordZ()) / 2;
				mid1.setCoord(mid1x, mid1y, mid1z);
				

				Node mid2;
				double mid2x, mid2y, mid2z;

				Node rtmodc = m_hbm_contours->Right_Thigh[m_hbm_contours->Right_Thigh.size() - 1]->centroid_calculation();
				Node ltmodc = m_hbm_contours->Left_Thigh[m_hbm_contours->Left_Thigh.size() - 1]->centroid_calculation();
				mid2x = (rtmodc.getCoordX() + ltmodc.getCoordX() ) / 2;
				mid2y = (rtmodc.getCoordY() + ltmodc.getCoordY()) / 2;
				mid2z = (rtmodc.getCoordZ() + ltmodc.getCoordZ()) / 2;
				mid2.setCoord(mid2x, mid2y, mid2z);

				dist1 = repo.distance(mid1, mid2);
				del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;

				division = m_hbm_contours->Hip.size() - 18;

				del1 = (ratios[13] - ratios[15]) / (division);

				del2 = (ratios[14] - ratios[16]) / (division);

				sum1 = ratios[15];

				sum2 = ratios[16];

				a = m_hbm_contours->Hip[0]->centroid;

				dist = repo.distance(mid1, a);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);

				



				for (int i = 1; i<m_hbm_contours->Hip.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Hip[i - 1]->centroid, m_hbm_contours->Hip[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
				}

				for (int i = 0; i<m_hbm_contours->Hip.size(); i++)
				{


					for (int w = 0; w < m_hbm_contours->Hip.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Hip.at(i)->contour_points.at(w));
					}






					int idhip = m_hbm_contours->Hip[i]->contid;

					repo.translate_contour(contm, idhip, dist1, mid1, mid2);

					dist3 = cumulative_distance1[i] * (gebod_value[4] - gebod_value[23]) / (body_value[4] - body_value[23]) - cumulative_distance1[i];
					
					if (i != 0)
						repo.translate_contour(contm, idhip , dist3, m_hbm_contours->Hip[i - 1]->centroid, m_hbm_contours->Hip[i]->centroid);
					else
						repo.translate_contour(contm, idhip, dist3, mid1, a);

	/*				if (i<18)
					{
						dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->c_modified.R1 = dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->c_modified.R1 * sum1;
						dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->c_modified.R2 = dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->c_modified.R2 * sum2;
						dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->generate_circle(true);
					}
					else
					{
						sum1 = sum1 + del1;
						dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->c_modified.R1 = dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->c_modified.R1 * sum1;

						sum2 = sum2 + del2;
						dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->c_modified.R2 = dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->c_modified.R2 * sum2;
						dynamic_pointer_cast<circle_contour>(hbm_contours.Hip[i])->generate_circle(true);
					}
					*/


					for (int w = 0; w < m_hbm_contours->Hip.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Hip.at(i)->contour_points.at(w));
					}




				}

				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();




				/**************************Abdomen**************************************************/


				//---------------Abdomen---------------------------------

				del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;

				division = m_hbm_contours->Abdomen.size();

				del1 = (ratios[11] - ratios[13]) / (division);

				del2 = (ratios[12] - ratios[14]) / (division);

				sum1 = ratios[13];

				sum2 = ratios[14];

				a = m_hbm_contours->Hip[m_hbm_contours->Hip.size() - 1]->centroid;
				
				b = m_hbm_contours->Hip[m_hbm_contours->Hip.size() - 1]->centroid_calculation();
				m_hbm_contours->Hip[m_hbm_contours->Hip.size() - 1]->modified_centroid = b;
				
				c = m_hbm_contours->Abdomen[0]->centroid;
				
				dist1 = repo.distance(a, b);

				dist = repo.distance(a, c);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);


				for (int i = 1; i<m_hbm_contours->Abdomen.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Abdomen[i - 1]->centroid, m_hbm_contours->Abdomen[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
				}

				for (int i = 0; i<m_hbm_contours->Abdomen.size(); i++)
				{

					for (int w = 0; w < m_hbm_contours->Abdomen.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Abdomen.at(i)->contour_points.at(w));
					}



					int idabd = m_hbm_contours->Abdomen[i]->contid;

					repo.translate_contour(contm, idabd, dist1, a, b);

					dist3 = cumulative_distance1[i] * (gebod_value[2] - gebod_value[4]) / (body_value[2] - body_value[4]) - cumulative_distance1[i];
					if (i != 0)
						repo.translate_contour(contm,idabd, dist3, m_hbm_contours->Abdomen[i - 1]->centroid, m_hbm_contours->Abdomen[i]->centroid);
					else
						repo.translate_contour(contm, idabd, dist3, a, c);

					sum1 = sum1 + del1;
					
					
					/*
					dynamic_pointer_cast<circle_contour>(hbm_contours.Abdomen[i])->c_modified.R1 = dynamic_pointer_cast<circle_contour>(hbm_contours.Abdomen[i])->c_modified.R1 * sum1;

					sum2 = sum2 + del2;
					dynamic_pointer_cast<circle_contour>(hbm_contours.Abdomen[i])->c_modified.R2 = dynamic_pointer_cast<circle_contour>(hbm_contours.Abdomen[i])->c_modified.R2 * sum2;
					dynamic_pointer_cast<circle_contour>(hbm_contours.Abdomen[i])->generate_circle(true);
					*/

					for (int w = 0; w < m_hbm_contours->Abdomen.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Abdomen.at(i)->contour_points.at(w));
					}


				}

				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();




				//---------------------Thorax------------------

				del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;

				division = m_hbm_contours->Thorax.size();

				del2 = (ratios[10] - ratios[12]) / (division);

				sum1 = ratios[11];

				sum2 = ratios[12];

				a = m_hbm_contours->Abdomen[m_hbm_contours->Abdomen.size() - 1]->centroid;
				
				b = m_hbm_contours->Abdomen[m_hbm_contours->Abdomen.size() - 1]->centroid_calculation();
				m_hbm_contours->Abdomen[m_hbm_contours->Abdomen.size() - 1]->modified_centroid = b;

				c = m_hbm_contours->Thorax[0]->centroid;
				
				dist1 = repo.distance(a, b);

				dist = repo.distance(a, c);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);


				for (int i = 1; i<m_hbm_contours->Thorax.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Thorax[i - 1]->centroid, m_hbm_contours->Thorax[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
				}

				for (int i = 0; i<m_hbm_contours->Thorax.size(); i++)
				{


					for (int w = 0; w < m_hbm_contours->Thorax.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Thorax.at(i)->contour_points.at(w));
					}


					int idthorax = m_hbm_contours->Thorax[i]->contid;

					repo.translate_contour(contm,idthorax, dist1, a, b);

					dist3 = cumulative_distance1[i] * (gebod_value[2] - gebod_value[4]) / (body_value[2] - body_value[4]) - cumulative_distance1[i];
					if (i != 0)
						repo.translate_contour(contm,idthorax, dist3, m_hbm_contours->Thorax[i - 1]->centroid, m_hbm_contours->Thorax[i]->centroid);
					else
						repo.translate_contour(contm,idthorax, dist3, a, c);

					/*dynamic_pointer_cast<circle_contour>(hbm_contours.Thorax[i])->c_modified.R1 = dynamic_pointer_cast<circle_contour>(hbm_contours.Thorax[i])->c_modified.R1 * sum1;

					sum2 = sum2 + del2;
					dynamic_pointer_cast<circle_contour>(hbm_contours.Thorax[i])->c_modified.R2 = dynamic_pointer_cast<circle_contour>(hbm_contours.Thorax[i])->c_modified.R2 * sum2;
					dynamic_pointer_cast<circle_contour>(hbm_contours.Thorax[i])->generate_circle(true);
					*/
				
					for (int w = 0; w < m_hbm_contours->Thorax.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Thorax.at(i)->contour_points.at(w));
					}



				}

				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();





				
				/***********************************Neck*********************************/





				//---------------------Neck----------------------

				division = m_hbm_contours->Neck.size();

				del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;

				del1 = (ratios[9] - ratios[11]) / (division);

				del2 = (ratios[9] - ratios[10]) / (division);

				sum1 = ratios[11];

				sum2 = ratios[10];

				a = m_hbm_contours->Thorax[m_hbm_contours->Thorax.size() - 1]->centroid;
				
				b = m_hbm_contours->Thorax[m_hbm_contours->Thorax.size() - 1]->centroid_calculation();
				m_hbm_contours->Thorax[m_hbm_contours->Thorax.size() - 1]->modified_centroid = b;

				c = m_hbm_contours->Neck[0]->centroid;
				dist1 = repo.distance(a, b);

				dist = repo.distance(a, c);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);


				for (int i = 1; i<m_hbm_contours->Neck.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Neck[i - 1]->centroid, m_hbm_contours->Neck[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
				}

				double ratio = (gebod_value[1] - gebod_value[2] - gebod_value[8]) / (body_value[1] - body_value[2] - body_value[8]);

				for (int i = 0; i<m_hbm_contours->Neck.size(); i++)
				{

					for (int w = 0; w < m_hbm_contours->Neck.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Neck.at(i)->contour_points.at(w));
					}



					int idneck = m_hbm_contours->Neck[i]->contid;
					repo.translate_contour(contm,idneck, dist1, a, b);

					dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];
					if (i != 0)
						repo.translate_contour(contm, idneck,dist3, m_hbm_contours->Neck[i - 1]->centroid, m_hbm_contours->Neck[i]->centroid);
					else
						repo.translate_contour(contm,idneck, dist3, a, c);

					/*
					sum1 = sum1 + del1;
					dynamic_pointer_cast<circle_contour>(hbm_contours.Neck[i])->c_modified.R1 = dynamic_pointer_cast<circle_contour>(hbm_contours.Neck[i])->c_modified.R1 * sum1;

					sum2 = sum2 + del2;
					dynamic_pointer_cast<circle_contour>(hbm_contours.Neck[i])->c_modified.R2 = dynamic_pointer_cast<circle_contour>(hbm_contours.Neck[i])->c_modified.R2 * sum2;
					dynamic_pointer_cast<circle_contour>(hbm_contours.Neck[i])->generate_circle(true);
					*/

					for (int w = 0; w < m_hbm_contours->Neck.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Neck.at(i)->contour_points.at(w));
					}


				}

				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();





				/******************************************Head*********************************/

				
				//--------------------------Head-------------------------

				division = 70;

				del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;

				del1 = (ratios[6] - ratios[9]) / (division);

				del2 = (ratios[7] - ratios[9]) / (division);

				sum1 = ratios[9];

				sum2 = ratios[9];

				a = m_hbm_contours->Neck[m_hbm_contours->Neck.size() - 1]->centroid;
				
				b = m_hbm_contours->Neck[m_hbm_contours->Neck.size() - 1]->centroid_calculation();
				m_hbm_contours->Neck[m_hbm_contours->Neck.size() - 1]->modified_centroid = b;

				c = m_hbm_contours->Head[0]->centroid;
				
				dist1 = repo.distance(a, b);

				dist = repo.distance(a, c);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);


				for (int i = 1; i<m_hbm_contours->Head.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Head[i - 1]->centroid, m_hbm_contours->Head[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
				}

				ratio = (gebod_value[8]) / (body_value[8]);

				for (int i = 0; i<m_hbm_contours->Head.size(); i++)
				{


					for (int w = 0; w < m_hbm_contours->Head.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Head.at(i)->contour_points.at(w));
					}


					int idhead = m_hbm_contours->Head[i]->contid;

					repo.translate_contour(contm,idhead, dist1, a, b);

					dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];
					if (i != 0)
						repo.translate_contour(contm,idhead, dist3, m_hbm_contours->Head[i - 1]->centroid, m_hbm_contours->Head[i]->centroid);
					else
						repo.translate_contour(contm,idhead, dist3, a, c);
					if (i < division)
					{
						sum1 = sum1 + del1;
						sum2 = sum2 + del2;
					}
					/*
					dynamic_pointer_cast<circle_contour>(hbm_contours.Head[i])->c_modified.R1 = dynamic_pointer_cast<circle_contour>(hbm_contours.Head[i])->c_modified.R1 * sum1;
					dynamic_pointer_cast<circle_contour>(hbm_contours.Head[i])->c_modified.R2 = dynamic_pointer_cast<circle_contour>(hbm_contours.Head[i])->c_modified.R2 * sum2;
					dynamic_pointer_cast<circle_contour>(hbm_contours.Head[i])->generate_circle(true);
					*/

					for (int w = 0; w < m_hbm_contours->Head.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Head.at(i)->contour_points.at(w));
					}



				}

				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();


				



				/********************************************Hand Forearm*********************************************/


				//------------------------Hand Forearm------------------------

				del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;
				division = m_hbm_contours->Right_Forearm.size();

				del1 = (ratios[21] - ratios[22]) / (division);

				division = m_hbm_contours->Right_Elbow_lower.size();

				del2 = (ratios[20] - ratios[21]) / (division);

				sum1 = ratios[22] + del1;

				sum2 = ratios[21] + del2;

				ratio = (gebod_value[18] - gebod_value[33]) / (body_value[18]);

				a = m_hbm_contours->Right_Palm[m_hbm_contours->Right_Palm.size() - 1]->centroid;
				b = m_hbm_contours->Right_Forearm[m_hbm_contours->Right_Palm.size() - 1]->centroid;
				c = m_hbm_contours->Left_Palm[m_hbm_contours->Left_Palm.size() - 1]->centroid;
				d = m_hbm_contours->Left_Forearm[m_hbm_contours->Left_Palm.size() - 1]->centroid;
				e = m_hbm_contours->Right_Forearm[0]->centroid;
				f = m_hbm_contours->Left_Forearm[0]->centroid;
				g = m_hbm_contours->Right_Elbow_lower[0]->centroid;
				h = m_hbm_contours->Left_Elbow_lower[0]->centroid;


				dist = repo.distance(a, e);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);
				dist = repo.distance(c, f);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);

				for (int i = 1; i<m_hbm_contours->Right_Forearm.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Forearm[i - 1]->centroid, m_hbm_contours->Right_Forearm[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
					dist = repo.distance(m_hbm_contours->Left_Forearm[i - 1]->centroid, m_hbm_contours->Left_Forearm[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}

				l = m_hbm_contours->Right_Forearm[m_hbm_contours->Right_Forearm.size() - 1]->centroid_calculation();
				m = m_hbm_contours->Left_Forearm[m_hbm_contours->Left_Forearm.size() - 1]->centroid_calculation();

				dist = repo.distance(b, g);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);
				dist = repo.distance(d, h);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);

				for (int i = 1; i<m_hbm_contours->Right_Elbow_lower.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Elbow_lower[i - 1]->centroid, m_hbm_contours->Right_Elbow_lower[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
					dist = repo.distance(m_hbm_contours->Left_Elbow_lower[i - 1]->centroid, m_hbm_contours->Left_Elbow_lower[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}

				//dist1 = distance(e,l);
				//dist2 = distance(f,m);

				for (int i = 0; i<m_hbm_contours->Right_Forearm.size(); i++)
				{


					for (int w = 0; w < m_hbm_contours->Right_Forearm.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Forearm.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_Forearm.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Forearm.at(i)->contour_points.at(w));
					}


					std::vector<Node*> conptsrf = m_hbm_contours->Right_Forearm.at(i)->contour_points;
					m_hbm_contours->Right_Forearm.at(i)->contour_points = m_hbm_contours->Right_Forearm[i]->enlarge_contour(conptsrf, sum1);
					
					std::vector<Node*> conptslf = m_hbm_contours->Left_Forearm.at(i)->contour_points;
					m_hbm_contours->Left_Forearm.at(i)->contour_points = m_hbm_contours->Left_Forearm[i]->enlarge_contour(conptslf, sum1);
					sum1 = sum1 + del1;

					//translate_contour(hbm_contours.Right_Forearm[i]->id, dist1, a, b, false);
					int idrf = m_hbm_contours->Right_Forearm[i]->contid;

					dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];
					
					if (i != 0)
						repo.translate_contour(contm, idrf , dist3, m_hbm_contours->Right_Forearm[i - 1]->centroid, m_hbm_contours->Right_Forearm[i]->centroid);
					else
						repo.translate_contour(contm, idrf , dist3, a, e);


					//translate_contour(hbm_contours.Left_Forearm[i]->id, dist2, c, d, false);

					int idlf = m_hbm_contours->Left_Forearm[i]->contid;
					dist4 = cumulative_distance2[i] * (ratio)-cumulative_distance2[i];
					if (i != 0)
						repo.translate_contour(contm, idlf,  dist4, m_hbm_contours->Left_Forearm[i - 1]->centroid, m_hbm_contours->Left_Forearm[i]->centroid);
					else
						repo.translate_contour(contm, idlf,  dist4, c, f);


					next = i;


					for (int w = 0; w < m_hbm_contours->Right_Forearm.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Forearm.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_Forearm.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Forearm.at(i)->contour_points.at(w));
					}



				}

				for (int i = 0; i<m_hbm_contours->Right_Elbow_lower.size(); i++)
				{


					for (int w = 0; w < m_hbm_contours->Right_Elbow_lower.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Elbow_lower.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_Elbow_lower.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Elbow_lower.at(i)->contour_points.at(w));
					}


					std::vector<Node*> conptsrel = m_hbm_contours->Right_Elbow_lower.at(i)->contour_points;
					m_hbm_contours->Right_Elbow_lower.at(i)->contour_points = m_hbm_contours->Right_Elbow_lower[i]->enlarge_contour(conptsrel, sum1);

					std::vector<Node*> conptslel = m_hbm_contours->Left_Elbow_lower.at(i)->contour_points;
					m_hbm_contours->Left_Elbow_lower.at(i)->contour_points = m_hbm_contours->Left_Elbow_lower[i]->enlarge_contour(conptslel, sum1);

					sum2 = sum2 + del2;

					//translate_contour(hbm_contours.Right_Elbow_lower[i]->id, dist1, e, l, false);

					int idrel = m_hbm_contours->Right_Elbow_lower[i]->contid;

					dist3 = cumulative_distance1[next] * (ratio)-cumulative_distance1[next];
					if (i != 0)
						repo.translate_contour(contm,idrel, dist3, m_hbm_contours->Right_Elbow_lower[i - 1]->centroid, m_hbm_contours->Right_Elbow_lower[i]->centroid);
					else
						repo.translate_contour(contm,idrel, dist3, b, g);

					//translate_contour(hbm_contours.Left_Elbow_lower[i]->id, dist2, f, m, false);

					int idlel = m_hbm_contours->Left_Elbow_lower[i]->contid;
					dist4 = cumulative_distance2[next] * (ratio)-cumulative_distance2[next];
					if (i != 0)
						repo.translate_contour(contm,idlel, dist4, m_hbm_contours->Left_Elbow_lower[i - 1]->centroid, m_hbm_contours->Left_Elbow_lower[i]->centroid);
					else
						repo.translate_contour(contm,idlel, dist4, d, h);



					for (int w = 0; w < m_hbm_contours->Right_Elbow_lower.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Elbow_lower.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_Elbow_lower.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Elbow_lower.at(i)->contour_points.at(w));
					}



				}

				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = c_dist2 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();
				centroid_distance2.clear();
				cumulative_distance2.clear();




				/*****************************************Biceps***************************************/










				//--------------------------Hand Biceps---------------------

				del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;
				division = m_hbm_contours->Right_Elbow_upper.size() + 347;

				del1 = (ratios[19] - ratios[20]) / (division);

				sum1 = ratios[22] + del1;

				ratio = (gebod_value[16]) / (body_value[16]);

				a = m_hbm_contours->Right_Elbow_lower[m_hbm_contours->Right_Elbow_lower.size() - 1]->centroid;
				b = m_hbm_contours->Right_Elbow_lower[m_hbm_contours->Right_Elbow_lower.size() - 1]->centroid_calculation();
				c = m_hbm_contours->Left_Elbow_lower[m_hbm_contours->Left_Elbow_lower.size() - 1]->centroid;
				d = m_hbm_contours->Left_Elbow_lower[m_hbm_contours->Left_Elbow_lower.size() - 1]->centroid_calculation();
				e = m_hbm_contours->Right_Elbow_upper[0]->centroid;
				f = m_hbm_contours->Left_Elbow_upper[0]->centroid;
				g = m_hbm_contours->Right_Biceps[0]->centroid;
				h = m_hbm_contours->Left_Biceps[0]->centroid;


				dist = repo.distance(a, e);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);
				dist = repo.distance(c, f);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);

				for (int i = 1; i<m_hbm_contours->Right_Elbow_upper.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Elbow_upper[i - 1]->centroid, m_hbm_contours->Right_Elbow_upper[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
					dist = repo.distance(m_hbm_contours->Left_Elbow_upper[i - 1]->centroid, m_hbm_contours->Left_Elbow_upper[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}

				l = m_hbm_contours->Right_Forearm[m_hbm_contours->Right_Forearm.size() - 1]->centroid;
				m = m_hbm_contours->Left_Forearm[m_hbm_contours->Left_Forearm.size() - 1]->centroid;

				dist = repo.distance(l, g);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);
				dist = repo.distance(m, h);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);

				for (int i = 1; i<m_hbm_contours->Right_Biceps.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Biceps[i - 1]->centroid, m_hbm_contours->Right_Biceps[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
					dist = repo.distance(m_hbm_contours->Left_Biceps[i - 1]->centroid, m_hbm_contours->Left_Biceps[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}

				dist1 = repo.distance(a, b);
				dist2 = repo.distance(c, d);

				for (int i = 0; i<m_hbm_contours->Right_Elbow_upper.size(); i++)
				{



					for (int w = 0; w < m_hbm_contours->Right_Elbow_upper.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Elbow_upper.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_Elbow_upper.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Elbow_upper.at(i)->contour_points.at(w));
					}



					std::vector<Node*> conptsreu = m_hbm_contours->Right_Elbow_upper[i]->contour_points;
					m_hbm_contours->Right_Elbow_upper[i]->contour_points = m_hbm_contours->Right_Elbow_upper[i]->enlarge_contour(conptsreu, sum1);

					std::vector<Node*> conptsleu = m_hbm_contours->Left_Elbow_upper[i]->contour_points;
					m_hbm_contours->Left_Elbow_upper[i]->contour_points = m_hbm_contours->Left_Elbow_upper[i]->enlarge_contour(conptsleu, sum1);

					sum1 = sum1 + del1;

					int idreu = m_hbm_contours->Right_Elbow_upper[i]->contid;
					repo.translate_contour(contm,idreu, dist1, a, b);

					dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];
					if (i != 0)
						repo.translate_contour(contm,idreu, dist3, m_hbm_contours->Right_Elbow_upper[i - 1]->centroid, m_hbm_contours->Right_Elbow_upper[i]->centroid);
					else
						repo.translate_contour(contm,idreu, dist3, a, e);


					int idleu = m_hbm_contours->Left_Elbow_upper[i]->contid;
					repo.translate_contour(contm,idleu, dist2, c, d);

					dist4 = cumulative_distance2[i] * (ratio)-cumulative_distance2[i];
					if (i != 0)
						repo.translate_contour(contm,idleu, dist4, m_hbm_contours->Left_Elbow_upper[i - 1]->centroid, m_hbm_contours->Left_Elbow_upper[i]->centroid);
					else
						repo.translate_contour(contm,idleu, dist4, c, f);

					next = i;






					for (int w = 0; w < m_hbm_contours->Right_Elbow_upper.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Elbow_upper.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_Elbow_upper.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Elbow_upper.at(i)->contour_points.at(w));
					}




				}

				for (int i = 0; i<m_hbm_contours->Right_Biceps.size(); i++)
				{



					for (int w = 0; w < m_hbm_contours->Right_Biceps.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Biceps.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_Biceps.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Biceps.at(i)->contour_points.at(w));
					}



					if (i < 347)
					{

						std::vector<Node*> conptsrb = m_hbm_contours->Right_Biceps.at(i)->contour_points;
						m_hbm_contours->Right_Biceps.at(i)->contour_points = m_hbm_contours->Right_Biceps[i]->enlarge_contour(conptsrb, sum1);

						std::vector<Node*> conptslb = m_hbm_contours->Left_Biceps.at(i)->contour_points;
						m_hbm_contours->Left_Biceps.at(i)->contour_points = m_hbm_contours->Left_Biceps[i]->enlarge_contour(conptslb, sum1);


						sum1 = sum1 + del1;
					}
					else
					{


						std::vector<Node*> conptsrb = m_hbm_contours->Right_Biceps.at(i)->contour_points;
						m_hbm_contours->Right_Biceps.at(i)->contour_points = m_hbm_contours->Right_Biceps[i]->enlarge_contour(conptsrb, sum1);

						std::vector<Node*> conptslb = m_hbm_contours->Left_Biceps.at(i)->contour_points;
						m_hbm_contours->Left_Biceps.at(i)->contour_points = m_hbm_contours->Left_Biceps[i]->enlarge_contour(conptslb, sum1);

					}

					int rbid = m_hbm_contours->Right_Biceps[i]->contid;

					repo.translate_contour(contm,rbid, dist1, a, b);

					dist3 = cumulative_distance1[next] * (ratio)-cumulative_distance1[next];
					if (i != 0)
						repo.translate_contour(contm,rbid, dist3, m_hbm_contours->Right_Biceps[i - 1]->centroid, m_hbm_contours->Right_Biceps[i]->centroid);
					else
						repo.translate_contour(contm,rbid, dist3, l, g);

					int lbid = m_hbm_contours->Left_Biceps[i]->contid;
					
					repo.translate_contour(contm,lbid, dist2, c, d);

					dist4 = cumulative_distance2[next] * (ratio)-cumulative_distance2[next];
					if (i != 0)
						repo.translate_contour(contm,lbid, dist4, m_hbm_contours->Left_Biceps[i - 1]->centroid, m_hbm_contours->Left_Biceps[i]->centroid);
					else
						repo.translate_contour(contm,lbid, dist4, m, h);





					for (int w = 0; w < m_hbm_contours->Right_Biceps.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Biceps.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_Biceps.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Biceps.at(i)->contour_points.at(w));
					}



				}

				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = c_dist2 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();
				centroid_distance2.clear();
				cumulative_distance2.clear();





				/****************************Biceps to shoulder*******************************/










				//--------------------------Biceps to Shoulder---------------------------

				a = m_hbm_contours->Right_Biceps[m_hbm_contours->Right_Biceps.size() - 1]->centroid;
				b = m_hbm_contours->Right_Biceps[m_hbm_contours->Right_Biceps.size() - 1]->centroid_calculation();
				c = m_hbm_contours->Left_Biceps[m_hbm_contours->Left_Biceps.size() - 1]->centroid;
				d = m_hbm_contours->Left_Biceps[m_hbm_contours->Left_Biceps.size() - 1]->centroid_calculation();
				e = m_hbm_contours->Right_biceps_to_shoulder[0]->centroid;
				f = m_hbm_contours->Left_biceps_to_shoulder[0]->centroid;

				dist = repo.distance(a, e);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);
				dist = repo.distance(c, f);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);

				for (int i = 1; i<m_hbm_contours->Right_biceps_to_shoulder.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_biceps_to_shoulder[i - 1]->centroid, m_hbm_contours->Right_biceps_to_shoulder[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);
					dist = repo.distance(m_hbm_contours->Left_biceps_to_shoulder[i - 1]->centroid, m_hbm_contours->Left_biceps_to_shoulder[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}

				dist1 = repo.distance(a, b);
				dist2 = repo.distance(c, d);

				for (int i = 0; i<m_hbm_contours->Right_biceps_to_shoulder.size(); i++)
				{


					for (int w = 0; w < m_hbm_contours->Right_biceps_to_shoulder.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_biceps_to_shoulder.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_biceps_to_shoulder.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_biceps_to_shoulder.at(i)->contour_points.at(w));
					}


					int rbtsid = m_hbm_contours->Right_biceps_to_shoulder[i]->contid;
					repo.translate_contour(contm,rbtsid, dist1, a, b);

					dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];
					if (i != 0)
						repo.translate_contour(contm,rbtsid, dist3, m_hbm_contours->Right_biceps_to_shoulder[i - 1]->centroid, m_hbm_contours->Right_biceps_to_shoulder[i]->centroid);
					else
						repo.translate_contour(contm,rbtsid, dist3, a, e);


					int lbtsid = m_hbm_contours->Left_biceps_to_shoulder[i]->contid;
					repo.translate_contour(contm,lbtsid, dist2, c, d);

					dist4 = cumulative_distance2[i] * (ratio)-cumulative_distance2[i];
					if (i != 0)
						repo.translate_contour(contm,lbtsid, dist4, m_hbm_contours->Left_biceps_to_shoulder[i - 1]->centroid, m_hbm_contours->Left_biceps_to_shoulder[i]->centroid);
					else
						repo.translate_contour(contm,lbtsid, dist4, c, f);





					for (int w = 0; w < m_hbm_contours->Right_biceps_to_shoulder.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_biceps_to_shoulder.at(i)->contour_points.at(w));
					}
					for (int w = 0; w < m_hbm_contours->Left_biceps_to_shoulder.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_biceps_to_shoulder.at(i)->contour_points.at(w));
					}







				}

				dist1 = 0; dist2 = 0;
				dist = 0;
				c_dist1 = c_dist2 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();
				centroid_distance2.clear();
				cumulative_distance2.clear();










				
				
				repo.write_delaunay_input_file_3("foot_initial_contours.k", true, all_contours_initial);
				repo.write_delaunay_input_file_3("foot_final_contours.k", true, all_contours_final);
















			}



			void Delaunay_Personalization(set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, contour_detail cont_detail){


				std::cout << "1";
				vector<Node*> list_foot_ini;
				list_foot_ini.clear();
				set<Id> list_foot_ini_ids;
				Entity const& entity5 = meta_ent.entity("right_lower_leg_person");
				std::set<Id> sidnodes_left_foot; //stores node ids in a set
				list_foot_ini_ids = repo.getnodesbypart(entity5, sidnodes_left_foot, fem);


				for (auto it = list_foot_ini_ids.begin(); it != list_foot_ini_ids.end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}

				std::cout << "2";


				vector<Node*> list_foot_inip;
				list_foot_inip.clear();
				set<Id> list_foot_ini_idsp;
				Entity const& entity5p = meta_ent.entity("left_lower_leg_person");
				std::set<Id> sidnodes_left_footp; //stores node ids in a set
				list_foot_ini_idsp = repo.getnodesbypart(entity5p, sidnodes_left_footp, fem);


				for (auto it = list_foot_ini_idsp.begin(); it != list_foot_ini_idsp.end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}


				std::cout << "3";





				vector<Node*> list_foot_inip1;
				list_foot_inip1.clear();
				set<Id> list_foot_ini_idsp1;
				Entity const& entity5p1 = meta_ent.entity("right_foot_person");
				std::set<Id> sidnodes_left_footp1; //stores node ids in a set
				list_foot_ini_idsp1 = repo.getnodesbypart(entity5p1, sidnodes_left_footp1, fem);


				for (auto it = list_foot_ini_idsp1.begin(); it != list_foot_ini_idsp1.end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}

				std::cout << "4";

				vector<Node*> list_foot_inip2;
				list_foot_inip2.clear();
				set<Id> list_foot_ini_idsp2;
				Entity const& entity5p2 = meta_ent.entity("left_foot_person");
				std::set<Id> sidnodes_left_footp2; //stores node ids in a set
				list_foot_ini_idsp2 = repo.getnodesbypart(entity5p2, sidnodes_left_footp2, fem);


				for (auto it = list_foot_ini_idsp2.begin(); it != list_foot_ini_idsp2.end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}

				std::cout << "5";


				vector<Node*> list_foot_inip3;
				list_foot_inip3.clear();
				set<Id> list_foot_ini_idsp3;
				Entity const& entity5p3 = meta_ent.entity("left_knee_person");
				std::set<Id> sidnodes_left_footp3; //stores node ids in a set
				list_foot_ini_idsp3 = repo.getnodesbypart(entity5p3, sidnodes_left_footp3, fem);


				for (auto it = list_foot_ini_idsp3.begin(); it != list_foot_ini_idsp3.end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}


				std::cout << "6";

				vector<Node*> list_foot_inip4;
				list_foot_inip4.clear();
				set<Id> list_foot_ini_idsp4;
				Entity const& entity5p4 = meta_ent.entity("right_knee_person");
				std::set<Id> sidnodes_left_footp4; //stores node ids in a set
				list_foot_ini_idsp4 = repo.getnodesbypart(entity5p4, sidnodes_left_footp4, fem);


				for (auto it = list_foot_ini_idsp4.begin(); it != list_foot_ini_idsp4.end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}




				std::cout << "7";

				/*******************************************Flesh Nodes*************************************************************************/
				std::vector<point> vec_point;
				vec_point = dmp.call_delaunay("foot_initial_contours.node", "foot_final_contours.node", list_foot_ini);
				for (int i = 0; i < vec_point.size(); i++){
					Node* p = fem1.get<Node>(vec_point.at(i).point_id);
					double x = vec_point.at(i).p_x;
					double y = vec_point.at(i).p_y;
					double z = vec_point.at(i).p_z;
					p->setCoord(x, y, z);
				}












			}


			void Personalization(set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, contour_detail cont_detail){
				



				std::ofstream testing("testing.txt");
				const int MAXLEN = 512;
				char line[MAXLEN];
				double value;
				vector<double> body_value, gebod_value, ratios;
				int ankle_id = 4;
				int calf_id = 144;
				
				std::map<int, Contour*> contm = cont_detail.contour_map;
				testing << "contour_map size" << contm.size() << std::endl;


				ifstream body_data("BodyData.txt");

				while (!body_data.eof())
				{
					body_data.getline(line, MAXLEN, '\n');
					istringstream iss_line(line);
					iss_line >> value;
					body_value.push_back(value);
				}
				body_data.close();


				body_data.open("GEBOD_Dimensions.txt");

				body_data.getline(line, MAXLEN, '\n');
				while (!body_data.eof())
				{
					body_data.getline(line, MAXLEN, '\n');
					istringstream iss_line(line);
					iss_line >> value;
					gebod_value.push_back(value);
				}
				body_data.close();

				for (int i = 0; i<gebod_value.size(); i++)
				{
					ratios.push_back(gebod_value[i] / body_value[i]);
					testing << "ratio:" << gebod_value[i] << "/" << body_value[i] << "   " << ratios.at(i) << std::endl;
				}

				// FOOT

				
				std::reverse(m_hbm_contours->Right_Foot.begin(), m_hbm_contours->Right_Foot.end());
				std::reverse(m_hbm_contours->Left_Foot.begin(), m_hbm_contours->Left_Foot.end());
				std::reverse(m_hbm_contours->Right_Ankle_to_Calf.begin(), m_hbm_contours->Right_Ankle_to_Calf.end());
				std::reverse(m_hbm_contours->Left_Ankle_to_Calf.begin(), m_hbm_contours->Left_Ankle_to_Calf.end());
				std::reverse(m_hbm_contours->Right_Knee_lower.begin(), m_hbm_contours->Right_Knee_lower.end());
				std::reverse(m_hbm_contours->Left_Knee_lower.begin(), m_hbm_contours->Left_Knee_lower.end());
//				std::reverse(m_hbm_contours->Right_Knee_upper.begin(), m_hbm_contours->Right_Knee_upper.end());
//				std::reverse(m_hbm_contours->Left_Knee_upper.begin(), m_hbm_contours->Left_Knee_upper.end());
				std::reverse(m_hbm_contours->Right_Thigh.begin(), m_hbm_contours->Right_Thigh.end());
				std::reverse(m_hbm_contours->Left_Thigh.begin(), m_hbm_contours->Left_Thigh.end());

				
				vector<double> centroid_distance1, cumulative_distance1, centroid_distance2, cumulative_distance2;
			
				double dist = 0, c_dist1 = 0, c_dist2 = 0;
				
			
				
				
				/******************saving all contour points of foot**********************************/
				
				std::vector<Node> all_contours_initial;
				for (int i = 1; i < m_hbm_contours->Right_Foot.size(); i++){
					for (int k = 0; k < m_hbm_contours->Right_Foot.at(i)->contour_points.size(); k++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Foot.at(i)->contour_points.at(k));
					}
				}


				for (int i = 1; i < m_hbm_contours->Left_Foot.size(); i++){
					for (int k = 0; k < m_hbm_contours->Left_Foot.at(i)->contour_points.size(); k++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Foot.at(i)->contour_points.at(k));
					}
				}


				/******************saving all contour points of foot**********************************/



				/*******************************Right Foot Distance Between Two Contours*****************************************************/

				for (int i = 1; i<m_hbm_contours->Right_Foot.size(); i++)
				{

					dist = repo.distance(m_hbm_contours->Right_Foot[i - 1]->centroid, m_hbm_contours->Right_Foot[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);

					dist = repo.distance(m_hbm_contours->Left_Foot[i - 1]->centroid, m_hbm_contours->Left_Foot[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				
				}



				/*******************************Right Foot Distance Between Two Contours*****************************************************/

				double dist1 = 0, dist2 = 0, dist3 = 0, dist4 = 0, dist5 = 0, dist6 = 0;

				Node a = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->centroid;
				Node b = m_hbm_contours->Right_Ankle_to_Calf[0]->centroid;
				Node c = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->centroid;
				Node d = m_hbm_contours->Left_Ankle_to_Calf[0]->centroid;



				std::vector<Node*> con_pts1 = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points;
				testing << con_pts1.size() << "size rf" << std::endl;
				std::vector<Node*> con_pts2 = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->contour_points;
				testing << con_pts2.size() << "size lf" << std::endl;

				std::ofstream cont_points("cont_points.k");
				cont_points << "*NODE";

				for (int i = 1; i < con_pts1.size(); i++){
					cont_points << std::endl << std::setw(8) << i << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordX() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordY() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordZ();
				}
				cont_points << std::endl << "*END";

				m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->enlarge_contour(con_pts1, ratios[28]);


				std::ofstream cont_points1("cont_points1.k");
				cont_points1 << "*NODE";
				for (int i = 0; i < con_pts1.size(); i++){
					cont_points1 << std::endl << std::setw(8) << i << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordX() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordY() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordZ();
				}
				cont_points1 << std::endl << "*END";



				m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->contour_points = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->enlarge_contour(con_pts2, ratios[28]);




				std::ofstream changed_contour("changed_contour.k");
				changed_contour << "*Node";
				std::ofstream changed_contour1("changed_contour1.k");
				changed_contour1 << "*Node";
				int q = 0;


				for (int i = 4; i < m_hbm_contours->Right_Foot.size(); i++){
					int id1 = m_hbm_contours->Right_Foot.at(i)->contid;
					dist1 = (cumulative_distance1[i - 1] - cumulative_distance1[10])*ratios[29] - (cumulative_distance1[i - 1] - cumulative_distance1[10]);
					//dist1 = rfd1.at(i-4);
					repo.translate_contour(contm, id1 , dist1, a, b);
					m_hbm_contours->Right_Foot.at(i)->modified_centroid = m_hbm_contours->Right_Foot.at(i)->centroid_calculation();
					
					int id2 = m_hbm_contours->Left_Foot.at(i)->contid;
//					dist2 = lfd1.at(i-4);
					dist2 = (cumulative_distance2[i - 1] - cumulative_distance2[10])*ratios[29] - (cumulative_distance2[i - 1] - cumulative_distance2[10]);
					repo.translate_contour(contm, id2, dist2, c, d);
					m_hbm_contours->Left_Foot.at(i)->modified_centroid = m_hbm_contours->Left_Foot.at(i)->centroid_calculation();
				}




				std::vector<Node> all_contours_final;
				for (int i = 1; i < m_hbm_contours->Right_Foot.size(); i++){
					for (int k = 0; k < m_hbm_contours->Right_Foot.at(i)->contour_points.size(); k++){
						all_contours_final.push_back(*m_hbm_contours->Right_Foot.at(i)->contour_points.at(k));
					}
				}


				for (int i = 1; i < m_hbm_contours->Left_Foot.size(); i++){
					for (int k = 0; k < m_hbm_contours->Left_Foot.at(i)->contour_points.size(); k++){
						all_contours_final.push_back(*m_hbm_contours->Left_Foot.at(i)->contour_points.at(k));
					}
				}








				c_dist1 = c_dist2 = 0;
				centroid_distance1.clear();
				cumulative_distance1.clear();
				centroid_distance2.clear();
				cumulative_distance2.clear();

				double del1 = 0, del2 = 0, sum1 = 0, sum2 = 0;

				del1 = (ratios[27] - ratios[28]) / 144;   // last no of foot contour

				del2 = (ratios[26] - ratios[27]) / (m_hbm_contours->Right_Ankle_to_Calf.size() - 144 - m_hbm_contours->Right_Knee_lower.size());

				sum1 = ratios[28] + del1;

				sum2 = ratios[27] + del2;

				Node e = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->modified_centroid;
				Node f = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->modified_centroid;

				dist1 = repo.distance(a, e);
				dist2 = repo.distance(c, f);
				cout << "dist1" << dist1 << std::endl;
				cout << "dist2" << dist2 << std::endl;


				/*******************************Lower Leg***************************************/
				
				dist = repo.distance(a, b);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);
				
				dist = repo.distance(c, d);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);
				





				for (int i = 1; i<m_hbm_contours->Right_Ankle_to_Calf.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Ankle_to_Calf.at(i - 1)->centroid, m_hbm_contours->Right_Ankle_to_Calf[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);

					dist = repo.distance(m_hbm_contours->Left_Ankle_to_Calf.at(i - 1)->centroid, m_hbm_contours->Left_Ankle_to_Calf[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}



				Node g = m_hbm_contours->Right_Ankle_to_Calf[m_hbm_contours->Right_Ankle_to_Calf.size() - 1]->centroid;
				Node h = m_hbm_contours->Right_Knee_lower[0]->centroid;
				Node l = m_hbm_contours->Left_Ankle_to_Calf[m_hbm_contours->Right_Ankle_to_Calf.size() - 1]->centroid;
				Node m = m_hbm_contours->Left_Knee_lower[0]->centroid;
				

				dist = repo.distance(g, h);
				c_dist1 = dist;
				centroid_distance1.push_back(dist);
				cumulative_distance1.push_back(c_dist1);

				dist = repo.distance(l, m);
				c_dist2 = dist;
				centroid_distance2.push_back(dist);
				cumulative_distance2.push_back(c_dist2);



				for (int i = 1; i<m_hbm_contours->Right_Knee_lower.size(); i++)
				{
					dist = repo.distance(m_hbm_contours->Right_Knee_lower[i - 1]->centroid, m_hbm_contours->Right_Knee_lower[i]->centroid);
					c_dist1 = c_dist1 + dist;
					centroid_distance1.push_back(dist);
					cumulative_distance1.push_back(c_dist1);

					dist = repo.distance(m_hbm_contours->Left_Knee_lower[i - 1]->centroid, m_hbm_contours->Left_Knee_lower[i]->centroid);
					c_dist2 = c_dist2 + dist;
					centroid_distance2.push_back(dist);
					cumulative_distance2.push_back(c_dist2);
				}






				int next;
				// m_hbm_contours->Right_Ankle_to_Calf.size()




				for (int i = 0; i < m_hbm_contours->Right_Ankle_to_Calf.size(); i++)
				{

					for (int w = 0; w < m_hbm_contours->Right_Ankle_to_Calf.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Ankle_to_Calf.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Ankle_to_Calf.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Ankle_to_Calf.at(i)->contour_points.at(w));
					}



					
					if (i < 144)            // no of last foot contour
					{

						std::vector<Node*> fu = m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points;
						std::vector<Node*> fu1 = m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points;

						m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Right_Ankle_to_Calf[i]->enlarge_contour(fu, sum1);
						m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Left_Ankle_to_Calf[i]->enlarge_contour(fu1, sum1);
						sum1 = sum1 + del1;
					}
					else
					{
						std::vector<Node*> fu = m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points;
						std::vector<Node*> fu1 = m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points;

						m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Right_Ankle_to_Calf[i]->enlarge_contour(fu, sum2);
						m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Left_Ankle_to_Calf[i]->enlarge_contour(fu1, sum2);
						sum2 = sum2 + del2;
					}


					
					dist3 = cumulative_distance1[i] * (gebod_value[23] - gebod_value[29]) / (body_value[23] - body_value[29]) - cumulative_distance1[i];
					int id3 = m_hbm_contours->Right_Ankle_to_Calf.at(i)->contid;
					if (i != 0){
						repo.translate_contour(contm, id3, dist3, m_hbm_contours->Right_Ankle_to_Calf[i - 1]->centroid, m_hbm_contours->Right_Ankle_to_Calf[i]->centroid);
					}
					else{
						repo.translate_contour(contm, id3, dist3, a, b);
					}
					repo.translate_contour(contm, id3, dist1, a, e);

//					m_hbm_contours->Right_Ankle_to_Calf.at(i)->modified_centroid = m_hbm_contours->Right_Ankle_to_Calf.at(i)->centroid_calculation();


					for (int w = 0; w < m_hbm_contours->Right_Ankle_to_Calf.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Ankle_to_Calf.at(i)->contour_points.at(w));
					}



					dist4 = cumulative_distance2[i] * (gebod_value[23] - gebod_value[29]) / (body_value[23] - body_value[29]) - cumulative_distance2[i];
					int id4 = m_hbm_contours->Left_Ankle_to_Calf.at(i)->contid;

					int coid = contm[id4]->contid;
					if (i != 0){
						if (coid != 542 && coid && 543){
							repo.translate_contour(contm, id4, dist4, m_hbm_contours->Left_Ankle_to_Calf[i - 1]->centroid, m_hbm_contours->Left_Ankle_to_Calf[i]->centroid);
							//						repo.translate_contour(contm, id4, dist4, g,b);
						}
						else{
							repo.translate_contour(contm, id4, dist4, g,b);
						}
						}
					else{
						repo.translate_contour(contm, id4, dist4, c, d);
					}


					repo.translate_contour(contm, id4, dist2, c, f);

//					m_hbm_contours->Left_Ankle_to_Calf.at(i)->modified_centroid = m_hbm_contours->Left_Ankle_to_Calf.at(i)->centroid_calculation();

					next = i;


					for (int w = 0; w < m_hbm_contours->Left_Ankle_to_Calf.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Ankle_to_Calf.at(i)->contour_points.at(w));
					}

				}



				

				for (int i = 0; i<m_hbm_contours->Right_Knee_lower.size(); i++)
				{

					for (int w = 0; w < m_hbm_contours->Right_Knee_lower.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Right_Knee_lower.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Knee_lower.at(i)->contour_points.size(); w++){
						all_contours_initial.push_back(*m_hbm_contours->Left_Knee_lower.at(i)->contour_points.at(w));
					}

					std::vector<Node*> gu1 = m_hbm_contours->Right_Knee_lower[i]->contour_points;
					std::vector<Node*> gu2 = m_hbm_contours->Left_Knee_lower[i]->contour_points;

					m_hbm_contours->Right_Knee_lower[i]->contour_points = m_hbm_contours->Right_Knee_lower[i]->enlarge_contour(gu1, sum2);
					m_hbm_contours->Left_Knee_lower[i]->contour_points = m_hbm_contours->Left_Knee_lower[i]->enlarge_contour(gu2, sum2);
					sum2 = sum2 + del2;


					dist3 = cumulative_distance1[next] * (gebod_value[23] - gebod_value[29]) / (body_value[23] - body_value[29]) - cumulative_distance1[next];
					int id5 = m_hbm_contours->Right_Knee_lower.at(i)->contid;
					if (i != 0){
						repo.translate_contour(contm, id5, dist3, m_hbm_contours->Right_Knee_lower[i - 1]->centroid, m_hbm_contours->Right_Knee_lower[i]->centroid);
					}
					else{
						repo.translate_contour(contm, id5, dist3, g, h);
					}
					repo.translate_contour(contm, id5, dist2, a, e);

//					m_hbm_contours->Right_Knee_lower.at(i)->modified_centroid = m_hbm_contours->Right_Knee_lower.at(i)->centroid_calculation();

					dist4 = cumulative_distance2[next] * (gebod_value[23] - gebod_value[29]) / (body_value[23] - body_value[29]) - cumulative_distance2[next];
					int id6 = m_hbm_contours->Left_Knee_lower.at(i)->contid;
					if (i != 0){
						repo.translate_contour(contm, id6, dist4, m_hbm_contours->Left_Knee_lower[i - 1]->centroid, m_hbm_contours->Left_Knee_lower[i]->centroid);
					}
					else{
						repo.translate_contour(contm, id6, dist4, l, m);
					}
					repo.translate_contour(contm, id6, dist2, c, f);

//					m_hbm_contours->Left_Knee_lower.at(i)->modified_centroid = m_hbm_contours->Left_Knee_lower.at(i)->centroid_calculation();

					for (int w = 0; w < m_hbm_contours->Right_Knee_lower.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Right_Knee_lower.at(i)->contour_points.at(w));
					}

					for (int w = 0; w < m_hbm_contours->Left_Knee_lower.at(i)->contour_points.size(); w++){
						all_contours_final.push_back(*m_hbm_contours->Left_Knee_lower.at(i)->contour_points.at(w));
					}

				}



				



				repo.write_delaunay_input_file_3("foot_initial_contours.k", true, all_contours_initial);
				repo.write_delaunay_input_file_3("foot_final_contours.k", true, all_contours_final);














				
				
			}






			void OnrotationFoot(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){



				/******************************* Transform foot (flexion) ********************************************/

				flexion_angle = 58.328 - 30;
				vector<Node*> list_foot_ini;
				list_foot_ini.clear();
				set<Id> list_foot_ini_ids;
				Entity const& entity5 = meta_ent.entity("Left_eg_foot");
				std::set<Id> sidnodes_left_foot; //stores node ids in a set
				list_foot_ini_ids = repo.getnodesbypart(entity5, sidnodes_left_foot, fem);


				for (auto it = list_foot_ini_ids.begin(); it != list_foot_ini_ids.end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}



				list_foot_ini = repo.rotate_points(list_foot_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894


				/******************************* Transform foot (flexion) ********************************************/

				std::ofstream foot_show("foot_show.k");
				foot_show << "*Node";
				for (std::vector<Node*>::iterator it = list_foot_ini.begin(); it != list_foot_ini.end(); ++it) {
					Node* a = *it;
					foot_show << std::endl << setw(8) << a->getId() << setw(16) << a->getCoordX() << setw(16) << a->getCoordY() << setw(16) << a->getCoordZ();
				}
				foot_show << std::endl << "*END";






			}



			
			void delaunaypersona(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){




				vector<Node*> list_foot_ini;
				list_foot_ini.clear();

				

				for (auto it = sidnodes->begin(); it != sidnodes->end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}




				std::cout << "7";

				/*******************************************Flesh Nodes*************************************************************************/
				std::vector<point> vec_point;
				vec_point = dmp.call_delaunay("foot_initial_contours.node", "foot_final_contours.node", list_foot_ini);
				for (int i = 0; i < vec_point.size(); i++){
					Node* p = fem1.get<Node>(vec_point.at(i).point_id);
					double x = vec_point.at(i).p_x;
					double y = vec_point.at(i).p_y;
					double z = vec_point.at(i).p_z;
					p->setCoord(x, y, z);
				}











			}




			void OnFlexionLeftLegKneeFoot(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){



				/******************************* Transform foot (flexion) ********************************************/
				/*
				flexion_angle = 58.328 - 30;
				vector<Node*> list_foot_ini;
				list_foot_ini.clear();
				set<Id> list_foot_ini_ids;
				Entity const& entity5 = meta_ent.entity("Left_eg_foot");
				std::set<Id> sidnodes_left_foot; //stores node ids in a set
				list_foot_ini_ids = repo.getnodesbypart(entity5, sidnodes_left_foot, fem);

				
				for (auto it = list_foot_ini_ids.begin(); it != list_foot_ini_ids.end(); it++)
				{
					list_foot_ini.push_back(fem1.get<Node>(*it));

				}

				
				
				list_foot_ini = repo.rotate_points(list_foot_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
				*/

				/******************************* Transform foot (flexion) ********************************************/
				/*
				std::ofstream foot_show("foot_show.k");
				foot_show << "*Node";
				for (std::vector<Node*>::iterator it = list_foot_ini.begin(); it != list_foot_ini.end(); ++it) {
					Node* a = *it;
					foot_show << std::endl << setw(8) << a->getId() << setw(16) << a->getCoordX() << setw(16) << a->getCoordY() << setw(16) << a->getCoordZ();
				}
				foot_show << std::endl << "*END";

				*/




				/*******************************************Flesh Nodes*************************************************************************/


				std::map<Id, ModCoord> modifiedcord;

				std::ofstream left_lower_leg_flesh("left_lower_leg_flesh.txt");

				std::vector<Node*> Left_dev_lower_leg_ini;
				std::set<Id> Left_dev_lower_leg_ids;
				Entity const& entity2 = meta_ent.entity("full_left_leg_flesh");
				std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
				Left_dev_lower_leg_ids = repo.getnodesbypart(entity2, sidnodes_Left_dev_lower_leg, fem);

				for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
				{
					Left_dev_lower_leg_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
				}

				left_lower_leg_flesh << "size : " << Left_dev_lower_leg_ini.size();

				/*******************************************Flesh Nodes*************************************************************************/
				
				
				std::vector<point> vec_point;
				vec_point = dmp.call_delaunay("Left_knee_contour.node", "Left_knee_contour_final_run.node", Left_dev_lower_leg_ini);
				for (int i = 0; i < vec_point.size(); i++){
					Node* p = fem1.get<Node>(vec_point.at(i).point_id);
					double x = vec_point.at(i).p_x;
					double y = vec_point.at(i).p_y;
					double z = vec_point.at(i).p_z;
					p->setCoord(x, y, z);
				}


				std::ofstream tibia("tibia.k");


				tibia << "*NODE";
				int m = 10000;
				for (std::vector<Node*>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
					Node* a = *it;
					tibia << std::endl << std::setw(8) << a->getId() << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
					m++;
				}
				tibia << "*END";











			}




			void OnFlexionLeftLegKnee_2_parallel(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){








				/*****************************************Step 1***************************************/

				flexion_angle = 58.328 - 30;
				std::vector<Node> flexion_lknee_nodes;
				std::vector<Node> flexion_lknee_nodes_final;
				std::vector<Node> all_bones_initial;
				std::vector<Node> all_bones_final;
				int size_t;
				std::ofstream test("test_result.txt");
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
				vector<Node*> list_patella_ini;
				list_patella_ini.clear();
				set<Id> list_patella_ini_ids;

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
				test << "twist angle : " << twist_angle << std::endl; // 11.1 degree

				/***********************************Step 1*******************************************************/




				/***********************************Step 2*******************************************************/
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
				std::cout << "1" << std::endl;
				list_patella_ini_ids = repo.getnodesbypart(entity1, sidnodes_left_patella, fem);
				std::cout << "2";
				//			test << "patella_ids_size : " << list_patella_ini_ids.size();  // 1272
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
				}



				for (std::vector<Node*>::iterator it = list_patella_ini.begin(); it != list_patella_ini.end(); ++it) {
					all_bones_initial.push_back(**it);
					flexion_lknee_nodes.push_back(**it);
				}


				// patella_flexion
				list_patella_ini = repo.rotate_points(list_patella_ini,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_patella[0], interp_flexion_patella[1], interp_flexion_patella_SIZE, flexion_angle),
					patella_flexion_axis_a, patella_flexion_axis_b);

				// patella twisting
				double twist_angle_patella = -repo.lagrangeInterpolatingPolynomial(interp_twist_patella[0], interp_twist_patella[1], interp_twist_patella_SIZE, flexion_angle);
				list_patella_ini = repo.rotate_points(list_patella_ini,
					twist_angle_patella,
					patella_twist_axis_a, patella_twist_axis_b);


				for (std::vector<Node*>::iterator it = list_patella_ini.begin(); it != list_patella_ini.end(); ++it) {
					all_bones_final.push_back(**it);
					flexion_lknee_nodes_final.push_back(**it);
				}



				/*********************** Rotate Patella ***************************/
				/***********************************Step 2*******************************************************/




				/***********************************Step 3*******************************************************/
				/******************************* Transform femur bone (flexion) ********************************************/

				vector<Node*> list_femur_ini;
				list_femur_ini.clear();
				set<Id> list_femur_ini_ids;
				Entity const& entity3 = meta_ent.entity("Left_femur");
				std::set<Id> sidnodes_left_femur; //stores node ids in a set
				list_femur_ini_ids = repo.getnodesbypart(entity3, sidnodes_left_femur, fem);
				for (auto it = list_femur_ini_ids.begin(); it != list_femur_ini_ids.end(); it++)
				{
					list_femur_ini.push_back(fem1.get<Node>(*it)); //list_patella_+ini is filled with pointer to the nodes of patella
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
				}


				for (std::vector<Node*>::iterator it = list_femur_ini.begin(); it != list_femur_ini.end(); ++it) {
					all_bones_initial.push_back(**it);
					all_bones_final.push_back(**it);
					flexion_lknee_nodes.push_back(**it);
					flexion_lknee_nodes_final.push_back(**it);

				}


				/******************************* Transform femur bone (flexion) ********************************************/
				/***********************************Step 3*******************************************************/



				/***********************************Step 4*******************************************************/
				/*********************** Fibula_Tibia_bone Rotation(rotation of fibula_tibia about patella flexion axis) ***************************/

				/*
				std::vector<Node*> list_fibula_tibia_ini;
				std::set<Id> list_fibula_tibia_ids;
				Entity const& entity2 = meta_ent.entity("Left_Fibula_Tibia");
				std::set<Id> sidnodes_fibula_tibia; //stores node ids in a set
				list_fibula_tibia_ids = repo.getnodesbypart(entity2, sidnodes_fibula_tibia, fem);

				for (auto it = list_fibula_tibia_ids.begin(); it != list_fibula_tibia_ids.end(); it++)
				{
					list_fibula_tibia_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
				}


				for (std::vector<Node*>::iterator it = list_fibula_tibia_ini.begin(); it != list_fibula_tibia_ini.end(); ++it) {
					all_bones_initial.push_back(**it);
					flexion_lknee_nodes.push_back(**it);
				}


//				list_fibula_tibia_ini = repo.rotate_points(list_fibula_tibia_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				for (std::vector<Node*>::iterator it = list_fibula_tibia_ini.begin(); it != list_fibula_tibia_ini.end(); ++it) {
					all_bones_final.push_back(**it);
					flexion_lknee_nodes_final.push_back(**it);
				}


				*/
				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis = femur_flexion_axis) ***************************/
				/***********************************Step 4*******************************************************/



				/***********************************Step 5*******************************************************/
				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/

				size_t = m_hbm_contours->Left_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){

					vector<Node*> cur_contour;
					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Left_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
					}

					cur_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
//					m_hbm_contours->Left_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

//					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
//						flexion_lknee_nodes_final.push_back(**it);
//						m_hbm_contours->Left_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
//					}


				}



				/******************************* Transform the contours (flexion) Thigh Region ********************************************/
				/***********************************Step 5*******************************************************/

				/***********************************Step 6*******************************************************/
				/******************************* Transform the contours (flexion) Thigh Region ********************************************/

				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->Left_Thigh.size();

				for (int j = 0; j<size_t; j++){
					std::vector<Node*> cur_contour;
					cur_contour = m_hbm_contours->Left_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
	//				m_hbm_contours->Left_Thigh.at(j)->modified_contour_points = cur_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
	//					flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Thigh.at(j)->initial_contour_points.push_back(**it);
	//					m_hbm_contours->Left_Thigh.at(j)->final_contour_points.push_back(**it);
					}


				}



				/******************************* Transform the contours (flexion) ********************************************/
				/***********************************Step 6*******************************************************/




				/***********************************Step 7*******************************************************/
				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/

				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 0; j<2; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;
	//				m_hbm_contours->Left_Knee_lower.at(j)->modified_contour_points = rotated_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
	//					flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);
	//					m_hbm_contours->Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
					}

				}

				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/





				/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/

				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 2; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);

					}

					// Flexion the contour
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

//					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
//						flexion_lknee_nodes_final.push_back(**it);
//						m_hbm_contours->Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
//					}

//					m_hbm_contours->Left_Knee_lower.at(j)->modified_contour_points = rotated_contour;

				}

				/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/
				/***********************************Step 7*******************************************************/








				/***********************************Step 8*******************************************************/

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






				/*
				Collection of all contours :
				left_leg_femur : femur (26)
				left_leg_knee : knee (5)
				left_leg_tibia : tibia and lower (62)
				*/



				/***********************************Step 9*******************************************************/

				/********************************** Left Thigh Femur *******************************/

				for (int i = 0; i<m_hbm_contours->Left_Thigh.size(); i++)
				{
					Contour*  temp = m_hbm_contours->Left_Thigh[i];
					m_hbm_contours->left_leg_femur.push_back(temp);             // Left thigh femur filled in left leg femur vector
				}//left_leg_femur_size : 26
				// size of left thigh contour : 26
				// Add one more contour at the begining to avoid the skip nodes during the delaunay process


				/********************************** Left Thigh Femur *******************************/
				/***********************************Step 9*******************************************************/





				std::ofstream node("node.k");



				/***********************************Step 10*******************************************************/

				/******************************* Left Knee upper and lower contour and left ankle to calf contour *********************/

				/***************left knee upper and lower in left_leg_knee****************************************/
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


				/***************left knee upper and lower in left_leg_knee****************************************/
				/***********************************Step 10*******************************************************/


				/***********************************Step 11*******************************************************/

				for (int i = 0; i<m_hbm_contours->Left_Ankle_to_Calf.size(); i++)
				{
					Contour * temp = m_hbm_contours->Left_Ankle_to_Calf[i];
					m_hbm_contours->left_leg_tibia.push_back(temp);
				}// left_leg_tibia_size = 62   : m_hbm_contours->Left_Ankle_to_Calf size : 62

				/***********************************Step 11*******************************************************/

				/******************************* Left Knee upper and lower contour and left ankle to calf contour *********************/




				std::ofstream parallel("parallel.txt");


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
					CC = repo.line_plane_intersect(plane_temp, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Thigh.at(iterContour)->contour_points = rotated_contour;

					parallel << "femur angle:" << angle << std::endl;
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
					CC = repo.line_plane_intersect(plane_temp, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;


					parallel << "tibia angle:" << angle << std::endl;

				}


				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points;
					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
					}
				}




				/***********************************Step 13*******************************************************/
				/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/







				// What axis to chooose

				double c1a1x, c1a1y, c1a1z, c2a1x, c2a1y, c2a1z;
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



				std::vector<Node*> cur_contour, rotated_contour;


				



				if (flexion_angle > 43.32){ // for flexion 15 degrees


					Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(Knee_C1_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C1_axis_a1_transformed = processor.perform_rotation(Knee_C1_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

					cur_contour = m_hbm_contours->Left_Knee_lower[0]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[0]->contour_points = rotated_contour;
					parallel << "knee_43.32_0" << -angle;
					
					
					
					
					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;


					cur_contour = m_hbm_contours->Left_Knee_lower[1]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[1]->contour_points = rotated_contour;
					parallel << "knee_43.32_1" << -angle;





					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;





					angle = flexion_angle / 2.0;


					cur_contour = m_hbm_contours->Left_Knee_lower[2]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[2]->contour_points = rotated_contour;
					parallel << "knee_43.32_2" << -angle;




					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);

					cur_contour = m_hbm_contours->Left_Knee_lower[3]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[3]->contour_points = rotated_contour;
					parallel << "knee_43.32_3" << -angle;


					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


					cur_contour = m_hbm_contours->Left_Knee_lower[4]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[4]->contour_points = rotated_contour;
					parallel << "knee_43.32_4" << -angle;

				}
				else if (flexion_angle > 28.32){ // for flexion 30 degrees

					Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(Knee_C1_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

					

					cur_contour = m_hbm_contours->Left_Knee_lower[0]->contour_points;
					angle = 100;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[0]->contour_points = rotated_contour;
					parallel << "knee_28.32_0" << -angle;


					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;


					cur_contour = m_hbm_contours->Left_Knee_lower[1]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					angle = 100;
					m_hbm_contours->Left_Knee_lower[1]->contour_points = rotated_contour;
					parallel << "knee_28.32_1" << -angle;



					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0;



					cur_contour = m_hbm_contours->Left_Knee_lower[2]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					angle = 100;
					m_hbm_contours->Left_Knee_lower[2]->contour_points = rotated_contour;
					parallel << "knee_28.32_2" << -angle;


					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);


					cur_contour = m_hbm_contours->Left_Knee_lower[3]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					angle = 100;
					m_hbm_contours->Left_Knee_lower[3]->contour_points = rotated_contour;
					parallel << "knee_28.32_3" << -angle;



					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


					cur_contour = m_hbm_contours->Left_Knee_lower[4]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					angle = 100;
					m_hbm_contours->Left_Knee_lower[4]->contour_points = rotated_contour;
					parallel << "knee_28.32_4" << -angle;


				}
				else if (flexion_angle < -16.67){ // for flexion 75 degrees

					Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(Knee_C1_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

					cur_contour = m_hbm_contours->Left_Knee_lower[0]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[0]->contour_points = rotated_contour;
					parallel << "knee_16.67_0" << -angle;


					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;


					cur_contour = m_hbm_contours->Left_Knee_lower[1]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[1]->contour_points = rotated_contour;
					parallel << "knee_16.67_1" << -angle;



					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0;

					cur_contour = m_hbm_contours->Left_Knee_lower[2]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[2]->contour_points = rotated_contour;
					parallel << "knee_16.67_2" << -angle;

					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);


					cur_contour = m_hbm_contours->Left_Knee_lower[3]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[3]->contour_points = rotated_contour;
					parallel << "knee_16.67_3" << -angle;

					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);

					cur_contour = m_hbm_contours->Left_Knee_lower[3]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[3]->contour_points = rotated_contour;
					parallel << "knee_16.67_4" << -angle;

				}

				








				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;


					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
					}

				}






				repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, m_hbm_contours, all_bones_initial);
				repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, m_hbm_contours, all_bones_final);

				std::ofstream all_nodes_final("all_nodes_final.k");
				std::ofstream all_nodes("all_nodes.k");
				all_nodes << "*NODE";
				for (int j = 0; j < flexion_lknee_nodes.size(); j++){
					all_nodes << std::endl << setw(8) << flexion_lknee_nodes.at(j).getId() << setw(16) << flexion_lknee_nodes.at(j).getCoordX() << setw(16) << flexion_lknee_nodes.at(j).getCoordY() << setw(16) << flexion_lknee_nodes.at(j).getCoordZ();
				}
				all_nodes << std::endl << "*END";


				all_nodes_final << "*NODE";
				for (int j = 0; j < flexion_lknee_nodes_final.size(); j++){
					all_nodes_final << std::endl << setw(8) << flexion_lknee_nodes_final.at(j).getId() << setw(16) << flexion_lknee_nodes_final.at(j).getCoordX() << setw(16) << flexion_lknee_nodes_final.at(j).getCoordY() << setw(16) << flexion_lknee_nodes_final.at(j).getCoordZ();
				}
				all_nodes_final << std::endl << "*END";


			}




			void OnFlexionLeftLegKnee(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){
				
				
				
				
				
				
				
				
				/*****************************************Step 1***************************************/
				
				flexion_angle = 58.328 - 30;
				std::vector<Node> flexion_lknee_nodes;
				std::vector<Node> flexion_lknee_nodes_final;
				std::vector<Node> all_bones_initial;
				std::vector<Node> all_bones_final;
				int size_t;
				std::ofstream test("test_result.txt");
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
				vector<Node*> list_patella_ini;
				list_patella_ini.clear();
				set<Id> list_patella_ini_ids;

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
				test << "twist angle : " << twist_angle << std::endl; // 11.1 degree

				/***********************************Step 1*******************************************************/











				/***********************************Step 5*******************************************************/
				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/

				size_t = m_hbm_contours->Left_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){
					
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Left_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
					}

					cur_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					m_hbm_contours->Left_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171



				}
				


				/******************************* Transform the contours (flexion) Thigh Region ********************************************/
				/***********************************Step 5*******************************************************/

				/***********************************Step 6*******************************************************/
				/******************************* Transform the contours (flexion) Thigh Region ********************************************/

				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->Left_Thigh.size();

				for (int j = 0; j<size_t; j++){
					std::vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					m_hbm_contours->Left_Thigh.at(j)->modified_contour_points = cur_contour;

						for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
							flexion_lknee_nodes.push_back(**it);
//							flexion_lknee_nodes_final.push_back(**it);
							m_hbm_contours->Left_Thigh.at(j)->initial_contour_points.push_back(**it);
//							m_hbm_contours->Left_Thigh.at(j)->final_contour_points.push_back(**it);
						}


				}



				/******************************* Transform the contours (flexion) ********************************************/
				/***********************************Step 6*******************************************************/




				/***********************************Step 7*******************************************************/
				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/

				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 0; j<2; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;
					m_hbm_contours->Left_Knee_lower.at(j)->modified_contour_points = rotated_contour;

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes.push_back(**it);
						m_hbm_contours->Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);
//						flexion_lknee_nodes_final.push_back(**it);
//						m_hbm_contours->Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
					}

				}

				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/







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


				/******************************* Transform Left Foot Contours **********************************/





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
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
//						flexion_lknee_nodes_final.push_back(**it);
//						m_hbm_contours->Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
					}

//					m_hbm_contours->Left_Knee_lower.at(j)->modified_contour_points = rotated_contour;

				}

				/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/
				/***********************************Step 7*******************************************************/





				/***********************************Step 8*******************************************************/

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

				test << "femur_anatomical_axis_a" << femur_anatomical_axis_a.a[0] << "   " << femur_anatomical_axis_a.a[1] << "  " << femur_anatomical_axis_a.a[2] << std::endl;


				tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				tempp = repo.perform_rotation(tempp,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
					femur_twist_axis_a, femur_twist_axis_b);
				new_femur_anatomical_axis_a = vectors(tempp);
				// x: 151.649  y= -175.747
				test << "new_femur_anatomical_axis_a" << new_femur_anatomical_axis_a.a[0] << "   " << new_femur_anatomical_axis_a.a[1] << "  " << new_femur_anatomical_axis_a.a[2] << std::endl;

				// Node b
				s = femur_anatomical_axis_b.a[0];
				f = femur_anatomical_axis_b.a[1];
				h = femur_anatomical_axis_b.a[2];
				tempp->setCoord(s, f, h);

				test << "femur_anatomical_axis_b" << femur_anatomical_axis_b.a[0] << "   " << femur_anatomical_axis_b.a[1] << "  " << femur_anatomical_axis_b.a[2] << std::endl;


				tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				tempp = repo.perform_rotation(tempp,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
					femur_twist_axis_a, femur_twist_axis_b);
				new_femur_anatomical_axis_b = vectors(tempp);

				test << "new_femur_anatomical_axis_b" << new_femur_anatomical_axis_b.a[0] << "   " << new_femur_anatomical_axis_b.a[1] << "  " << new_femur_anatomical_axis_b.a[2] << std::endl;


				// x: 309.392 , y: -153.612

				/********************** Flexion, Femur Anatomical and Thigh Contour Twist Axis **************************/
				/************************NewFemurAnatomicalaxis id defined here*******************************************/

				/***********************************Step 8*******************************************************/









				/*
				Collection of all contours :
				left_leg_femur : femur (26)
				left_leg_knee : knee (5)
				left_leg_tibia : tibia and lower (62)
				*/








				std::ofstream node("node.k");





				std::ofstream parallel("parallel.txt");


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
					CC = repo.line_plane_intersect(plane_temp, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Thigh.at(iterContour)->contour_points = rotated_contour;

					parallel << "femur angle:" << angle << std::endl;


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
					CC = repo.line_plane_intersect(plane_temp, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;


					parallel << "tibia angle:" << angle << std::endl;

				}


				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points;
					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
					}
				}




				/***********************************Step 13*******************************************************/
				/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/




				// What axis to chooose

				double c1a1x, c1a1y, c1a1z, c2a1x, c2a1y, c2a1z;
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



				std::vector<Node*> cur_contour, rotated_contour;






				if (flexion_angle > 43.32){ // for flexion 15 degrees


					Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(Knee_C1_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C1_axis_a1_transformed = processor.perform_rotation(Knee_C1_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

					cur_contour = m_hbm_contours->Left_Knee_lower[0]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[0]->contour_points = rotated_contour;
					parallel << "knee_43.32_0" << -angle;




					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;


					cur_contour = m_hbm_contours->Left_Knee_lower[1]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[1]->contour_points = rotated_contour;
					parallel << "knee_43.32_1" << -angle;





					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;





					angle = flexion_angle / 2.0;


					cur_contour = m_hbm_contours->Left_Knee_lower[2]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[2]->contour_points = rotated_contour;
					parallel << "knee_43.32_2" << -angle;




					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);

					cur_contour = m_hbm_contours->Left_Knee_lower[3]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[3]->contour_points = rotated_contour;
					parallel << "knee_43.32_3" << -angle;


					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


					cur_contour = m_hbm_contours->Left_Knee_lower[4]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[4]->contour_points = rotated_contour;
					parallel << "knee_43.32_4" << -angle;

				}
				else if (flexion_angle > 28.32){ // for flexion 30 degrees

					Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(Knee_C1_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);



					cur_contour = m_hbm_contours->Left_Knee_lower[0]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[0]->contour_points = rotated_contour;
					parallel << "knee_28.32_0" << -angle;


					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;


					cur_contour = m_hbm_contours->Left_Knee_lower[1]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[1]->contour_points = rotated_contour;
					parallel << "knee_28.32_1" << -angle;



					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0;



					cur_contour = m_hbm_contours->Left_Knee_lower[2]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[2]->contour_points = rotated_contour;
					parallel << "knee_28.32_2" << -angle;


					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);


					cur_contour = m_hbm_contours->Left_Knee_lower[3]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[3]->contour_points = rotated_contour;
					parallel << "knee_28.32_3" << -angle;



					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


					cur_contour = m_hbm_contours->Left_Knee_lower[4]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[4]->contour_points = rotated_contour;
					parallel << "knee_28.32_4" << -angle;


				}
				else if (flexion_angle < -16.67){ // for flexion 75 degrees

					Node* Knee_C1_axis_a1_transformed = repo.perform_rotation(Knee_C1_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

					cur_contour = m_hbm_contours->Left_Knee_lower[0]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[0]->contour_points = rotated_contour;
					parallel << "knee_16.67_0" << -angle;


					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;


					cur_contour = m_hbm_contours->Left_Knee_lower[1]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[1]->contour_points = rotated_contour;
					parallel << "knee_16.67_1" << -angle;



					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0;

					cur_contour = m_hbm_contours->Left_Knee_lower[2]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[2]->contour_points = rotated_contour;
					parallel << "knee_16.67_2" << -angle;

					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);


					cur_contour = m_hbm_contours->Left_Knee_lower[3]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[3]->contour_points = rotated_contour;
					parallel << "knee_16.67_3" << -angle;

					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);

					cur_contour = m_hbm_contours->Left_Knee_lower[3]->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Knee_lower[3]->contour_points = rotated_contour;
					parallel << "knee_16.67_4" << -angle;

				}










				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;


					for (std::vector<Node*>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_lknee_nodes_final.push_back(**it);
						m_hbm_contours->Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
					}

				}











































				repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, m_hbm_contours, all_bones_initial);
				repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, m_hbm_contours, all_bones_final);

				std::ofstream all_nodes_final("all_nodes_final.k");
				std::ofstream all_nodes("all_nodes.k");


			}



			void OnFlexionLeftTibia_1(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){




				/******************************* Transform foot (flexion) ********************************************/

				vector<Node*> list_foot_ini;
				list_foot_ini.clear();
				set<Id> list_foot_ini_ids;
				Entity const& entity5 = meta_ent.entity("Left_eg_foot");
				std::set<Id> sidnodes_left_foot; //stores node ids in a set
				list_foot_ini_ids = repo.getnodesbypart(entity5, sidnodes_left_foot, fem);

				list_foot_ini = repo.rotate_points(list_foot_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894


				/******************************* Transform foot (flexion) ********************************************/



				/*******************************************Flesh Nodes*************************************************************************/


				std::map<Id, ModCoord> modifiedcord;

				std::ofstream left_lower_leg_flesh("left_lower_leg_flesh.txt");

				std::vector<Node*> Left_dev_lower_leg_ini;
				std::set<Id> Left_dev_lower_leg_ids;
				Entity const& entity2 = meta_ent.entity("Left_dev_lower_leg");
				std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
				Left_dev_lower_leg_ids = repo.getnodesbypart(entity2, sidnodes_Left_dev_lower_leg, fem);

				for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
				{
					Left_dev_lower_leg_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
				}

				left_lower_leg_flesh << "size : " << Left_dev_lower_leg_ini.size();

				/*******************************************Flesh Nodes*************************************************************************/
				std::vector<point> vec_point;
				vec_point = dmp.call_delaunay("Left_knee_contour.node", "Left_knee_contour_final_run.node", Left_dev_lower_leg_ini);
				for (int i = 0; i < vec_point.size(); i++){
					Node* p = fem1.get<Node>(vec_point.at(i).point_id);
					double x = vec_point.at(i).p_x;
					double y = vec_point.at(i).p_y;
					double z = vec_point.at(i).p_z;
					p->setCoord(x, y, z);
				}


				std::ofstream tibia("tibia.k");


				tibia << "*NODE";
				int m = 10000;
				for (std::vector<Node*>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
					Node* a = *it;
					tibia << std::endl << std::setw(8) << m << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
					m++;
				}
				tibia << "*END";



			}


			void OnFlexionLeftTibia(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){

				
				
				flexion_angle = 58.328 - 30;
				std::ofstream test("test_result.txt");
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
				vector<Node*> list_patella_ini;
				list_patella_ini.clear();
				set<Id> list_patella_ini_ids;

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
				test << "twist angle : " << twist_angle << std::endl; // 11.1 degree



				std::ofstream left_tibia_rotation("left_tibia_rotation.k");
				left_tibia_rotation << "*NODE";








				std::vector<Node*> all_bones;
				std::vector<Node*> all_bones_final;







				/******************************* Transform femur bone (flexion) ********************************************/

				vector<Node*> list_femur_ini;
				list_femur_ini.clear();
				set<Id> list_femur_ini_ids;
				Entity const& entity3 = meta_ent.entity("Left_Femur");
				std::set<Id> sidnodes_left_femur; //stores node ids in a set
				list_femur_ini_ids = repo.getnodesbypart(entity3, sidnodes_left_femur, fem);
				for (auto it = list_femur_ini_ids.begin(); it != list_femur_ini_ids.end(); it++)
				{
					list_femur_ini.push_back(fem1.get<Node>(*it)); //list_patella_+ini is filled with pointer to the nodes of patella
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
				}
//				list_femur_ini = repo.rotate_this_contour(&list_femur_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894

				for (std::vector<Node*>::iterator it = list_femur_ini.begin(); it != list_femur_ini.end(); ++it) {
					all_bones.push_back(*it);
					all_bones_final.push_back(*it);
				}

				/******************************* Transform femur bone (flexion) ********************************************/




				/*********************** Fibula_Tibia_bone Rotation(rotation of fibula_tibia about patella flexion axis) ***************************/


				std::vector<Node*> list_fibula_tibia_ini;
				std::set<Id> list_fibula_tibia_ids;
				Entity const& entity2 = meta_ent.entity("Left_Fibula_Tibia");
				std::set<Id> sidnodes_fibula_tibia; //stores node ids in a set
				list_fibula_tibia_ids = repo.getnodesbypart(entity2, sidnodes_fibula_tibia, fem);

				for (auto it = list_fibula_tibia_ids.begin(); it != list_fibula_tibia_ids.end(); it++)
				{
					list_fibula_tibia_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
				}
				for (std::vector<Node*>::iterator it = list_fibula_tibia_ini.begin(); it != list_fibula_tibia_ini.end(); ++it) {
					all_bones.push_back(*it);
				}







				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis = femur_flexion_axis) ***************************/



				std::ofstream tibia_bone("tibia_bone.k");


				tibia_bone << "*NODE";
				int m = 10000;
				for (std::vector<Node*>::iterator it = list_fibula_tibia_ini.begin(); it != list_fibula_tibia_ini.end(); ++it) {
					Node* a = *it;
					tibia_bone << std::endl << std::setw(8) << m << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
					m++;
				}
//				int m = 10000;
//				tibia_bone << initial.size() << std::endl;
//					tibia_bone << std::endl << std::setw(8) << m << std::setw(16) << initial.at(i)->getCoordX() << std::setw(16) << initial.at(i)->getCoordY() << std::setw(16) << initial.at(i)->getCoordZ();
//					m++;
//					tibia_bone << std::endl << std::setw(8) << m << std::setw(16) << final.at(i)->getCoordX() << std::setw(16) << final.at(i)->getCoordY() << std::setw(16) << final.at(i)->getCoordZ();
//					m++;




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
				//			test << "patella_ids_size : " << list_patella_ini_ids.size();  // 1272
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
				}

				for (std::vector<Node*>::iterator it = list_femur_ini.begin(); it != list_femur_ini.end(); ++it) {
					all_bones.push_back(*it);
				}

				// patella_flexion
				list_patella_ini = repo.rotate_points(list_patella_ini,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_patella[0], interp_flexion_patella[1], interp_flexion_patella_SIZE, flexion_angle),
					patella_flexion_axis_a, patella_flexion_axis_b);

				// patella twisting
				double twist_angle_patella = -repo.lagrangeInterpolatingPolynomial(interp_twist_patella[0], interp_twist_patella[1], interp_twist_patella_SIZE, flexion_angle);
				list_patella_ini = repo.rotate_points(list_patella_ini,
					twist_angle_patella,
					patella_twist_axis_a, patella_twist_axis_b);



				for (std::vector<Node*>::iterator it = list_femur_ini.begin(); it != list_femur_ini.end(); ++it) {
					all_bones_final.push_back(*it);
				}



				/*********************** Rotate Patella ***************************/





				repo.write_delaunay_input_file_1("Left_knee_contour.k", true, false, m_hbm_contours, list_fibula_tibia_ini);


				list_fibula_tibia_ini = repo.rotate_points(list_fibula_tibia_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);


				for (std::vector<Node*>::iterator it = list_fibula_tibia_ini.begin(); it != list_fibula_tibia_ini.end(); ++it) {
					all_bones_final.push_back(*it);
				}


				for (std::vector<Node*>::iterator it = list_fibula_tibia_ini.begin(); it != list_fibula_tibia_ini.end(); ++it) {
					Node* a = *it;
					tibia_bone << std::endl << std::setw(8) << m << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
					m++;
				}



				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis) ***************************/













				
				int size_t;
				std::cout << "100" << std::endl;


			


				int n = 70000;


				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/
				size_t = m_hbm_contours->Left_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					cur_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					m_hbm_contours->Left_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

					for (int k = 0; k < m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.size(); k++){
						left_tibia_rotation << std::endl << std::setw(8) << n << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.at(k)->getCoordX() << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.at(k)->getCoordY() << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.at(k)->getCoordZ();
						n++;
					}


					//temp_t->p_modified.Pi = twisted_contour;
				}







				/******************************* Transform the contours (flexion) Thigh Region ********************************************/

				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->Left_Thigh.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					// Flexion the contour
//					rotated_contour = repo.rotate_this_contour(&cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					//temp_t->p_modified.Pi = twisted_contour;
					m_hbm_contours->Left_Thigh.at(j)->modified_contour_points = rotated_contour;
				}


				/******************************* Transform the contours (flexion) ********************************************/







				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/
				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 0; j<2; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;

					// Flexion the contour
//					rotated_contour = repo.rotate_this_contour(&cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					//temp_t->p_modified.Pi = twisted_contour;
					m_hbm_contours->Left_Knee_lower.at(j)->modified_contour_points = rotated_contour;

				}



				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/





				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/
				size_t = m_hbm_contours->Left_Knee_lower.size();

				for (int j = 2; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;

					// Flexion the contour
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					//temp_t->p_modified.Pi = twisted_contour;
					m_hbm_contours->Left_Knee_lower.at(j)->modified_contour_points = rotated_contour;

				}



				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/











				left_tibia_rotation << std::endl << "*END";


				





				
				
//				repo.write_delaunay_input_file("Left_knee_contour.k", true, false, m_hbm_contours);
				repo.write_delaunay_input_file_1("Left_knee_contour_final_run.k", true, true, m_hbm_contours, all_bones);
				std::vector<Node*> all_lower_flesh;
//				dmp.call_delaunay("Left_knee_contour.node", "Left_knee_contour_final_run.node");



			}


			
			void delaunnay_test(string tetGen_file){
				


				std::map<Id, int> hash_tet_node;
				std::map<Id, int> hash_tet_node2;
				std::vector<tet_element> tet_list;
				std::vector<Node*> tet_node_list;

					//				clock_t begin, end;
					//				double time_spent;
					//				begin = clock();
					char fname[512];
					const char * c = tetGen_file.c_str();
					strcpy(fname, c);
					char *pch;
					pch = strtok(fname, ".");
					string tetNodeListInputFileName, tetListInputFileName, mapNode2TetOutputFileName, delaunayInputFileName, keywordFileName;
					tetNodeListInputFileName = string(pch) + ".1." + "node";
					tetListInputFileName = string(pch) + ".1." + "ele";
					mapNode2TetOutputFileName = string(pch) + ".map." + "node";
					delaunayInputFileName = tetGen_file;
					keywordFileName = string(pch) + "_transformed.k";
					std::cout << "Calling Delaunay...";
					repo.delaunayTetGen(delaunayInputFileName);
					std::cout << "Delaunay completed.";

					std::cout << "Reading tet node file";
					repo.readTetNodeListFile(tetNodeListInputFileName, &hash_tet_node, &tet_node_list);
					std::ofstream size("size.txt");
					size << hash_tet_node.size() << std::endl;
					size << tet_node_list.size();
					std::cout << "Reading Done";
					std::cout << "Now reading tetListfile ";
					std::cout << tetListInputFileName;
					repo.readTetListFile(tetListInputFileName, &tet_list, &hash_tet_node2, &tet_node_list, &hash_tet_node);
					std::ofstream size2("size2.txt");
					size2 << tet_list.size() << std::endl;
					size2 << hash_tet_node2.size() << std::endl;
				}


			void OnFlexionRightKneetibia(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){
			
	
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
				vector<Node*> list_patella_ini;
				list_patella_ini.clear();
				set<Id> list_patella_ini_ids;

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
				std::ofstream left_tibia_rotation("left_tibia_rotation.k");
				left_tibia_rotation << "*NODE";


				twist_angle = repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle); // Returns a twist angle an interpolated value
				//			test << "twist angle : " << twist_angle << std::endl; // 11.1 degree

				
				std::vector<Node*> list_fibula_tibia_ini;
				std::set<Id> list_fibula_tibia_ids;
				Entity const& entity2 = meta_ent.entity("Left_Fibula_Tibia");
				std::set<Id> sidnodes_fibula_tibia; //stores node ids in a set
				list_fibula_tibia_ids = repo.getnodesbypart(entity2, sidnodes_fibula_tibia, fem);

				for (auto it = list_fibula_tibia_ids.begin(); it != list_fibula_tibia_ids.end(); it++)
				{
					list_fibula_tibia_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);

				}


				list_fibula_tibia_ini = repo.rotate_points(list_fibula_tibia_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);




				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis) ***************************/
		


				int size_t;
				std::cout << "100" << std::endl;

				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/
				/*
				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->Right_Foot.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Foot.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					// Flexion the contour
					rotated_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);
					int	m = 0;
					for (int l = 0; l < size_t; l++){
						for (int j = 0; j < m_hbm_contours->Right_Ankle_to_Calf.at(l)->contour_points.size(); j++){
							m = m + 1;
							circle_contours << std::endl << std::setw(8) << m << std::setw(16) << m_hbm_contours->Right_Ankle_to_Calf.at(l)->contour_points.at(j)->getCoordX() << std::setw(16) << m_hbm_contours->Right_Ankle_to_Calf.at(l)->contour_points.at(j)->getCoordY() << std::setw(16) << m_hbm_contours->Right_Ankle_to_Calf.at(l)->contour_points.at(j)->getCoordZ();
						}
					}

					//temp_t->p_modified.Pi = twisted_contour;
					m_hbm_contours->Right_Foot.at(j)->modified_contour_points = rotated_contour;
				}
				*/

				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/



				int n = 70000;
				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->Left_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					// Flexion the contour

					for (int p = 0; p < m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.size(); p++){
							
						left_tibia_rotation << std::endl << std::setw(8) << n << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.at(p)->getCoordX() << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.at(p)->getCoordY() << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.at(p)->getCoordZ();
							n++;
					}


					rotated_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);
					m_hbm_contours->Left_Ankle_to_Calf.at(j)->modified_contour_points = rotated_contour;

					for (int k = 0; k < m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.size(); k++){
						left_tibia_rotation << std::endl << std::setw(8) << n << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.at(k)->getCoordX() << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.at(k)->getCoordY() << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.at(k)->getCoordZ();
						n++;
					}

					for (int k = 0; k < m_hbm_contours->Left_Ankle_to_Calf.at(j)->contour_points.size(); k++){
						left_tibia_rotation << std::endl << std::setw(8) << n << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->modified_contour_points.at(k)->getCoordX() << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->modified_contour_points.at(k)->getCoordY() << std::setw(16) << m_hbm_contours->Left_Ankle_to_Calf.at(j)->modified_contour_points.at(k)->getCoordZ();
						n++;
					}



					//temp_t->p_modified.Pi = twisted_contour;
				}




			




				left_tibia_rotation << std::endl << "*END";

				repo.write_delaunay_input_file("Left_knee_contour.k", true, false, m_hbm_contours);
				repo.write_delaunay_input_file("Left_knee_contour_final_run.k", true, true, m_hbm_contours);


				/*
				std::vector<Node*> left_lower_leg_flesh;
				std::set<Id> left_lower_leg_flesh_ids;
				Entity const& entity2 = meta_ent.entity("Left_dev_lower_leg");
				std::set<Id> sidnodes_left_lower_leg_flesh; //stores node ids in a set
				left_lower_leg_flesh_ids = repo.getnodesbypart(entity2, sidnodes_left_lower_leg_flesh, fem);

//				fem.get<Node>(sidnodes_left_lower_leg_flesh);

				typedef std::set<Id>::iterator it;
				it iter;
				std::vector<Node> all_lower_flesh;

				for (iter = sidnodes_left_lower_leg_flesh.begin(); iter != sidnodes_left_lower_leg_flesh.end(); iter++){
					Node* n = fem1.get<Node>(*iter);
					all_lower_flesh.push_back(n);

				}

				dmp.call_delaunay("Left_knee_contour.node", "Left_knee_contour_final_run.node", all_lower_flesh  );

				*/
			
			}
			






















			void OnFlexionLeftKneetibia(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){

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
				vector<Node*> list_patella_ini;
				list_patella_ini.clear();
				set<Id> list_patella_ini_ids;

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
				//			test << "twist angle : " << twist_angle << std::endl; // 11.1 degree



				std::ofstream fibula_tibia("fibula_tibia.txt");

				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis = femur_flexion_axis) ***************************/



				std::vector<Node*> list_fibula_tibia_ini;
				std::set<Id> list_fibula_tibia_ids;
				Entity const& entity2 = meta_ent.entity("Left_Fibula_Tibia");
				std::set<Id> sidnodes_fibula_tibia; //stores node ids in a set
				list_fibula_tibia_ids = repo.getnodesbypart(entity2, sidnodes_fibula_tibia, fem);

				for (auto it = list_fibula_tibia_ids.begin(); it != list_fibula_tibia_ids.end(); it++)
				{
					list_fibula_tibia_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
					
				}

				fibula_tibia << " femur_flexion_axis_a_before_bone:" << " x: " << femur_flexion_axis_a.a[0] << " y: " << femur_flexion_axis_a.a[1] << " z: " << femur_flexion_axis_a.a[2] << std::endl;
				fibula_tibia << " femur_flexion_axis_b_before_bone:" << " x: " << femur_flexion_axis_b.a[0] << " y: " << femur_flexion_axis_b.a[1] << " z: " << femur_flexion_axis_b.a[2] << std::endl;

				list_fibula_tibia_ini = repo.rotate_points(list_fibula_tibia_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				fibula_tibia << " femur_flexion_axis_a_after_bone:" << " x: " << femur_flexion_axis_a.a[0] << " y: " << femur_flexion_axis_a.a[1] << " z: " << femur_flexion_axis_a.a[2] << std::endl;
				fibula_tibia << " femur_flexion_axis_b_after_bone:" << " x: " << femur_flexion_axis_b.a[0] << " y: " << femur_flexion_axis_b.a[1] << " z: " << femur_flexion_axis_b.a[2] << std::endl;

				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis) ***************************/
				



				std::cout << "100" << std::endl;













				/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/
				
				// Transform (rotate) femur region contour
				int size_t = m_hbm_contours->Right_Ankle_to_Calf.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					// Flexion the contour
					rotated_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					//temp_t->p_modified.Pi = twisted_contour;
//					m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points = rotated_contour;
				}





				fibula_tibia << " femur_flexion_axis_a_after_contour:" << " x: " << femur_flexion_axis_a.a[0] << " y: " << femur_flexion_axis_a.a[1] << " z: " << femur_flexion_axis_a.a[2] << std::endl;
				fibula_tibia << " femur_flexion_axis_b_after_contour:" << " x: " << femur_flexion_axis_b.a[0] << " y: " << femur_flexion_axis_b.a[1] << " z: " << femur_flexion_axis_b.a[2] << std::endl;







			}










































			void OnFlexionLeftKneeNew(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){
				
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
				vector<Node*> list_patella_ini;
				list_patella_ini.clear();
				set<Id> list_patella_ini_ids;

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
				//			test << "twist angle : " << twist_angle << std::endl; // 11.1 degree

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
				//			test << "patella_ids_size : " << list_patella_ini_ids.size();  // 1272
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
				}

				// patella_flexion
				list_patella_ini = repo.rotate_points(list_patella_ini,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_patella[0], interp_flexion_patella[1], interp_flexion_patella_SIZE, flexion_angle),
					patella_flexion_axis_a, patella_flexion_axis_b);
				
				// patella twisting
				double twist_angle_patella = -repo.lagrangeInterpolatingPolynomial(interp_twist_patella[0], interp_twist_patella[1], interp_twist_patella_SIZE, flexion_angle);
				list_patella_ini = repo.rotate_points(list_patella_ini,
					twist_angle_patella,
					patella_twist_axis_a, patella_twist_axis_b);

				/*********************** Rotate Patella ***************************/

				
				
				
				
				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis = femur_flexion_axis) ***************************/



				vector<Node*> list_fibula_tibia_ini;
				std::set<Id> list_fibula_tibia_ids;
				Entity const& entity2 = meta_ent.entity("Left_Fibula_Tibia");
				std::set<Id> sidnodes_fibula_tibia; //stores node ids in a set
				list_fibula_tibia_ids = repo.getnodesbypart(entity1, sidnodes_fibula_tibia, fem);

				for (auto it = list_fibula_tibia_ids.begin(); it != list_fibula_tibia_ids.end(); it++)
				{
					list_fibula_tibia_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
//					fibula_tibia2 << " x:" << cordiX << " y:" << cordiY << " z:" << cordiZ << std::endl;

				}

				list_fibula_tibia_ini = repo.rotate_points(list_fibula_tibia_ini, flexion_angle, patella_flexion_axis_a, patella_flexion_axis_b);


				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis) ***************************/






				/************************NewFemurAnatomicalaxis id defined here*******************************************/
				/********************** Flexion, Femur Anatomical and Thigh Contour Twist Axis **************************/

				double s, f, h;
				// Node a

				Node* tempp = new Node();
				s = femur_anatomical_axis_a.a[0];
				f = femur_anatomical_axis_a.a[1];
				h = femur_anatomical_axis_a.a[2];
				tempp->setCoord(s, f, h);

				// flexion about femur flexion axis
				tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				// twisting about femur twist axis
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

				// flexion about femur flexion axis
				tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

				// twisting about femur twist axis
				tempp = repo.perform_rotation(tempp,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
					femur_twist_axis_a, femur_twist_axis_b);
				new_femur_anatomical_axis_b = vectors(tempp);

				// x: 309.392 , y: -153.612

				/********************** Flexion, Femur Anatomical and Thigh Contour Twist Axis **************************/
				/************************NewFemurAnatomicalaxis id defined here*******************************************/


				/*
				Collection of all contours :
				left_leg_femur : femur (26)
				left_leg_knee : knee (5)
				left_leg_tibia : tibia and lower (62)
				*/




				/********************************** Left Thigh Femur *******************************/

				for (int i = 0; i<m_hbm_contours->Left_Thigh.size(); i++)
				{
					Contour*  temp = m_hbm_contours->Left_Thigh[i];
					m_hbm_contours->left_leg_femur.push_back(temp);             // Left thigh femur filled in left leg femur vector
				}//left_leg_femur_size : 26
				// size of left thigh contour : 26
				// Add one more contour at the begining to avoid the skip nodes during the delaunay process


				/********************************** Left Thigh Femur *******************************/


				std::ofstream node("node.k");


				/******************************* Left Knee upper and lower contour and left ankle to calf contour *********************/

				/***************left knee upper and lower in left_leg_knee****************************************/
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


				/***************left knee upper and lower in left_leg_knee****************************************/



				for (int i = 0; i<m_hbm_contours->Left_Ankle_to_Calf.size(); i++)
				{
					Contour * temp = m_hbm_contours->Left_Ankle_to_Calf[i];
					m_hbm_contours->left_leg_tibia.push_back(temp);
				}// left_leg_tibia_size = 62   : m_hbm_contours->Left_Ankle_to_Calf size : 62


				/******************************* Left Knee upper and lower contour and left ankle to calf contour *********************/

				/******************************* prepare CONTOUR_FLEXION_AXIS, CONTOUR_TWIST_AXIS *************************************/
				//CIRCUMCENTRE



				//processor.m1->contours.contour_list = contours_list_sorted;
				// int ele_count = 0;


				/* prepare CONTOUR_FLEXION_AXIS, CONTOUR_TWIST_AXIS */
				//CIRCUMCENTRE
				/*Dynamic casting will be slower, because it needs to access the RTTI (run-time type information) table for the object, and check that the cast is valid.
				Then, in order to use it properly, you will need to add error-handling code that checks whether the returned pointer is NULL. All of this takes up cycles.*/
				
				int size_t = m_hbm_contours->left_leg_femur.size();
				Contour* temp_t = m_hbm_contours->left_leg_femur[size_t - 1];

				vector<Node*> nthcontour = temp_t->contour_points;

				//					Node* a = nthcontour.at(nthcontour.size()/3); // x : -395.6 , y: -71.73 , z: 22.38
				//					Node* b = nthcontour.at(0); // x:-377, y:-177, z: 31.78
				//					Node* c = nthcontour.at(2*nthcontour.size()/3); //x:-372.3 , y:-116.3,z:136.3



				vectors P = repo.circumcentre(vectors(nthcontour[nthcontour.size() / 3], nthcontour[0]), vectors(nthcontour[2 * nthcontour.size() / 3], nthcontour[0]));

				std::ofstream writefile_temp("Temp_data.k");
				writefile_temp << "*KEYWORD" << std::endl;

				writefile_temp << P.a[0] << "," << P.a[1] << "," << P.a[2] << std::endl;

				P = P + vectors(nthcontour[0]);



				//contour flexion axis
//				contour_flexion_axis << "contour_flexion_axis : " << std::endl;
				contours_flexion_axis_a = P;
				contours_flexion_axis_b = P + femur_flexion_axis_b - femur_flexion_axis_a;
//				contour_flexion_axis << "a: " << contours_flexion_axis_a.a[0] << "," << contours_flexion_axis_a.a[1] << "," << contours_flexion_axis_a.a[2] << std::endl;
//				contour_flexion_axis << "a: " << contours_flexion_axis_b.a[0] << "," << contours_flexion_axis_b.a[1] << "," << contours_flexion_axis_b.a[2] << std::endl;

				//thigh contour twist axis
//				contour_flexion_axis << "thigh contour_twist_axis : " << std::endl;
				thigh_contours_twist_axis_a = P;
				thigh_contours_twist_axis_b = P + femur_twist_axis_b - femur_twist_axis_a;
//				contour_flexion_axis << "a: " << thigh_contours_twist_axis_a.a[0] << "," << thigh_contours_twist_axis_a.a[1] << "," << thigh_contours_twist_axis_a.a[2] << std::endl;
//				contour_flexion_axis << "a: " << thigh_contours_twist_axis_b.a[0] << "," << thigh_contours_twist_axis_b.a[1] << "," << thigh_contours_twist_axis_b.a[2] << std::endl;



				writefile_temp << contours_flexion_axis_a.a[0] << "," << contours_flexion_axis_a.a[1] << "," << contours_flexion_axis_a.a[2] << std::endl;
				writefile_temp << contours_flexion_axis_b.a[0] << "," << contours_flexion_axis_b.a[1] << "," << contours_flexion_axis_b.a[2] << std::endl;

				writefile_temp << thigh_contours_twist_axis_a.a[0] << "," << thigh_contours_twist_axis_a.a[1] << "," << thigh_contours_twist_axis_a.a[2] << std::endl;
				writefile_temp << thigh_contours_twist_axis_b.a[0] << "," << thigh_contours_twist_axis_b.a[1] << "," << thigh_contours_twist_axis_b.a[2] << std::endl;

				writefile_temp.close();

//				int node_count = 10000;


				/******************************* prepare CONTOUR_FLEXION_AXIS, CONTOUR_TWIST_AXIS *************************************/




				/******************************* Transform femur bone (flexion) ********************************************/

				vector<Node*> list_femur_ini;
				list_femur_ini.clear();
				set<Id> list_femur_ini_ids;
				Entity const& entity3 = meta_ent.entity("Left_Femur");
				std::set<Id> sidnodes_left_femur; //stores node ids in a set
				list_femur_ini_ids = repo.getnodesbypart(entity3, sidnodes_left_femur, fem);
				for (auto it = list_femur_ini_ids.begin(); it != list_femur_ini_ids.end(); it++)
				{
					list_femur_ini.push_back(fem1.get<Node>(*it)); //list_patella_+ini is filled with pointer to the nodes of patella
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
				}
				list_femur_ini = repo.rotate_this_contour(&list_femur_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894


				/******************************* Transform femur bone (flexion) ********************************************/


				/******************************* Transform the contours (flexion) Thigh Region ********************************************/

				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->Left_Thigh.size();

				for (int j = 0; j<size_t; j++){
					vector<Node*> cur_contour, rotated_contour;
					cur_contour = m_hbm_contours->Left_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					// Flexion the contour
					rotated_contour = repo.rotate_this_contour(&cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					//temp_t->p_modified.Pi = twisted_contour;
					m_hbm_contours->Left_Thigh.at(j)->contour_points = rotated_contour;
				}


				/******************************* Transform the contours (flexion) ********************************************/







				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/
				for (int j = 0; j<2; j++){
					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Knee_lower.at(j)->contour_points;

					// Flexion the contour
					rotated_contour = repo.rotate_this_contour(&cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					//temp_t->p_modified.Pi = twisted_contour;
					m_hbm_contours->Left_Knee_lower.at(j)->contour_points = rotated_contour;

				}



				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/







				// Number of Femur contours involved in contour parallelization
				double num_femur_cont_parallel = 12.0;
				double angle;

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
					CC = repo.line_plane_intersect(plane_temp, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
					Contour*  temp_t1 = new Contour();


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Thigh.at(iterContour)->contour_points = rotated_contour;
				}




				/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/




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
					CC = repo.line_plane_intersect(plane_temp, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
					Contour*  temp_t1 = new Contour();


					vector<Node*> cur_contour, rotated_contour;

					cur_contour = m_hbm_contours->Left_Ankle_to_Calf.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					m_hbm_contours->Left_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;








					



				}


//				repo.write_delaunay_input_file("Left_knee_contour.k", true, m_hbm_contours);
			}




			void OnFlexionLeftKneeMy(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords){

				std::ofstream test("test.txt");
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
				vector<Node*> list_patella_ini;
				list_patella_ini.clear(); 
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
	//			test << "twist angle : " << twist_angle << std::endl; // 11.1 degree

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
	//			test << "patella_ids_size : " << list_patella_ini_ids.size();  // 1272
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
				}
				list_patella_ini = repo.rotate_points(list_patella_ini,
					repo.lagrangeInterpolatingPolynomial(interp_flexion_patella[0], interp_flexion_patella[1], interp_flexion_patella_SIZE, flexion_angle),
					patella_flexion_axis_a, patella_flexion_axis_b);


				/*********************** Rotate Patella ***************************/




				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis) ***************************/



				vector<Node*> list_fibula_tibia_ini, list_fibula_tibia_final;
				std::set<Id> list_fibula_tibia_ids;
				Entity const& entity2 = meta_ent.entity("Left_Fibula_Tibia");
				std::set<Id> sidnodes_fibula_tibia; //stores node ids in a set
				list_fibula_tibia_ids = repo.getnodesbypart(entity1, sidnodes_fibula_tibia, fem);

//				test << "fibula_tibia_size " << list_fibula_tibia_ids.size() << std::endl;  // 1272
				std::ofstream initial("initial.txt");
				std::ofstream final("final.txt");
				std::ofstream orgcord("orgcord.txt");
//				initial << "size: " << list_fibula_tibia_ids.size() << std::endl;  // 1272
				for (auto it = list_fibula_tibia_ids.begin(); it != list_fibula_tibia_ids.end(); it++)
				{
					list_fibula_tibia_ini.push_back(fem1.get<Node>(*it));
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;

					sidnodes->insert(*it);

				}

				list_fibula_tibia_ini = repo.rotate_points(list_fibula_tibia_ini, flexion_angle, patella_flexion_axis_a, patella_flexion_axis_b);

	

				/*********************** Fibula_Tibia(rotation of fibula_tibia about patella flexion axis) ***************************/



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
				test << "x: " << tempp->getCoordX() << std::endl;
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
				test << "s: " << s << " " << tempp->getCoordX() << std::endl;

				// x: 309.392 , y: -153.612

				/********************** Flexion, Femur Anatomical and Thigh Contour Twist Axis **************************/
				/************************NewFemurAnatomicalaxis id defined here*******************************************/





				/*
				Collection of all contours :
				left_leg_femur : femur (26)
				left_leg_knee : knee (5)
				left_leg_tibia : tibia and lower (62)
				*/


				/********************************** Left Thigh Femur *******************************/

				for (int i = 0; i<m_hbm_contours->Left_Thigh.size(); i++)
				{
					Contour*  temp = m_hbm_contours->Left_Thigh[i];
					m_hbm_contours->left_leg_femur.push_back(temp);             // Left thigh femur filled in left leg femur vector
				}//left_leg_femur_size : 26
				// size of left thigh contour : 26
				// Add one more contour at the begining to avoid the skip nodes during the delaunay process


				/********************************** Left Thigh Femur *******************************/


				std::ofstream node("node.k");


				/******************************* Left Knee upper and lower contour and left ankle to calf contour *********************/
				/***************left knee upper and lower in left_leg_knee****************************************/
				for (int i = 0; i<m_hbm_contours->Left_Knee_upper.size(); i++)
				{
					Contour * temp = m_hbm_contours->Left_Knee_upper[i];
					m_hbm_contours->left_leg_knee.push_back(temp);
				} // size of m_hbm_contours->Left_Knee_upper.size() : 0
				test << "m_hbm_contours->Left_Knee_upper.size()" << m_hbm_contours->Left_Knee_upper.size() << std::endl;
				for (int i = 0; i<m_hbm_contours->Left_Knee_lower.size(); i++)
				{
					Contour* temp = m_hbm_contours->Left_Knee_lower[i];
					m_hbm_contours->left_leg_knee.push_back(temp);
				} // size of m_hbm_contours->Left_Knee_lower.size() : 5
				// left_leg_knee_size : 5
				std::ofstream knee("knee.txt");
				test << "m_hbm_contours->Left_Knee_upper.size()" << m_hbm_contours->Left_Knee_lower.size() << std::endl;
				int o = 0;
				for (auto it = m_hbm_contours->Left_Knee_lower.begin(); it != m_hbm_contours->Left_Knee_lower.end(); it++){
					knee << "size:" << o  << "  " << m_hbm_contours->Left_Knee_lower.at(o)->contour_points.size();
					int u = 0;
					for (auto it = m_hbm_contours->Left_Knee_lower.at(o)->contour_points.begin(); it != m_hbm_contours->Left_Knee_lower.at(o)->contour_points.end(); it++){
						node << m_hbm_contours->Left_Knee_lower.at(o)->contour_points.at(u)->getId() << "	" << m_hbm_contours->Left_Knee_lower.at(o)->contour_points.at(u)->getCoordX() << "	" << m_hbm_contours->Left_Knee_lower.at(o)->contour_points.at(u)->getCoordY() << "	" << m_hbm_contours->Left_Knee_lower.at(o)->contour_points.at(u)->getCoordZ() << "	" << std::endl;
						u++;

					}
					o++;

				}

				/***************left knee upper and lower in left_leg_knee****************************************/



				for (int i = 0; i<m_hbm_contours->Left_Ankle_to_Calf.size(); i++)
				{
					Contour * temp = m_hbm_contours->Left_Ankle_to_Calf[i];
					m_hbm_contours->left_leg_tibia.push_back(temp);
				}// left_leg_tibia_size = 62   : m_hbm_contours->Left_Ankle_to_Calf size : 62
				test << "m_hbm_contours->Left_Ankle_to_Calf.size()" << m_hbm_contours->Left_Ankle_to_Calf.size() << std::endl;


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
				initial << "size : " << size_t << std::endl; // 26
				Contour* temp_t = m_hbm_contours->left_leg_femur[size_t - 1]; 

				vector<Node*> nthcontour = temp_t->contour_points;
				cout << "circum_before" << std::endl;
				cout << nthcontour.size(); // 46

				//					Node* a = nthcontour.at(nthcontour.size()/3); // x : -395.6 , y: -71.73 , z: 22.38
				//					Node* b = nthcontour.at(0); // x:-377, y:-177, z: 31.78
				//					Node* c = nthcontour.at(2*nthcontour.size()/3); //x:-372.3 , y:-116.3,z:136.3



				vectors P = repo.circumcentre(vectors(nthcontour[nthcontour.size() / 3], nthcontour[0]), vectors(nthcontour[2 * nthcontour.size() / 3], nthcontour[0]));

				cout << "circum_after" << std::endl;

				

				std::ofstream writefile_temp("Temp_data.k");
				writefile_temp << "*KEYWORD" << std::endl;

				writefile_temp << P.a[0] << "," << P.a[1] << "," << P.a[2] << std::endl;

				P = P + vectors(nthcontour[0]);



				//contour flexion axis
				contours_flexion_axis_a = P;
				contours_flexion_axis_b = P + femur_flexion_axis_b - femur_flexion_axis_a;
				//thigh contour twist axis
				thigh_contours_twist_axis_a = P;
				thigh_contours_twist_axis_b = P + femur_twist_axis_b - femur_twist_axis_a;



				writefile_temp << contours_flexion_axis_a.a[0] << "," << contours_flexion_axis_a.a[1] << "," << contours_flexion_axis_a.a[2] << std::endl;
				writefile_temp << contours_flexion_axis_b.a[0] << "," << contours_flexion_axis_b.a[1] << "," << contours_flexion_axis_b.a[2] << std::endl;

				writefile_temp << thigh_contours_twist_axis_a.a[0] << "," << thigh_contours_twist_axis_a.a[1] << "," << thigh_contours_twist_axis_a.a[2] << std::endl;
				writefile_temp << thigh_contours_twist_axis_b.a[0] << "," << thigh_contours_twist_axis_b.a[1] << "," << thigh_contours_twist_axis_b.a[2] << std::endl;

				writefile_temp.close();

				int node_count = 10000;
				initial << "prepare CONTOUR_FLEXION_AXIS, CONTOUR_TWIST_AXIS" << std::endl;


				/******************************* prepare CONTOUR_FLEXION_AXIS, CONTOUR_TWIST_AXIS *************************************/


				/******************************* Transform femur bone (flexion) ********************************************/
				
				vector<Node*> list_femur_ini;
				list_femur_ini.clear();
				set<Id> list_femur_ini_ids;
				Entity const& entity3= meta_ent.entity("Left_Femur");
				std::set<Id> sidnodes_left_femur; //stores node ids in a set
				list_femur_ini_ids = repo.getnodesbypart(entity3, sidnodes_left_femur, fem);
				for (auto it = list_femur_ini_ids.begin(); it != list_femur_ini_ids.end(); it++)
				{
					list_femur_ini.push_back(fem1.get<Node>(*it)); //list_patella_+ini is filled with pointer to the nodes of patella
					double cordiZ = fem.get<Node>(*it)->getCoordZ();
					double cordiX = fem.get<Node>(*it)->getCoordX();
					double cordiY = fem.get<Node>(*it)->getCoordY();
					ModCoord modcord(cordiX, cordiY, cordiZ, *it);
					modifiedcord[*it] = modcord;
					sidnodes->insert(*it);
				}
				list_femur_ini = repo.rotate_this_contour(&list_femur_ini, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894


				/******************************* Transform femur bone (flexion) ********************************************/



				/******************************* Transform the contours (flexion) ********************************************/

				// Transform (rotate) femur region contour
				size_t = m_hbm_contours->left_leg_femur.size();
				std::ofstream test1("test1.txt");
				std::ofstream test2("test2.txt");

				for (int j = 0; j<size_t; j++){

					Contour* temp_t = m_hbm_contours->left_leg_femur.at(j);

					vector<Node*> cur_contour, rotated_contour, twisted_contour;

					cur_contour = temp_t->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
					test1 << "current: " << cur_contour.at(1)->getCoordX() << std::endl;

					// Flexion the contour
					rotated_contour = repo.rotate_this_contour(&cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894

					// Twist the contour
					//double twist=(twist_angle-27)*(25-j)/200;
					//twisted_contour=processor.rotate_this_contour(rotated_contour,twist, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					//temp_t->p_modified.Pi = twisted_contour;
					temp_t->contour_points = rotated_contour;
					test2 << "modi: " << cur_contour.at(1)->getCoordX() << "    " << m_hbm_contours->left_leg_femur.at(j)->contour_points.at(1)->getCoordX() << std::endl;
					temp_t->modified_contour_points = temp_t->contour_points;
				}


				/******************************* Transform the contours (flexion) ********************************************/


				orgcord << "map size: " << modifiedcord.size() << std::endl;
				*modcords = modifiedcord;

				std::ofstream knee_upper1("knee_upper1.txt");
				std::ofstream knee_upper2("knee_upper2.txt");


				/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/

				for (int j = 0; j<2; j++){
					Contour* temp_t = m_hbm_contours->left_leg_knee[j];
					vector<Node*> cur_contour, rotated_contour, twisted_contour;
					cur_contour = temp_t->contour_points;
					// Flexion the contour
					int u = 0;
					for (auto it = m_hbm_contours->left_leg_knee[j]->contour_points.begin(); it != m_hbm_contours->left_leg_knee[j]->contour_points.end(); it++){
						knee_upper1 << "piperid: " << m_hbm_contours->left_leg_knee[j]->contour_points.at(u)->getId() << "x: " << m_hbm_contours->left_leg_knee[j]->contour_points.at(u)->getCoordX() << "y: " << m_hbm_contours->left_leg_knee[j]->contour_points.at(u)->getCoordY() << "z: " << m_hbm_contours->left_leg_knee[j]->contour_points.at(u)->getCoordZ() << std::endl;
							u++;
					}
					
					rotated_contour = repo.rotate_this_contour(&cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);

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






				/**********************Transformation of all contour planes******************************************/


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




				/**********************Transformation of all contour planes******************************************/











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

					initial << "angle_final" << angle << std::endl;
					vector<Node*> thisPlane; thisPlane.clear();
					vectors CC = vectors();
					for (int i = 0; i < thisPlane.size(); i++){
						test << "plane" << i << " x:" << thisPlane.at(i)->getCoordX() << " y:" << thisPlane.at(i)->getCoordY() << " z:" << thisPlane.at(i)->getCoordZ() << std::endl;
					}
					thisPlane = femur_contour_planes[iterContour];
					initial << "plane_size : " << thisPlane.size() << std::endl;
					CC = repo.line_plane_intersect(thisPlane, new_femur_anatomical_axis_a, new_femur_anatomical_axis_b);

					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
					Contour*  temp_t1 = new Contour();
					temp_t1 = m_hbm_contours->left_leg_femur[iterContour];
					test << "anatomical axisa: x " << contours_parallel_axis_a.a[0] << " y " << contours_parallel_axis_a.a[1] << " z " << contours_parallel_axis_a.a[1] << std::endl;
					final << "anatomical axisb: x " << contours_parallel_axis_b.a[0] << " y " << contours_parallel_axis_b.a[1] << " z " << contours_parallel_axis_b.a[1] << std::endl;


					vector<Node*> cur_contour, rotated_contour;
					cur_contour = temp_t1->contour_points;
					std::cout << "before: " << temp_t1->contour_points.at(0)->getCoordX() << std::endl;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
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

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;

					Node* Knee_C2_axis_a1_transformed = repo.perform_rotation(Knee_C2_axis_a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					//Knee_C2_axis_a1_transformed = processor.perform_rotation(Knee_C2_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

					contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
					contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = -(flexion_angle - 8) / 2.0;



					temp_t = m_hbm_contours->left_leg_knee[1];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;





					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;





					angle = flexion_angle / 2.0;


					//					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[2];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;


					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);

					//					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[3];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;


					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


					//					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[4];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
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

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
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

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;



					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0;



					//					Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[2];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;


					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);


					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[3];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;



					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);


					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[4];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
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

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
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

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;



					contours_parallel_axis_a = Knee_C3_axis_a;
					contours_parallel_axis_b = Knee_C3_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0;

					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[2];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;

					contours_parallel_axis_a = Knee_C4_axis_a;
					contours_parallel_axis_b = Knee_C4_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);


					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[3];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
					temp_t->contour_points = rotated_contour;
					temp_t->modified_contour_points = temp_t->contour_points;

					contours_parallel_axis_a = Knee_C5_axis_a;
					contours_parallel_axis_b = Knee_C5_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;

					angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);

					//Contour* temp_t = new Contour();
					temp_t = m_hbm_contours->left_leg_knee[4];
					cur_contour = temp_t->contour_points;

					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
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
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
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

