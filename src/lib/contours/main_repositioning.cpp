#include "main_repositioning.h"
using namespace std;
using namespace piper::hbm;

#define TIMING_ANALYSIS
#ifdef TIMING_ANALYSIS
#include <chrono>
#endif

#ifdef TIMING_ANALYSIS
using namespace std::chrono;
#endif


namespace piper {
	namespace contours {





		void MainRepositioning::Personalization(FEModel const& fem, HBM_contours* m_hbm_contours, contour_detail cont_detail, std::vector<double> gebod_value, hbm::Metadata& meta_ent, std::string bodyDataFile){


			const int MAXLEN = 512;
			char line[MAXLEN];
			char end[MAXLEN] = { '#' };
			double value;
			vector<double> body_value, ratios;
			int ankle_id = 4;
			int calf_id = 144;

			std::map<int, piper::hbm::Contour*> contm = meta_ent.cont_det.contour_map;


			ifstream body_data(bodyDataFile.c_str());
			body_data.getline(line, MAXLEN, '\n');

			while (!body_data.eof())
			{
				body_data.getline(line, MAXLEN, '\n');
				istringstream iss_line(line);
				if (strcmp(line, end) == 0){
					break;
				}
				iss_line >> value;
				body_value.push_back(value);
			}
			body_data.close();


			for (int i = 0; i<gebod_value.size(); i++)
			{


				ratios.push_back(gebod_value[i] / body_value[i]);
			}

			// FOOT



			vector<double> centroid_distance1, cumulative_distance1, centroid_distance2, cumulative_distance2;

			double dist = 0, c_dist1 = 0, c_dist2 = 0;




			/******************saving all contour points of foot**********************************/

			std::vector<Node> all_contours_initial;
			all_contours_initial.clear();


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


			/******************saving all contour points of foot**********************************/

		

			for (int i = 1; i < m_hbm_contours->Right_Palm.size(); i++){
				for (int k = 0; k < m_hbm_contours->Right_Palm.at(i)->contour_points.size(); k++){
					all_contours_initial.push_back(*m_hbm_contours->Right_Palm.at(i)->contour_points.at(k));
				}
			}


			for (int i = 1; i < m_hbm_contours->Left_Palm.size(); i++){
				for (int k = 0; k < m_hbm_contours->Left_Palm.at(i)->contour_points.size(); k++){
					all_contours_initial.push_back(*m_hbm_contours->Left_Palm.at(i)->contour_points.at(k));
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



			std::vector<NodePtr> con_pts1;
			con_pts1.clear();
			con_pts1 = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points;
			std::vector<NodePtr> con_pts2;
			con_pts2.clear();
			con_pts2 = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->contour_points;

			/*				std::ofstream cont_points("cont_points.k");
			cont_points << "*NODE";

			for (int i = 1; i < con_pts1.size(); i++){
			cont_points << std::endl << std::setw(8) << i << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordX() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordY() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordZ();
			}
			cont_points << std::endl << "*END";
			*/
			m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points = m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->enlarge_contour(con_pts1, ratios[28]);


			/*				std::ofstream cont_points1("cont_points1.k");
			cont_points1 << "*NODE";
			for (int i = 0; i < con_pts1.size(); i++){
			cont_points1 << std::endl << std::setw(8) << i << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordX() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordY() << std::setw(16) << m_hbm_contours->Right_Foot[m_hbm_contours->Right_Foot.size() - 1]->contour_points.at(i)->getCoordZ();
			}
			cont_points1 << std::endl << "*END";
			*/


			m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->contour_points = m_hbm_contours->Left_Foot[m_hbm_contours->Left_Foot.size() - 1]->enlarge_contour(con_pts2, ratios[28]);


			con_pts1.clear();
			con_pts2.clear();

			int q = 0;

			for (int i = 0; i < m_hbm_contours->Right_Foot.size(); i++){
				int id1 = m_hbm_contours->Right_Foot.at(i)->contid;
				dist1 = (cumulative_distance1[i - 1] - cumulative_distance1[10])*ratios[29] - (cumulative_distance1[i - 1] - cumulative_distance1[10]);
				//dist1 = rfd1.at(i-4);

				if ( gebod_value.at(29) > 1.00 )
					repo.translate_contour(contm, id1, dist1, a, b);
				m_hbm_contours->Right_Foot.at(i)->modified_centroid = m_hbm_contours->Right_Foot.at(i)->centroid_calculation();

				int id2 = m_hbm_contours->Left_Foot.at(i)->contid;
				//					dist2 = lfd1.at(i-4);
				dist2 = (cumulative_distance2[i - 1] - cumulative_distance2[10])*ratios[29] - (cumulative_distance2[i - 1] - cumulative_distance2[10]);

				if (gebod_value.at(29) > 1.00)
					repo.translate_contour(contm, id2, dist2, c, d);
				m_hbm_contours->Left_Foot.at(i)->modified_centroid = m_hbm_contours->Left_Foot.at(i)->centroid_calculation();
			}





			std::vector<Node> all_contours_final;
			all_contours_final.clear();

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


			for (int i = 1; i < m_hbm_contours->Right_Palm.size(); i++){
				for (int k = 0; k < m_hbm_contours->Right_Palm.at(i)->contour_points.size(); k++){
					all_contours_final.push_back(*m_hbm_contours->Right_Palm.at(i)->contour_points.at(k));
				}
			}


			for (int i = 1; i < m_hbm_contours->Left_Palm.size(); i++){
				for (int k = 0; k < m_hbm_contours->Left_Palm.at(i)->contour_points.size(); k++){
					all_contours_final.push_back(*m_hbm_contours->Left_Palm.at(i)->contour_points.at(k));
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

					std::vector<NodePtr> fu;
					fu.clear();
					fu = m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points;

					std::vector<NodePtr> fu1;
					fu1.clear();
					fu1 = m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points;

					m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Right_Ankle_to_Calf[i]->enlarge_contour(fu, sum1);
					m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points = m_hbm_contours->Left_Ankle_to_Calf[i]->enlarge_contour(fu1, sum1);
					sum1 = sum1 + del1;
				}
				else
				{
					std::vector<NodePtr> fu;
					fu.clear();
					fu = m_hbm_contours->Right_Ankle_to_Calf[i]->contour_points;

					std::vector<NodePtr> fu1;
					fu1.clear();
					fu1 = m_hbm_contours->Left_Ankle_to_Calf[i]->contour_points;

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

				std::vector<NodePtr> gu1;
				gu1.clear();
				gu1 = m_hbm_contours->Right_Knee_lower[i]->contour_points;

				std::vector<NodePtr> gu2;
				gu2.clear();
				gu2 = m_hbm_contours->Left_Knee_lower[i]->contour_points;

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
			size_t division = m_hbm_contours->Right_Knee_upper.size() + m_hbm_contours->Right_Thigh.size();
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
				std::vector<NodePtr> conptsrk;
				conptsrk.clear();
				conptsrk = m_hbm_contours->Right_Knee_upper[i]->contour_points;

				m_hbm_contours->Right_Knee_upper[i]->contour_points = m_hbm_contours->Right_Knee_upper[i]->enlarge_contour(conptsrk, sum1);


				std::vector<NodePtr> conptslk;
				conptslk.clear();
				conptslk = m_hbm_contours->Left_Knee_upper[i]->contour_points;
				m_hbm_contours->Left_Knee_upper[i]->contour_points = m_hbm_contours->Left_Knee_upper[i]->enlarge_contour(conptslk, sum1);
				sum1 = sum1 + del1;
				// enlargement of contours






				int idrk = m_hbm_contours->Right_Knee_upper[i]->contid;

				repo.translate_contour(contm, idrk, dist1, a, b);

				dist3 = cumulative_distance1[i] * (gebod_value[4] - gebod_value[23]) / (body_value[4] - body_value[23]) - cumulative_distance1[i];

				if (i != 0)
					repo.translate_contour(contm, idrk, dist3, m_hbm_contours->Right_Knee_upper[i - 1]->centroid, m_hbm_contours->Right_Knee_upper[i]->centroid);
				else
					repo.translate_contour(contm, idrk, dist3, a, e);



				int idlk = m_hbm_contours->Left_Knee_upper[i]->contid;

				repo.translate_contour(contm, idlk, dist2, c, d);

				dist4 = cumulative_distance2[i] * (gebod_value[4] - gebod_value[23]) / (body_value[4] - body_value[23]) - cumulative_distance2[i];

				if (i != 0)
					repo.translate_contour(contm, idlk, dist4, m_hbm_contours->Left_Knee_upper[i - 1]->centroid, m_hbm_contours->Left_Knee_upper[i]->centroid);
				else
					repo.translate_contour(contm, idlk, dist4, c, f);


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
				std::vector<NodePtr> conptsrt;
				conptsrt.clear();
				conptsrt = m_hbm_contours->Right_Thigh[i]->contour_points;

				m_hbm_contours->Right_Thigh[i]->contour_points = m_hbm_contours->Right_Thigh[i]->enlarge_contour(conptsrt, sum1);


				std::vector<NodePtr> conptslt;
				conptslt.clear();
				conptslt = m_hbm_contours->Left_Thigh[i]->contour_points;
				m_hbm_contours->Left_Thigh[i]->contour_points = m_hbm_contours->Left_Thigh[i]->enlarge_contour(conptslt, sum1);
				sum1 = sum1 + del1;
				// enlarge contours


				int idrt = m_hbm_contours->Right_Thigh[i]->contid;

				repo.translate_contour(contm, idrt, dist1, a, b);

				dist3 = cumulative_distance1[next] * (gebod_value[4] - gebod_value[23]) / (body_value[4] - body_value[23]) - cumulative_distance1[next];

				if (i != 0)
					repo.translate_contour(contm, idrt, dist3, m_hbm_contours->Right_Thigh[i - 1]->centroid, m_hbm_contours->Right_Thigh[i]->centroid);
				else
					repo.translate_contour(contm, idrt, dist3, l, g);


				int idlt = m_hbm_contours->Left_Thigh[i]->contid;
				repo.translate_contour(contm, idlt, dist2, c, d);

				dist4 = cumulative_distance2[next] * (gebod_value[4] - gebod_value[23]) / (body_value[4] - body_value[23]) - cumulative_distance2[next];
				if (i != 0)
					repo.translate_contour(contm, idlt, dist4, m_hbm_contours->Left_Thigh[i - 1]->centroid, m_hbm_contours->Left_Thigh[i]->centroid);
				else
					repo.translate_contour(contm, idlt, dist4, m, h);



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
			mid1y = 0;
			mid1z = (m_hbm_contours->Right_Thigh[m_hbm_contours->Right_Thigh.size() - 1]->centroid.getCoordZ() + m_hbm_contours->Left_Thigh[m_hbm_contours->Left_Thigh.size() - 1]->centroid.getCoordZ()) / 2;
			mid1.setCoord(mid1x, mid1y, mid1z);


			Node mid2;
			double mid2x, mid2y, mid2z;

			Node rtmodc = m_hbm_contours->Right_Thigh[m_hbm_contours->Right_Thigh.size() - 1]->centroid_calculation();
			Node ltmodc = m_hbm_contours->Left_Thigh[m_hbm_contours->Left_Thigh.size() - 1]->centroid_calculation();
			mid2x = (rtmodc.getCoordX() + ltmodc.getCoordX()) / 2;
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
					repo.translate_contour(contm, idhip, dist3, m_hbm_contours->Hip[i - 1]->centroid, m_hbm_contours->Hip[i]->centroid);
				else
					repo.translate_contour(contm, idhip, dist3, mid1, a);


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
					repo.translate_contour(contm, idabd, dist3, m_hbm_contours->Abdomen[i - 1]->centroid, m_hbm_contours->Abdomen[i]->centroid);
				else
					repo.translate_contour(contm, idabd, dist3, a, c);

				sum1 = sum1 + del1;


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

				repo.translate_contour(contm, idthorax, dist1, a, b);

				dist3 = cumulative_distance1[i] * (gebod_value[2] - gebod_value[4]) / (body_value[2] - body_value[4]) - cumulative_distance1[i];
				if (i != 0)
					repo.translate_contour(contm, idthorax, dist3, m_hbm_contours->Thorax[i - 1]->centroid, m_hbm_contours->Thorax[i]->centroid);
				else
					repo.translate_contour(contm, idthorax, dist3, a, c);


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
				repo.translate_contour(contm, idneck, dist1, a, b);

				dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];
				if (i != 0)
					repo.translate_contour(contm, idneck, dist3, m_hbm_contours->Neck[i - 1]->centroid, m_hbm_contours->Neck[i]->centroid);
				else
					repo.translate_contour(contm, idneck, dist3, a, c);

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

				repo.translate_contour(contm, idhead, dist1, a, b);

				dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];
				if (i != 0)
					repo.translate_contour(contm, idhead, dist3, m_hbm_contours->Head[i - 1]->centroid, m_hbm_contours->Head[i]->centroid);
				else
					repo.translate_contour(contm, idhead, dist3, a, c);
				if (i < division)
				{
					sum1 = sum1 + del1;
					sum2 = sum2 + del2;
				}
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

			for (int i = 0; i<m_hbm_contours->Right_Forearm.size(); i++)
			{


				for (int w = 0; w < m_hbm_contours->Right_Forearm.at(i)->contour_points.size(); w++){
					all_contours_initial.push_back(*m_hbm_contours->Right_Forearm.at(i)->contour_points.at(w));
				}
				for (int w = 0; w < m_hbm_contours->Left_Forearm.at(i)->contour_points.size(); w++){
					all_contours_initial.push_back(*m_hbm_contours->Left_Forearm.at(i)->contour_points.at(w));
				}


				std::vector<NodePtr> conptsrf;
				conptsrf.clear();
				conptsrf = m_hbm_contours->Right_Forearm.at(i)->contour_points;

				m_hbm_contours->Right_Forearm.at(i)->contour_points = m_hbm_contours->Right_Forearm[i]->enlarge_contour(conptsrf, sum1);

				std::vector<NodePtr> conptslf;
				conptslf.clear();
				conptslf = m_hbm_contours->Left_Forearm.at(i)->contour_points;
				m_hbm_contours->Left_Forearm.at(i)->contour_points = m_hbm_contours->Left_Forearm[i]->enlarge_contour(conptslf, sum1);
				sum1 = sum1 + del1;

				//translate_contour(hbm_contours.Right_Forearm[i]->id, dist1, a, b, false);
				int idrf = m_hbm_contours->Right_Forearm[i]->contid;

				dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];

				if (i != 0)
					repo.translate_contour(contm, idrf, dist3, m_hbm_contours->Right_Forearm[i - 1]->centroid, m_hbm_contours->Right_Forearm[i]->centroid);
				else
					repo.translate_contour(contm, idrf, dist3, a, e);


				//translate_contour(hbm_contours.Left_Forearm[i]->id, dist2, c, d, false);

				int idlf = m_hbm_contours->Left_Forearm[i]->contid;
				dist4 = cumulative_distance2[i] * (ratio)-cumulative_distance2[i];
				if (i != 0)
					repo.translate_contour(contm, idlf, dist4, m_hbm_contours->Left_Forearm[i - 1]->centroid, m_hbm_contours->Left_Forearm[i]->centroid);
				else
					repo.translate_contour(contm, idlf, dist4, c, f);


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


				std::vector<NodePtr> conptsrel;
				conptsrel.clear();
				conptsrel = m_hbm_contours->Right_Elbow_lower.at(i)->contour_points;
				m_hbm_contours->Right_Elbow_lower.at(i)->contour_points = m_hbm_contours->Right_Elbow_lower[i]->enlarge_contour(conptsrel, sum1);

				std::vector<NodePtr> conptslel;
				conptslel.clear();
				conptslel = m_hbm_contours->Left_Elbow_lower.at(i)->contour_points;
				m_hbm_contours->Left_Elbow_lower.at(i)->contour_points = m_hbm_contours->Left_Elbow_lower[i]->enlarge_contour(conptslel, sum1);

				sum2 = sum2 + del2;

				//translate_contour(hbm_contours.Right_Elbow_lower[i]->id, dist1, e, l, false);

				int idrel = m_hbm_contours->Right_Elbow_lower[i]->contid;

				dist3 = cumulative_distance1[next] * (ratio)-cumulative_distance1[next];
				if (i != 0)
					repo.translate_contour(contm, idrel, dist3, m_hbm_contours->Right_Elbow_lower[i - 1]->centroid, m_hbm_contours->Right_Elbow_lower[i]->centroid);
				else
					repo.translate_contour(contm, idrel, dist3, b, g);

				//translate_contour(hbm_contours.Left_Elbow_lower[i]->id, dist2, f, m, false);

				int idlel = m_hbm_contours->Left_Elbow_lower[i]->contid;
				dist4 = cumulative_distance2[next] * (ratio)-cumulative_distance2[next];
				if (i != 0)
					repo.translate_contour(contm, idlel, dist4, m_hbm_contours->Left_Elbow_lower[i - 1]->centroid, m_hbm_contours->Left_Elbow_lower[i]->centroid);
				else
					repo.translate_contour(contm, idlel, dist4, d, h);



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



				std::vector<NodePtr> conptsreu;
				conptsreu.clear();
				conptsreu = m_hbm_contours->Right_Elbow_upper[i]->contour_points;
				m_hbm_contours->Right_Elbow_upper[i]->contour_points = m_hbm_contours->Right_Elbow_upper[i]->enlarge_contour(conptsreu, sum1);

				std::vector<NodePtr> conptsleu;
				conptsleu.clear();
				conptsleu = m_hbm_contours->Left_Elbow_upper[i]->contour_points;
				m_hbm_contours->Left_Elbow_upper[i]->contour_points = m_hbm_contours->Left_Elbow_upper[i]->enlarge_contour(conptsleu, sum1);

				sum1 = sum1 + del1;

				int idreu = m_hbm_contours->Right_Elbow_upper[i]->contid;
				repo.translate_contour(contm, idreu, dist1, a, b);

				dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];
				if (i != 0)
					repo.translate_contour(contm, idreu, dist3, m_hbm_contours->Right_Elbow_upper[i - 1]->centroid, m_hbm_contours->Right_Elbow_upper[i]->centroid);
				else
					repo.translate_contour(contm, idreu, dist3, a, e);


				int idleu = m_hbm_contours->Left_Elbow_upper[i]->contid;
				repo.translate_contour(contm, idleu, dist2, c, d);

				dist4 = cumulative_distance2[i] * (ratio)-cumulative_distance2[i];
				if (i != 0)
					repo.translate_contour(contm, idleu, dist4, m_hbm_contours->Left_Elbow_upper[i - 1]->centroid, m_hbm_contours->Left_Elbow_upper[i]->centroid);
				else
					repo.translate_contour(contm, idleu, dist4, c, f);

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

					std::vector<NodePtr> conptsrb;
					conptsrb.clear();
					conptsrb = m_hbm_contours->Right_Biceps.at(i)->contour_points;
					m_hbm_contours->Right_Biceps.at(i)->contour_points = m_hbm_contours->Right_Biceps[i]->enlarge_contour(conptsrb, sum1);

					std::vector<NodePtr> conptslb;
					conptslb.clear();
					conptslb = m_hbm_contours->Left_Biceps.at(i)->contour_points;
					m_hbm_contours->Left_Biceps.at(i)->contour_points = m_hbm_contours->Left_Biceps[i]->enlarge_contour(conptslb, sum1);


					sum1 = sum1 + del1;
				}
				else
				{


					std::vector<NodePtr> conptsrb;
					conptsrb.clear();
					conptsrb = m_hbm_contours->Right_Biceps.at(i)->contour_points;
					m_hbm_contours->Right_Biceps.at(i)->contour_points = m_hbm_contours->Right_Biceps[i]->enlarge_contour(conptsrb, sum1);

					std::vector<NodePtr> conptslb;
					conptslb.clear();
					conptslb = m_hbm_contours->Left_Biceps.at(i)->contour_points;
					m_hbm_contours->Left_Biceps.at(i)->contour_points = m_hbm_contours->Left_Biceps[i]->enlarge_contour(conptslb, sum1);

				}

				int rbid = m_hbm_contours->Right_Biceps[i]->contid;

				repo.translate_contour(contm, rbid, dist1, a, b);

				dist3 = cumulative_distance1[next] * (ratio)-cumulative_distance1[next];
				if (i != 0)
					repo.translate_contour(contm, rbid, dist3, m_hbm_contours->Right_Biceps[i - 1]->centroid, m_hbm_contours->Right_Biceps[i]->centroid);
				else
					repo.translate_contour(contm, rbid, dist3, l, g);

				int lbid = m_hbm_contours->Left_Biceps[i]->contid;

				repo.translate_contour(contm, lbid, dist2, c, d);

				dist4 = cumulative_distance2[next] * (ratio)-cumulative_distance2[next];
				if (i != 0)
					repo.translate_contour(contm, lbid, dist4, m_hbm_contours->Left_Biceps[i - 1]->centroid, m_hbm_contours->Left_Biceps[i]->centroid);
				else
					repo.translate_contour(contm, lbid, dist4, m, h);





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
				repo.translate_contour(contm, rbtsid, dist1, a, b);

				dist3 = cumulative_distance1[i] * (ratio)-cumulative_distance1[i];
				if (i != 0)
					repo.translate_contour(contm, rbtsid, dist3, m_hbm_contours->Right_biceps_to_shoulder[i - 1]->centroid, m_hbm_contours->Right_biceps_to_shoulder[i]->centroid);
				else
					repo.translate_contour(contm, rbtsid, dist3, a, e);


				int lbtsid = m_hbm_contours->Left_biceps_to_shoulder[i]->contid;
				repo.translate_contour(contm, lbtsid, dist2, c, d);

				dist4 = cumulative_distance2[i] * (ratio)-cumulative_distance2[i];
				if (i != 0)
					repo.translate_contour(contm, lbtsid, dist4, m_hbm_contours->Left_biceps_to_shoulder[i - 1]->centroid, m_hbm_contours->Left_biceps_to_shoulder[i]->centroid);
				else
					repo.translate_contour(contm, lbtsid, dist4, c, f);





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
			all_contours_initial.clear();
			all_contours_final.clear();

		}


		Node MainRepositioning::centroid(vector<NodePtr> a)
		{
			double x = 0, y = 0, z = 0;

			for (int i = 0; i < a.size(); i++)
			{
				x += a[i]->getCoordX();
				y += a[i]->getCoordY();
				z += a[i]->getCoordZ();
			}
			x = x / a.size();
			y = y / a.size();
			z = z / a.size();

			Node ret;
			ret.setCoord(x, y, z);
			return ret;
		};



		NodePtr MainRepositioning::cent(vector<NodePtr> a)
		{
			double x = 0, y = 0, z = 0;

			for (int i = 0; i < a.size(); i++)
			{
				x += a[i]->getCoordX();
				y += a[i]->getCoordY();
				z += a[i]->getCoordZ();
			}
			x = x / a.size();
			y = y / a.size();
			z = z / a.size();

			NodePtr ret(new Node);
			ret->setCoord(x, y, z);
			return ret;
		};

		void MainRepositioning::DelaunayPersonalization(set<hbm::Id>* sidnodes, FEModel& fem1, std::map<Id, ModCoord>* modcords, bool del_map){



			vector<NodePtr> list_foot_ini;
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
                NodePtr p = fem1.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}











		}

        void MainRepositioning::Delaunay_Left_Leg_Repositioning(FEModel& fem, Metadata& meta_ent,
                                                                bool del_map, std::string tmpPath){

			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<NodePtr> Left_dev_lower_leg_ini;
			VId left_leg;
			meta_ent.genericmetadata("Left_full_leg").getGMNodesIds(fem, left_leg);    // Flesh Nodes

			/*!< Backup Coordinates */
			for (auto it = left_leg.begin(); it != left_leg.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}
			
			/*******************************************Flesh Nodes*************************************************************************/


			std::vector<point> vec_point;

			/*!< Asking for preprocessing */

            std::string tetgen_in_path = tmpPath + "/Left_knee_contour.node";
            std::string tetgen_out_path = tmpPath + "/Left_knee_contour_final_run.node";

			if (del_map == true){
                vec_point = dmp.call_delaunay(tetgen_in_path,tetgen_out_path, Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
                vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list , Left_dev_lower_leg_ini,vtk_tet_list);
#endif

/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


			
			Left_dev_lower_leg_ini.clear();
			vec_point.clear();
		}

		void MainRepositioning::DelaunayRightLegFlexion(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){

			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<NodePtr> Left_dev_lower_leg_ini;
			VId right_leg;
			meta_ent.genericmetadata("Right_full_leg").getGMNodesIds(fem, right_leg);    // Flesh Nodes

			/*!< Backup Coordinates */
			for (auto it = right_leg.begin(); it != right_leg.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}

			/*******************************************Flesh Nodes*************************************************************************/


			std::vector<point> vec_point;

			/*!< Asking for preprocessing */

			std::string tetgen_in_path = tmpPath + "/Right_knee_contour.node";
			std::string tetgen_out_path = tmpPath + "/Right_knee_contour_final_run.node";


			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


			Left_dev_lower_leg_ini.clear();
			vec_point.clear();
		}


		void MainRepositioning::Delaunay_neck_Repositioning(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){

			/*******************************************Flesh Nodes*************************************************************************/

			VId fleshheadneck;
			meta_ent.genericmetadata("Flesh_Head_Neck").getGMNodesIds(fem, fleshheadneck);

			VId c1ID, c2ID, c3ID, c4ID, c5ID, c6ID, c7ID, t1ID, skullID;
			meta_ent.entity("Atlas").getEntityNodesIds(fem, c1ID);
			meta_ent.entity("Axis").getEntityNodesIds(fem, c2ID);
			meta_ent.entity("Third_cervical_vertebra").getEntityNodesIds(fem, c3ID);
			meta_ent.entity("Fourth_cervical_vertebra").getEntityNodesIds(fem, c4ID);
			meta_ent.entity("Fifth_cervical_vertebra").getEntityNodesIds(fem, c5ID);
			meta_ent.entity("Sixth_cervical_vertebra").getEntityNodesIds(fem, c6ID);
			meta_ent.entity("Seventh_cervical_vertebra").getEntityNodesIds(fem, c7ID);
			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem, t1ID);
			meta_ent.entity("Skull").getEntityNodesIds(fem, skullID);

			c1ID.insert(c1ID.end(), c2ID.begin(), c2ID.end());
			c1ID.insert(c1ID.end(), c3ID.begin(), c3ID.end());
			c1ID.insert(c1ID.end(), c4ID.begin(), c4ID.end());
			c1ID.insert(c1ID.end(), c5ID.begin(), c5ID.end());
			c1ID.insert(c1ID.end(), c6ID.begin(), c6ID.end());
			c1ID.insert(c1ID.end(), c7ID.begin(), c7ID.end());
			c1ID.insert(c1ID.end(), t1ID.begin(), t1ID.end());
			c1ID.insert(c1ID.end(), skullID.begin(), skullID.end());

			VId::iterator it;
			for (it = fleshheadneck.begin(); it != fleshheadneck.end(); it++) {
				for (int i = 0; i < c1ID.size(); i++){
					if (*it == c1ID.at(i)){
						fleshheadneck.erase(std::remove(fleshheadneck.begin(), fleshheadneck.end(), *it));
					}
				}
			}

			for (it = fleshheadneck.begin(); it != fleshheadneck.end(); it++) {
				for (int i = 0; i < c3ID.size(); i++){
					if (*it == c3ID.at(i)){
						fleshheadneck.erase(std::remove(fleshheadneck.begin(), fleshheadneck.end(), *it));
					}
				}
			}

			std::vector<NodePtr> fleshnodesvec;
			for (auto it = fleshheadneck.begin(); it != fleshheadneck.end(); it++)
			{
				fleshnodesvec.push_back(fem.get<Node>(*it));
			}

			std::vector<point> vec_point;

			std::string tetgen_in_path = tmpPath + "/Neck_Flexion_Extension.node";
			std::string tetgen_out_path = tmpPath + "/Neck_Flexion_Extension_final_run.node";

			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, fleshnodesvec);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, fleshnodesvec);    	/*!< Do not do the preprocessing */

			}

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}
			
			
		}

		void MainRepositioning::Delaunay_lumbarmotion(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){

			/*******************************************Flesh Nodes*************************************************************************/

			


			VId fleshheadneck;
			meta_ent.genericmetadata("upperbody").getGMNodesIds(fem, fleshheadneck);

			VId L1ID, L2ID, L3ID, L4ID, L5ID, T1ID, T2ID, T3ID, T4ID, T5ID, T6ID, T7ID, T8ID, T9ID, T10ID, T11ID, T12ID;
			meta_ent.entity("First_lumbar_vertebra").getEntityNodesIds(fem, L1ID);
			meta_ent.entity("Second_lumbar_vertebra").getEntityNodesIds(fem, L2ID);
			meta_ent.entity("Third_lumbar_vertebra").getEntityNodesIds(fem, L3ID);
			meta_ent.entity("Fourth_lumbar_vertebra").getEntityNodesIds(fem, L4ID);
			meta_ent.entity("Fifth_lumbar_vertebra").getEntityNodesIds(fem, L5ID);
			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem, T1ID);
			meta_ent.entity("Second_thoracic_vertebra").getEntityNodesIds(fem, T2ID);
			meta_ent.entity("Third_thoracic_vertebra").getEntityNodesIds(fem, T3ID);
			meta_ent.entity("Fourth_thoracic_vertebra").getEntityNodesIds(fem, T4ID);
			meta_ent.entity("Fifth_thoracic_vertebra").getEntityNodesIds(fem, T5ID);
			meta_ent.entity("Sixth_thoracic_vertebra").getEntityNodesIds(fem, T6ID);
			meta_ent.entity("Seventh_thoracic_vertebra").getEntityNodesIds(fem, T7ID);
			meta_ent.entity("Eighth_thoracic_vertebra").getEntityNodesIds(fem, T8ID);
			meta_ent.entity("Ninth_thoracic_vertebra").getEntityNodesIds(fem, T9ID);
			meta_ent.entity("Tenth_thoracic_vertebra").getEntityNodesIds(fem, T10ID);
			meta_ent.entity("Eleventh_thoracic_vertebra").getEntityNodesIds(fem, T11ID);
			meta_ent.entity("Twelfth_thoracic_vertebra").getEntityNodesIds(fem, T12ID);

			L1ID.insert(L1ID.end(), L2ID.begin(), L2ID.end());
			L1ID.insert(L1ID.end(), L3ID.begin(), L3ID.end());
			L1ID.insert(L1ID.end(), L4ID.begin(), L4ID.end());
			L1ID.insert(L1ID.end(), L5ID.begin(), L5ID.end());
			L1ID.insert(L1ID.end(), T1ID.begin(), T1ID.end());
			L1ID.insert(L1ID.end(), T2ID.begin(), T2ID.end());
			L1ID.insert(L1ID.end(), T3ID.begin(), T3ID.end());
			L1ID.insert(L1ID.end(), T4ID.begin(), T4ID.end());
			L1ID.insert(L1ID.end(), T5ID.begin(), T5ID.end());
			L1ID.insert(L1ID.end(), T6ID.begin(), T6ID.end());
			L1ID.insert(L1ID.end(), T7ID.begin(), T7ID.end());
			L1ID.insert(L1ID.end(), T8ID.begin(), T8ID.end());
			L1ID.insert(L1ID.end(), T9ID.begin(), T9ID.end());
			L1ID.insert(L1ID.end(), T10ID.begin(), T10ID.end());
			L1ID.insert(L1ID.end(), T11ID.begin(), T11ID.end());
			L1ID.insert(L1ID.end(), T12ID.begin(), T12ID.end());

			
			VId::iterator it;
			for (it = fleshheadneck.begin(); it != fleshheadneck.end(); it++) {
				for (int i = 0; i < L1ID.size(); i++){
					if (*it == L1ID.at(i)){
						fleshheadneck.erase(std::remove(fleshheadneck.begin(), fleshheadneck.end(), *it));
						i--;
					}
				}
			}


			std::vector<NodePtr> fleshnodesvec;
			for (auto it = fleshheadneck.begin(); it != fleshheadneck.end(); it++)
			{
				fleshnodesvec.push_back(fem.get<Node>(*it));
			}

			std::vector<point> vec_point;

			std::string tetgen_in_path = "Neck_Flexion_Extension.node";
			std::string tetgen_out_path = "Neck_Flexion_Extension_final_run.node";

			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, fleshnodesvec);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, fleshnodesvec);    	/*!< Do not do the preprocessing */

			}

			for (int i = 0; i < vec_point.size(); i++){
				NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


		}


		void MainRepositioning::Delaunay_neck_lateral(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){

			/*******************************************Flesh Nodes*************************************************************************/

			VId fleshheadneck;
			meta_ent.genericmetadata("Flesh_Head_Neck").getGMNodesIds(fem, fleshheadneck);

			VId c1ID, c2ID, c3ID, c4ID, c5ID, c6ID, c7ID, t1ID, skullID;
			meta_ent.entity("Atlas").getEntityNodesIds(fem, c1ID);
			meta_ent.entity("Axis").getEntityNodesIds(fem, c2ID);
			meta_ent.entity("Third_cervical_vertebra").getEntityNodesIds(fem, c3ID);
			meta_ent.entity("Fourth_cervical_vertebra").getEntityNodesIds(fem, c4ID);
			meta_ent.entity("Fifth_cervical_vertebra").getEntityNodesIds(fem, c5ID);
			meta_ent.entity("Sixth_cervical_vertebra").getEntityNodesIds(fem, c6ID);
			meta_ent.entity("Seventh_cervical_vertebra").getEntityNodesIds(fem, c7ID);
			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem, t1ID);
			meta_ent.entity("Skull").getEntityNodesIds(fem, skullID);

			c1ID.insert(c1ID.end(), c2ID.begin(), c2ID.end());
			c1ID.insert(c1ID.end(), c3ID.begin(), c3ID.end());
			c1ID.insert(c1ID.end(), c4ID.begin(), c4ID.end());
			c1ID.insert(c1ID.end(), c5ID.begin(), c5ID.end());
			c1ID.insert(c1ID.end(), c6ID.begin(), c6ID.end());
			c1ID.insert(c1ID.end(), c7ID.begin(), c7ID.end());
			c1ID.insert(c1ID.end(), t1ID.begin(), t1ID.end());
			c1ID.insert(c1ID.end(), skullID.begin(), skullID.end());

			VId::iterator it;
			for (it = fleshheadneck.begin(); it != fleshheadneck.end(); it++) {
				for (int i = 0; i < c1ID.size(); i++){
					if (*it == c1ID.at(i)){
						fleshheadneck.erase(std::remove(fleshheadneck.begin(), fleshheadneck.end(), *it));
					}
				}
			}

			for (it = fleshheadneck.begin(); it != fleshheadneck.end(); it++) {
				for (int i = 0; i < c3ID.size(); i++){
					if (*it == c3ID.at(i)){
						fleshheadneck.erase(std::remove(fleshheadneck.begin(), fleshheadneck.end(), *it));
					}
				}
			}

			std::vector<NodePtr> fleshnodesvec;
			for (auto it = fleshheadneck.begin(); it != fleshheadneck.end(); it++)
			{
				fleshnodesvec.push_back(fem.get<Node>(*it));
			}

			std::vector<point> vec_point;


			std::string tetgen_in_path = tmpPath + "/Neck_lateral_contour.node";
			std::string tetgen_out_path = tmpPath + "/Neck_lateral_contour_final_run.node";

			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, fleshnodesvec);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, fleshnodesvec);    	/*!< Do not do the preprocessing */

			}

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


		}


		void MainRepositioning::Delaunay_neck_twisting(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){

			/*******************************************Flesh Nodes*************************************************************************/

			VId fleshheadneck;
			meta_ent.genericmetadata("Flesh_Head_Neck").getGMNodesIds(fem, fleshheadneck);

			VId c1ID, c2ID, c3ID, c4ID, c5ID, c6ID, c7ID, t1ID, skullID;
			meta_ent.entity("Atlas").getEntityNodesIds(fem, c1ID);
			meta_ent.entity("Axis").getEntityNodesIds(fem, c2ID);
			meta_ent.entity("Third_cervical_vertebra").getEntityNodesIds(fem, c3ID);
			meta_ent.entity("Fourth_cervical_vertebra").getEntityNodesIds(fem, c4ID);
			meta_ent.entity("Fifth_cervical_vertebra").getEntityNodesIds(fem, c5ID);
			meta_ent.entity("Sixth_cervical_vertebra").getEntityNodesIds(fem, c6ID);
			meta_ent.entity("Seventh_cervical_vertebra").getEntityNodesIds(fem, c7ID);
			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem, t1ID);
			meta_ent.entity("Skull").getEntityNodesIds(fem, skullID);

			c1ID.insert(c1ID.end(), c2ID.begin(), c2ID.end());
			c1ID.insert(c1ID.end(), c3ID.begin(), c3ID.end());
			c1ID.insert(c1ID.end(), c4ID.begin(), c4ID.end());
			c1ID.insert(c1ID.end(), c5ID.begin(), c5ID.end());
			c1ID.insert(c1ID.end(), c6ID.begin(), c6ID.end());
			c1ID.insert(c1ID.end(), c7ID.begin(), c7ID.end());
			c1ID.insert(c1ID.end(), t1ID.begin(), t1ID.end());
			c1ID.insert(c1ID.end(), skullID.begin(), skullID.end());

			VId::iterator it;
			for (it = fleshheadneck.begin(); it != fleshheadneck.end(); it++) {
				for (int i = 0; i < c1ID.size(); i++){
					if (*it == c1ID.at(i)){
						fleshheadneck.erase(std::remove(fleshheadneck.begin(), fleshheadneck.end(), *it));
					}
				}
			}

			for (it = fleshheadneck.begin(); it != fleshheadneck.end(); it++) {
				for (int i = 0; i < c3ID.size(); i++){
					if (*it == c3ID.at(i)){
						fleshheadneck.erase(std::remove(fleshheadneck.begin(), fleshheadneck.end(), *it));
					}
				}
			}

			std::vector<NodePtr> fleshnodesvec;
			for (auto it = fleshheadneck.begin(); it != fleshheadneck.end(); it++)
			{
				fleshnodesvec.push_back(fem.get<Node>(*it));
			}

			std::vector<point> vec_point;

			std::string tetgen_in_path = tmpPath + "/Neck_twist_contour.node";
			std::string tetgen_out_path = tmpPath + "/Neck_twist_contour_final_run.node";

			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, fleshnodesvec);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, fleshnodesvec);    	/*!< Do not do the preprocessing */

			}

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}
		}


		void MainRepositioning::DelaunayNeckFlexionExtension(FEModel& fem, Metadata& meta_ent, bool del_map){

			/*******************************************Flesh Nodes*************************************************************************/
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			VId c1ID, c2ID, c3ID, c4ID, c5ID, c6ID, c7ID, t1ID, skullID, neckheadflesh;
			meta_ent.entity("Skull").getEntityNodesIds(fem, skullID);
			meta_ent.entity("Atlas").getEntityNodesIds(fem, c1ID);
			meta_ent.entity("Axis").getEntityNodesIds(fem, c2ID);
			meta_ent.entity("Third_cervical_vertebra").getEntityNodesIds(fem, c3ID);
			meta_ent.entity("Fourth_cervical_vertebra").getEntityNodesIds(fem, c4ID);
			meta_ent.entity("Fifth_cervical_vertebra").getEntityNodesIds(fem, c5ID);
			meta_ent.entity("Sixth_cervical_vertebra").getEntityNodesIds(fem, c6ID);
			meta_ent.entity("Seventh_cervical_vertebra").getEntityNodesIds(fem, c7ID);
			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem, t1ID);

			vector<NodePtr> skull;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			vector<vector<NodePtr>> all_nodes;
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			for (auto it = skullID.begin(); it != skullID.end(); it++){
				skull.push_back(fem.get<Node>(*it));
			}
			all_nodes.push_back(skull);
			// we load all the vertebrae
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem.get<Node>(*it));
			}
			all_nodes.push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem.get<Node>(*it));
			}
			all_nodes.push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem.get<Node>(*it));
			}
			all_nodes.push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem.get<Node>(*it));
			}
			all_nodes.push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem.get<Node>(*it));
			}
			all_nodes.push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem.get<Node>(*it));
			}
			all_nodes.push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem.get<Node>(*it));
			}
			all_nodes.push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem.get<Node>(*it));
			}
			all_nodes.push_back(t1);
			meta_ent.entity("Flesh_Head_Neck").getEntityNodesIds(fem, neckheadflesh);
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			//			std::cout << "tot size: " << head.size();
			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::vector<NodePtr> neckpureflesh;
			std::set<Id> Left_dev_lower_leg_ids;
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			/*!< Backup Coordinates */
			for (auto it = neckheadflesh.begin(); it != neckheadflesh.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}
			std::ofstream piperid("piperid.txt");
			std::ofstream keyword_file("fleshkfile.k");
			keyword_file << "*NODE";
			int jnum = 0;
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			for (int j = 0; j < Left_dev_lower_leg_ini.size(); j++){
				keyword_file << endl << setw(8) << jnum++ << setw(16) << Left_dev_lower_leg_ini.at(j)->getCoordX() << setw(16) << Left_dev_lower_leg_ini.at(j)->getCoordY() << setw(16) << Left_dev_lower_leg_ini.at(j)->getCoordZ();
				piperid << Left_dev_lower_leg_ini.at(j)->getId() << std::endl;
			}
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			keyword_file << std::endl << "*END";

			int knum = 0;
			std::ofstream skipnodes("skippednodes123.txt");
			for (size_t i = 0; i < Left_dev_lower_leg_ini.size(); i++){
				for (size_t j = 0; j < all_nodes.size(); j++){
					for (size_t k = 0; k < all_nodes.at(j).size(); k++){
						if (Left_dev_lower_leg_ini.at(i)->getId() == all_nodes.at(j).at(k)->getId()){
							skipnodes << knum++ << "  piperid: " << Left_dev_lower_leg_ini.at(i)->getId() << std::endl;
						}
						else{
							neckpureflesh.push_back(Left_dev_lower_leg_ini.at(i));
						}
					}
				}
			}
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;

			std::vector<point> vec_point;
			vec_point.clear();
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			/*!< Asking for preprocessing */
			//			std::cout << "2 again";
			if (del_map == true){
				vec_point = dmp.call_delaunay("Neck_Flexion_Extension.node", "Neck_Flexion_Extension_final_run.node", neckpureflesh);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2("Neck_Flexion_Extension.node", "Neck_Flexion_Extension_final_run.node", neckpureflesh);    	/*!< Do not do the preprocessing */

			}
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}

			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			std::ofstream tibia("tibia.k");


			tibia << "*NODE";
			for (std::vector<NodePtr>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
				NodePtr a(new Node);
				a = *it;
				tibia << std::endl << std::setw(8) << a->getId() << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
			}
			tibia << std::endl << "*END";
			//			*sidnodes = Left_dev_lower_leg_ids;
			Left_dev_lower_leg_ini.clear();
			Left_dev_lower_leg_ids.clear();
			neckheadflesh.clear();
			vec_point.clear();
			tibia.close();
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
		}

		void MainRepositioning::DelaunayRightElbow(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){
			/*******************************************Flesh Nodes*************************************************************************/

			std::set<hbm::Id> fleshID;
			fleshID = contHbm.getGenericMetadataNodeids(fem, meta_ent, "Right_arm_Flesh");

			VId radius, ulna, hand, humerus;
			meta_ent.entity("Right_radius").getEntityNodesIds(fem, radius);
			meta_ent.entity("Right_ulna").getEntityNodesIds(fem, ulna);
			meta_ent.entity("Right_hand_skeleton").getEntityNodesIds(fem, hand);
			meta_ent.entity("Right_humerus").getEntityNodesIds(fem, humerus);
			radius.insert(radius.end(), ulna.begin(), ulna.end());
			radius.insert(radius.end(), hand.begin(), hand.end());
			radius.insert(radius.end(), humerus.begin(), humerus.end());


			set<Id>::iterator it;
			for (it = fleshID.begin(); it != fleshID.end(); it++) {
				Id x = *it;
				for (int i = 0; i < radius.size(); i++){
					if (x == radius.at(i)){
						fleshID.erase(it);
					}
				}
			}



			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			std::map<Id, ModCoord> modify_cord;


			/*!< Backup Coordinates */
			for (auto it = fleshID.begin(); it != fleshID.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}

			std::string tetgen_in_path = tmpPath + "/Right_elbow_contour.node";
			std::string tetgen_out_path = tmpPath + "/Right_elbow_final_run.node";

			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<point> vec_point;
			vec_point.clear();

			/*!< Asking for preprocessing */
			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


		}

		void MainRepositioning::DelaunayRightElbowTwist(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){
			/*******************************************Flesh Nodes*************************************************************************/

			std::set<hbm::Id> fleshID;
			fleshID = contHbm.getGenericMetadataNodeids(fem, meta_ent, "Right_arm_Flesh");

			VId radius, ulna, hand, humerus;
			meta_ent.entity("Right_radius").getEntityNodesIds(fem, radius);
			meta_ent.entity("Right_ulna").getEntityNodesIds(fem, ulna);
			meta_ent.entity("Right_hand_skeleton").getEntityNodesIds(fem, hand);
			meta_ent.entity("Right_humerus").getEntityNodesIds(fem, humerus);
			radius.insert(radius.end(), ulna.begin(), ulna.end());
			radius.insert(radius.end(), hand.begin(), hand.end());
			radius.insert(radius.end(), humerus.begin(), humerus.end());


			set<Id>::iterator it;
			for (it = fleshID.begin(); it != fleshID.end(); it++) {
				Id x = *it;
				for (int i = 0; i < radius.size(); i++){
					if (x == radius.at(i)){
						fleshID.erase(it);
					}
				}
			}



			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			std::map<Id, ModCoord> modify_cord;


			/*!< Backup Coordinates */
			for (auto it = fleshID.begin(); it != fleshID.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}


			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<point> vec_point;
			vec_point.clear();

			std::string tetgen_in_path = tmpPath + "/Right_elbow_twist_contour.node";
			std::string tetgen_out_path = tmpPath + "/Right_elbow_twist_final_run.node";

			/*!< Asking for preprocessing */
			if (del_map == true){
			
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


		}


		void MainRepositioning::DelaunayLeftElbowTwist(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){
			/*******************************************Flesh Nodes*************************************************************************/

			std::set<hbm::Id> fleshID;
			fleshID = contHbm.getGenericMetadataNodeids(fem, meta_ent, "Left_arm_Flesh");

			VId radius, ulna, hand, humerus;
			meta_ent.entity("Left_radius").getEntityNodesIds(fem, radius);
			meta_ent.entity("Left_ulna").getEntityNodesIds(fem, ulna);
			meta_ent.entity("Left_hand_skeleton").getEntityNodesIds(fem, hand);
			meta_ent.entity("Left_humerus").getEntityNodesIds(fem, humerus);
			radius.insert(radius.end(), ulna.begin(), ulna.end());
			radius.insert(radius.end(), hand.begin(), hand.end());
			radius.insert(radius.end(), humerus.begin(), humerus.end());


			set<Id>::iterator it;
			for (it = fleshID.begin(); it != fleshID.end(); it++) {
				Id x = *it;
				for (int i = 0; i < radius.size(); i++){
					if (x == radius.at(i)){
						fleshID.erase(it);
					}
				}
			}



			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			std::map<Id, ModCoord> modify_cord;


			/*!< Backup Coordinates */
			for (auto it = fleshID.begin(); it != fleshID.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}



			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<point> vec_point;
			vec_point.clear();

			std::string tetgen_in_path = tmpPath + "/Left_elbow_twist_contour.node";
			std::string tetgen_out_path = tmpPath + "/Left_elbow_twist_final_run.node";

			/*!< Asking for preprocessing */
			if (del_map == true){

				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


			//			*sidnodes = Left_dev_lower_leg_ids;

		}


		void MainRepositioning::DelaunayLeftElbow(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){

			/*******************************************Flesh Nodes*************************************************************************/

			std::set<hbm::Id> fleshID;
			fleshID = contHbm.getGenericMetadataNodeids(fem, meta_ent, "Left_arm_Flesh");

			VId radius, ulna, hand, humerus;
			meta_ent.entity("Left_radius").getEntityNodesIds(fem, radius);
			meta_ent.entity("Left_ulna").getEntityNodesIds(fem, ulna);
			meta_ent.entity("Left_hand_skeleton").getEntityNodesIds(fem, hand);
			meta_ent.entity("Left_humerus").getEntityNodesIds(fem, humerus);
			radius.insert(radius.end(), ulna.begin(), ulna.end());
			radius.insert(radius.end(), hand.begin(), hand.end());
			radius.insert(radius.end(), humerus.begin(), humerus.end());


			set<Id>::iterator it;
			for (it = fleshID.begin(); it != fleshID.end(); it++) {
				Id x = *it;
				for (int i = 0; i < radius.size(); i++){
					if (x == radius.at(i)){
						fleshID.erase(it);
					}
				}
			}



			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			std::map<Id, ModCoord> modify_cord;


			/*!< Backup Coordinates */
			for (auto it = fleshID.begin(); it != fleshID.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}


			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<point> vec_point;
			vec_point.clear();

			std::string tetgen_in_path = tmpPath + "/Left_elbow_contour.node";
			std::string tetgen_out_path = tmpPath + "/Left_elbow_final_run.node";


			/*!< Asking for preprocessing */
			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}



		}

		void MainRepositioning::DelaunayLeftWrist(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){

			/*******************************************Flesh Nodes*************************************************************************/




			std::set<hbm::Id> fleshID;
			fleshID = contHbm.getGenericMetadataNodeids(fem, meta_ent, "Left_hand_flesh");



			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			std::map<Id, ModCoord> modify_cord;


			/*!< Backup Coordinates */
			for (auto it = fleshID.begin(); it != fleshID.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}


			//			meta_ent.setids = head;
			//			meta_ent.map_mod_coord = modify_cord;

			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<point> vec_point;
			vec_point.clear();

			std::string tetgen_in_path = tmpPath + "/Left_wrist_contour.node";
			std::string tetgen_out_path = tmpPath + "/Left_wrist_final_run.node";

			/*!< Asking for preprocessing */
			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


		}
		void MainRepositioning::DelaunayRightWrist(FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){

			/*******************************************Flesh Nodes*************************************************************************/



			std::set<hbm::Id> fleshID;
			fleshID = contHbm.getGenericMetadataNodeids(fem, meta_ent, "Right_hand_flesh");


			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			std::map<Id, ModCoord> modify_cord;


			/*!< Backup Coordinates */
			for (auto it = fleshID.begin(); it != fleshID.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}



			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<point> vec_point;
			vec_point.clear();

			std::string tetgen_in_path = tmpPath + "/Right_wrist_contour.node";
			std::string tetgen_out_path = tmpPath + "/Right_wrist_final_run.node";

			/*!< Asking for preprocessing */
			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}




		}


		void MainRepositioning::Delaunay_neck(FEModel& fem, Metadata& meta_ent, std::set<Id>* neckhead, bool del_map){

			/*******************************************Flesh Nodes*************************************************************************/
			del_map = false;
			std::vector<NodePtr> fleshnodes;
			std::set<Id> fleshids;
			std::map<Id, ModCoord> modcordin;
			std::map<Id, ModCoord> modify_cord;
//			fleshids = neckhead;
			std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set

			/*!< Backup Coordinates */
			for (auto it = neckhead->begin(); it != neckhead->end(); it++)
			{
				fleshnodes.push_back(fem.get<Node>(*it));
				double cordiZ = fem.get<Node>(*it)->getCoordZ();
				double cordiX = fem.get<Node>(*it)->getCoordX();
				double cordiY = fem.get<Node>(*it)->getCoordY();
				ModCoord modcord(cordiX, cordiY, cordiZ, *it);
				modify_cord[*it] = modcord;
			}
			meta_ent.setids = *neckhead;
			meta_ent.map_mod_coord = modify_cord;

			/*******************************************Flesh Nodes*************************************************************************/


			std::vector<point> vec_point;
			vec_point.clear();

			/*!< Asking for preprocessing */

			if (del_map == true){
				std::cout << __LINE__ << std::endl;
				vec_point = dmp.call_delaunay("neck_contour.node", "neck_contour_final_run.node", fleshnodes);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2("neck_contour.node", "neck_contour_final_run.node", fleshnodes);    	/*!< Do not do the preprocessing */

			}

		}








		void MainRepositioning::srrrDelaunay_Left_Leg_Repositioning(FEModel& fem, Metadata& meta_ent, bool del_map){

			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			Entity const& entity2 = meta_ent.entity("full_left_thigh");    // Flesh Nodes
			std::map<Id, ModCoord> modify_cord;

			std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
			Left_dev_lower_leg_ids = repo.getnodesfromentity(entity2, sidnodes_Left_dev_lower_leg, fem);

			/*!< Backup Coordinates */
			for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
				double cordiZ = fem.get<Node>(*it)->getCoordZ();
				double cordiX = fem.get<Node>(*it)->getCoordX();
				double cordiY = fem.get<Node>(*it)->getCoordY();
				ModCoord modcord(cordiX, cordiY, cordiZ, *it);
				modify_cord[*it] = modcord;
			}
			meta_ent.setids = Left_dev_lower_leg_ids;
			meta_ent.map_mod_coord = modify_cord;

			/*******************************************Flesh Nodes*************************************************************************/


			std::vector<point> vec_point;
			vec_point.clear();

			/*!< Asking for preprocessing */

			if (del_map == true){
				vec_point = dmp.call_delaunay("Left_knee_contour.node", "Left_knee_contour_final_run.node", Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2("Left_knee_contour.node", "Left_knee_contour_final_run.node", Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
				NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


			std::ofstream tibia("tibia.k");


			tibia << "*NODE";
			for (std::vector<NodePtr>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
				NodePtr a(new Node);
				a = *it;
				tibia << std::endl << std::setw(8) << a->getId() << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
			}
			tibia << std::endl << "*END";
			//			*sidnodes = Left_dev_lower_leg_ids;
			Left_dev_lower_leg_ini.clear();
			Left_dev_lower_leg_ids.clear();
			sidnodes_Left_dev_lower_leg.clear();
			vec_point.clear();
			tibia.close();
		}



		void MainRepositioning::srrrfootDelaunay_Left_Leg_Repositioning(FEModel& fem, Metadata& meta_ent, bool del_map){

			/*******************************************Flesh Nodes*************************************************************************/

			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			Entity const& entity2 = meta_ent.entity("Left_full_leg");    // Flesh Nodes

			std::map<Id, ModCoord> modify_cord;

			std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
			Left_dev_lower_leg_ids = repo.getnodesfromentity(entity2, sidnodes_Left_dev_lower_leg, fem);

			/*!< Backup Coordinates */
			for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
				double cordiZ = fem.get<Node>(*it)->getCoordZ();
				double cordiX = fem.get<Node>(*it)->getCoordX();
				double cordiY = fem.get<Node>(*it)->getCoordY();
				ModCoord modcord(cordiX, cordiY, cordiZ, *it);
				modify_cord[*it] = modcord;
			}
			meta_ent.setids = Left_dev_lower_leg_ids;
			meta_ent.map_mod_coord = modify_cord;

			/*******************************************Flesh Nodes*************************************************************************/


			std::vector<point> vec_point;
			vec_point.clear();

			
			
			/*!< Asking for preprocessing */

			if (del_map == true){
				vec_point = dmp.call_delaunay("Left_knee_contour.node", "Left_knee_contour_final_run.node", Left_dev_lower_leg_ini);  	/*!< Do the preprocessing and generate three files usnig tetGen */

			}
			else{
				vec_point = dmp.call_delaunay_2("Left_knee_contour.node", "Left_knee_contour_final_run.node", Left_dev_lower_leg_ini);    	/*!< Do not do the preprocessing */

			}

#ifdef VTK_DELAUNAY
			vec_point = dmp.ProcessTetMapping(initial_node_list, final_node_list, Left_dev_lower_leg_ini, vtk_tet_list);
#endif

			/*!< Do the preprocessing and generate three files usnig tetGen */

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


			std::ofstream tibia("tibia.k");


			tibia << "*NODE";
			for (std::vector<NodePtr>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
				NodePtr a(new Node);
				a = *it;
				tibia << std::endl << std::setw(8) << a->getId() << std::setw(16) << a->getCoordX() << std::setw(16) << a->getCoordY() << std::setw(16) << a->getCoordZ();
			}
			tibia << std::endl << "*END";
			//			*sidnodes = Left_dev_lower_leg_ids;
			Left_dev_lower_leg_ini.clear();
			Left_dev_lower_leg_ids.clear();
			sidnodes_Left_dev_lower_leg.clear();
			vec_point.clear();
			tibia.close();
		}



//Compute Dalaunay
	void MainRepositioning::ProcessDelaunay(bool IsModified, HBM_contours* m_hbm_contours, vector<Node> all_bones)
	{
        //Store Final Node List
		if (IsModified){

			for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
				for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
					for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->final_contour_points.size(); k++){
						final_node_list.push_back(m_hbm_contours->full_body.at(i).at(j)->final_contour_points.at(k));
					}
				}
			}

			for (vector<Node>::iterator it = all_bones.begin(); it != all_bones.end(); ++it) {
					final_node_list.push_back(*it);
			}


		}
		else{ //Store Initial Node List

			for (int i = 0; i < m_hbm_contours->full_body.size(); i++){
				for (int j = 0; j < m_hbm_contours->full_body.at(i).size(); j++){
					for (int k = 0; k < m_hbm_contours->full_body.at(i).at(j)->initial_contour_points.size(); k++){
						initial_node_list.push_back(m_hbm_contours->full_body.at(i).at(j)->initial_contour_points.at(k));
					}
				}
			}

			for (vector<Node>::iterator it = all_bones.begin(); it != all_bones.end(); ++it) {
					initial_node_list.push_back(*it);
			}

			//Call VTK Base Delaunay Routines
			vtkdelaunay.SetDataForDelaunay(initial_node_list);
#ifdef TIMING_ANALYSIS
			high_resolution_clock::time_point t1 = high_resolution_clock::now();
#endif
			vtkdelaunay.ComputeDelaunay();
#ifdef TIMING_ANALYSIS
			high_resolution_clock::time_point t2 = high_resolution_clock::now();
			auto duration = duration_cast<microseconds>( t2 - t1 ).count();
			std::cout << "Left_Leg_Repositioning Duration:  " << duration<< std::endl;
#endif

			vtkdelaunay.GetTets(vtk_tet_list);

		}


	}





        void MainRepositioning::Left_Leg_Repositioning(double flexion_angle, FEModel& fem,
                                                       Metadata& meta_ent, string tmpPath){

			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
			flexion_angle = 58.328 - flexion_angle;
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */

			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_b(coord[0], coord[1], coord[2]);

			static vectors patella_flexion_axis_a = femur_flexion_axis_a;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b;

			/**
			* Step 1
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Ankle_to_Calf Region )
			*/
			size = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.size();		/*!< Size of Ankle to Calf Contours */
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->contour_points;  
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
				}
			}

			/**
			* Step 2
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Thigh Region )
			*/
			size = meta_ent.m_hbm_contours.Left_Thigh.size();		/*!< Size of Thigh Contours */
			for (int j = 0; j<size; j++){
				std::vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;  
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Thigh.at(j)->initial_contour_points.push_back(**it);
				}
			}

			/**
			* Step 3
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Knee region - first two from femur side )
			* Transform (rotate) knee region contour (first two from femur side)
			*/
			size = meta_ent.m_hbm_contours.Left_Knee_lower.size();		/*!< Size of Thigh Contours */
			for (int j = 0; j<2; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);
				}
				cur_contour = repo.rotate_points(cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); /*!< Transform (rotate) knee region contour (first two from femur side) by -flexion angle */
			}

			/**
			* Step 4
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Knee region - Last three  )
			*/
			for (int j = 2; j < size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);
				}
			}

			/**
			* Step 5
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Foot Contours  )
			* Transform (rotate) Foot region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Foot Contours  )
			*/
			size = meta_ent.m_hbm_contours.Left_Foot.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Foot.at(j)->contour_points;
				meta_ent.m_hbm_contours.Left_Foot.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Foot.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Foot.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.Left_Foot.at(j)->modified_contour_points = rotated_contour;
			}

			/// New Femur Anatomical Axis
			vectors new_femur_anatomical_axis_a;
			vectors new_femur_anatomical_axis_b;
			
			/// Contour Flexion Axis
			vectors contours_flexion_axis_a;
			vectors contours_flexion_axis_b;

			/// Thigh Contour Twist Axis
			vectors thigh_contours_twist_axis_a;
			vectors thigh_contours_twist_axis_b;

			/**
			* Step 6
			* New Femur Anatomical axis defined here
			*/
			double s, f, h;
			NodePtr tempp(new Node);
			/// Node a
			s = femur_anatomical_axis_a.a[0];
			f = femur_anatomical_axis_a.a[1];
			h = femur_anatomical_axis_a.a[2];
			tempp->setCoord(s, f, h);
			tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
			tempp = repo.perform_rotation(tempp,
				repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
				femur_twist_axis_a, femur_twist_axis_b);
			new_femur_anatomical_axis_a = vectors(tempp);
			/// Node b
			s = femur_anatomical_axis_b.a[0];
			f = femur_anatomical_axis_b.a[1];
			h = femur_anatomical_axis_b.a[2];
			tempp->setCoord(s, f, h);
			tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
			tempp = repo.perform_rotation(tempp,
				repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
				femur_twist_axis_a, femur_twist_axis_b);
			new_femur_anatomical_axis_b = vectors(tempp);

			/**
			* Step 7
			* Femur contours parallelization (back rotation) to remove penetrations
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Thigh  )
			*/
			double num_femur_cont_parallel = 12.0;	/*!< Number of Femur contours involved in contour parallelization */
			double angle;	/*!< parallelization angle of contours */
			size = meta_ent.m_hbm_contours.Left_Thigh.size();	/*!< Size of Left Thigh Contours */
			for (size_t iterContour = size - 1; iterContour>size - 1 - num_femur_cont_parallel + 2; iterContour--){
				if (flexion_angle < -16.67){ // for flexion 75degrees
					angle = -(flexion_angle) / 3.0*(1.0 - (size - 1 + 2 - iterContour) / num_femur_cont_parallel);
				}
				else{
					angle = -(flexion_angle) / 5.0*(1.0 - (size - 1 + 2 - iterContour) / num_femur_cont_parallel);
				}
				vector<NodePtr> plane_temp;
				meta_ent.m_hbm_contours.Left_Thigh.at(iterContour)->get_points_for_plane();
				plane_temp = meta_ent.m_hbm_contours.Left_Thigh.at(iterContour)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
				vectors CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);
				contours_parallel_axis_a = CC;
				contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				meta_ent.m_hbm_contours.Left_Thigh.at(iterContour)->contour_points = rotated_contour;
			}

			/// All contours in final state are saved in final_contour_points member variable of contour class ( Left Thigh  )
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Thigh.at(j)->final_contour_points.push_back(**it);
				}
			}

			/**
			* Step 8
			* Tibia contours parallelization (back rotation) to remove penetrations
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Ankle To Calf  )
			* Tibia contours flexion 
			*/
			size = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.size();	/*!< Size of Left Ankle To Calf Contours */
			for (int iterContour = 0; iterContour<num_femur_cont_parallel - 3; iterContour++){
				angle = flexion_angle / 3.0*(num_femur_cont_parallel - 3 - iterContour) / num_femur_cont_parallel;
				vector<NodePtr> plane_temp;
				meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(iterContour)->get_points_for_plane();
				plane_temp = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(iterContour)->plane_points;
				vectors CC = repo.line_plane_intersect(plane_temp, calf_contours_twist_axis_a, calf_contours_twist_axis_b);
				contours_parallel_axis_a = CC;
				contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(iterContour)->contour_points; 
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;
			}

			/// Tibia contours flexion
			/// All contours in final state are saved in final_contour_points member variable of contour class (Left Ankle To Calf)
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->contour_points;
				cur_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
				meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
				}
			}

			/**
			* Step 8
			* Knee contours parallelization (back rotation) to remove penetrations
			* All five knee contours have different parallelization angles
			*/
			std::vector<NodePtr> cur_contour, rotated_contour;
			Node* raw_ptr = new Node;
			raw_ptr = &meta_ent.m_hbm_contours.Left_Knee_lower[0]->centroid;    /*!< Centroid of First knee contour from femur side */
			NodePtr a1(raw_ptr);
			raw_ptr = &meta_ent.m_hbm_contours.Left_Knee_lower[1]->centroid;    /*!< Centroid of Second knee contour from femur side */
			NodePtr a2(raw_ptr);
//			NodePtr a1 = &meta_ent.m_hbm_contours.Left_Knee_lower[0]->centroid;	/*!< Centroid of First knee contour from femur side */
//			NodePtr a2 = _l_lower[1]->centroid;	/*!< Centroid of Second knee contour from femur side */
			vectors a3 = meta_ent.m_hbm_contours.Left_Knee_lower[2]->centroid;	/*!< Centroid of Third knee contour from femur side */
			vectors a4 = meta_ent.m_hbm_contours.Left_Knee_lower[3]->centroid;	/*!< Centroid of Fourth knee contour from femur side */
			vectors a5 = meta_ent.m_hbm_contours.Left_Knee_lower[4]->centroid;	/*!< Centroid of Fifth knee contour from femur side */

			/// Parallelization of First knee contour from femur side
			NodePtr Knee_C1_axis_a1_transformed(new Node);
			Knee_C1_axis_a1_transformed = repo.perform_rotation(a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
			contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[0]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[0]->contour_points = rotated_contour;

			/// Parallelization of Second knee contour from femur side
			NodePtr Knee_C2_axis_a1_transformed(new Node);
			Knee_C2_axis_a1_transformed = repo.perform_rotation(a2, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
			contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = -(flexion_angle - 8) / 2.0;
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[1]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[1]->contour_points = rotated_contour;

			/// Parallelization of Third knee contour from femur side
			contours_parallel_axis_a = a3;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = flexion_angle / 2.0;
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[2]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[2]->contour_points = rotated_contour;

			/// Parallelization of Fourth knee contour from femur side
			contours_parallel_axis_a = a4;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[3]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[3]->contour_points = rotated_contour;

			/// Parallelization of Fifth knee contour from femur side
			contours_parallel_axis_a = a5;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[4]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[4]->contour_points = rotated_contour;

			/**
			* Step 8
			* Left Knee contours flexion 
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Contours  )
			*/
			size = meta_ent.m_hbm_contours.Left_Knee_lower.size();	/*!< Size of Left Knee Contours */
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
				}
			}

			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
#ifdef VTK_DELAUNAY
			//Process the Node Lists and Compute VTK Based Delaunay
			ProcessDelaunay(false, &meta_ent.m_hbm_contours, all_bones_initial);
			ProcessDelaunay(true, &meta_ent.m_hbm_contours, all_bones_final);
#endif
            contHbm.writeDelaunayInput(tmpPath + "/Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
            contHbm.writeDelaunayInput(tmpPath + "/Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
//			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
//			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();
		}

		void MainRepositioning::LeftKneeFlexionContourCL(double flexion_angle, FEModel& fem, Metadata& meta_ent){
			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
			flexion_angle = 58.328 - flexion_angle;
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size_t;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);

			static vectors patella_flexion_axis_a = femur_flexion_axis_a;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b;

			nid_content = repo.getLandmarks(fem, meta_ent, "thighl_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors thighl_distal(coord[0], coord[1], coord[2]);
			NodePtr thighl_distal_node(new Node);
			thighl_distal_node->setCoord(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "proximal_diaphysis_of_left_tibia");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors tibial_prximal(coord[0], coord[1], coord[2]);
			NodePtr tibial_prximal_node(new Node);
			tibial_prximal_node->setCoord(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "thighl_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors thighl_proximal(coord[0], coord[1], coord[2]);
			double diffx, diffy, diffz;
			NodePtr tangent1(new Node);
			diffx = thighl_distal.a[0] - thighl_proximal.a[0];
			diffy = thighl_distal.a[1] - thighl_proximal.a[1];
			diffz = thighl_distal.a[2] - thighl_proximal.a[2];
			tangent1->setCoord(diffx, diffy, diffz);

			nid_content = repo.getLandmarks(fem, meta_ent, "distal_diaphysis_of_left_tibia");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors tibial_distal(coord[0], coord[1], coord[2]);
			NodePtr tangent2(new Node);
			diffx = tibial_distal.a[0] - tibial_prximal.a[0];
			diffy = tibial_distal.a[0] - tibial_prximal.a[0];
			diffz = tibial_distal.a[0] - tibial_prximal.a[0];
			tangent2->setCoord(diffx, diffy, diffz);

			std::vector<NodePtr> bezier_vector_pts;
			bezier_vector_pts.push_back(thighl_distal_node);
			bezier_vector_pts.push_back(tibial_prximal_node);
			bezier_vector_pts.push_back(tangent1);
			bezier_vector_pts.push_back(tangent2);

			std::ofstream Node_info("Node_info.txt");
			Node_info << thighl_distal_node->getCoordX() << "  " << thighl_distal_node->getCoordY() << "  " << thighl_distal_node->getCoordZ() << endl;
			Node_info << tibial_prximal_node->getCoordX() << "  " << tibial_prximal_node->getCoordY() << "  " << tibial_prximal_node->getCoordZ() << endl;
			Node_info << thighl_proximal.a[0] << "  " << thighl_proximal.a[1] << "  " << thighl_proximal.a[2] << endl;
			Node_info << tibial_distal.a[0] << "  " << tibial_distal.a[1] << "  " << tibial_distal.a[2] << endl;

			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);
			Bezier_pts_mat = repo.Control_pts_bezier(bezier_vector_pts);




			Node_info << endl << "bezier pts" << Bezier_pts_mat << endl;


			/**
			* Step 1 :
			* adityachhabra
			*/


			std::ofstream uparam("tvalue.txt");
			std::ofstream conttest("conttest.txt");



			/**
			* Step 5
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Foot Contours  )
			* Transform (rotate) Foot region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Foot Contours  )
			*/

			std::vector<hbm::Contour*> leftanklecont;
			std::vector<hbm::Contour*> leftfoot;

			leftanklecont = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointcont;
			leftfoot = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			leftanklecont.insert(leftanklecont.end(), leftfoot.begin(), leftfoot.end());
			//			vector1.insert(vector1.end(), vector2.begin(), vector2.end());
			conttest << "left_foot_size" << leftfoot.size();
			size_t = leftanklecont.size();  /*!< Size of Left Foot Contours */

			conttest << endl << leftanklecont.size();
			conttest << endl << leftanklecont.at(0)->contour_points.size();
			for (int i = 0; i < leftanklecont.at(0)->contour_points.size(); i++){
				conttest << endl << leftanklecont.at(0)->contour_points.at(i)->getCoordX() << "  " << leftanklecont.at(0)->contour_points.at(i)->getCoordY() << "  " << leftanklecont.at(0)->contour_points.at(i)->getCoordZ();
			}
			conttest << endl << leftanklecont.at(1)->contour_points.size();
			conttest << endl << leftanklecont.at(2)->contour_points.size();


			std::vector<NodePtr> allpointsini;

			for (int i = 0; i < leftanklecont.size(); i++){
				for (int j = 0; j < leftanklecont.at(i)->contour_points.size(); j++){
					allpointsini.push_back(leftanklecont.at(i)->contour_points.at(j));
				}
			}

			std::ofstream testingcontini("testingcontini.k");
			testingcontini << "*NODE";
			int knum = 0;
			for (int j = 0; j<allpointsini.size(); j++)
			{
				testingcontini << endl << setw(8) << knum++ << setw(16) << allpointsini.at(j)->getCoordX() << setw(16) << allpointsini.at(j)->getCoordY() << setw(16) << allpointsini.at(j)->getCoordZ();
			}
			testingcontini << endl << "*END";

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = leftanklecont.at(j)->contour_points;
				leftanklecont.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					leftanklecont.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					leftanklecont.at(j)->final_contour_points.push_back(**it);
				}
				leftanklecont.at(j)->modified_contour_points = rotated_contour;
			}

			std::vector<NodePtr> allpoints;

			for (int i = 0; i < leftanklecont.size(); i++){
				for (int j = 0; j < leftanklecont.at(i)->contour_points.size(); j++){
					allpoints.push_back(leftanklecont.at(i)->contour_points.at(j));
				}
			}

			std::ofstream testingcont("testingcont.k");
			testingcont << "*NODE";
			knum = 0;
			for (int j = 0; j<allpoints.size(); j++)
			{
				testingcont << endl << setw(8) << knum++ << setw(16) << allpoints.at(j)->getCoordX() << setw(16) << allpoints.at(j)->getCoordY() << setw(16) << allpoints.at(j)->getCoordZ();
			}
			testingcont << endl << "*END";




			std::vector<double> abcd_contplane;
			double tvalue;
			std::ofstream angles_knee("angles_knee.txt");
			/**
			* Step 6
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Thigh Contours  )
			* Transform (rotate) Thigh region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Thigh Contours  )
			*/
			std::vector<hbm::Contour*> thighleft;
			thighleft = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->brcont;
			size_t = thighleft.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = thighleft.at(j)->contour_points;
				thighleft.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					thighleft.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*thighleft.at(j));

				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "femur : " << endl;
				uparam << j << "  " << tvalue << endl;



				/*			vector<NodePtr> plane_temp;
				meta_ent.m_hbm_contours.Left_Thigh.at(j)->get_points_for_plane();
				plane_temp = meta_ent.m_hbm_contours.Left_Thigh.at(j)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
				//	vectors CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);
				//	contours_parallel_axis_a = CC;
				//	contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
				//	vector<NodePtr> cur_contour, rotated_contour;
				//	cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				//	rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);



				if (tvalue >= 0 && tvalue < 1){
					vector<NodePtr> plane_temp;
					thighleft.at(j)->get_points_for_plane();
					plane_temp = thighleft.at(j)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
					vectors CC = repo.line_plane_intersect(plane_temp, thighl_proximal, thighl_distal);
					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
					cur_contour = thighleft.at(j)->contour_points;
					double centx = thighleft.at(j)->centroid.getCoordX();
					double centy = thighleft.at(j)->centroid.getCoordY();
					double centz = thighleft.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
					//					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					angles_knee << "femur:" << j << "   " << tvalue*flexion_angle << endl;
				}

				/*				if (tvalue >= 0 && tvalue < 1){
				rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				}
				*/
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					thighleft.at(j)->final_contour_points.push_back(**it);
				}
				thighleft.at(j)->modified_contour_points = rotated_contour;
			}

			std::ofstream test_abcd("abcd.txt");
			Eigen::Matrix4d bezier_mat;  // N
			bezier_mat << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;


			thighleft.insert(thighleft.end(), leftanklecont.begin(), leftanklecont.end());



			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Knee Lower Contours  )
			* Transform (rotate) Knee Lower region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Lower Contours  )
			*/
			std::vector<hbm::Contour*> kneecont;
			kneecont = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointcont;
			size_t = kneecont.size();		/*!< Size of Left Foot Contours */
			std::cout << "kneecontsize " << size_t;

			std::ofstream finallyj12("finallyj12.k");
			finallyj12 << "*NODE";
			knum = 0;
			for (int k = 0; k < 1; k++){
				for (int j = 0; j < kneecont.at(k)->contour_points.size(); j++){
					//					finallyj << std::endl << current_br->childrenjts.at(index)->jointcont.at(k)->contour_points.at(j)->getCoordX() << "  " << current_br->childrenjts.at(index)->jointcont.at(k)->contour_points.at(j)->getCoordY() << "  " << current_br->childrenjts.at(index)->jointcont.at(k)->contour_points.at(j)->getCoordZ() << std::endl;
					finallyj12 << std::endl << setw(8) << knum++ << setw(16) << kneecont.at(k)->contour_points.at(j)->getCoordX() << setw(16) << kneecont.at(k)->contour_points.at(j)->getCoordY() << setw(16) << kneecont.at(k)->contour_points.at(j)->getCoordZ();
				}
			}
			finallyj12 << std::endl << "*END";

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = kneecont.at(j)->contour_points;
				kneecont.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					kneecont.at(j)->initial_contour_points.push_back(**it);
				}
				std::cout << std::endl << "ini size pts" << cur_contour.size();
				abcd_contplane = repo.getAbcdOfContourPlane(*kneecont.at(j));
				std::cout << std::endl << "abcd" << abcd_contplane.at(0);
				test_abcd << "abcd_contplane0" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "Knee : " << endl;
				uparam << j << "  " << tvalue << endl;
				if (tvalue >= 0 && tvalue < 1){
					Node cent = kneecont.at(j)->centroid_calculation();
					double centx = cent.getCoordX();
					double centy = cent.getCoordY();
					double centz = cent.getCoordZ();
					angles_knee << centx << "  " << centy << "  " << centz << std::endl;
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;

					if (j < 2){
						Eigen::MatrixXd tvaluemat(1, 4);
						tvaluemat << tvalue*tvalue*tvalue, tvalue*tvalue, tvalue, 1;
						pointx = tvaluemat*bezier_mat*Bezier_pts_mat;
						double ax = pointx(0, 0);
						double ay = pointx(0, 1);
						double az = pointx(0, 2);
						vectors CC(ax, ay, az);
						contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
						cur_contour = kneecont.at(j)->contour_points;
						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						angles_knee << "knee_upper:" << j << "   " << tvalue*flexion_angle << endl;

					}
					else{

						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
						double angle_corr = flexion_angle - tvalue*flexion_angle;
						rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
						angles_knee << "knee_lower:" << j << "   " << tvalue*flexion_angle << endl;

					}
				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					kneecont.at(j)->final_contour_points.push_back(**it);
				}
				kneecont.at(j)->modified_contour_points = rotated_contour;
			}

			kneecont.insert(kneecont.end(), thighleft.begin(), thighleft.end());








			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Ankle To Calf Contours  )
			* Transform (rotate) Ankle To Calf region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Ankle To Calf Contours  )
			*/
			std::vector<hbm::Contour*> ankletocalf;
			ankletocalf = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			size_t = ankletocalf.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankletocalf.at(j)->contour_points;
				ankletocalf.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankletocalf.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*ankletocalf.at(j));
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "aNKLE_TO_CALF : " << endl;
				uparam << j << "  " << tvalue << endl;
				if (tvalue > 0 && tvalue < 1){
					Node cent = ankletocalf.at(j)->centroid_calculation();
					double centx = cent.getCoordX();
					double centy = cent.getCoordY();
					double centz = cent.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;

					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					double angle_corr = flexion_angle - tvalue*flexion_angle;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
					//					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					angles_knee << "tibia:" << j << "   " << tvalue*flexion_angle << endl;

				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankletocalf.at(j)->final_contour_points.push_back(**it);
				}
				ankletocalf.at(j)->modified_contour_points = rotated_contour;
			}

			ankletocalf.insert(ankletocalf.end(), kneecont.begin(), kneecont.end());



			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
			repo.write_delaunay_input_file_contourCL("Left_knee_contour.k", true, false, ankletocalf, all_bones_initial);
			repo.write_delaunay_input_file_contourCL("Left_knee_contour_final_run.k", true, true, ankletocalf, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();
		}


		void MainRepositioning::srrfootLeft_Leg_Repositioning(double flexion_angle, FEModel& fem, Metadata& meta_ent){

			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
			flexion_angle = 58.328 - flexion_angle;
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */

			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_b(coord[0], coord[1], coord[2]);

			static vectors patella_flexion_axis_a = femur_flexion_axis_a;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b;


			/**
			* Step 5
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Foot Contours  )
			* Transform (rotate) Foot region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Foot Contours  )
			*/
			size = meta_ent.m_hbm_contours.Left_Foot.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Foot.at(j)->contour_points;
				meta_ent.m_hbm_contours.Left_Foot.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Foot.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Foot.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.Left_Foot.at(j)->modified_contour_points = rotated_contour;
			}


			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
#ifdef VTK_DELAUNAY
			//Process the Node Lists and Compute VTK Based Delaunay
			ProcessDelaunay(false, &meta_ent.m_hbm_contours, all_bones_initial);
			ProcessDelaunay(true, &meta_ent.m_hbm_contours, all_bones_final);
#endif
			contHbm.writeDelaunayInput("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			contHbm.writeDelaunayInput("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			//			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			//			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();
		}

		void MainRepositioning::srrankle2calfLeft_Leg_Repositioning(double flexion_angle, FEModel& fem, Metadata& meta_ent){

			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
			flexion_angle = 58.328 - flexion_angle;
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */

			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_b(coord[0], coord[1], coord[2]);

			static vectors patella_flexion_axis_a = femur_flexion_axis_a;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b;




			/**
			* Step 1
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Ankle_to_Calf Region )
			*/
			size = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.size();		/*!< Size of Ankle to Calf Contours */
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
				}
			}

			/**
			* Step 8
			* Tibia contours parallelization (back rotation) to remove penetrations
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Ankle To Calf  )
			* Tibia contours flexion
			*/
			double num_femur_cont_parallel = 12.0;	/*!< Number of Femur contours involved in contour parallelization */
			size = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.size();	/*!< Size of Left Ankle To Calf Contours */
			for (int iterContour = 0; iterContour<num_femur_cont_parallel - 3; iterContour++){
				double angle = flexion_angle / 3.0*(num_femur_cont_parallel - 3 - iterContour) / num_femur_cont_parallel;
				vector<NodePtr> plane_temp;
				meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(iterContour)->get_points_for_plane();
				plane_temp = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(iterContour)->plane_points;
				vectors CC = repo.line_plane_intersect(plane_temp, calf_contours_twist_axis_a, calf_contours_twist_axis_b);
				contours_parallel_axis_a = CC;
				contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(iterContour)->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;
			}

			/// Tibia contours flexion
			/// All contours in final state are saved in final_contour_points member variable of contour class (Left Ankle To Calf)
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->contour_points;
				cur_contour = repo.rotate_points(cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
				meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
				}
			}

			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
#ifdef VTK_DELAUNAY
			//Process the Node Lists and Compute VTK Based Delaunay
			ProcessDelaunay(false, &meta_ent.m_hbm_contours, all_bones_initial);
			ProcessDelaunay(true, &meta_ent.m_hbm_contours, all_bones_final);
#endif
			contHbm.writeDelaunayInput("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			contHbm.writeDelaunayInput("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			//			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			//			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();
		}

		void MainRepositioning::srrkneeLeft_Leg_Repositioning(double flexion_angle, FEModel& fem, Metadata& meta_ent){

			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
			flexion_angle = 58.328 - flexion_angle;
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */

			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_b(coord[0], coord[1], coord[2]);

			static vectors patella_flexion_axis_a = femur_flexion_axis_a;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b;


			double num_femur_cont_parallel = 12.0;	/*!< Number of Femur contours involved in contour parallelization */
			double angle;	/*!< parallelization angle of contours */




			/**
			* Step 3
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Knee region - first two from femur side )
			* Transform (rotate) knee region contour (first two from femur side)
			*/
			size = meta_ent.m_hbm_contours.Left_Knee_lower.size();		/*!< Size of Thigh Contours */
			for (int j = 0; j<2; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);
				}
				cur_contour = repo.rotate_points(cur_contour, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b); /*!< Transform (rotate) knee region contour (first two from femur side) by -flexion angle */
			}

			/**
			* Step 4
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Knee region - Last three  )
			*/
			for (int j = 2; j < size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);
				}
			}


			/**
			* Step 8
			* Knee contours parallelization (back rotation) to remove penetrations
			* All five knee contours have different parallelization angles
			*/
			std::vector<NodePtr> cur_contour, rotated_contour;
			Node* raw_ptr = new Node;
			raw_ptr = &meta_ent.m_hbm_contours.Left_Knee_lower[0]->centroid;    /*!< Centroid of First knee contour from femur side */
			NodePtr a1(raw_ptr);
			raw_ptr = &meta_ent.m_hbm_contours.Left_Knee_lower[1]->centroid;    /*!< Centroid of Second knee contour from femur side */
			NodePtr a2(raw_ptr);
			//			NodePtr a1 = &meta_ent.m_hbm_contours.Left_Knee_lower[0]->centroid;	/*!< Centroid of First knee contour from femur side */
			//			NodePtr a2 = &meta_ent.m_hbm_contours.Left_Knee_lower[1]->centroid;	/*!< Centroid of Second knee contour from femur side */
			vectors a3 = meta_ent.m_hbm_contours.Left_Knee_lower[2]->centroid;	/*!< Centroid of Third knee contour from femur side */
			vectors a4 = meta_ent.m_hbm_contours.Left_Knee_lower[3]->centroid;	/*!< Centroid of Fourth knee contour from femur side */
			vectors a5 = meta_ent.m_hbm_contours.Left_Knee_lower[4]->centroid;	/*!< Centroid of Fifth knee contour from femur side */

			/// Parallelization of First knee contour from femur side
			NodePtr Knee_C1_axis_a1_transformed(new Node);
			Knee_C1_axis_a1_transformed = repo.perform_rotation(a1, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
			contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = -(flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[0]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[0]->contour_points = rotated_contour;

			/// Parallelization of Second knee contour from femur side
			NodePtr Knee_C2_axis_a1_transformed(new Node);
			Knee_C2_axis_a1_transformed = repo.perform_rotation(a2, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
			contours_parallel_axis_a = Knee_C2_axis_a1_transformed;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = -(flexion_angle - 8) / 2.0;
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[1]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[1]->contour_points = rotated_contour;

			/// Parallelization of Third knee contour from femur side
			contours_parallel_axis_a = a3;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = flexion_angle / 2.0;
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[2]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[2]->contour_points = rotated_contour;

			/// Parallelization of Fourth knee contour from femur side
			contours_parallel_axis_a = a4;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = flexion_angle / 2.0*(1.0 - 1.0 / num_femur_cont_parallel);
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[3]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[3]->contour_points = rotated_contour;

			/// Parallelization of Fifth knee contour from femur side
			contours_parallel_axis_a = a5;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b - femur_flexion_axis_a;
			angle = flexion_angle / 2.0*(1.0 - 3.0 / num_femur_cont_parallel);
			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower[4]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			meta_ent.m_hbm_contours.Left_Knee_lower[4]->contour_points = rotated_contour;

			/**
			* Step 8
			* Left Knee contours flexion
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Contours  )
			*/
			size = meta_ent.m_hbm_contours.Left_Knee_lower.size();	/*!< Size of Left Knee Contours */
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
				}
			}
			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
#ifdef VTK_DELAUNAY
			//Process the Node Lists and Compute VTK Based Delaunay
			ProcessDelaunay(false, &meta_ent.m_hbm_contours, all_bones_initial);
			ProcessDelaunay(true, &meta_ent.m_hbm_contours, all_bones_final);
#endif
			contHbm.writeDelaunayInput("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			contHbm.writeDelaunayInput("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			//			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			//			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();
		}


		void MainRepositioning::srrrLeft_Leg_Repositioning(double flexion_angle, FEModel& fem, Metadata& meta_ent){

			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
			flexion_angle = 58.328 - flexion_angle;
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */

			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_b(coord[0], coord[1], coord[2]);

			static vectors patella_flexion_axis_a = femur_flexion_axis_a;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b;

			/**
			* Step 2
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Thigh Region )
			*/
			size = meta_ent.m_hbm_contours.Left_Thigh.size();		/*!< Size of Thigh Contours */
			for (int j = 0; j<size; j++){
				std::vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Thigh.at(j)->initial_contour_points.push_back(**it);
				}
			}


			/// New Femur Anatomical Axis
			vectors new_femur_anatomical_axis_a;
			vectors new_femur_anatomical_axis_b;

			/// Contour Flexion Axis
			vectors contours_flexion_axis_a;
			vectors contours_flexion_axis_b;

			/// Thigh Contour Twist Axis
			vectors thigh_contours_twist_axis_a;
			vectors thigh_contours_twist_axis_b;

			/**
			* Step 6
			* New Femur Anatomical axis defined here
			*/
			double s, f, h;
			NodePtr tempp(new Node);
			/// Node a
			s = femur_anatomical_axis_a.a[0];
			f = femur_anatomical_axis_a.a[1];
			h = femur_anatomical_axis_a.a[2];
			tempp->setCoord(s, f, h);
			tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
			tempp = repo.perform_rotation(tempp,
				repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
				femur_twist_axis_a, femur_twist_axis_b);
			new_femur_anatomical_axis_a = vectors(tempp);
			/// Node b
			s = femur_anatomical_axis_b.a[0];
			f = femur_anatomical_axis_b.a[1];
			h = femur_anatomical_axis_b.a[2];
			tempp->setCoord(s, f, h);
			tempp = repo.perform_rotation(tempp, -flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
			tempp = repo.perform_rotation(tempp,
				repo.lagrangeInterpolatingPolynomial(interp_flexion_twist[0], interp_flexion_twist[1], interp_flexion_twist_SIZE, flexion_angle),
				femur_twist_axis_a, femur_twist_axis_b);
			new_femur_anatomical_axis_b = vectors(tempp);

			/**
			* Step 7
			* Femur contours parallelization (back rotation) to remove penetrations
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Thigh  )
			*/
			double num_femur_cont_parallel = 12.0;	/*!< Number of Femur contours involved in contour parallelization */
			double angle;	/*!< parallelization angle of contours */
			size = meta_ent.m_hbm_contours.Left_Thigh.size();	/*!< Size of Left Thigh Contours */
			for (size_t iterContour = size - 1; iterContour>size - 1 - num_femur_cont_parallel + 2; iterContour--){
				if (flexion_angle < -16.67){ // for flexion 75degrees
					angle = -(flexion_angle) / 3.0*(1.0 - (size - 1 + 2 - iterContour) / num_femur_cont_parallel);
				}
				else{
					angle = -(flexion_angle) / 5.0*(1.0 - (size - 1 + 2 - iterContour) / num_femur_cont_parallel);
				}
				vector<NodePtr> plane_temp;
				meta_ent.m_hbm_contours.Left_Thigh.at(iterContour)->get_points_for_plane();
				plane_temp = meta_ent.m_hbm_contours.Left_Thigh.at(iterContour)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
				vectors CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);
				contours_parallel_axis_a = CC;
				contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				meta_ent.m_hbm_contours.Left_Thigh.at(iterContour)->contour_points = rotated_contour;
			}

			/// All contours in final state are saved in final_contour_points member variable of contour class ( Left Thigh  )
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Thigh.at(j)->final_contour_points.push_back(**it);
				}
			}



			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
#ifdef VTK_DELAUNAY
			//Process the Node Lists and Compute VTK Based Delaunay
			ProcessDelaunay(false, &meta_ent.m_hbm_contours, all_bones_initial);
			ProcessDelaunay(true, &meta_ent.m_hbm_contours, all_bones_final);
#endif
			contHbm.writeDelaunayInput("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			contHbm.writeDelaunayInput("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			//			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			//			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();
		}














		void MainRepositioning::Left_Knee_Spline_Repositioning(double flexion_angle, FEModel& fem, Metadata& meta_ent){

			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
			flexion_angle = 58.328 - flexion_angle;
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			Id id;
			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size_t;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);

			
			double diffx, diffy, diffz;

			
			///
			/// femur_anatomical_axis : b-knee , a-hip
			///


			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_b_left");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_b(coord[0], coord[1], coord[2]);

			NodePtr femur_anatomical_axis_b_left(new Node);
			id = femur_anatomical_axis_b_left->getId(); //piper id attributed to the new node
			femur_anatomical_axis_b_left->setCoord(femur_anatomical_axis_b.a[0], femur_anatomical_axis_b.a[1], femur_anatomical_axis_b.a[2]);


			nid_content = repo.getLandmarks(fem, meta_ent, "femur_anatomical_axis_a_left");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a(coord[0], coord[1], coord[2]);


			diffx = femur_anatomical_axis_b.a[0] - femur_anatomical_axis_a.a[0];
			diffx = femur_anatomical_axis_b.a[1] - femur_anatomical_axis_a.a[1];
			diffx = femur_anatomical_axis_b.a[2] - femur_anatomical_axis_a.a[2];


			NodePtr femur_anatomical_axis_a_left(new Node);
			id = femur_anatomical_axis_a_left->getId(); //piper id attributed to the new node
			femur_anatomical_axis_a_left->setCoord(diffx, diffy, diffz);
			std::cout << "femur_anatom" << femur_anatomical_axis_a_left->getCoordX() << std::endl;

			
			
			///
			/// tibia_anatomical_axis : b-knee , a-foot
			///

			nid_content = repo.getLandmarks(fem, meta_ent, "tibia_anatomical_axis_a_left");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors tibia_anatomical_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "tibia_anatomical_axis_b_left");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors tibia_anatomical_axis_b(coord[0], coord[1], coord[2]);


			diffx = tibia_anatomical_axis_a.a[0] - tibia_anatomical_axis_b.a[0];
			diffx = tibia_anatomical_axis_a.a[1] - tibia_anatomical_axis_b.a[1];
			diffx = tibia_anatomical_axis_a.a[2] - tibia_anatomical_axis_b.a[2];

			tibia_anatomical_axis_b.a[0] = tibia_anatomical_axis_b.a[0] + diffx / 4;
			tibia_anatomical_axis_b.a[1] = tibia_anatomical_axis_b.a[1] + diffy / 4;
			tibia_anatomical_axis_b.a[2] = tibia_anatomical_axis_b.a[2] + diffz / 4;

			NodePtr tibia_anatomical_axis_b_left(new Node);
			id = tibia_anatomical_axis_b_left->getId(); //piper id attributed to the new node
			tibia_anatomical_axis_b_left->setCoord(tibia_anatomical_axis_b.a[0], tibia_anatomical_axis_b.a[1], tibia_anatomical_axis_b.a[2]);

			NodePtr tibia_anatomical_axis_a_left(new Node);
			id = tibia_anatomical_axis_a_left->getId(); //piper id attributed to the new node
			tibia_anatomical_axis_a_left->setCoord(diffx, diffy, diffz);

			static vectors patella_flexion_axis_a = femur_flexion_axis_a;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b;



			std::vector<NodePtr> bezier_vector_pts;
			bezier_vector_pts.push_back(femur_anatomical_axis_b_left);
			bezier_vector_pts.push_back(tibia_anatomical_axis_b_left);
			bezier_vector_pts.push_back(femur_anatomical_axis_a_left);
			bezier_vector_pts.push_back(tibia_anatomical_axis_a_left);

			std::ofstream Node_info("Node_info.txt");
			Node_info << femur_anatomical_axis_b_left->getCoordX() << "  " << femur_anatomical_axis_b_left->getCoordY() << "  " << femur_anatomical_axis_b_left->getCoordZ() << endl;
			Node_info << tibia_anatomical_axis_b_left->getCoordX() << "  " << tibia_anatomical_axis_b_left->getCoordY() << "  " << tibia_anatomical_axis_b_left->getCoordZ() << endl;
			Node_info << femur_anatomical_axis_a_left->getCoordX() << "  " << femur_anatomical_axis_a_left->getCoordY() << "  " << femur_anatomical_axis_a_left->getCoordZ() << endl;
			Node_info << tibia_anatomical_axis_a_left->getCoordX() << "  " << tibia_anatomical_axis_a_left->getCoordY() << "  " << tibia_anatomical_axis_a_left->getCoordZ() << endl;

			Eigen::MatrixXd Bezier_pts_mat(4,3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);
			Bezier_pts_mat = repo.Control_pts_bezier(bezier_vector_pts);

		
	

			Node_info << endl << "bezier pts" << Bezier_pts_mat << endl;
			

			/**
			* Step 1 :
			* adityachhabra
			*/


			std::ofstream uparam("tvalue.txt");




			/**
			* Step 5
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Foot Contours  )
			* Transform (rotate) Foot region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Foot Contours  )
			*/
			size_t = meta_ent.m_hbm_contours.Left_Foot.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Foot.at(j)->contour_points;
				meta_ent.m_hbm_contours.Left_Foot.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Foot.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Foot.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.Left_Foot.at(j)->modified_contour_points = rotated_contour;
			}

			std::vector<double> abcd_contplane;
			double tvalue;
			std::ofstream angles_knee("angles_knee.txt");
			/**
			* Step 6
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Thigh Contours  )
			* Transform (rotate) Thigh region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Thigh Contours  )
			*/
			size_t = meta_ent.m_hbm_contours.Left_Thigh.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;
				meta_ent.m_hbm_contours.Left_Thigh.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Thigh.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.Left_Thigh.at(j));

				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "femur : " << endl;
				uparam << j << "  " << tvalue << endl;



	/*			vector<NodePtr> plane_temp;
				meta_ent.m_hbm_contours.Left_Thigh.at(j)->get_points_for_plane();
				plane_temp = meta_ent.m_hbm_contours.Left_Thigh.at(j)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
			//	vectors CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);
			//	contours_parallel_axis_a = CC;
			//	contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
			//	vector<NodePtr> cur_contour, rotated_contour;
			//	cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
			//	rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				


				if (tvalue >= 0 && tvalue < 1){
					vector<NodePtr> plane_temp;
					meta_ent.m_hbm_contours.Left_Thigh.at(j)->get_points_for_plane();
					plane_temp = meta_ent.m_hbm_contours.Left_Thigh.at(j)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
					vectors CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);
					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
					cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;
					double centx = meta_ent.m_hbm_contours.Left_Thigh.at(j)->centroid.getCoordX();
					double centy = meta_ent.m_hbm_contours.Left_Thigh.at(j)->centroid.getCoordY();
					double centz = meta_ent.m_hbm_contours.Left_Thigh.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
//					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					angles_knee << "femur:" << j << "   " << tvalue*flexion_angle << endl;
				}

/*				if (tvalue >= 0 && tvalue < 1){
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				}
				*/
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Thigh.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.Left_Thigh.at(j)->modified_contour_points = rotated_contour;
			}

			std::ofstream test_abcd("abcd.txt");
			Eigen::Matrix4d bezier_mat;  // N
			bezier_mat << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;

			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Knee Lower Contours  )
			* Transform (rotate) Knee Lower region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Lower Contours  )
			*/
			size_t = meta_ent.m_hbm_contours.Left_Knee_lower.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;
				meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.Left_Knee_lower.at(j));
				test_abcd << "abcd_contplane0" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "Knee : " << endl;
				uparam << j << "  " << tvalue << endl;
				if (tvalue >= 0 && tvalue < 1){
					double centx = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->centroid.getCoordX();
					double centy = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->centroid.getCoordY();
					double centz = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;

					if (j < 2){
						Eigen::MatrixXd tvaluemat(1, 4);
						tvaluemat << tvalue*tvalue*tvalue, tvalue*tvalue, tvalue, 1;
						pointx = tvaluemat*bezier_mat*Bezier_pts_mat;
						double ax = pointx(0, 0);
						double ay = pointx(0, 1);
						double az = pointx(0, 2);
						vectors CC(ax, ay, az);
						contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
						cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;
						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						angles_knee << "knee_upper:" << j << "   " << tvalue*flexion_angle << endl;

					}
					else{

						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
						double angle_corr = flexion_angle - tvalue*flexion_angle;
						rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
						angles_knee << "knee_lower:" << j << "   " << tvalue*flexion_angle << endl;

					}
				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->modified_contour_points = rotated_contour;
			}


			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Ankle To Calf Contours  )
			* Transform (rotate) Ankle To Calf region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Ankle To Calf Contours  )
			*/
			size_t = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->contour_points;
				meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j));
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "aNKLE_TO_CALF : " << endl;
				uparam << j << "  " << tvalue << endl;
				if (tvalue > 0 && tvalue < 1){
					double centx = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->centroid.getCoordX();
					double centy = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->centroid.getCoordY();
					double centz = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;

					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					double angle_corr = flexion_angle - tvalue*flexion_angle;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
//					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					angles_knee << "tibia:" << j << "   " << tvalue*flexion_angle << endl;

				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->modified_contour_points = rotated_contour;
			}



			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();
		}


		void MainRepositioning::LumbarMotion(double angle, vector<NodePtr>* cstore, vector<vector<NodePtr> >* all_set, FEModel &fem1, FEModel const &fem, Metadata& meta_ent, string tmpPath)
		{
			std::cout << "Lumbar motion starts" << std::endl;
			// algo: rotate L1-L5 by cubic spline reppositioning and put back T1-T12 as rigid motion, same as L1
			VId L1ID, L2ID, L3ID, L4ID, L5ID, T1ID, T2ID, T3ID, T4ID, T5ID, T6ID, T7ID, T8ID, T9ID, T10ID, T11ID, T12ID;
			meta_ent.entity("First_lumbar_vertebra").getEntityNodesIds(fem1, L1ID);
			meta_ent.entity("Second_lumbar_vertebra").getEntityNodesIds(fem1, L2ID);
			meta_ent.entity("Third_lumbar_vertebra").getEntityNodesIds(fem1, L3ID);
			meta_ent.entity("Fourth_lumbar_vertebra").getEntityNodesIds(fem1, L4ID);
			meta_ent.entity("Fifth_lumbar_vertebra").getEntityNodesIds(fem1, L5ID);

			std::cout << "Lumbar Done" << std::endl;

			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem1, T1ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Second_thoracic_vertebra").getEntityNodesIds(fem1, T2ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Third_thoracic_vertebra").getEntityNodesIds(fem1, T3ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Fourth_thoracic_vertebra").getEntityNodesIds(fem1, T4ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Fifth_thoracic_vertebra").getEntityNodesIds(fem1, T5ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Sixth_thoracic_vertebra").getEntityNodesIds(fem1, T6ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Seventh_thoracic_vertebra").getEntityNodesIds(fem1, T7ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Eighth_thoracic_vertebra").getEntityNodesIds(fem1, T8ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Ninth_thoracic_vertebra").getEntityNodesIds(fem1, T9ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Tenth_thoracic_vertebra").getEntityNodesIds(fem1, T10ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Eleventh_thoracic_vertebra").getEntityNodesIds(fem1, T11ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Twelfth_thoracic_vertebra").getEntityNodesIds(fem1, T12ID);
			std::ofstream ad("ad.k");

			std::cout << "T12 SIZE" << std::endl;

			Coord flexiona, flexionb;
			flexiona = meta_ent.landmark("Left_point_of_the_inferior_plate_of_L5").position(fem);
			flexionb = meta_ent.landmark("Right_point_of_the_inferior_plate_of_L5").position(fem);

			vector<Node> initial, finale;
			vectors flexveca(flexiona[0], flexiona[1], flexiona[2]);
			vectors flexvecb(flexionb[0], flexionb[1], flexionb[2]);

			
			vector<NodePtr> L1;
			vector<NodePtr> L2;
			vector<NodePtr> L3;
			vector<NodePtr> L4;
			vector<NodePtr> L5;

			vector<NodePtr> T1;
			vector<NodePtr> T2;
			vector<NodePtr> T3;
			vector<NodePtr> T4;
			vector<NodePtr> T5;
			vector<NodePtr> T6;
			vector<NodePtr> T7;
			vector<NodePtr> T8;
			vector<NodePtr> T9;
			vector<NodePtr> T10;
			vector<NodePtr> T11;
			vector<NodePtr> T12;
			//vector<vector<NodePtr>> all_set;
			for (auto it = T1ID.begin(); it != T1ID.end(); it++){
				T1.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T1);
			cstore->push_back(cent(T1));
			for (auto it = T2ID.begin(); it != T2ID.end(); it++){
				T2.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T2);
			cstore->push_back(cent(T2));
			for (auto it = T3ID.begin(); it != T3ID.end(); it++){
				T3.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T3);
			cstore->push_back(cent(T3));
			for (auto it = T4ID.begin(); it != T4ID.end(); it++){
				T4.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T4);
			cstore->push_back(cent(T4));
			for (auto it = T5ID.begin(); it != T5ID.end(); it++){
				T5.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T5);
			cstore->push_back(cent(T5));
			for (auto it = T6ID.begin(); it != T6ID.end(); it++){
				T6.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T6);
			cstore->push_back(cent(T6));
			for (auto it = T7ID.begin(); it != T7ID.end(); it++){
				T7.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T7);
			cstore->push_back(cent(T7));
			for (auto it = T8ID.begin(); it != T8ID.end(); it++){
				T8.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T8);
			cstore->push_back(cent(T8));
			for (auto it = T9ID.begin(); it != T9ID.end(); it++){
				T9.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T9);
			cstore->push_back(cent(T9));
			for (auto it = T10ID.begin(); it != T10ID.end(); it++){
				T10.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T10);
			cstore->push_back(cent(T10));
			for (auto it = T11ID.begin(); it != T11ID.end(); it++){
				T11.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T11);
			cstore->push_back(cent(T11));
			for (auto it = T12ID.begin(); it != T12ID.end(); it++){
				T12.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T12);
			cstore->push_back(cent(T12));

			for (auto it = L1ID.begin(); it != L1ID.end(); it++){
				L1.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L1);
			cstore->push_back(cent(L1));
			for (auto it = L2ID.begin(); it != L2ID.end(); it++){
				L2.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L2);
			cstore->push_back(cent(L2));
			for (auto it = L3ID.begin(); it != L3ID.end(); it++){
				L3.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L3);
			cstore->push_back(cent(L3));
			for (auto it = L4ID.begin(); it != L4ID.end(); it++){
				L4.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L4);
			cstore->push_back(cent(L4));
			for (auto it = L5ID.begin(); it != L5ID.end(); it++){
				L5.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L5);
			cstore->push_back(cent(L5));
			
			for (int i = 0; i < all_set->size(); i++)
			{
				std::cout << i << "  " << cent(all_set->at(i))->getCoordX() << "  " << cent(all_set->at(i))->getCoordY() << "  " << cent(all_set->at(i))->getCoordZ() << std::endl;
			}
			std::cout << "cstore L5" << cstore->size() << std::endl;

			for (int i = 0; i < all_set->size();i++)
			for (int j = 0; j < all_set->at(i).size(); j++)
				initial.push_back(*(all_set->at(i)[j]));

			// loading data points complete

			// beging l1-l5 mapping
			std::vector<hbm::Coord> T1T4T9T12;
			T1T4T9T12.resize(4);
			T1T4T9T12.at(0)[0] = repo.Centroid(T1)[0];
			T1T4T9T12.at(0)[1] = repo.Centroid(T1)[1];
			T1T4T9T12.at(0)[2] = repo.Centroid(T1)[2];

			T1T4T9T12.at(1)[0] = repo.Centroid(T4)[0];
			T1T4T9T12.at(1)[1] = repo.Centroid(T4)[1];
			T1T4T9T12.at(1)[2] = repo.Centroid(T4)[2];

			
			T1T4T9T12.at(2)[0] = repo.Centroid(T12)[0];
			T1T4T9T12.at(2)[1] = repo.Centroid(T12)[1];
			T1T4T9T12.at(2)[2] = repo.Centroid(T12)[2];

			T1T4T9T12.at(3)[0] = repo.Centroid(L5)[0];
			T1T4T9T12.at(3)[1] = repo.Centroid(L5)[1];
			T1T4T9T12.at(3)[2] = repo.Centroid(L5)[2];

			
			
			double rot_angle = -50;
			Eigen::MatrixXd controlPts = repo.getBezierControlPointsnoTangent(T1T4T9T12);
			std::cout << "CPS " << controlPts(0, 0) << "  " << controlPts(0, 1) << "  " << controlPts(0, 2) << endl;
			std::cout << "CPS " << controlPts(1, 0) << "  " << controlPts(1, 1) << "  " << controlPts(1, 2) << endl;
			std::cout << "CPS " << controlPts(2, 0) << "  " << controlPts(2, 1) << "  " << controlPts(2, 2) << endl;
			std::cout << "CPS " << controlPts(3, 0) << "  " << controlPts(3, 1) << "  " << controlPts(3, 2) << endl;


			NodePtr n0(new Node);
			n0->setCoord(controlPts(0, 0), controlPts(0, 1), controlPts(0, 2));

			NodePtr n1(new Node);
			n1->setCoord(controlPts(1, 0), controlPts(1, 1), controlPts(1, 2));

			NodePtr n2(new Node);
			n2->setCoord(controlPts(2, 0), controlPts(2, 1), controlPts(2, 2));

			NodePtr n3(new Node);
			n3->setCoord(controlPts(3, 0), controlPts(3, 1), controlPts(3, 2));

			NodePtr nT1(new Node);
			nT1->setCoord(cent(T1)->getCoordX(), cent(T1)->getCoordY(), cent(T1)->getCoordZ());
			NodePtr nL5(new Node);
			nL5->setCoord(cent(L5)->getCoordX(), cent(L5)->getCoordY(), cent(L5)->getCoordZ());

			std::cout << "n0" << n0->getCoordX() << "  " << n0->getCoordY() << "  " << n0->getCoordZ() << "\n";
			std::cout << "ctrl pts" << controlPts << std::endl;

			std::ofstream inicoord("inicoord.k");

			int knum = 0;
			inicoord << "*NODE";
			for (int j = 0; j<all_set->size(); j++)
				{
				for (int i = 0; i < all_set->at(j).size(); i++){
					inicoord << endl << setw(8) << knum++ << setw(16) << all_set->at(j).at(i)->getCoordX() << setw(16) << all_set->at(j).at(i)->getCoordY() << setw(16) << all_set->at(j).at(i)->getCoordZ();
					//inicoord << all_set->at(j)[i]->getId() << endl;
				}
				}
			inicoord << std::endl << "*END";
			double maxiC = 1e6;
			std::cout << "Start t val step\n";
			for (int i = 12; i >=12; i--)
			{

				double t_val = 0;
				NodePtr minDis(new Node);

				//NodePtr orgVertb(new Node);
				//orgVertb->setCoord(cent(all_set[i])->getCoordX(), cent(all_set[i])->getCoordY(), cent(all_set[i])->getCoordZ());
				
				minDis->setCoord(maxiC, maxiC, maxiC);
				vectors minDisV = vectors(minDis);

				while (t_val <= 1)
				{

					double tx = pow(t_val, 3)*n0->getCoordX() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordX() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordX() +
						pow(1 - t_val, 3)*n3->getCoordX();
					double ty = pow(t_val, 3)*n0->getCoordY() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordY() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordY() +
						pow(1 - t_val, 3)*n3->getCoordY();
					double tz = pow(t_val, 3)*n0->getCoordZ() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordZ() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordZ() +
						pow(1 - t_val, 3)*n3->getCoordZ();
					if (abs(minDisV.operator-(vectors(cent(all_set->at(i)))).a[2]) > abs(vectors(tx, ty, tz).operator-(vectors(cent(all_set->at(i)))).a[2]))
					{
						minDisV.a[0] = tx;
						minDisV.a[1] = ty;
						minDisV.a[2] = tz;
						maxiC = t_val;
						
					}
					t_val += 0.001;

				}
			}
			std::cout << maxiC<<" End t val step\n";
			NodePtr nn0(new Node);
			double nx, ny, nz;
			nx = n0->getCoordX();
			ny = n0->getCoordY();
			nz = n0->getCoordZ();
			nn0->setCoord(nx, ny, nz);
			NodePtr nn1(new Node);
			nx = n1->getCoordX();
			ny = n1->getCoordY();
			nz = n1->getCoordZ();
			nn1->setCoord(nx, ny, nz);
			NodePtr nn2(new Node);
			nx = n2->getCoordX();
			ny = n2->getCoordY();
			nz = n2->getCoordZ();
			nn2->setCoord(nx, ny, nz);
			

			nn0 = repo.perform_rotation(nn0, rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
				//	repo.perform_rotation(nn0, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, ; , 0)))->getCoordY(),
				//	repo.perform_rotation(nn0, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordZ());
			nn1 = repo.perform_rotation(nn1, rot_angle*2/3, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
			//	repo.perform_rotation(nn1, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordY(),
			//	repo.perform_rotation(nn1, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordZ());
			nn2 = repo.perform_rotation(nn2, rot_angle/3, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
			//	repo.perform_rotation(nn2, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordY(),
			//	repo.perform_rotation(nn2, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordZ());
			std::cout << "Rotation step done\n";
			std::cout << "Rotated " << nn0->getCoordX() << "  " << nn0->getCoordY() << "  " << nn0->getCoordZ() << " \n";
			std::cout << "Rotated " << nn1->getCoordX() << "  " << nn1->getCoordY() << "  " << nn1->getCoordZ() << " \n";
			std::cout << "Rotated " << nn2->getCoordX() << "  " << nn2->getCoordY() << "  " << nn2->getCoordZ() << " \n";
			std::cout << "Rotated " << n3->getCoordX() << "  " << n3->getCoordY() << "  " << n3->getCoordZ() << " \n";
			std::ofstream testnode("testnode.txt");
			double last_maxi = 0;
			for (int i = all_set->size()-1; i >=0 ; i--)
			{
				
				double t_val = 0;
				NodePtr minDis(new Node);

				//NodePtr orgVertb(new Node);
				//orgVertb->setCoord(cent(all_set[i])->getCoordX(), cent(all_set[i])->getCoordY(), cent(all_set[i])->getCoordZ());
				double maxi = 1e6;
				//if (i <= all_set->size() - 6)
				//	maxi = last_maxi;
				minDis->setCoord(maxi, maxi, maxi);
				vectors minDisV = vectors(maxi,maxi,maxi);

				while (t_val <= 1 )
				{
					
					double tx = pow( t_val, 3)*n0->getCoordX() +
						3 * pow(t_val, 2)*(1-t_val)*n1->getCoordX() +
						3 * pow(1-t_val, 2)*t_val*n2->getCoordX() +
						pow(1-t_val,3)*n3->getCoordX();
					double ty = pow(t_val, 3)*n0->getCoordY() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordY() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordY() +
						pow(1 - t_val, 3)*n3->getCoordY();
					double tz = pow(t_val, 3)*n0->getCoordZ() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordZ() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordZ() +
						pow(1 - t_val, 3)*n3->getCoordZ();
					if (abs(minDisV.operator-(vectors(cent(all_set->at(i)))).a[2]) > abs(vectors(tx, ty, tz).operator-(vectors(cent(all_set->at(i)))).a[2]))
					{
						minDisV.a[0] = tx;
						minDisV.a[1] = ty;
						minDisV.a[2] = tz;
						maxi = t_val;
						//std::cout<<"maxi "<<"  "<< maxi<< "\n";
					}
					t_val += 0.0001;
					
				}
				if (i==12)
				  last_maxi = maxi;
				std::cout << "i " << i << "    "<<maxi<<std::endl;
				//std::cout << "n1" << nn0->getCoordX() << "  " << nn0->getCoordY() << "  " << nn0->getCoordZ() << "\n";
				t_val = maxi;
				double tx = pow(t_val, 3)*nn0->getCoordX() +
					3 * pow(t_val, 2)*(1-t_val)*nn1->getCoordX() +
					3 * pow(1-t_val, 2)*t_val*nn2->getCoordX() +
					pow(1-t_val,3)*n3->getCoordX();
				double ty = pow(t_val, 3)*nn0->getCoordY() +
					3 * pow(t_val, 2)*(1 - t_val)*nn1->getCoordY() +
					3 * pow(1 - t_val, 2)*t_val*nn2->getCoordY() +
					pow(1 - t_val, 3)*n3->getCoordY();
				double tz = pow(t_val, 3)*nn0->getCoordZ() +
					3 * pow(t_val, 2)*(1 - t_val)*nn1->getCoordZ() +
					3 * pow(1 - t_val, 2)*t_val*nn2->getCoordZ() +
					pow(1 - t_val, 3)*n3->getCoordZ();
				NodePtr newPt(new Node);
				newPt->setCoord(tx, ty, tz);

				testnode << "new point: " << newPt->getCoordX() << "  " << newPt->getCoordY() << "  " << newPt->getCoordZ() << std::endl;
				//std::cout << "new point: "<<i<<"   " << newPt->getCoordX() << "  " << newPt->getCoordY() << "  " << newPt->getCoordZ() << std::endl;
				for (int j = 0; j < all_set->at(i).size(); j++)
				{
					if (i <= 11)
					{
						vectors a1 = vectors(cent(all_set->at(12))).operator-(cstore->at(cstore->size() - 1));
						vectors a2 = vectors(cstore->at(12)).operator-(cstore->at(cstore->size() - 1));
						all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j],(-180/3.14159)*std::acos(a1.dot(a2)/(a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
						continue;
					}
					t_val = maxi;
					NodePtr sx(new Node);
					sx->setCoord(all_set->at(i)[j]->getCoordX() - minDisV.a[0], all_set->at(i)[j]->getCoordY() - minDisV.a[1], all_set->at(i)[j]->getCoordZ() - minDisV.a[2]);

					testnode << "sx first: " << t_val << "   " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;
					//cout << "sx first: " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;
					sx=repo.perform_rotation(sx, (t_val)*rot_angle, vectors(1, 1, 1), vectors(1, 1, 1).operator+(vectors(0, 2, 0)));
					//	repo.perform_rotation(sx, t_val*rot_angle, vectors(1, 1, 1), vectors(1, 1, 1).operator+(vectors(0, 2, 0)))->getCoordY(),
					//	repo.perform_rotation(sx, t_val*rot_angle, vectors(1, 1, 1), vectors(1, 1, 1).operator+(vectors(0, 2, 0)))->getCoordZ()
					//	);

					testnode << "sx second: " << t_val<<"   "<< sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;
					//cout << "sx second: "<<t_val<<"   " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;

					double ttx = vectors(newPt).a[0] + sx->getCoordX();
					double tty = vectors(newPt).a[1] + sx->getCoordY();
					double ttz = vectors(newPt).a[2] + sx->getCoordZ();

					//testnode << "sx second: " << ttx << "  " << tty << "  " << ttz << std::endl;
					
					all_set->at(i)[j]->setCoord(ttx, tty, ttz);
					//testnode << "sx second: " << all_set->at(i)[j]->getCoordX() << "  " << all_set->at(i)[j]->getCoordY() << "  " << all_set->at(i)[j]->getCoordZ() << std::endl;

				}

			}

			std::ofstream outcoord("outcoord.k");

			int anum = 1;
			outcoord << "*NODE";
			outcoord << endl << setw(8) << anum++ << setw(16) << nn0->getCoordX() << setw(16) << nn0->getCoordY() << setw(16) << nn0->getCoordZ();
			outcoord << endl << setw(8) << anum++ << setw(16) << nn1->getCoordX() << setw(16) << nn1->getCoordY() << setw(16) << nn1->getCoordZ();
			outcoord << endl << setw(8) << anum++ << setw(16) << nn2->getCoordX() << setw(16) << nn2->getCoordY() << setw(16) << nn2->getCoordZ();
			outcoord << endl << setw(8) << anum++ << setw(16) << n3->getCoordX() << setw(16) << n3->getCoordY() << setw(16) << n3->getCoordZ();
			
			std::ofstream outcoords("outcoords.k");
			outcoords << "*NODE"; 
			for (int j = 0; j<all_set->size(); j++)
			{
				for (int i = 0; i < all_set->at(j).size(); i++){
					outcoords << endl << setw(8) << anum++ << setw(16) << all_set->at(j).at(i)->getCoordX() << setw(16) << all_set->at(j).at(i)->getCoordY() << setw(16) << all_set->at(j).at(i)->getCoordZ();
					//outcoords << all_set->at(j)[i]->getId() << endl;
				}
			}
			outcoords << std::endl << "*END";
			outcoord << std::endl << "*END";
			
			for (int i = 0; i < all_set->size(); i++)
			for (int j = 0; j < all_set->at(i).size(); j++)
				finale.push_back(*(all_set->at(i)[j]));
			std::ofstream out("initial.k");
				anum = 1;
			out << "*NODE";
			out << endl << setw(8) << anum++ << setw(16) << n0->getCoordX() << setw(16) << n0->getCoordY() << setw(16) << n0->getCoordZ();
			out << endl << setw(8) << anum++ << setw(16) << n1->getCoordX() << setw(16) << n1->getCoordY() << setw(16) << n1->getCoordZ();
			out << endl << setw(8) << anum++ << setw(16) << n2->getCoordX() << setw(16) << n2->getCoordY() << setw(16) << n2->getCoordZ();
			out << endl << setw(8) << anum++ << setw(16) << n3->getCoordX() << setw(16) << n3->getCoordY() << setw(16) << n3->getCoordZ();
			out << std::endl << "*END";

			angle = rot_angle;
			std::vector<hbm::Contour*> SkinT;
			SkinT = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->brcont;
			std::cout << "Skin Size " << SkinT.size() << endl;
			for (size_t i = 0; i<SkinT.size(); i++)
			{
				vector<NodePtr> cur_contour = SkinT.at(i)->contour_points;
				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					SkinT.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				double gz = cent(cur_contour)->getCoordZ();
				std::cout << "     gz " << gz << std::endl;
				for (int j = 0; j <cstore->size(); j += 1)
				{
					std::cout << "     j " << j << std::endl;
					if (abs(vectors(cstore->at(minj)).a[2] - gz) > abs(vectors(cstore->at(j)).a[2] - gz))
						minj = j;
					//all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));

				}
				//if (i == 0)
				//	minj = cstore->size() - 1;
				double gz1 = 1e6;
				double gz2 = 1e6;
				gz = abs(vectors(cstore->at(minj)).a[2] - gz);
				if (minj < cstore->size() - 1)
					gz1 = abs(vectors(cstore->at(minj + 1)).a[2] - cent(cur_contour)->getCoordZ());
				if (minj > 0)
					gz2 = abs(vectors(cstore->at(minj - 1)).a[2] - cent(cur_contour)->getCoordZ());
				double flatj = 0;
				flatj = (gz2 < gz1) ? (minj - 1) : (minj + 1);
				//std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				vectors aa1 = vectors(cstore->at(flatj)).operator-(cstore->at(16));
				//std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				vectors aa2 = vectors(cent(all_set->at(flatj))).operator-(cstore->at(16));
				if (flatj == cstore->size() - 1) aa2 = aa1;
				//std::cout << gz << "  " << flatj << std::endl;
				//std::cout << "Haha " << (180 / 3.14159)*std::acos((min(gz1, gz2) / (gz + min(gz1, gz2)))*a1.dot(a2) / ((a1.mod()*a2.mod())) + (min(gz1, gz2) / (gz + flatj))*aa1.dot(aa2) / (aa1.mod()*aa2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					//std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					//if (minj!=0)
					if (i!=0)
						(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(aa1.dot(aa2) / ((aa1.mod()*aa2.mod()))) , vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					//std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					//head.at(i)->final_contour_points.push_back(**it);
					SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}

			std::vector<hbm::Contour*> head;

			head = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			std::cout << "head size" << head.size() << std::endl;

			for (size_t i = 0; i<head.size(); i++)
			{
				vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					head.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));
				
				int minj = 0;

				double gz = cent(cur_contour)->getCoordZ();
				//std::cout << "     gz " << gz << std::endl;
				for (int j = 0; j <cstore->size(); j += 1)
				{
					//std::cout << "     j " << j << std::endl;
					if (abs(vectors(cstore->at(minj)).a[2] - gz) > abs(vectors(cstore->at(j)).a[2] - gz))
						minj = j;
					//all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));

				}
				//std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				//std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				//std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) 
				{
						//head_arr.push_back(**it);
					//	std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
						(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					//	std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
						head.at(i)->final_contour_points.push_back(**it); 
						//SkinT.at(i)->final_contour_points.push_back(**it);
					
				}
			}
			SkinT.insert(SkinT.end(), head.begin(), head.end());

			std::vector<hbm::Contour*> neck;
			neck = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			//std::cout << "neck size" << neck.size() << std::endl;

			double for_hands = 0;
			for (int i = 0; i<neck.size(); i++)
			{
				vector<NodePtr> cur_contour = neck.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					neck.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				double gz = cent(cur_contour)->getCoordZ();
				std::cout << "     gz " << gz << std::endl;
				for (int j = 0; j <cstore->size(); j += 1)
				{
					std::cout << "     j " << j << std::endl;
					if (abs(vectors(cstore->at(minj)).a[2] - gz) > abs(vectors(cstore->at(j)).a[2] - gz))
						minj = j;
					//all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));

				}
				for_hands = minj;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					neck.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}

			SkinT.insert(SkinT.end(), neck.begin(), neck.end());



			std::vector<hbm::Contour*> upperhand1;
			//std::string name;
			//name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->name;
			upperhand1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->brcont;
			for (int i = 0; i<upperhand1.size(); i++)
			{
				vector<NodePtr> cur_contour = upperhand1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					upperhand1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				
				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					upperhand1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), upperhand1.begin(), upperhand1.end());
			std::vector<hbm::Contour*> elbow1;
			
			//name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->name;
			elbow1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointcont;
			for (int i = 0; i<elbow1.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				
				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					elbow1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), elbow1.begin(), elbow1.end());

			std::vector<hbm::Contour*> forearm1;
			//name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (int i = 0; i<forearm1.size(); i++)
			{
				vector<NodePtr> cur_contour = forearm1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forearm1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}

			SkinT.insert(SkinT.end(), forearm1.begin(), forearm1.end());

			std::vector<hbm::Contour*> forehand1;
			std::string  names1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
		//	forehand1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			std::cout << "wrist " << names1<< std::endl;
			for (int i = 0; i<forehand1.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

			
				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forehand1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), forehand1.begin(), forehand1.end());


			std::vector<hbm::Contour*> upperhand;
			std::string name;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->name;
			upperhand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->brcont;

			for (int i = 0; i<upperhand.size(); i++)
			{
				vector<NodePtr> cur_contour = upperhand.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					upperhand.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				
				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					upperhand.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), upperhand.begin(), upperhand.end());

			std::vector<hbm::Contour*> elbow;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->name;
			elbow = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->jointcont;
			std::cout << name << "elbow\n";
			for (int i = 0; i<elbow.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				
				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					elbow.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), elbow.begin(), elbow.end());
			std::vector<hbm::Contour*> forearm;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (int i = 0; i<forearm.size(); i++)
			{
				vector<NodePtr> cur_contour = forearm.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forearm.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), forearm.begin(), forearm.end());

			std::vector<hbm::Contour*> forehand;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			std::cout << "wrist " << name << std::endl;

			for (int i = 0; i<forehand.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forehand.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), forehand.begin(), forehand.end());

//			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_Flexion_Extension.k", true, false, head, all_bones_initial);
//			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_Flexion_Extension_final_run.k", true, true, head, all_bones_final);


			
			repo.write_delaunay_input_file_contourCL("Neck_Flexion_Extension.k", true, false, SkinT, initial);
			repo.write_delaunay_input_file_contourCL("Neck_Flexion_Extension_final_run.k", true, true, SkinT, finale);
			
		};

		void MainRepositioning::LumbarLateral(double angle, vector<NodePtr>* cstore, vector<vector<NodePtr> >* all_set, FEModel &fem1, FEModel const &fem, Metadata& meta_ent, string tmpPath)
		{
			std::cout << "Lumbar motion starts" << std::endl;
			// algo: rotate L1-L5 by cubic spline reppositioning and put back T1-T12 as rigid motion, same as L1
			VId L1ID, L2ID, L3ID, L4ID, L5ID, T1ID, T2ID, T3ID, T4ID, T5ID, T6ID, T7ID, T8ID, T9ID, T10ID, T11ID, T12ID;
			meta_ent.entity("First_lumbar_vertebra").getEntityNodesIds(fem1, L1ID);
			meta_ent.entity("Second_lumbar_vertebra").getEntityNodesIds(fem1, L2ID);
			meta_ent.entity("Third_lumbar_vertebra").getEntityNodesIds(fem1, L3ID);
			meta_ent.entity("Fourth_lumbar_vertebra").getEntityNodesIds(fem1, L4ID);
			meta_ent.entity("Fifth_lumbar_vertebra").getEntityNodesIds(fem1, L5ID);

			std::cout << "Lumbar Done" << std::endl;

			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem1, T1ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Second_thoracic_vertebra").getEntityNodesIds(fem1, T2ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Third_thoracic_vertebra").getEntityNodesIds(fem1, T3ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Fourth_thoracic_vertebra").getEntityNodesIds(fem1, T4ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Fifth_thoracic_vertebra").getEntityNodesIds(fem1, T5ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Sixth_thoracic_vertebra").getEntityNodesIds(fem1, T6ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Seventh_thoracic_vertebra").getEntityNodesIds(fem1, T7ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Eighth_thoracic_vertebra").getEntityNodesIds(fem1, T8ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Ninth_thoracic_vertebra").getEntityNodesIds(fem1, T9ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Tenth_thoracic_vertebra").getEntityNodesIds(fem1, T10ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Eleventh_thoracic_vertebra").getEntityNodesIds(fem1, T11ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Twelfth_thoracic_vertebra").getEntityNodesIds(fem1, T12ID);
			std::ofstream ad("ad.k");

			std::cout << "T12 SIZE" << std::endl;

			Coord flexiona, flexionb;
			flexiona = meta_ent.landmark("Left_point_of_the_inferior_plate_of_L5").position(fem);
			flexionb = meta_ent.landmark("Right_point_of_the_inferior_plate_of_L5").position(fem);

			vector<Node> initial, finale;
			vectors flexveca(flexiona[0], flexiona[1], flexiona[2]);
			vectors flexvecb(flexionb[0], flexionb[1], flexionb[2]);


			vector<NodePtr> L1;
			vector<NodePtr> L2;
			vector<NodePtr> L3;
			vector<NodePtr> L4;
			vector<NodePtr> L5;

			vector<NodePtr> T1;
			vector<NodePtr> T2;
			vector<NodePtr> T3;
			vector<NodePtr> T4;
			vector<NodePtr> T5;
			vector<NodePtr> T6;
			vector<NodePtr> T7;
			vector<NodePtr> T8;
			vector<NodePtr> T9;
			vector<NodePtr> T10;
			vector<NodePtr> T11;
			vector<NodePtr> T12;
			//vector<vector<NodePtr>> all_set;
			for (auto it = T1ID.begin(); it != T1ID.end(); it++){
				T1.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T1);
			cstore->push_back(cent(T1));
			for (auto it = T2ID.begin(); it != T2ID.end(); it++){
				T2.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T2);
			cstore->push_back(cent(T2));
			for (auto it = T3ID.begin(); it != T3ID.end(); it++){
				T3.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T3);
			cstore->push_back(cent(T3));
			for (auto it = T4ID.begin(); it != T4ID.end(); it++){
				T4.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T4);
			cstore->push_back(cent(T4));
			for (auto it = T5ID.begin(); it != T5ID.end(); it++){
				T5.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T5);
			cstore->push_back(cent(T5));
			for (auto it = T6ID.begin(); it != T6ID.end(); it++){
				T6.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T6);
			cstore->push_back(cent(T6));
			for (auto it = T7ID.begin(); it != T7ID.end(); it++){
				T7.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T7);
			cstore->push_back(cent(T7));
			for (auto it = T8ID.begin(); it != T8ID.end(); it++){
				T8.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T8);
			cstore->push_back(cent(T8));
			for (auto it = T9ID.begin(); it != T9ID.end(); it++){
				T9.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T9);
			cstore->push_back(cent(T9));
			for (auto it = T10ID.begin(); it != T10ID.end(); it++){
				T10.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T10);
			cstore->push_back(cent(T10));
			for (auto it = T11ID.begin(); it != T11ID.end(); it++){
				T11.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T11);
			cstore->push_back(cent(T11));
			for (auto it = T12ID.begin(); it != T12ID.end(); it++){
				T12.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T12);
			cstore->push_back(cent(T12));

			for (auto it = L1ID.begin(); it != L1ID.end(); it++){
				L1.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L1);
			cstore->push_back(cent(L1));
			for (auto it = L2ID.begin(); it != L2ID.end(); it++){
				L2.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L2);
			cstore->push_back(cent(L2));
			for (auto it = L3ID.begin(); it != L3ID.end(); it++){
				L3.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L3);
			cstore->push_back(cent(L3));
			for (auto it = L4ID.begin(); it != L4ID.end(); it++){
				L4.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L4);
			cstore->push_back(cent(L4));
			for (auto it = L5ID.begin(); it != L5ID.end(); it++){
				L5.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L5);
			cstore->push_back(cent(L5));

			for (int i = 0; i < all_set->size(); i++)
			{
				std::cout << i << "  " << cent(all_set->at(i))->getCoordX() << "  " << cent(all_set->at(i))->getCoordY() << "  " << cent(all_set->at(i))->getCoordZ() << std::endl;
			}
			std::cout << "cstore L5" << cstore->size() << std::endl;

			for (int i = 0; i < all_set->size(); i++)
			for (int j = 0; j < all_set->at(i).size(); j++)
				initial.push_back(*(all_set->at(i)[j]));

			// loading data points complete

			// beging l1-l5 mapping
			std::vector<hbm::Coord> T1T4T9T12;
			T1T4T9T12.resize(4);
			T1T4T9T12.at(0)[0] = repo.Centroid(T1)[0];
			T1T4T9T12.at(0)[1] = repo.Centroid(T1)[1];
			T1T4T9T12.at(0)[2] = repo.Centroid(T1)[2];

			T1T4T9T12.at(1)[0] = repo.Centroid(T4)[0];
			T1T4T9T12.at(1)[1] = repo.Centroid(T4)[1];
			T1T4T9T12.at(1)[2] = repo.Centroid(T4)[2];


			T1T4T9T12.at(2)[0] = repo.Centroid(T12)[0];
			T1T4T9T12.at(2)[1] = repo.Centroid(T12)[1];
			T1T4T9T12.at(2)[2] = repo.Centroid(T12)[2];

			T1T4T9T12.at(3)[0] = repo.Centroid(L5)[0];
			T1T4T9T12.at(3)[1] = repo.Centroid(L5)[1];
			T1T4T9T12.at(3)[2] = repo.Centroid(L5)[2];



			double rot_angle = -50;
			Eigen::MatrixXd controlPts = repo.getBezierControlPointsnoTangent(T1T4T9T12);
			std::cout << "CPS " << controlPts(0, 0) << "  " << controlPts(0, 1) << "  " << controlPts(0, 2) << endl;
			std::cout << "CPS " << controlPts(1, 0) << "  " << controlPts(1, 1) << "  " << controlPts(1, 2) << endl;
			std::cout << "CPS " << controlPts(2, 0) << "  " << controlPts(2, 1) << "  " << controlPts(2, 2) << endl;
			std::cout << "CPS " << controlPts(3, 0) << "  " << controlPts(3, 1) << "  " << controlPts(3, 2) << endl;


			NodePtr n0(new Node);
			n0->setCoord(controlPts(0, 0), controlPts(0, 1), controlPts(0, 2));

			NodePtr n1(new Node);
			n1->setCoord(controlPts(1, 0), controlPts(1, 1), controlPts(1, 2));

			NodePtr n2(new Node);
			n2->setCoord(controlPts(2, 0), controlPts(2, 1), controlPts(2, 2));

			NodePtr n3(new Node);
			n3->setCoord(controlPts(3, 0), controlPts(3, 1), controlPts(3, 2));

			NodePtr nT1(new Node);
			nT1->setCoord(cent(T1)->getCoordX(), cent(T1)->getCoordY(), cent(T1)->getCoordZ());
			NodePtr nL5(new Node);
			nL5->setCoord(cent(L5)->getCoordX(), cent(L5)->getCoordY(), cent(L5)->getCoordZ());

			std::cout << "n0" << n0->getCoordX() << "  " << n0->getCoordY() << "  " << n0->getCoordZ() << "\n";
			std::cout << "ctrl pts" << controlPts << std::endl;

			std::ofstream inicoord("inicoord.k");

			int knum = 0;
			inicoord << "*NODE";
			for (int j = 0; j<all_set->size(); j++)
			{
				for (int i = 0; i < all_set->at(j).size(); i++){
					inicoord << endl << setw(8) << knum++ << setw(16) << all_set->at(j).at(i)->getCoordX() << setw(16) << all_set->at(j).at(i)->getCoordY() << setw(16) << all_set->at(j).at(i)->getCoordZ();
					//inicoord << all_set->at(j)[i]->getId() << endl;
				}
			}
			inicoord << std::endl << "*END";
			double maxiC = 1e6;
			std::cout << "Start t val step\n";
			for (int i = 12; i >= 12; i--)
			{

				double t_val = 0;
				NodePtr minDis(new Node);

				//NodePtr orgVertb(new Node);
				//orgVertb->setCoord(cent(all_set[i])->getCoordX(), cent(all_set[i])->getCoordY(), cent(all_set[i])->getCoordZ());

				minDis->setCoord(maxiC, maxiC, maxiC);
				vectors minDisV = vectors(minDis);

				while (t_val <= 1)
				{

					double tx = pow(t_val, 3)*n0->getCoordX() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordX() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordX() +
						pow(1 - t_val, 3)*n3->getCoordX();
					double ty = pow(t_val, 3)*n0->getCoordY() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordY() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordY() +
						pow(1 - t_val, 3)*n3->getCoordY();
					double tz = pow(t_val, 3)*n0->getCoordZ() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordZ() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordZ() +
						pow(1 - t_val, 3)*n3->getCoordZ();
					if (abs(minDisV.operator-(vectors(cent(all_set->at(i)))).a[2]) > abs(vectors(tx, ty, tz).operator-(vectors(cent(all_set->at(i)))).a[2]))
					{
						minDisV.a[0] = tx;
						minDisV.a[1] = ty;
						minDisV.a[2] = tz;
						maxiC = t_val;

					}
					t_val += 0.001;

				}
			}
			std::cout << maxiC << " End t val step\n";
			NodePtr nn0(new Node);
			double nx, ny, nz;
			nx = n0->getCoordX();
			ny = n0->getCoordY();
			nz = n0->getCoordZ();
			nn0->setCoord(nx, ny, nz);
			NodePtr nn1(new Node);
			nx = n1->getCoordX();
			ny = n1->getCoordY();
			nz = n1->getCoordZ();
			nn1->setCoord(nx, ny, nz);
			NodePtr nn2(new Node);
			nx = n2->getCoordX();
			ny = n2->getCoordY();
			nz = n2->getCoordZ();
			nn2->setCoord(nx, ny, nz);
			nn0 = repo.perform_rotation(nn0, rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
			//	repo.perform_rotation(nn0, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, ; , 0)))->getCoordY(),
			//	repo.perform_rotation(nn0, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordZ());
			nn1 = repo.perform_rotation(nn1, rot_angle * 2 / 3, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
			//	repo.perform_rotation(nn1, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordY(),
			//	repo.perform_rotation(nn1, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordZ());
			nn2 = repo.perform_rotation(nn2, rot_angle / 3, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
			//	repo.perform_rotation(nn2, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordY(),
			//	repo.perform_rotation(nn2, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordZ());
			std::cout << "Rotation step done\n";
			std::cout << "Rotated " << nn0->getCoordX() << "  " << nn0->getCoordY() << "  " << nn0->getCoordZ() << " \n";
			std::cout << "Rotated " << nn1->getCoordX() << "  " << nn1->getCoordY() << "  " << nn1->getCoordZ() << " \n";
			std::cout << "Rotated " << nn2->getCoordX() << "  " << nn2->getCoordY() << "  " << nn2->getCoordZ() << " \n";
			std::cout << "Rotated " << n3->getCoordX() << "  " << n3->getCoordY() << "  " << n3->getCoordZ() << " \n";
			std::ofstream testnode("testnode.txt");
			double last_maxi = 0;
			for (int i = all_set->size() - 1; i >= 0; i--)
			{

				double t_val = 0;
				NodePtr minDis(new Node);

				//NodePtr orgVertb(new Node);
				//orgVertb->setCoord(cent(all_set[i])->getCoordX(), cent(all_set[i])->getCoordY(), cent(all_set[i])->getCoordZ());
				double maxi = 1e6;
				//if (i <= all_set->size() - 6)
				//	maxi = last_maxi;
				minDis->setCoord(maxi, maxi, maxi);
				vectors minDisV = vectors(maxi, maxi, maxi);

				while (t_val <= 1)
				{

					double tx = pow(t_val, 3)*n0->getCoordX() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordX() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordX() +
						pow(1 - t_val, 3)*n3->getCoordX();
					double ty = pow(t_val, 3)*n0->getCoordY() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordY() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordY() +
						pow(1 - t_val, 3)*n3->getCoordY();
					double tz = pow(t_val, 3)*n0->getCoordZ() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordZ() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordZ() +
						pow(1 - t_val, 3)*n3->getCoordZ();
					if (abs(minDisV.operator-(vectors(cent(all_set->at(i)))).a[2]) > abs(vectors(tx, ty, tz).operator-(vectors(cent(all_set->at(i)))).a[2]))
					{
						minDisV.a[0] = tx;
						minDisV.a[1] = ty;
						minDisV.a[2] = tz;
						maxi = t_val;
						//std::cout<<"maxi "<<"  "<< maxi<< "\n";
					}
					t_val += 0.0001;

				}
				if (i == 12)
					last_maxi = maxi;
				std::cout << "i " << i << "    " << maxi << std::endl;
				//std::cout << "n1" << nn0->getCoordX() << "  " << nn0->getCoordY() << "  " << nn0->getCoordZ() << "\n";
				t_val = maxi;
				double tx = pow(t_val, 3)*nn0->getCoordX() +
					3 * pow(t_val, 2)*(1 - t_val)*nn1->getCoordX() +
					3 * pow(1 - t_val, 2)*t_val*nn2->getCoordX() +
					pow(1 - t_val, 3)*n3->getCoordX();
				double ty = pow(t_val, 3)*nn0->getCoordY() +
					3 * pow(t_val, 2)*(1 - t_val)*nn1->getCoordY() +
					3 * pow(1 - t_val, 2)*t_val*nn2->getCoordY() +
					pow(1 - t_val, 3)*n3->getCoordY();
				double tz = pow(t_val, 3)*nn0->getCoordZ() +
					3 * pow(t_val, 2)*(1 - t_val)*nn1->getCoordZ() +
					3 * pow(1 - t_val, 2)*t_val*nn2->getCoordZ() +
					pow(1 - t_val, 3)*n3->getCoordZ();
				NodePtr newPt(new Node);
				newPt->setCoord(tx, ty, tz);

				testnode << "new point: " << newPt->getCoordX() << "  " << newPt->getCoordY() << "  " << newPt->getCoordZ() << std::endl;
				//std::cout << "new point: "<<i<<"   " << newPt->getCoordX() << "  " << newPt->getCoordY() << "  " << newPt->getCoordZ() << std::endl;
				for (int j = 0; j < all_set->at(i).size(); j++)
				{
					if (i <= 11)
					{
						vectors a1 = vectors(cent(all_set->at(12))).operator-(cstore->at(cstore->size() - 1));
						vectors a2 = vectors(cstore->at(12)).operator-(cstore->at(cstore->size() - 1));
						all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0,0,2)));
						continue; 
					}
					t_val = maxi;
					NodePtr sx(new Node);
					sx->setCoord(all_set->at(i)[j]->getCoordX() - minDisV.a[0], all_set->at(i)[j]->getCoordY() - minDisV.a[1], all_set->at(i)[j]->getCoordZ() - minDisV.a[2]);

					testnode << "sx first: " << t_val << "   " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;
					//cout << "sx first: " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;
					sx = repo.perform_rotation(sx, (t_val)*rot_angle, vectors(1, 1, 1), vectors(1, 1, 1).operator+(vectors(0, 0, 2)));
					//	repo.perform_rotation(sx, t_val*rot_angle, vectors(1, 1, 1), vectors(1, 1, 1).operator+(vectors(0, 2, 0)))->getCoordY(),
					//	repo.perform_rotation(sx, t_val*rot_angle, vectors(1, 1, 1), vectors(1, 1, 1).operator+(vectors(0, 2, 0)))->getCoordZ()
					//	);

					testnode << "sx second: " << t_val << "   " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;
					//cout << "sx second: "<<t_val<<"   " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;

					double ttx = vectors(newPt).a[0] + sx->getCoordX();
					double tty = vectors(newPt).a[1] + sx->getCoordY();
					double ttz = vectors(newPt).a[2] + sx->getCoordZ();

					//testnode << "sx second: " << ttx << "  " << tty << "  " << ttz << std::endl;

					all_set->at(i)[j]->setCoord(ttx, tty, ttz);
					//testnode << "sx second: " << all_set->at(i)[j]->getCoordX() << "  " << all_set->at(i)[j]->getCoordY() << "  " << all_set->at(i)[j]->getCoordZ() << std::endl;

				}

			}

			std::ofstream outcoord("outcoord.k");

			int anum = 1;
			outcoord << "*NODE";
			outcoord << endl << setw(8) << anum++ << setw(16) << nn0->getCoordX() << setw(16) << nn0->getCoordY() << setw(16) << nn0->getCoordZ();
			outcoord << endl << setw(8) << anum++ << setw(16) << nn1->getCoordX() << setw(16) << nn1->getCoordY() << setw(16) << nn1->getCoordZ();
			outcoord << endl << setw(8) << anum++ << setw(16) << nn2->getCoordX() << setw(16) << nn2->getCoordY() << setw(16) << nn2->getCoordZ();
			outcoord << endl << setw(8) << anum++ << setw(16) << n3->getCoordX() << setw(16) << n3->getCoordY() << setw(16) << n3->getCoordZ();

			std::ofstream outcoords("outcoords.k");
			outcoords << "*NODE";
			for (int j = 0; j<all_set->size(); j++)
			{
				for (int i = 0; i < all_set->at(j).size(); i++){
					outcoords << endl << setw(8) << anum++ << setw(16) << all_set->at(j).at(i)->getCoordX() << setw(16) << all_set->at(j).at(i)->getCoordY() << setw(16) << all_set->at(j).at(i)->getCoordZ();
					//outcoords << all_set->at(j)[i]->getId() << endl;
				}
			}
			outcoords << std::endl << "*END";
			outcoord << std::endl << "*END";

			for (int i = 0; i < all_set->size(); i++)
			for (int j = 0; j < all_set->at(i).size(); j++)
				finale.push_back(*(all_set->at(i)[j]));
			std::ofstream out("initial.k");
			anum = 1;
			out << "*NODE";
			out << endl << setw(8) << anum++ << setw(16) << n0->getCoordX() << setw(16) << n0->getCoordY() << setw(16) << n0->getCoordZ();
			out << endl << setw(8) << anum++ << setw(16) << n1->getCoordX() << setw(16) << n1->getCoordY() << setw(16) << n1->getCoordZ();
			out << endl << setw(8) << anum++ << setw(16) << n2->getCoordX() << setw(16) << n2->getCoordY() << setw(16) << n2->getCoordZ();
			out << endl << setw(8) << anum++ << setw(16) << n3->getCoordX() << setw(16) << n3->getCoordY() << setw(16) << n3->getCoordZ();
			out << std::endl << "*END";

			angle = rot_angle;
			std::vector<hbm::Contour*> SkinT;
			SkinT = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->brcont;
			std::cout << "Skin Size " << SkinT.size() << endl;
			for (size_t i = 0; i<SkinT.size(); i++)
			{
				vector<NodePtr> cur_contour = SkinT.at(i)->contour_points;
				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					SkinT.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				double gz = cent(cur_contour)->getCoordZ();
				std::cout << "     gz " << gz << std::endl;
				for (int j = 0; j <cstore->size(); j += 1)
				{
					std::cout << "     j " << j << std::endl;
					if (abs(vectors(cstore->at(minj)).a[2] - gz) > abs(vectors(cstore->at(j)).a[2] - gz))
						minj = j;
					//all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));

				}
				//if (i == 0)
				//	minj = cstore->size() - 1;
				double gz1 = 1e6;
				double gz2 = 1e6;
				gz = abs(vectors(cstore->at(minj)).a[2] - gz);
				if (minj < cstore->size() - 1)
					gz1 = abs(vectors(cstore->at(minj + 1)).a[2] - cent(cur_contour)->getCoordZ());
				if (minj > 0)
					gz2 = abs(vectors(cstore->at(minj - 1)).a[2] - cent(cur_contour)->getCoordZ());
				double flatj = 0;
				flatj = (gz2 < gz1) ? (minj - 1) : (minj + 1);
				//std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				vectors aa1 = vectors(cstore->at(flatj)).operator-(cstore->at(16));
				//std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				vectors aa2 = vectors(cent(all_set->at(flatj))).operator-(cstore->at(16));
				if (flatj == cstore->size() - 1) aa2 = aa1;
				//std::cout << gz << "  " << flatj << std::endl;
				//std::cout << "Haha " << (180 / 3.14159)*std::acos((min(gz1, gz2) / (gz + min(gz1, gz2)))*a1.dot(a2) / ((a1.mod()*a2.mod())) + (min(gz1, gz2) / (gz + flatj))*aa1.dot(aa2) / (aa1.mod()*aa2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					//std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					//if (minj!=0)
					if (i != 0)
						(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(aa1.dot(aa2) / ((aa1.mod()*aa2.mod()))), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					//std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					//head.at(i)->final_contour_points.push_back(**it);
					SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}

			std::vector<hbm::Contour*> head;

			head = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			std::cout << "head size" << head.size() << std::endl;

			for (size_t i = 0; i<head.size(); i++)
			{
				vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					head.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				double gz = cent(cur_contour)->getCoordZ();
				//std::cout << "     gz " << gz << std::endl;
				for (int j = 0; j <cstore->size(); j += 1)
				{
					//std::cout << "     j " << j << std::endl;
					if (abs(vectors(cstore->at(minj)).a[2] - gz) > abs(vectors(cstore->at(j)).a[2] - gz))
						minj = j;
					//all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));

				}
				//std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				//std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				//std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					//	std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					//	std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					head.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), head.begin(), head.end());

			std::vector<hbm::Contour*> neck;
			neck = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			//std::cout << "neck size" << neck.size() << std::endl;

			double for_hands = 0;
			for (int i = 0; i<neck.size(); i++)
			{
				vector<NodePtr> cur_contour = neck.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					neck.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				double gz = cent(cur_contour)->getCoordZ();
				std::cout << "     gz " << gz << std::endl;
				for (int j = 0; j <cstore->size(); j += 1)
				{
					std::cout << "     j " << j << std::endl;
					if (abs(vectors(cstore->at(minj)).a[2] - gz) > abs(vectors(cstore->at(j)).a[2] - gz))
						minj = j;
					//all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));

				}
				for_hands = minj;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					neck.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}

			SkinT.insert(SkinT.end(), neck.begin(), neck.end());



			std::vector<hbm::Contour*> upperhand1;
			//std::string name;
			//name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->name;
			upperhand1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->brcont;
			for (int i = 0; i<upperhand1.size(); i++)
			{
				vector<NodePtr> cur_contour = upperhand1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					upperhand1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					upperhand1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), upperhand1.begin(), upperhand1.end());
			std::vector<hbm::Contour*> elbow1;

			//name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->name;
			elbow1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointcont;
			for (int i = 0; i<elbow1.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2 )));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					elbow1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), elbow1.begin(), elbow1.end());

			std::vector<hbm::Contour*> forearm1;
			//name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (int i = 0; i<forearm1.size(); i++)
			{
				vector<NodePtr> cur_contour = forearm1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forearm1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}

			SkinT.insert(SkinT.end(), forearm1.begin(), forearm1.end());

			std::vector<hbm::Contour*> forehand1;
			std::string  names1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			//	forehand1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			std::cout << "wrist " << names1 << std::endl;
			for (int i = 0; i<forehand1.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forehand1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), forehand1.begin(), forehand1.end());


			std::vector<hbm::Contour*> upperhand;
			std::string name;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->name;
			upperhand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->brcont;

			for (int i = 0; i<upperhand.size(); i++)
			{
				vector<NodePtr> cur_contour = upperhand.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					upperhand.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					upperhand.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), upperhand.begin(), upperhand.end());

			std::vector<hbm::Contour*> elbow;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->name;
			elbow = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->jointcont;
			std::cout << name << "elbow\n";
			for (int i = 0; i<elbow.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					elbow.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), elbow.begin(), elbow.end());
			std::vector<hbm::Contour*> forearm;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (int i = 0; i<forearm.size(); i++)
			{
				vector<NodePtr> cur_contour = forearm.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forearm.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), forearm.begin(), forearm.end());

			std::vector<hbm::Contour*> forehand;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			std::cout << "wrist " << name << std::endl;

			for (int i = 0; i<forehand.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(16));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(16));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 0, 2)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forehand.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), forehand.begin(), forehand.end());

			//			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_Flexion_Extension.k", true, false, head, all_bones_initial);
			//			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_Flexion_Extension_final_run.k", true, true, head, all_bones_final);



			repo.write_delaunay_input_file_contourCL("Neck_Flexion_Extension.k", true, false, SkinT, initial);
			repo.write_delaunay_input_file_contourCL("Neck_Flexion_Extension_final_run.k", true, true, SkinT, finale);

		};


		void MainRepositioning::ThoraxMotion(double angle, vector<NodePtr>* cstore, vector<vector<NodePtr> >* all_set, FEModel &fem1, FEModel const &fem, Metadata& meta_ent, string tmpPath)
		{
			std::cout << "Lumbar motion starts" << std::endl;
			// algo: rotate L1-L5 by cubic spline reppositioning and put back T1-T12 as rigid motion, same as L1
			VId L1ID, L2ID, L3ID, L4ID, L5ID, T1ID, T2ID, T3ID, T4ID, T5ID, T6ID, T7ID, T8ID, T9ID, T10ID, T11ID, T12ID;
			meta_ent.entity("First_lumbar_vertebra").getEntityNodesIds(fem1, L1ID);
			meta_ent.entity("Second_lumbar_vertebra").getEntityNodesIds(fem1, L2ID);
			meta_ent.entity("Third_lumbar_vertebra").getEntityNodesIds(fem1, L3ID);
			meta_ent.entity("Fourth_lumbar_vertebra").getEntityNodesIds(fem1, L4ID);
			meta_ent.entity("Fifth_lumbar_vertebra").getEntityNodesIds(fem1, L5ID);

			std::cout << "Lumbar Done" << std::endl;

			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem1, T1ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Second_thoracic_vertebra").getEntityNodesIds(fem1, T2ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Third_thoracic_vertebra").getEntityNodesIds(fem1, T3ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Fourth_thoracic_vertebra").getEntityNodesIds(fem1, T4ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Fifth_thoracic_vertebra").getEntityNodesIds(fem1, T5ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Sixth_thoracic_vertebra").getEntityNodesIds(fem1, T6ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Seventh_thoracic_vertebra").getEntityNodesIds(fem1, T7ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Eighth_thoracic_vertebra").getEntityNodesIds(fem1, T8ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Ninth_thoracic_vertebra").getEntityNodesIds(fem1, T9ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Tenth_thoracic_vertebra").getEntityNodesIds(fem1, T10ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Eleventh_thoracic_vertebra").getEntityNodesIds(fem1, T11ID);
			std::cout << "T12 SIZE" << std::endl;
			meta_ent.entity("Twelfth_thoracic_vertebra").getEntityNodesIds(fem1, T12ID);
			std::ofstream ad("ad.k");

			std::cout << "T12 SIZE" << std::endl;

			Coord flexiona, flexionb;
			flexiona = meta_ent.landmark("Left_point_of_the_inferior_plate_of_L5").position(fem);
			flexionb = meta_ent.landmark("Right_point_of_the_inferior_plate_of_L5").position(fem);

			vector<Node> initial, finale;
			vectors flexveca(flexiona[0], flexiona[1], flexiona[2]);
			vectors flexvecb(flexionb[0], flexionb[1], flexionb[2]);


			vector<NodePtr> L1;
			vector<NodePtr> L2;
			vector<NodePtr> L3;
			vector<NodePtr> L4;
			vector<NodePtr> L5;

			vector<NodePtr> T1;
			vector<NodePtr> T2;
			vector<NodePtr> T3;
			vector<NodePtr> T4;
			vector<NodePtr> T5;
			vector<NodePtr> T6;
			vector<NodePtr> T7;
			vector<NodePtr> T8;
			vector<NodePtr> T9;
			vector<NodePtr> T10;
			vector<NodePtr> T11;
			vector<NodePtr> T12;
			//vector<vector<NodePtr>> all_set;
			for (auto it = T1ID.begin(); it != T1ID.end(); it++){
				T1.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T1);
			cstore->push_back(cent(T1));
			for (auto it = T2ID.begin(); it != T2ID.end(); it++){
				T2.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T2);
			cstore->push_back(cent(T2));
			for (auto it = T3ID.begin(); it != T3ID.end(); it++){
				T3.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T3);
			cstore->push_back(cent(T3));
			for (auto it = T4ID.begin(); it != T4ID.end(); it++){
				T4.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T4);
			cstore->push_back(cent(T4));
			for (auto it = T5ID.begin(); it != T5ID.end(); it++){
				T5.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T5);
			cstore->push_back(cent(T5));
			for (auto it = T6ID.begin(); it != T6ID.end(); it++){
				T6.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T6);
			cstore->push_back(cent(T6));
			for (auto it = T7ID.begin(); it != T7ID.end(); it++){
				T7.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T7);
			cstore->push_back(cent(T7));
			for (auto it = T8ID.begin(); it != T8ID.end(); it++){
				T8.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T8);
			cstore->push_back(cent(T8));
			for (auto it = T9ID.begin(); it != T9ID.end(); it++){
				T9.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T9);
			cstore->push_back(cent(T9));
			for (auto it = T10ID.begin(); it != T10ID.end(); it++){
				T10.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T10);
			cstore->push_back(cent(T10));
			for (auto it = T11ID.begin(); it != T11ID.end(); it++){
				T11.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T11);
			cstore->push_back(cent(T11));
			for (auto it = T12ID.begin(); it != T12ID.end(); it++){
				T12.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(T12);
			cstore->push_back(cent(T12));

			for (auto it = L1ID.begin(); it != L1ID.end(); it++){
				L1.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L1);
			cstore->push_back(cent(L1));
			for (auto it = L2ID.begin(); it != L2ID.end(); it++){
				L2.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L2);
			cstore->push_back(cent(L2));
			for (auto it = L3ID.begin(); it != L3ID.end(); it++){
				L3.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L3);
			cstore->push_back(cent(L3));
			for (auto it = L4ID.begin(); it != L4ID.end(); it++){
				L4.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L4);
			cstore->push_back(cent(L4));
			for (auto it = L5ID.begin(); it != L5ID.end(); it++){
				L5.push_back(fem1.get<Node>(*it));
			}
			all_set->push_back(L5);
			cstore->push_back(cent(L5));

			for (int i = 0; i < all_set->size(); i++)
			{
				std::cout << i << "  " << cent(all_set->at(i))->getCoordX() << "  " << cent(all_set->at(i))->getCoordY() << "  " << cent(all_set->at(i))->getCoordZ() << std::endl;
			}
			std::cout << "cstore T12" << cstore->size() << std::endl;

			for (int i = 0; i < all_set->size(); i++)
			for (int j = 0; j < all_set->at(i).size(); j++)
				initial.push_back(*(all_set->at(i)[j]));

			// loading data points complete

			// beging l1-l5 mapping
			std::vector<hbm::Coord> T1T4T9T12;
			T1T4T9T12.resize(4);
			T1T4T9T12.at(0)[0] = repo.Centroid(T1)[0];
			T1T4T9T12.at(0)[1] = repo.Centroid(T1)[1];
			T1T4T9T12.at(0)[2] = repo.Centroid(T1)[2];

			T1T4T9T12.at(1)[0] = repo.Centroid(T4)[0];
			T1T4T9T12.at(1)[1] = repo.Centroid(T4)[1];
			T1T4T9T12.at(1)[2] = repo.Centroid(T4)[2];


			T1T4T9T12.at(2)[0] = repo.Centroid(T9)[0];
			T1T4T9T12.at(2)[1] = repo.Centroid(T9)[1];
			T1T4T9T12.at(2)[2] = repo.Centroid(T9)[2];

			T1T4T9T12.at(3)[0] = repo.Centroid(T12)[0];
			T1T4T9T12.at(3)[1] = repo.Centroid(T12)[1];
			T1T4T9T12.at(3)[2] = repo.Centroid(T12)[2];



			double rot_angle = -15;
			Eigen::MatrixXd controlPts = repo.getBezierControlPointsnoTangent(T1T4T9T12);
			std::cout << "CPS " << controlPts(0, 0) << "  " << controlPts(0, 1) << "  " << controlPts(0, 2) << endl;
			std::cout << "CPS " << controlPts(1, 0) << "  " << controlPts(1, 1) << "  " << controlPts(1, 2) << endl;
			std::cout << "CPS " << controlPts(2, 0) << "  " << controlPts(2, 1) << "  " << controlPts(2, 2) << endl;
			std::cout << "CPS " << controlPts(3, 0) << "  " << controlPts(3, 1) << "  " << controlPts(3, 2) << endl;


			NodePtr n0(new Node);
			n0->setCoord(controlPts(0, 0), controlPts(0, 1), controlPts(0, 2));

			NodePtr n1(new Node);
			n1->setCoord(controlPts(1, 0), controlPts(1, 1), controlPts(1, 2));

			NodePtr n2(new Node);
			n2->setCoord(controlPts(2, 0), controlPts(2, 1), controlPts(2, 2));

			NodePtr n3(new Node);
			n3->setCoord(controlPts(3, 0), controlPts(3, 1), controlPts(3, 2));

			NodePtr nT1(new Node);
			nT1->setCoord(cent(T1)->getCoordX(), cent(T1)->getCoordY(), cent(T1)->getCoordZ());
			NodePtr nL5(new Node);
			nL5->setCoord(cent(L5)->getCoordX(), cent(L5)->getCoordY(), cent(L5)->getCoordZ());

			std::cout << "n0" << n0->getCoordX() << "  " << n0->getCoordY() << "  " << n0->getCoordZ() << "\n";
			std::cout << "ctrl pts" << controlPts << std::endl;

			std::ofstream inicoord("inicoord.k");

			int knum = 0;
			inicoord << "*NODE";
			for (int j = 0; j<all_set->size(); j++)
			{
				for (int i = 0; i < all_set->at(j).size(); i++){
					inicoord << endl << setw(8) << knum++ << setw(16) << all_set->at(j).at(i)->getCoordX() << setw(16) << all_set->at(j).at(i)->getCoordY() << setw(16) << all_set->at(j).at(i)->getCoordZ();
					//inicoord << all_set->at(j)[i]->getId() << endl;
				}
			}
			inicoord << std::endl << "*END";
			double maxiC = 1e6;
			std::cout << "Start t val step\n";
			
			NodePtr nn0(new Node);
			double nx, ny, nz;
			nx = n0->getCoordX();
			ny = n0->getCoordY();
			nz = n0->getCoordZ();
			nn0->setCoord(nx, ny, nz);
			NodePtr nn1(new Node);
			nx = n1->getCoordX();
			ny = n1->getCoordY();
			nz = n1->getCoordZ();
			nn1->setCoord(nx, ny, nz);
			NodePtr nn2(new Node);
			nx = n2->getCoordX();
			ny = n2->getCoordY();
			nz = n2->getCoordZ();
			nn2->setCoord(nx, ny, nz);
			nn0 = repo.perform_rotation(nn0, rot_angle, vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
			//	repo.perform_rotation(nn0, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, ; , 0)))->getCoordY(),
			//	repo.perform_rotation(nn0, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordZ());
			nn1 = repo.perform_rotation(nn1, rot_angle * 2 / 3, vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
			//	repo.perform_rotation(nn1, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordY(),
			//	repo.perform_rotation(nn1, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordZ());
			nn2 = repo.perform_rotation(nn2, rot_angle / 3, vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
			//	repo.perform_rotation(nn2, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordY(),
			//	repo.perform_rotation(nn2, (1.0 - maxiC)*rot_angle, vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)))->getCoordZ());
			std::cout << "Rotation step done\n";
			std::cout << "Rotated " << nn0->getCoordX() << "  " << nn0->getCoordY() << "  " << nn0->getCoordZ() << " \n";
			std::cout << "Rotated " << nn1->getCoordX() << "  " << nn1->getCoordY() << "  " << nn1->getCoordZ() << " \n";
			std::cout << "Rotated " << nn2->getCoordX() << "  " << nn2->getCoordY() << "  " << nn2->getCoordZ() << " \n";
			std::cout << "Rotated " << n3->getCoordX() << "  " << n3->getCoordY() << "  " << n3->getCoordZ() << " \n";
			std::ofstream testnode("testnode.txt");
			double last_maxi = 0;
			for (int i = all_set->size() - 6; i >= 0; i--)
			{

				double t_val = 0;
				NodePtr minDis(new Node);

				//NodePtr orgVertb(new Node);
				//orgVertb->setCoord(cent(all_set[i])->getCoordX(), cent(all_set[i])->getCoordY(), cent(all_set[i])->getCoordZ());
				double maxi = 1e6;
				//if (i <= all_set->size() - 6)
				//	maxi = last_maxi;
				minDis->setCoord(maxi, maxi, maxi);
				vectors minDisV = vectors(maxi, maxi, maxi);

				while (t_val <= 1)
				{

					double tx = pow(t_val, 3)*n0->getCoordX() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordX() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordX() +
						pow(1 - t_val, 3)*n3->getCoordX();
					double ty = pow(t_val, 3)*n0->getCoordY() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordY() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordY() +
						pow(1 - t_val, 3)*n3->getCoordY();
					double tz = pow(t_val, 3)*n0->getCoordZ() +
						3 * pow(t_val, 2)*(1 - t_val)*n1->getCoordZ() +
						3 * pow(1 - t_val, 2)*t_val*n2->getCoordZ() +
						pow(1 - t_val, 3)*n3->getCoordZ();
					if (abs(minDisV.operator-(vectors(cent(all_set->at(i)))).a[2]) > abs(vectors(tx, ty, tz).operator-(vectors(cent(all_set->at(i)))).a[2]))
					{
						minDisV.a[0] = tx;
						minDisV.a[1] = ty;
						minDisV.a[2] = tz;
						maxi = t_val;
						//std::cout<<"maxi "<<"  "<< maxi<< "\n";
					}
					t_val += 0.0001;

				}
				
				std::cout << "i " << i << "    " << maxi << std::endl;
				//std::cout << "n1" << nn0->getCoordX() << "  " << nn0->getCoordY() << "  " << nn0->getCoordZ() << "\n";
				t_val = maxi;
				double tx = pow(t_val, 3)*nn0->getCoordX() +
					3 * pow(t_val, 2)*(1 - t_val)*nn1->getCoordX() +
					3 * pow(1 - t_val, 2)*t_val*nn2->getCoordX() +
					pow(1 - t_val, 3)*n3->getCoordX();
				double ty = pow(t_val, 3)*nn0->getCoordY() +
					3 * pow(t_val, 2)*(1 - t_val)*nn1->getCoordY() +
					3 * pow(1 - t_val, 2)*t_val*nn2->getCoordY() +
					pow(1 - t_val, 3)*n3->getCoordY();
				double tz = pow(t_val, 3)*nn0->getCoordZ() +
					3 * pow(t_val, 2)*(1 - t_val)*nn1->getCoordZ() +
					3 * pow(1 - t_val, 2)*t_val*nn2->getCoordZ() +
					pow(1 - t_val, 3)*n3->getCoordZ();
				NodePtr newPt(new Node);
				newPt->setCoord(tx, ty, tz);

				testnode << "new point: " << newPt->getCoordX() << "  " << newPt->getCoordY() << "  " << newPt->getCoordZ() << std::endl;
				//std::cout << "new point: "<<i<<"   " << newPt->getCoordX() << "  " << newPt->getCoordY() << "  " << newPt->getCoordZ() << std::endl;
				for (int j = 0; j < all_set->at(i).size(); j++)
				{
					
					t_val = maxi;
					NodePtr sx(new Node);
					sx->setCoord(all_set->at(i)[j]->getCoordX() - minDisV.a[0], all_set->at(i)[j]->getCoordY() - minDisV.a[1], all_set->at(i)[j]->getCoordZ() - minDisV.a[2]);

					testnode << "sx first: " << t_val << "   " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;
					//cout << "sx first: " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;
					sx = repo.perform_rotation(sx, (t_val)*rot_angle, vectors(1, 1, 1), vectors(1, 1, 1).operator+(vectors(0, 2, 0)));
					//	repo.perform_rotation(sx, t_val*rot_angle, vectors(1, 1, 1), vectors(1, 1, 1).operator+(vectors(0, 2, 0)))->getCoordY(),
					//	repo.perform_rotation(sx, t_val*rot_angle, vectors(1, 1, 1), vectors(1, 1, 1).operator+(vectors(0, 2, 0)))->getCoordZ()
					//	);

					testnode << "sx second: " << t_val << "   " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;
					//cout << "sx second: "<<t_val<<"   " << sx->getCoordX() << "  " << sx->getCoordY() << "  " << sx->getCoordZ() << std::endl;

					double ttx = vectors(newPt).a[0] + sx->getCoordX();
					double tty = vectors(newPt).a[1] + sx->getCoordY();
					double ttz = vectors(newPt).a[2] + sx->getCoordZ();

					//testnode << "sx second: " << ttx << "  " << tty << "  " << ttz << std::endl;

					all_set->at(i)[j]->setCoord(ttx, tty, ttz);
					//testnode << "sx second: " << all_set->at(i)[j]->getCoordX() << "  " << all_set->at(i)[j]->getCoordY() << "  " << all_set->at(i)[j]->getCoordZ() << std::endl;

				}

			}

			std::ofstream outcoord("outcoord.k");

			int anum = 1;
			outcoord << "*NODE";
			outcoord << endl << setw(8) << anum++ << setw(16) << nn0->getCoordX() << setw(16) << nn0->getCoordY() << setw(16) << nn0->getCoordZ();
			outcoord << endl << setw(8) << anum++ << setw(16) << nn1->getCoordX() << setw(16) << nn1->getCoordY() << setw(16) << nn1->getCoordZ();
			outcoord << endl << setw(8) << anum++ << setw(16) << nn2->getCoordX() << setw(16) << nn2->getCoordY() << setw(16) << nn2->getCoordZ();
			outcoord << endl << setw(8) << anum++ << setw(16) << n3->getCoordX() << setw(16) << n3->getCoordY() << setw(16) << n3->getCoordZ();

			std::ofstream outcoords("outcoords.k");
			outcoords << "*NODE";
			for (int j = 0; j<all_set->size(); j++)
			{
				for (int i = 0; i < all_set->at(j).size(); i++){
					outcoords << endl << setw(8) << anum++ << setw(16) << all_set->at(j).at(i)->getCoordX() << setw(16) << all_set->at(j).at(i)->getCoordY() << setw(16) << all_set->at(j).at(i)->getCoordZ();
					//outcoords << all_set->at(j)[i]->getId() << endl;
				}
			}
			outcoords << std::endl << "*END";
			outcoord << std::endl << "*END";

			for (int i = 0; i < all_set->size(); i++)
			for (int j = 0; j < all_set->at(i).size(); j++)
				finale.push_back(*(all_set->at(i)[j]));
			std::ofstream out("initial.k");
			anum = 1;
			out << "*NODE";
			out << endl << setw(8) << anum++ << setw(16) << n0->getCoordX() << setw(16) << n0->getCoordY() << setw(16) << n0->getCoordZ();
			out << endl << setw(8) << anum++ << setw(16) << n1->getCoordX() << setw(16) << n1->getCoordY() << setw(16) << n1->getCoordZ();
			out << endl << setw(8) << anum++ << setw(16) << n2->getCoordX() << setw(16) << n2->getCoordY() << setw(16) << n2->getCoordZ();
			out << endl << setw(8) << anum++ << setw(16) << n3->getCoordX() << setw(16) << n3->getCoordY() << setw(16) << n3->getCoordZ();
			out << std::endl << "*END";

			angle = rot_angle;
			std::vector<hbm::Contour*> SkinT;
			SkinT = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->brcont;
			std::cout << "Skin Size " << SkinT.size() << endl;
			for (size_t i = 0; i<SkinT.size(); i++)
			{
				vector<NodePtr> cur_contour = SkinT.at(i)->contour_points;
				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					SkinT.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				double gz = cent(cur_contour)->getCoordZ();
				std::cout << "     gz " << gz << std::endl;
				for (int j = 0; j <cstore->size(); j += 1)
				{
					std::cout << "     j " << j << std::endl;
					if (abs(vectors(cstore->at(minj)).a[2] - gz) > abs(vectors(cstore->at(j)).a[2] - gz))
						minj = j;
					//all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));

				}
				//if (i == 0)
				//	minj = cstore->size() - 1;
				double gz1 = 1e6;
				double gz2 = 1e6;
				gz = abs(vectors(cstore->at(minj)).a[2] - gz);
				if (minj < cstore->size() - 1)
					gz1 = abs(vectors(cstore->at(minj + 1)).a[2] - cent(cur_contour)->getCoordZ());
				if (minj > 0)
					gz2 = abs(vectors(cstore->at(minj - 1)).a[2] - cent(cur_contour)->getCoordZ());
				double flatj = 0;
				flatj = (gz2 < gz1) ? (minj - 1) : (minj + 1);
				//std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				vectors aa1 = vectors(cstore->at(flatj)).operator-(cstore->at(12));
				//std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				vectors aa2 = vectors(cent(all_set->at(flatj))).operator-(cstore->at(12));
				if (flatj == cstore->size() - 1) aa2 = aa1;
				//std::cout << gz << "  " << flatj << std::endl;
				//std::cout << "Haha " << (180 / 3.14159)*std::acos((min(gz1, gz2) / (gz + min(gz1, gz2)))*a1.dot(a2) / ((a1.mod()*a2.mod())) + (min(gz1, gz2) / (gz + flatj))*aa1.dot(aa2) / (aa1.mod()*aa2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					//std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					//if (minj!=0)
					if (i != 0)
						(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(aa1.dot(aa2) / ((aa1.mod()*aa2.mod()))), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					//std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					//head.at(i)->final_contour_points.push_back(**it);
					SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}

			std::vector<hbm::Contour*> head;

			head = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			std::cout << "head size" << head.size() << std::endl;

			for (size_t i = 0; i<head.size(); i++)
			{
				vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					head.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				double gz = cent(cur_contour)->getCoordZ();
				//std::cout << "     gz " << gz << std::endl;
				for (int j = 0; j <cstore->size(); j += 1)
				{
					//std::cout << "     j " << j << std::endl;
					if (abs(vectors(cstore->at(minj)).a[2] - gz) > abs(vectors(cstore->at(j)).a[2] - gz))
						minj = j;
					//all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));

				}
				//std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				//std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				//std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					//	std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					//	std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					head.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), head.begin(), head.end());

			std::vector<hbm::Contour*> neck;
			neck = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			//std::cout << "neck size" << neck.size() << std::endl;

			double for_hands = 0;
			for (int i = 0; i<neck.size(); i++)
			{
				vector<NodePtr> cur_contour = neck.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					neck.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				double gz = cent(cur_contour)->getCoordZ();
				std::cout << "     gz " << gz << std::endl;
				for (int j = 0; j <cstore->size(); j += 1)
				{
					std::cout << "     j " << j << std::endl;
					if (abs(vectors(cstore->at(minj)).a[2] - gz) > abs(vectors(cstore->at(j)).a[2] - gz))
						minj = j;
					//all_set->at(i)[j] = repo.perform_rotation(all_set->at(i)[j], (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L5)), vectors(cent(L5)).operator+(vectors(0, 2, 0)));

				}
				for_hands = minj;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					neck.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}

			SkinT.insert(SkinT.end(), neck.begin(), neck.end());



			std::vector<hbm::Contour*> upperhand1;
			//std::string name;
			//name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->name;
			upperhand1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->brcont;
			for (int i = 0; i<upperhand1.size(); i++)
			{
				vector<NodePtr> cur_contour = upperhand1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					upperhand1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					upperhand1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), upperhand1.begin(), upperhand1.end());
			std::vector<hbm::Contour*> elbow1;

			//name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->name;
			elbow1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointcont;
			for (int i = 0; i<elbow1.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					elbow1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), elbow1.begin(), elbow1.end());

			std::vector<hbm::Contour*> forearm1;
			//name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (int i = 0; i<forearm1.size(); i++)
			{
				vector<NodePtr> cur_contour = forearm1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forearm1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}

			SkinT.insert(SkinT.end(), forearm1.begin(), forearm1.end());

			std::vector<hbm::Contour*> forehand1;
			std::string  names1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			//	forehand1 = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			std::cout << "wrist " << names1 << std::endl;
			for (int i = 0; i<forehand1.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand1.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand1.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forehand1.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), forehand1.begin(), forehand1.end());


			std::vector<hbm::Contour*> upperhand;
			std::string name;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->name;
			upperhand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->brcont;

			for (int i = 0; i<upperhand.size(); i++)
			{
				vector<NodePtr> cur_contour = upperhand.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					upperhand.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					upperhand.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), upperhand.begin(), upperhand.end());

			std::vector<hbm::Contour*> elbow;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->name;
			elbow = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->jointcont;
			std::cout << name << "elbow\n";
			for (int i = 0; i<elbow.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;


				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					elbow.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), elbow.begin(), elbow.end());
			std::vector<hbm::Contour*> forearm;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (int i = 0; i<forearm.size(); i++)
			{
				vector<NodePtr> cur_contour = forearm.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forearm.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), forearm.begin(), forearm.end());

			std::vector<hbm::Contour*> forehand;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			std::cout << "wrist " << name << std::endl;

			for (int i = 0; i<forehand.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand.at(i)->contour_points;

				//vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->initial_contour_points.push_back(**it);
				}

				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, flexveca, flexvecb);

				//vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				int minj = 0;

				minj = for_hands;
				std::cout << minj << " minj\n";
				vectors a1 = vectors(cstore->at(minj)).operator-(cstore->at(12));
				std::cout << "where?\n";
				vectors a2 = vectors(cent(all_set->at(minj))).operator-(cstore->at(12));
				std::cout << "Haha " << (180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())) << std::endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it)
				{
					//head_arr.push_back(**it);
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					(*it) = repo.perform_rotation(*it, (-180 / 3.14159)*std::acos(a1.dot(a2) / (a1.mod()*a2.mod())), vectors(cent(L1)), vectors(cent(L1)).operator+(vectors(0, 2, 0)));
					std::cout << (*it)->getCoordX() << "  " << (*it)->getCoordY() << "  " << (*it)->getCoordZ() << "  \n";
					forehand.at(i)->final_contour_points.push_back(**it);
					//SkinT.at(i)->final_contour_points.push_back(**it);

				}
			}
			SkinT.insert(SkinT.end(), forehand.begin(), forehand.end());

			//			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_Flexion_Extension.k", true, false, head, all_bones_initial);
			//			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_Flexion_Extension_final_run.k", true, true, head, all_bones_final);



			repo.write_delaunay_input_file_contourCL("Neck_Flexion_Extension.k", true, false, SkinT, initial);
			repo.write_delaunay_input_file_contourCL("Neck_Flexion_Extension_final_run.k", true, true, SkinT, finale);

		};

		void MainRepositioning::repositionContours(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath, std::string joint_name){

			ContourCLj* cur_joint;
			cur_joint = meta_ent.ctrl_line.getJoint(joint_name); /// get pointer to current joint name

			std::vector<hbm::Contour*> upperhand;
			std::string name;
			std::vector<hbm::Contour*> thigh, knee, ankle_to_calf, ankle, foot, spline_contours;
			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->name;
			thigh = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->brcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->name;
			knee = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			ankle_to_calf = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->name;
			ankle = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			foot = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			spline_contours.insert(spline_contours.end(), thigh.begin(), thigh.end());

			spline_contours.insert(spline_contours.end(), knee.begin(), knee.end());
			std::cout << "size spline contours final: " << spline_contours.size() << std::endl;


			vector<string> flexion_axes = cur_joint->getFlexionAxisLanadmarks();     /// flexion axis at the specific joint

			std::cout << "size of flexion axis landmarks " << cur_joint->flexionaxeslandmarks.size() << std::endl;

			Coord coorda, coordb;  /// flexion axis landmarks
			coorda = meta_ent.landmark(flexion_axes.at(0)).position(fem);
			coordb = meta_ent.landmark(flexion_axes.at(1)).position(fem);
			std::cout << "flexion axis medial " << coorda[0] << ": " << coorda[1] << ": " << coorda[2] << std::endl;

			vectors flexion_axis_medialpt(coorda[0], coorda[1], coorda[2]);
			vectors flexion_axis_lateralpt(coordb[0], coordb[1], coordb[2]);

			std::vector<double> flexionaxis;  ///flexion axis
			std::vector<double> changept;   /// midpoint of the flexion axis

			for (size_t cordcount = 0; cordcount < 3; cordcount++){
				flexionaxis.push_back(coorda[cordcount] - coordb[cordcount]);
				changept.push_back((coorda[cordcount] + coordb[cordcount]) / 2);
			}
			for (size_t cordcount = 0; cordcount < 3; cordcount++){
				std::cout << "flexion axis vector: " <<  flexionaxis.at(0) << ": " << flexionaxis.at(1) << ": " << flexionaxis.at(2) << std::endl;
				std::cout << "reference planept" << changept.at(0) << ": " << changept.at(1) << ": " << changept.at(2) << std::endl;
			}



			spline_contours.at(0)->setContourCentroid();   ///caclulate centroid of the first contour at the joint for reference
			std::cout << "cont - centoid: " << spline_contours.at(spline_contours.size() - 1)->centroid.getCoordX() << ": " << spline_contours.at(spline_contours.size() - 1)->centroid.getCoordY() << ": " << spline_contours.at(spline_contours.size() - 1)->centroid.getCoordZ() << std::endl;
			std::vector<double> reference_sidept;  /// vector which store the centroid coordinates
			reference_sidept.push_back(spline_contours.at(spline_contours.size() - 1)->centroid.getCoordX());
			reference_sidept.push_back(spline_contours.at(spline_contours.size() - 1)->centroid.getCoordY());
			reference_sidept.push_back(spline_contours.at(spline_contours.size() - 1)->centroid.getCoordZ());
			std::cout << "reference sidept: " << reference_sidept.at(0) << ": " << reference_sidept.at(1) << ": " << reference_sidept.at(2) << std::endl;


//			spline_contours.at(spline_contours.size() - 1)->setABCDcontPlane();   /// set the A,B,C,D coefficients of the first contour

//			bool referencebool = trans.pointOnsameSideOfPlane(reference_sidept, changept, spline_contours.at(spline_contours.size() - 1)->abcd_contplane);  /// determines 

			vector<string> spline_info = cur_joint->getJointSplineVector();   /// information about p0,p1,t1 and t2 of spline at the current joint
			std::cout << "spline info size: " << spline_info.size() << std::endl;
			std::cout << "spline info 0: " << spline_info.at(0) << std::endl;
			std::cout << "spline info 1: " << spline_info.at(1) << std::endl;
			std::cout << "spline info 2: " << spline_info.at(2) << std::endl;
			std::cout << "spline info 3: " << spline_info.at(3) << std::endl;

			Coord coorde, coordf, tan1, tan2;  /// flexion axis landmarks
			coorde = meta_ent.landmark(spline_info.at(0)).position(fem);
			coordf = meta_ent.landmark(spline_info.at(1)).position(fem);
			std::cout << "P0 " << coorde[0] << ": " << coorde[1] << ": " << coorde[2] << std::endl;
			std::cout << "P1 " << coordf[0] << ": " << coordf[1] << ": " << coordf[2] << std::endl;



			tan1 = meta_ent.landmark(spline_info.at(0)).position(fem) - meta_ent.landmark(spline_info.at(2)).position(fem);
			tan1 = tan1 / 1.5;
			tan2 = meta_ent.landmark(spline_info.at(3)).position(fem) - meta_ent.landmark(spline_info.at(1)).position(fem);
			tan2 = tan2 / 1.2;
			std::vector<Coord> spline_coord;
			for (size_t i = 0; i < spline_info.size(); i++){
				std::cout << spline_info.at(i) << std::endl;
				if (i==2)
					spline_coord.push_back(tan1);
				else if (i==3)
					spline_coord.push_back(tan2);
				else
					spline_coord.push_back(meta_ent.landmark(spline_info.at(i)).position(fem));
			}

			std::ofstream kneelsplinecpp("kneelsplinecpp.txt");
			for (int i = 0; i < spline_coord.size(); i++){
				kneelsplinecpp << spline_coord.at(i);
			}
			kneelsplinecpp << std::endl;
			kneelsplinecpp << cur_joint->spline_tangent.at(0);
			kneelsplinecpp << cur_joint->spline_tangent.at(1);

			Eigen::MatrixXd bezier_pts_mat(4, 3);
			bezier_pts_mat = repo.getBezierControlPoints(spline_coord);  /// bezier control points for given hermite spline (spline in form of two pints and two tangents)
			std::cout << "bezier P0: " << bezier_pts_mat(0, 0) << ": " << bezier_pts_mat(0, 1) << ": " << bezier_pts_mat(0, 2);
			std::cout << "bezier P1: " << bezier_pts_mat(3, 0) << ": " << bezier_pts_mat(3, 1) << ": " << bezier_pts_mat(3, 2);

			std::cout << "3";


			std::ofstream ini_contourfile("ini_contourfile.k");
			ini_contourfile << "*NODE";
			std::ofstream final_contourfile("final_contourfile.k");
			final_contourfile << "*NODE";
			int knum = 0;

			for (size_t contour_count = 0; contour_count < spline_contours.size(); contour_count++){


				std::cout << "5";
				vector<NodePtr> cur_contour, rotated_contour;

				spline_contours.at(contour_count)->setContourCentroid();
				cur_contour = spline_contours.at(contour_count)->contour_points;
				
				std::vector<double> cur_cent;
				cur_cent.push_back(spline_contours.at(contour_count)->centroid.getCoordX());
				cur_cent.push_back(spline_contours.at(contour_count)->centroid.getCoordY());
				cur_cent.push_back(spline_contours.at(contour_count)->centroid.getCoordZ());

				spline_contours.at(contour_count)->setABCDcontPlane();
				spline_contours.at(contour_count)->setUvalue(repo.uOfContour(bezier_pts_mat, spline_contours.at(contour_count)->abcd_contplane));

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it){
					spline_contours.at(contour_count)->initial_contour_points.push_back(**it);
				}

				for (int j = 0; j < spline_contours.at(contour_count)->initial_contour_points.size(); j++){
					ini_contourfile << std::endl << setw(8) << knum++ << setw(16) << spline_contours.at(contour_count)->initial_contour_points.at(j).getCoordX() << setw(16) << spline_contours.at(contour_count)->initial_contour_points.at(j).getCoordY() << setw(16) << spline_contours.at(contour_count)->initial_contour_points.at(j).getCoordZ();
				}

				std::cout << contour_count << " u value: " << spline_contours.at(contour_count)->uvalue << std::endl;

				if (spline_contours.at(contour_count)->uvalue >= 0 && spline_contours.at(contour_count)->uvalue < 1){

//					vectors distal_point(spline_coord.at(0)[0], spline_coord.at(0)[1], spline_coord.at(0)[2]);
//					vectors proximal_point(spline_coord.at(2)[0], spline_coord.at(2)[1], spline_coord.at(2)[2]);
					 
					vectors contours_parallel_axis_a(cur_cent.at(0), cur_cent.at(1), cur_cent.at(2));
					vectors contours_parallel_axis_b = contours_parallel_axis_a + flexion_axis_lateralpt - flexion_axis_medialpt;

					std::cout << contour_count << " u value: " << spline_contours.at(contour_count)->uvalue << std::endl;

					if (contour_count == 0){
						std::cout << contour_count << " u value: SAME SIDE " << spline_contours.at(contour_count)->uvalue << std::endl;
						std::cout << "flexion angle: " << spline_contours.at(contour_count)->uvalue*flexion_angle << std::endl;
						rotated_contour = repo.rotate_this_contour(&cur_contour, spline_contours.at(contour_count)->uvalue*flexion_angle, contours_parallel_axis_a, contours_parallel_axis_b);
					}
					else if (contour_count == spline_contours.size() - 1){
						std::cout << contour_count << " u value: OPPOSITE SIDE " << spline_contours.at(contour_count)->uvalue << std::endl;
						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, flexion_axis_medialpt, flexion_axis_lateralpt);
						double angle_corr = flexion_angle - spline_contours.at(contour_count)->uvalue*flexion_angle;
						rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a, contours_parallel_axis_b);
						std::cout << "flexion angle: " << spline_contours.at(contour_count)->uvalue*flexion_angle << std::endl;
						std::cout << "-angle_corr: " << -angle_corr;
					}
					else{
						if (trans.pointOnsameSideOfPlane(reference_sidept, changept, spline_contours.at(contour_count)->abcd_contplane)){
							std::cout << contour_count << " u value: SAME SIDE " << spline_contours.at(contour_count)->uvalue << std::endl;
							rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, flexion_axis_medialpt, flexion_axis_lateralpt);
							double angle_corr = flexion_angle - spline_contours.at(contour_count)->uvalue*flexion_angle;
							rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a, contours_parallel_axis_b);
							std::cout << "flexion angle: " << spline_contours.at(contour_count)->uvalue*flexion_angle << std::endl;
							std::cout << "-angle_corr: " << -angle_corr;
						}
						else{
							std::cout << contour_count << " u value: OPPOSITE SIDE " << spline_contours.at(contour_count)->uvalue << std::endl;
							rotated_contour = repo.rotate_this_contour(&cur_contour, spline_contours.at(contour_count)->uvalue*flexion_angle, contours_parallel_axis_a, contours_parallel_axis_b);
							std::cout << "flexion angle: " << spline_contours.at(contour_count)->uvalue*flexion_angle << std::endl;
						}
					}
					

				}
				else{
					std::cout << "contour no: " << contour_count << "  u value out of range" << std::endl;
				}

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it){
					spline_contours.at(contour_count)->final_contour_points.push_back(**it);
				}


				for (int j = 0; j < spline_contours.at(contour_count)->final_contour_points.size(); j++){
					final_contourfile << std::endl << setw(8) << knum++ << setw(16) << spline_contours.at(contour_count)->final_contour_points.at(j).getCoordX() << setw(16) << spline_contours.at(contour_count)->final_contour_points.at(j).getCoordY() << setw(16) << spline_contours.at(contour_count)->final_contour_points.at(j).getCoordZ();
				}

				std::cout << "5";

			}
		
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			
			


		}

        void MainRepositioning::Left_Knee_Spline_RepositioningcontourCL(double flexion_angle, FEModel& fem,
                                                                        Metadata& meta_ent, string tmpPath){
			std::string name;
			std::vector<hbm::Contour*> thigh, knee, ankle_to_calf, ankle, foot;
			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->name;
			thigh = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->brcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->name;
			knee = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			ankle_to_calf = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->name;
			ankle = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			foot = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
//			flexion_angle = 58.328 - flexion_angle;

			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			Id id;
			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size_t;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "lateral_condyle_of_left_femur");
			double cdx = fem.get<Node>(*nid_content.begin())->getCoordX();

			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "medial_condyle_left_femur");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);
			

			double diffx, diffy, diffz;


			///
			/// femur_anatomical_axis : b-knee , a-hip     femur_anatomical_axis_b_left: distal
			///


			nid_content = repo.getLandmarks(fem, meta_ent, "distal_diaphysis_of_left_femur");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_b(coord[0], coord[1], coord[2]);
//			std::cout << "7" << std::endl;

			Node* femur_anatomical_axis_b_leftptr = new Node;
			NodePtr femur_anatomical_axis_b_left(femur_anatomical_axis_b_leftptr);	//		NodePtr femur_anatomical_axis_b_left;
//			std::cout << "A" << std::endl;
			id = femur_anatomical_axis_b_left->getId(); //piper id attributed to the new node
//			std::cout << "b" << std::endl;
//			std::cout << femur_anatomical_axis_b.a[0] << "   " << femur_anatomical_axis_b.a[1] << "  "  << femur_anatomical_axis_b.a[2] << std::endl;
			
			femur_anatomical_axis_b_left->setCoord(femur_anatomical_axis_b.a[0], femur_anatomical_axis_b.a[1], femur_anatomical_axis_b.a[2]);
//			std::cout << "8" << std::endl;


			nid_content = repo.getLandmarks(fem, meta_ent, "proximal_diaphysis_of_left_femur");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a(coord[0], coord[1], coord[2]);
//			std::cout << "9" << std::endl;


			diffx = femur_anatomical_axis_b.a[0] - femur_anatomical_axis_a.a[0];
			diffx = femur_anatomical_axis_b.a[1] - femur_anatomical_axis_a.a[1];
			diffx = femur_anatomical_axis_b.a[2] - femur_anatomical_axis_a.a[2];

			Node* femur_anatomical_axis_a_leftptr = new Node;
			NodePtr femur_anatomical_axis_a_left(femur_anatomical_axis_a_leftptr);
//			std::cout << "10" << std::endl;

			id = femur_anatomical_axis_a_left->getId(); //piper id attributed to the new node
//			std::cout << "11" << std::endl;
			femur_anatomical_axis_a_left->setCoord(diffx, diffy, diffz);
//			std::cout << "12" << std::endl;
//			std::cout << "femur_anatom" << femur_anatomical_axis_a_left->getCoordX() << std::endl;



			///
			/// tibia_anatomical_axis : b-knee , a-foot
			///

			nid_content = repo.getLandmarks(fem, meta_ent, "distal_diaphysis_of_left_tibia");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors tibia_anatomical_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "proximal_diaphysis_of_left_tibia");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors tibia_anatomical_axis_b(coord[0], coord[1], coord[2]);


			diffx = tibia_anatomical_axis_a.a[0] - tibia_anatomical_axis_b.a[0];
			diffx = tibia_anatomical_axis_a.a[1] - tibia_anatomical_axis_b.a[1];
			diffx = tibia_anatomical_axis_a.a[2] - tibia_anatomical_axis_b.a[2];

			Node* tibia_anatomical_axis_b_leftptr = new Node();
			NodePtr tibia_anatomical_axis_b_left(tibia_anatomical_axis_b_leftptr);
			id = tibia_anatomical_axis_b_left->getId(); //piper id attributed to the new node
			tibia_anatomical_axis_b_left->setCoord(tibia_anatomical_axis_b.a[0], tibia_anatomical_axis_b.a[1], tibia_anatomical_axis_b.a[2]);

			Node* tibia_anatomical_axis_a_leftptr = new Node();
			NodePtr tibia_anatomical_axis_a_left(tibia_anatomical_axis_a_leftptr);
			id = tibia_anatomical_axis_a_left->getId(); //piper id attributed to the new node
			tibia_anatomical_axis_a_left->setCoord(diffx, diffy, diffz);

			static vectors patella_flexion_axis_a = femur_flexion_axis_a;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b;



			std::vector<NodePtr> bezier_vector_pts;
			bezier_vector_pts.push_back(femur_anatomical_axis_b_left);
			bezier_vector_pts.push_back(tibia_anatomical_axis_b_left);
			bezier_vector_pts.push_back(femur_anatomical_axis_a_left);
			bezier_vector_pts.push_back(tibia_anatomical_axis_a_left);

//			std::ofstream Node_info("Node_info.txt");
/*			Node_info << femur_anatomical_axis_b_left->getCoordX() << "  " << femur_anatomical_axis_b_left->getCoordY() << "  " << femur_anatomical_axis_b_left->getCoordZ() << endl;
			Node_info << tibia_anatomical_axis_b_left->getCoordX() << "  " << tibia_anatomical_axis_b_left->getCoordY() << "  " << tibia_anatomical_axis_b_left->getCoordZ() << endl;
			Node_info << femur_anatomical_axis_a_left->getCoordX() << "  " << femur_anatomical_axis_a_left->getCoordY() << "  " << femur_anatomical_axis_a_left->getCoordZ() << endl;
			Node_info << tibia_anatomical_axis_a_left->getCoordX() << "  " << tibia_anatomical_axis_a_left->getCoordY() << "  " << tibia_anatomical_axis_a_left->getCoordZ() << endl;
*/
			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);
			Bezier_pts_mat = repo.Control_pts_bezier(bezier_vector_pts);




//			Node_info << endl << "bezier pts" << Bezier_pts_mat << endl;


//			std::ofstream uparam("tvalue.txt");

			//			a.insert(std::end(a), std::begin(b), std::end(b));
			std::vector<hbm::Contour*> Left_Foot;
			foot.insert(foot.end(), ankle.begin(), ankle.end());

			/**
			* Step 5
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Foot Contours  )
			* Transform (rotate) Foot region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Foot Contours  )
			*/
			size_t = foot.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = foot.at(j)->contour_points;
				foot.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					foot.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					foot.at(j)->final_contour_points.push_back(**it);
				}
				foot.at(j)->modified_contour_points = rotated_contour;
			}

			std::vector<double> abcd_contplane;
			double tvalue;
//			std::ofstream angles_knee("angles_knee.txt");
			/**
			* Step 6
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Thigh Contours  )
			* Transform (rotate) Thigh region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Thigh Contours  )
			*/


			size_t = thigh.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = thigh.at(j)->contour_points;
				thigh.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					thigh.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*thigh.at(j));

				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "femur : " << endl;
//				uparam << j << "  " << tvalue << endl;



				/*			vector<NodePtr> plane_temp;
				thigh.at(j)->get_points_for_plane();
				plane_temp = thigh.at(j)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
				//	vectors CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);
				//	contours_parallel_axis_a = CC;
				//	contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
				//	vector<NodePtr> cur_contour, rotated_contour;
				//	cur_contour = thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				//	rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);



				if (tvalue >= 0 && tvalue < 1){
					vector<NodePtr> plane_temp;
					thigh.at(j)->get_points_for_plane();
					plane_temp = thigh.at(j)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
					vectors CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);
					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
					cur_contour = thigh.at(j)->contour_points;
					double centx = thigh.at(j)->centroid.getCoordX();
					double centy = thigh.at(j)->centroid.getCoordY();
					double centz = thigh.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
					//					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
//					angles_knee << "femur:" << j << "   " << tvalue*flexion_angle << endl;
				}

				/*				if (tvalue >= 0 && tvalue < 1){
				rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				}
				*/
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					thigh.at(j)->final_contour_points.push_back(**it);
				}
				thigh.at(j)->modified_contour_points = rotated_contour;
			}

			thigh.insert(thigh.end(), foot.begin(), foot.end());

//			std::ofstream test_abcd("abcd.txt");
			Eigen::Matrix4d bezier_mat;  // N
			bezier_mat << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;

			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Knee Lower Contours  )
			* Transform (rotate) Knee Lower region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Lower Contours  )
			*/
			size_t = knee.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = knee.at(j)->contour_points;
				knee.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					knee.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*knee.at(j));
//				test_abcd << "abcd_contplane0" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "Knee : " << endl;
//				uparam << j << "  " << tvalue << endl;

				if (tvalue >= 0 && tvalue < 1){
					Node centi = knee.at(j)->centroid_calculation();
					double centx = knee.at(j)->centroid.getCoordX();
					double centy = knee.at(j)->centroid.getCoordY();
					double centz = knee.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;

					if (j < 4){
						Eigen::MatrixXd tvaluemat(1, 4);
						tvaluemat << tvalue*tvalue*tvalue, tvalue*tvalue, tvalue, 1;
						pointx = tvaluemat*bezier_mat*Bezier_pts_mat;
						double ax = pointx(0, 0);
						double ay = pointx(0, 1);
						double az = pointx(0, 2);
						vectors CC(ax, ay, az);
						contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
						cur_contour = knee.at(j)->contour_points;
						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
//						angles_knee << "knee_upper:" << j << "   " << tvalue*flexion_angle << endl;

					}
					else{

						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
						double angle_corr = flexion_angle - tvalue*flexion_angle;
						rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
//						angles_knee << "knee_lower:" << j << "   " << tvalue*flexion_angle << endl;

					}
				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
//					angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					knee.at(j)->final_contour_points.push_back(**it);
				}
				knee.at(j)->modified_contour_points = rotated_contour;
			}

			thigh.insert(thigh.end(), knee.begin(), knee.end());


			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Ankle To Calf Contours  )
			* Transform (rotate) Ankle To Calf region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Ankle To Calf Contours  )
			*/





			size_t = ankle_to_calf.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle_to_calf.at(j)->contour_points;
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle_to_calf.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "aNKLE_TO_CALF : " << endl;
//				uparam << j << "  " << tvalue << endl;



				if (tvalue > 0 && tvalue < 1){
					Node centi = ankle_to_calf.at(j)->centroid_calculation();
					double centx = ankle_to_calf.at(j)->centroid.getCoordX();
					double centy = ankle_to_calf.at(j)->centroid.getCoordY();
					double centz = ankle_to_calf.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;

					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					double angle_corr = flexion_angle - tvalue*flexion_angle;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
					//					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
//					angles_knee << "tibia:" << j << "   " << tvalue*flexion_angle << endl;

				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				}




				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle_to_calf.at(j)->final_contour_points.push_back(**it);
				}
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
			}

			thigh.insert(thigh.end(), ankle_to_calf.begin(), ankle_to_calf.end());

			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/

            repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_knee_contour.k", true, false, thigh, all_bones_initial);
            repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_knee_contour_final_run.k", true, true, thigh, all_bones_final);
		}


		void MainRepositioning::Right_Knee_Spline_RepositioningcontourCL(double flexion_angle, FEModel& fem, Metadata& meta_ent, string tmpPath){
			std::string name;
			std::vector<hbm::Contour*> thigh, knee, ankle_to_calf, ankle, foot;
			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->name;
			thigh = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->brcont;
//			std::cout << name << " contour count: " << thigh.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->name;
			knee = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->jointcont;
//			std::cout << name << " contour count: " << knee.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			ankle_to_calf = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
//			std::cout << name << " contour count: " << ankle_to_calf.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->name;
			ankle = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointcont;
//			std::cout << name << " contour count: " << ankle.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			foot = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
//			std::cout << name << " contour count: " << foot.size() << std::endl;
		
			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			Id id;
			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size_t;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "medial_consdyle_of_right_femur");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "lateral_condyle_of_right_femur");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_a_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_twist_axis_b_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_a_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "calf_contours_twist_axis_b_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b(coord[0], coord[1], coord[2]);


			double diffx, diffy, diffz;


			///
			/// femur_anatomical_axis : b-knee , a-hip     femur_anatomical_axis_b_left: distal
			///


			nid_content = repo.getLandmarks(fem, meta_ent, "distal_diaphysis_of_right_femur");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_b(coord[0], coord[1], coord[2]);

			NodePtr femur_anatomical_axis_b_left(new Node);
			id = femur_anatomical_axis_b_left->getId(); //piper id attributed to the new node
			femur_anatomical_axis_b_left->setCoord(femur_anatomical_axis_b.a[0], femur_anatomical_axis_b.a[1], femur_anatomical_axis_b.a[2]);


			nid_content = repo.getLandmarks(fem, meta_ent, "proximal_diaphysis_of_right_femur");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a(coord[0], coord[1], coord[2]);


			diffx = femur_anatomical_axis_b.a[0] - femur_anatomical_axis_a.a[0];
			diffx = femur_anatomical_axis_b.a[1] - femur_anatomical_axis_a.a[1];
			diffx = femur_anatomical_axis_b.a[2] - femur_anatomical_axis_a.a[2];


			NodePtr femur_anatomical_axis_a_left(new Node);
			id = femur_anatomical_axis_a_left->getId(); //piper id attributed to the new node
			femur_anatomical_axis_a_left->setCoord(diffx, diffy, diffz);
//			std::cout << "femur_anatom" << femur_anatomical_axis_a_left->getCoordX() << std::endl;



			///
			/// tibia_anatomical_axis : b-knee , a-foot
			///

			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfr_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors tibia_anatomical_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfr_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors tibia_anatomical_axis_b(coord[0], coord[1], coord[2]);


			diffx = tibia_anatomical_axis_a.a[0] - tibia_anatomical_axis_b.a[0];
			diffx = tibia_anatomical_axis_a.a[1] - tibia_anatomical_axis_b.a[1];
			diffx = tibia_anatomical_axis_a.a[2] - tibia_anatomical_axis_b.a[2];


			NodePtr tibia_anatomical_axis_b_left(new Node);
			id = tibia_anatomical_axis_b_left->getId(); //piper id attributed to the new node
			tibia_anatomical_axis_b_left->setCoord(tibia_anatomical_axis_b.a[0], tibia_anatomical_axis_b.a[1], tibia_anatomical_axis_b.a[2]);

			NodePtr tibia_anatomical_axis_a_left(new Node);
			id = tibia_anatomical_axis_a_left->getId(); //piper id attributed to the new node
			tibia_anatomical_axis_a_left->setCoord(diffx, diffy, diffz);

			static vectors patella_flexion_axis_a = femur_flexion_axis_a;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b;



			std::vector<NodePtr> bezier_vector_pts;
			bezier_vector_pts.push_back(femur_anatomical_axis_b_left);
			bezier_vector_pts.push_back(tibia_anatomical_axis_b_left);
			bezier_vector_pts.push_back(femur_anatomical_axis_a_left);
			bezier_vector_pts.push_back(tibia_anatomical_axis_a_left);

/*			std::ofstream Node_info("Node_info.txt");
			Node_info << femur_anatomical_axis_b_left->getCoordX() << "  " << femur_anatomical_axis_b_left->getCoordY() << "  " << femur_anatomical_axis_b_left->getCoordZ() << endl;
			Node_info << tibia_anatomical_axis_b_left->getCoordX() << "  " << tibia_anatomical_axis_b_left->getCoordY() << "  " << tibia_anatomical_axis_b_left->getCoordZ() << endl;
			Node_info << femur_anatomical_axis_a_left->getCoordX() << "  " << femur_anatomical_axis_a_left->getCoordY() << "  " << femur_anatomical_axis_a_left->getCoordZ() << endl;
			Node_info << tibia_anatomical_axis_a_left->getCoordX() << "  " << tibia_anatomical_axis_a_left->getCoordY() << "  " << tibia_anatomical_axis_a_left->getCoordZ() << endl;
*/
			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);
			Bezier_pts_mat = repo.Control_pts_bezier(bezier_vector_pts);




//			Node_info << endl << "bezier pts" << Bezier_pts_mat << endl;


			/**
			* Step 1 :
			* 
			*/


//			std::ofstream uparam("tvalue.txt");

//			a.insert(std::end(a), std::begin(b), std::end(b));
			std::vector<hbm::Contour*> Left_Foot;
			foot.insert(foot.end(), ankle.begin(), ankle.end());

			/**
			* Step 5
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Foot Contours  )
			* Transform (rotate) Foot region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Foot Contours  )
			*/
			size_t = foot.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = foot.at(j)->contour_points;
				foot.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					foot.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					foot.at(j)->final_contour_points.push_back(**it);
				}
				foot.at(j)->modified_contour_points = rotated_contour;
			}

			std::vector<double> abcd_contplane;
			double tvalue;
//			std::ofstream angles_knee("angles_knee.txt");
			/**
			* Step 6
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Thigh Contours  )
			* Transform (rotate) Thigh region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Thigh Contours  )
			*/


			size_t = thigh.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = thigh.at(j)->contour_points;
				thigh.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					thigh.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*thigh.at(j));

				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "femur : " << endl;
//				uparam << j << "  " << tvalue << endl;



				/*			vector<NodePtr> plane_temp;
				thigh.at(j)->get_points_for_plane();
				plane_temp = thigh.at(j)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
				//	vectors CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);
				//	contours_parallel_axis_a = CC;
				//	contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
				//	vector<NodePtr> cur_contour, rotated_contour;
				//	cur_contour = thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				//	rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);



				if (tvalue >= 0 && tvalue < 1){
					vector<NodePtr> plane_temp;
					thigh.at(j)->get_points_for_plane();
					plane_temp = thigh.at(j)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
					vectors CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a, femur_anatomical_axis_b);
					contours_parallel_axis_a = CC;
					contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
					cur_contour = thigh.at(j)->contour_points;
					double centx = thigh.at(j)->centroid.getCoordX();
					double centy = thigh.at(j)->centroid.getCoordY();
					double centz = thigh.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
					//					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
//					angles_knee << "femur:" << j << "   " << tvalue*flexion_angle << endl;
				}

				/*				if (tvalue >= 0 && tvalue < 1){
				rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				}
				*/
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					thigh.at(j)->final_contour_points.push_back(**it);
				}
				thigh.at(j)->modified_contour_points = rotated_contour;
			}

			thigh.insert(thigh.end(), foot.begin(), foot.end());

//			std::ofstream test_abcd("abcd.txt");
			Eigen::Matrix4d bezier_mat;  // N
			bezier_mat << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;

			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Knee Lower Contours  )
			* Transform (rotate) Knee Lower region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Lower Contours  )
			*/
			size_t = knee.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = knee.at(j)->contour_points;
				knee.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					knee.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*knee.at(j));
//				test_abcd << "abcd_contplane0" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "Knee : " << endl;
//				uparam << j << "  " << tvalue << endl;

				if (tvalue >= 0 && tvalue < 1){
					Node centi = knee.at(j)->centroid_calculation();
					double centx = knee.at(j)->centroid.getCoordX();
					double centy = knee.at(j)->centroid.getCoordY();
					double centz = knee.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;

					if (j < 4){
						Eigen::MatrixXd tvaluemat(1, 4);
						tvaluemat << tvalue*tvalue*tvalue, tvalue*tvalue, tvalue, 1;
						pointx = tvaluemat*bezier_mat*Bezier_pts_mat;
						double ax = pointx(0, 0);
						double ay = pointx(0, 1);
						double az = pointx(0, 2);
						vectors CC(ax, ay, az);
						contours_parallel_axis_b = CC + femur_flexion_axis_b - femur_flexion_axis_a;
						cur_contour = knee.at(j)->contour_points;
						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
//						angles_knee << "knee_upper:" << j << "   " << tvalue*flexion_angle << endl;

					}
					else{

						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
						double angle_corr = flexion_angle - tvalue*flexion_angle;
						rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
//						angles_knee << "knee_lower:" << j << "   " << tvalue*flexion_angle << endl;

					}
				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
//					angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					knee.at(j)->final_contour_points.push_back(**it);
				}
				knee.at(j)->modified_contour_points = rotated_contour;
			}

			thigh.insert(thigh.end(), knee.begin(), knee.end());


			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Ankle To Calf Contours  )
			* Transform (rotate) Ankle To Calf region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Ankle To Calf Contours  )
			*/


			


			size_t = ankle_to_calf.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle_to_calf.at(j)->contour_points;
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle_to_calf.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "aNKLE_TO_CALF : " << endl;
//				uparam << j << "  " << tvalue << endl;



				if (tvalue > 0 && tvalue < 1){
					Node centi = ankle_to_calf.at(j)->centroid_calculation();
					double centx = ankle_to_calf.at(j)->centroid.getCoordX();
					double centy = ankle_to_calf.at(j)->centroid.getCoordY();
					double centz = ankle_to_calf.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;

					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					double angle_corr = flexion_angle - tvalue*flexion_angle;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
					//					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
//					angles_knee << "tibia:" << j << "   " << tvalue*flexion_angle << endl;

				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				}
				



				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle_to_calf.at(j)->final_contour_points.push_back(**it);
				}
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
			}

			thigh.insert(thigh.end(), ankle_to_calf.begin(), ankle_to_calf.end());

			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
			


			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_knee_contour.k", true, false, thigh, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_knee_contour_final_run.k", true, true, thigh, all_bones_final);
		}


		void MainRepositioning::RightElbowBoneRepos(double angle, FEModel& fem1 , hbm::FEModel const& fem, Metadata& meta_ent){

			NodePtr ax1(new Node);
			NodePtr ax2(new Node);
			SId nid_content;

			//nid_content = repo.getLandmarks(fem1, meta_ent, flexion_axis_1);
			//ax1 = fem1.get<Node>(*nid_content.begin());
			//nid_content = repo.getLandmarks(fem1, meta_ent, flexion_axis_2);
			//ax2 = fem1.get<Node>(*nid_content.begin());
//			ax1;
//			ax2;
			Id id = ax1->getId(); //piper id attributed to the new node
			double axx, axy, axz;
			axx = 19.895;
			axy = +208.383;
			axz = -224.504;
			ax2->setCoord(axx, axy, axz);
			axy = +248.383;
			ax1->setCoord(axx, axy, axz);


			VId radius, ulna, hand, humerus;
			meta_ent.entity("Right_radius").getEntityNodesIds(fem, radius);
			meta_ent.entity("Right_ulna").getEntityNodesIds(fem, ulna);
			meta_ent.entity("Right_hand_skeleton").getEntityNodesIds(fem, hand);
			meta_ent.entity("Right_humerus").getEntityNodesIds(fem, humerus);
			


			//mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
			//diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
			for (auto it = radius.begin(); it != radius.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}
			for (auto it = hand.begin(); it != hand.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}
			
			for (auto it = ulna.begin(); it != ulna.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}

		}

		void MainRepositioning::LeftWristFlexion(double angle, FEModel& fem1, hbm::FEModel const& fem, Metadata& meta_ent){

			NodePtr ax1(new Node);
			NodePtr ax2(new Node);
			SId nid_content;

			Id id = ax1->getId(); //piper id attributed to the new node
			Coord flexa = meta_ent.landmark("wrist_flexion_axis_a_left").position(fem1);
			ax1->setCoord(flexa[0],flexa[1],flexa[2]);
			Coord flexb = meta_ent.landmark("wrist_flexion_axis_b_left").position(fem1);
			ax2->setCoord(flexb[0],flexb[1],flexb[2]);


			VId left_hand_skele;
			meta_ent.entity("Left_hand_skeleton").getEntityNodesIds(fem, left_hand_skele);



			for (auto it = left_hand_skele.begin(); it != left_hand_skele.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}

		}

		void MainRepositioning::RightWristFlexion(double angle, FEModel& fem1, hbm::FEModel const& fem, Metadata& meta_ent){

			NodePtr ax1(new Node);
			NodePtr ax2(new Node);
			SId nid_content;

			Id id = ax1->getId(); //piper id attributed to the new node
			Coord flexa = meta_ent.landmark("wrist_flexion_axis_a_right").position(fem1);
			ax1->setCoord(flexa[0], flexa[1], flexa[2]);
			Coord flexb = meta_ent.landmark("wrist_flexion_axis_b_right").position(fem1);
			ax2->setCoord(flexb[0], flexb[1], flexb[2]);


			VId left_hand_skele;
			meta_ent.entity("Right_hand_skeleton").getEntityNodesIds(fem, left_hand_skele);



			for (auto it = left_hand_skele.begin(); it != left_hand_skele.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}

		}

		void MainRepositioning::LeftWristFlexionContourCL(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath){

			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */

			Coord flexa = meta_ent.landmark("wrist_flexion_axis_a_left").position(fem);
			Coord flexb = meta_ent.landmark("wrist_flexion_axis_b_left").position(fem);

			vectors axis1(flexa[0], flexa[1], flexa[2]);
			vectors axis2(flexb[0], flexb[1], flexb[2]);

			std::string name;
			std::vector<hbm::Contour*> forehand;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			size_t no = forehand.size() - 6;
			for (size_t i = 0; i<forehand.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->initial_contour_points.push_back(**it);
				}

				Node centi = forehand.at(i)->centroid_calculation();
				double centx = forehand.at(i)->centroid.getCoordX();
				double centy = forehand.at(i)->centroid.getCoordY();
				double centz = forehand.at(i)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + axis2 - axis1;

				
				if (i == no){
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle / 3, contours_parallel_axis_a1, contours_parallel_axis_b1);
				}
				else if (i == (no-1)){
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*2 / 3, contours_parallel_axis_a1, contours_parallel_axis_b1);
				}
				else if(i == (no-2)){
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*0.80, axis1, axis2);
				}
				else{
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, axis1, axis2);
				}

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					forehand.at(i)->final_contour_points.push_back(**it);
				}
			}



			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;



			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_wrist_contour.k", true, false, forehand, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_wrist_final_run.k", true, true, forehand, all_bones_final);


		}
		void MainRepositioning::RightWristFlexionContourCL(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath){

			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */

			Coord flexa = meta_ent.landmark("wrist_flexion_axis_a_right").position(fem);
			Coord flexb = meta_ent.landmark("wrist_flexion_axis_b_right").position(fem);

			vectors axis1(flexa[0], flexa[1], flexa[2]);
			vectors axis2(flexb[0], flexb[1], flexb[2]);

			std::string name;
			std::vector<hbm::Contour*> forehand;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;


			size_t no = forehand.size() - 6;
			for (size_t i = 0; i<forehand.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->initial_contour_points.push_back(**it);
				}

				Node centi = forehand.at(i)->centroid_calculation();
				double centx = forehand.at(i)->centroid.getCoordX();
				double centy = forehand.at(i)->centroid.getCoordY();
				double centz = forehand.at(i)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + axis2 - axis1;


				if (i == no){
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle / 3, contours_parallel_axis_a1, contours_parallel_axis_b1);
				}
				else if (i == (no - 1)){
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle * 2 / 3, contours_parallel_axis_a1, contours_parallel_axis_b1);
				}
				else if (i == (no - 2)){
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*0.80, axis1, axis2);
				}
				else{
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, axis1, axis2);
				}

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					forehand.at(i)->final_contour_points.push_back(**it);
				}
			}



			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;



			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_wrist_contour.k", true, false, forehand, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_wrist_final_run.k", true, true, forehand, all_bones_final);


		}


		void MainRepositioning::LeftElbowBoneRepos(double angle, FEModel& fem1, hbm::FEModel const& fem, Metadata& meta_ent){

			NodePtr ax1(new Node);
			NodePtr ax2(new Node);
			SId nid_content;

			//nid_content = repo.getLandmarks(fem1, meta_ent, flexion_axis_1);
			//ax1 = fem1.get<Node>(*nid_content.begin());
			//nid_content = repo.getLandmarks(fem1, meta_ent, flexion_axis_2);
			//ax2 = fem1.get<Node>(*nid_content.begin());
//			ax1;
//			ax2;
			Id id = ax1->getId(); //piper id attributed to the new node
			double axx, axy, axz;
			axx = 19.895;
			axy = -248.383;
			axz = -224.504;
			ax2->setCoord(axx, axy, axz);
			axy = -208.383;
			ax1->setCoord(axx, axy, axz);


			VId radius, ulna, hand, humerus;
			meta_ent.entity("Left_radius").getEntityNodesIds(fem, radius);
			meta_ent.entity("Left_ulna").getEntityNodesIds(fem, ulna);
			meta_ent.entity("Left_hand_skeleton").getEntityNodesIds(fem, hand);
			meta_ent.entity("Left_humerus").getEntityNodesIds(fem, humerus);

			for (auto it = radius.begin(); it != radius.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}
			for (auto it = hand.begin(); it != hand.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}

			for (auto it = ulna.begin(); it != ulna.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}

		}


		void MainRepositioning::RightElbowContourCL(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath){

			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			double axx, axy, axz;

			axx = 19.895;
			axy = 208.383;
			axz = -224.504;

			vectors axis2(axx, axy, axz);
			axy = 248.383;
			vectors axis1(axx, axy, axz);

			std::vector<hbm::Contour*> upperhand;
			std::string name;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->name;
			upperhand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->brcont;

			std::vector<hbm::Contour*> elbow;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->name;
			elbow = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->jointcont;

			std::vector<hbm::Contour*> forearm;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;


			std::vector<hbm::Contour*> forehand;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;


			nid_content = repo.getLandmarks(fem, meta_ent, "elbow_flex_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors elbow_flexion_axis_a(coord[0], coord[1], coord[2]);


			nid_content = repo.getLandmarks(fem, meta_ent, "elbow_flex_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors elbow_flexion_axis_b(coord[0], coord[1], coord[2]);


			for (int i = 0; i<upperhand.size(); i++)
			{
				vector<NodePtr> cur_contour = upperhand.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					upperhand.at(i)->initial_contour_points.push_back(**it);
				}

			

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					upperhand.at(i)->final_contour_points.push_back(**it);
				}
			}


			for (int i = 0; i<forearm.size(); i++)
			{
				vector<NodePtr> cur_contour = forearm.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm.at(i)->initial_contour_points.push_back(**it);
				}

			
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, axis1, axis2);


				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					forearm.at(i)->final_contour_points.push_back(**it);
				}
			}

			upperhand.insert(upperhand.end(), forearm.begin(), forearm.end());

			for (int i = 0; i<elbow.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow.at(i)->initial_contour_points.push_back(**it);
				}

				if (i < 4){
					Node cent;
					cent = elbow.at(i)->centroid_calculation();
					double centx = elbow.at(i)->centroid.getCoordX();
					double centy = elbow.at(i)->centroid.getCoordY();
					double centz = elbow.at(i)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + axis1 - axis2;
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*i / 7, contours_parallel_axis_a1, contours_parallel_axis_b1);
				}
				else{
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*i / 7, axis1, axis2);
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					elbow.at(i)->final_contour_points.push_back(**it);
				}
			}


			upperhand.insert(upperhand.end(), elbow.begin(), elbow.end());

	
			for (int i = 0; i<forehand.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->initial_contour_points.push_back(**it);
				}


				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, axis1, axis2);


				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					forehand.at(i)->final_contour_points.push_back(**it);
				}
			}

			upperhand.insert(upperhand.end(), forehand.begin(), forehand.end());


			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;


			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_elbow_contour.k", true, false, upperhand, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_elbow_final_run.k", true, true, upperhand, all_bones_final);


		}

		void MainRepositioning::LeftElbowContourCL(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath){

			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			double axx, axy, axz;

			axx = 19.895;
			axy = -248.383;
			axz = -224.504;

			vectors axis2(axx, axy, axz);
			axy = -208.383;
			vectors axis1(axx, axy, axz);

			std::vector<hbm::Contour*> upperhand;
			std::string name;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->name;
			upperhand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->brcont;

			std::vector<hbm::Contour*> elbow;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->name;
			elbow = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointcont;

			std::vector<hbm::Contour*> forearm;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			std::vector<hbm::Contour*> forehand;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			nid_content = repo.getLandmarks(fem, meta_ent, "elbow_flex_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors elbow_flexion_axis_a(coord[0], coord[1], coord[2]);


			nid_content = repo.getLandmarks(fem, meta_ent, "elbow_flex_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors elbow_flexion_axis_b(coord[0], coord[1], coord[2]);


			for (int i = 0; i<upperhand.size(); i++)
			{
				vector<NodePtr> cur_contour = upperhand.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					upperhand.at(i)->initial_contour_points.push_back(**it);
				}



				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					upperhand.at(i)->final_contour_points.push_back(**it);
				}
			}


			for (int i = 0; i<forearm.size(); i++)
			{
				vector<NodePtr> cur_contour = forearm.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm.at(i)->initial_contour_points.push_back(**it);
				}



				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, axis1, axis2);

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					forearm.at(i)->final_contour_points.push_back(**it);
				}
			}

			upperhand.insert(upperhand.end(), forearm.begin(), forearm.end());

			for (int i = 0; i<elbow.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow.at(i)->initial_contour_points.push_back(**it);
				}

				if (i < 4){
					Node cent;
					cent = elbow.at(i)->centroid_calculation();
					double centx = elbow.at(i)->centroid.getCoordX();
					double centy = elbow.at(i)->centroid.getCoordY();
					double centz = elbow.at(i)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + axis2 - axis1;
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*i / 7, contours_parallel_axis_a1, contours_parallel_axis_b1);
				}
				else{
				
				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*i / 7, axis1, axis2);
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					elbow.at(i)->final_contour_points.push_back(**it);
				}
			}


			upperhand.insert(upperhand.end(), elbow.begin(), elbow.end());


			for (int i = 0; i<forehand.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->initial_contour_points.push_back(**it);
				}



				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, axis1, axis2);

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					forehand.at(i)->final_contour_points.push_back(**it);
				}
			}

			upperhand.insert(upperhand.end(), forehand.begin(), forehand.end());


			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;



			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_elbow_contour.k", true, false, upperhand, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_elbow_final_run.k", true, true, upperhand, all_bones_final);

		}

		void MainRepositioning::RightElbowTwistContourCL(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath){
			



			std::set<hbm::Id> radius;
			radius = contHbm.getGenericMetadataNodeids(fem, meta_ent, "radius_right");

			std::set<hbm::Id> ulna;
			ulna = contHbm.getGenericMetadataNodeids(fem, meta_ent, "ulna_right");

			std::set<hbm::Id> hand;
			hand = contHbm.getGenericMetadataNodeids(fem, meta_ent, "right_hand_skeleton");

			std::set<hbm::Id> skin;
			skin = contHbm.getGenericMetadataNodeids(fem, meta_ent, "right_flesh_hand");



			std::set<hbm::Id> flesh;

			std::set<hbm::Id> humerus;
			humerus = contHbm.getGenericMetadataNodeids(fem, meta_ent, "humerus_right");

			std::set<hbm::Id> tempselector;

			std::string radius_axis_a = "radius_axis_a_right";
			std::string radius_axis_b = "radius_axis_b_right";
			std::string ulna_axis_a = "ulna_axis_a_right";
			std::string ulna_axis_b = "ulna_axis_b_right";


			NodePtr ul_ax1(new Node);
			NodePtr ul_ax2(new Node);
			NodePtr rd_ax1(new Node);
			NodePtr rd_ax2(new Node);
			SId nid_content;

			nid_content = repo.getLandmarks(fem, meta_ent, radius_axis_a);
			rd_ax1 = fem.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem, meta_ent, radius_axis_b);
			rd_ax2 = fem.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem, meta_ent, ulna_axis_a);
			ul_ax1 = fem.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem, meta_ent, ulna_axis_b);
			ul_ax2 = fem.get<Node>(*nid_content.begin());


			std::vector<hbm::Contour*> upperhand;
			std::string name;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->name;
			upperhand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->brcont;

			std::vector<hbm::Contour*> elbow;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->name;
			elbow = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->jointcont;

			std::vector<hbm::Contour*> forearm;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;


			std::vector<hbm::Contour*> forehand;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forehand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;


			int count = 0;
			size_t totsize = forearm.size() + 3;  /// elbow.size() - 3 -1

			for (int i = 3; i<elbow.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow.at(i)->initial_contour_points.push_back(**it);
				}

				Node cent;
				cent = elbow.at(i)->centroid_calculation();
				double centx = elbow.at(i)->centroid.getCoordX();
				double centy = elbow.at(i)->centroid.getCoordY();
				double centz = elbow.at(i)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + ul_ax1 - ul_ax2;
				
				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*count / totsize, ul_ax2, ul_ax1);
				count++;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					elbow.at(i)->final_contour_points.push_back(**it);
				}
			}

			
			for (size_t i = forearm.size()-1; i>=0; i--)
			{
				vector<NodePtr> cur_contour = forearm.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm.at(i)->initial_contour_points.push_back(**it);
				}

				Node cent;
				cent = forearm.at(i)->centroid_calculation();
				double centx = forearm.at(i)->centroid.getCoordX();
				double centy = forearm.at(i)->centroid.getCoordY();
				double centz = forearm.at(i)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + ul_ax1 - ul_ax2;

				if (i < 10){
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*count / 10, ul_ax2, ul_ax1);
					count++;
				}
				else{
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, ul_ax2, ul_ax1);
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					forearm.at(i)->final_contour_points.push_back(**it);
				}
				if (i == 0){
					break;
				}
			}





			elbow.insert(elbow.end(), forearm.begin(), forearm.end());



			for (int i = 0; i<forehand.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->initial_contour_points.push_back(**it);
				}


				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, ul_ax2, ul_ax1);

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					forehand.at(i)->final_contour_points.push_back(**it);
				}
			}

			elbow.insert(elbow.end(), forehand.begin(), forehand.end());

			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;


			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_elbow_twist_contour.k", true, false, elbow, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_elbow_twist_final_run.k", true, true, elbow, all_bones_final);


		}


		void MainRepositioning::LeftElbowTwistContourCL(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath){

			std::string radius_axis_a = "radius_axis_a_left";
			std::string radius_axis_b = "radius_axis_b_left";
			std::string ulna_axis_a = "ulna_axis_a_left";
			std::string ulna_axis_b = "ulna_axis_b_left";


			NodePtr ul_ax1(new Node);
			NodePtr ul_ax2(new Node);
			NodePtr rd_ax1(new Node);
			NodePtr rd_ax2(new Node);
			SId nid_content;

			nid_content = repo.getLandmarks(fem, meta_ent, radius_axis_a);
			rd_ax1 = fem.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem, meta_ent, radius_axis_b);
			rd_ax2 = fem.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem, meta_ent, ulna_axis_a);
			ul_ax1 = fem.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem, meta_ent, ulna_axis_b);
			ul_ax2 = fem.get<Node>(*nid_content.begin());


			std::vector<hbm::Contour*> upperhand;
			std::string name;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->name;
			upperhand = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->brcont;

			std::vector<hbm::Contour*> elbow;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->name;
			elbow = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointcont;

			std::vector<hbm::Contour*> forearm;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;


			std::vector<hbm::Contour*> forehand;
			name = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			forearm = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			int count = 0;
			size_t totsize = forearm.size() + 3;  /// elbow.size() - 3 -1

			for (int i = 3; i<elbow.size(); i++)
			{
				vector<NodePtr> cur_contour = elbow.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					elbow.at(i)->initial_contour_points.push_back(**it);
				}

				Node cent;
				cent = elbow.at(i)->centroid_calculation();
				double centx = elbow.at(i)->centroid.getCoordX();
				double centy = elbow.at(i)->centroid.getCoordY();
				double centz = elbow.at(i)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + ul_ax1 - ul_ax2;

				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*count / totsize, ul_ax2, ul_ax1);
				count++;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					elbow.at(i)->final_contour_points.push_back(**it);
				}
			}


			for (size_t i = forearm.size() - 1; i >= 0; i--)
			{
				vector<NodePtr> cur_contour = forearm.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forearm.at(i)->initial_contour_points.push_back(**it);
				}

				Node cent;
				cent = forearm.at(i)->centroid_calculation();
				double centx = forearm.at(i)->centroid.getCoordX();
				double centy = forearm.at(i)->centroid.getCoordY();
				double centz = forearm.at(i)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + ul_ax1 - ul_ax2;

				if (i < 10){
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*count / 10, ul_ax2, ul_ax1);
					count++;
				}
				else{
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, ul_ax2, ul_ax1);
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					forearm.at(i)->final_contour_points.push_back(**it);
				}
				if (i == 0){
					break;
				}
			}





			elbow.insert(elbow.end(), forearm.begin(), forearm.end());


			for (int i = 0; i<forehand.size(); i++)
			{
				vector<NodePtr> cur_contour = forehand.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->initial_contour_points.push_back(**it);
				}


				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, ul_ax2, ul_ax1);

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					forehand.at(i)->final_contour_points.push_back(**it);
				}
			}

			elbow.insert(elbow.end(), forehand.begin(), forehand.end());

			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;


			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_elbow_twist_contour.k", true, false, elbow, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_elbow_twist_final_run.k", true, true, elbow, all_bones_final);

		}


		void MainRepositioning::CervicalVertebraeLateral(double angle, vector<NodePtr>* cstore, vector<vector<NodePtr> >* all_nodes, FEModel& fem1, Metadata& meta_ent){
			
			std::ofstream logger("size_of_vertebrae_cervical.txt");

			std::set<hbm::Id> skin;
			skin = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "skin_neck_2d");
			logger << "radius " << skin.size() << std::endl;

			std::set<hbm::Id> octID;
			octID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "oct_3d");
			logger << "radius " << octID.size() << std::endl;

			std::set<hbm::Id> c1ID;
			c1ID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "c1_3d");
			logger << "radius " << c1ID.size() << std::endl;

			std::set<hbm::Id> c2ID;
			c2ID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "c2_3d");
			logger << "radius " << c2ID.size() << std::endl;

			std::set<hbm::Id> c3ID;
			c3ID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "c3_3d");
			logger << "radius " << c3ID.size() << std::endl;

			std::set<hbm::Id> c4ID;
			c4ID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "c4_3d");
			logger << "radius " << c4ID.size() << std::endl;

			std::set<hbm::Id> c5ID;
			c5ID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "c5_3d");
			logger << "radius " << c5ID.size() << std::endl;

			std::set<hbm::Id> c6ID;
			c6ID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "c6_3d");
			logger << "radius " << c6ID.size() << std::endl;

			std::set<hbm::Id> c7ID;
			c7ID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "c7_3d");
			logger << "radius " << c7ID.size() << std::endl;

			std::set<hbm::Id> t1ID;
			t1ID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "t1_3d");
			logger << "radius " << t1ID.size() << std::endl;

			std::set<hbm::Id> head;
			head = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "full_head_3d_2d");
			logger << "head " << head.size() << std::endl;

			std::set<hbm::Id> neck_fleshID;
			neck_fleshID = contHbm.getGenericMetadataNodeids(fem1, meta_ent, "neck_flesh");
			logger << "neck " << neck_fleshID.size() << std::endl;

			head.insert(neck_fleshID.begin(), neck_fleshID.end());
			logger << "head new" << head.size() << std::endl;
			
			vector<NodePtr> neck_flesh;


			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			// we load all the vertebrae
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c1));
			all_nodes->push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c2));
			all_nodes->push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c3));
			all_nodes->push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c4));
			all_nodes->push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c5));
			all_nodes->push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c6));
			all_nodes->push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c7));
			all_nodes->push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(t1));
			all_nodes->push_back(t1);

			vector<double> fracAngle;
			fracAngle.push_back(0.016);
			fracAngle.push_back(0.164);
			fracAngle.push_back(0.18);
			fracAngle.push_back(0.18);
			fracAngle.push_back(0.13114);
			fracAngle.push_back(0.1147);
			fracAngle.push_back(0.065);

			//setting the y coordinate as zero
			for (int i = 0; i < cstore->size(); i++)
			{
				double y = 0;
				cstore->at(i)->setCoord(cstore->at(i)->getCoordX(), y, cstore->at(i)->getCoordZ());
			}

			// disfrac was just used for testing purposes
			double disfrac = 0;

			for (int i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			// rel_rot is fraction of angle to be distributed to different rotation
			double rel_rotation = angle / disfrac;

			std::ofstream spinemovement1("spinemovement1.k");
			spinemovement1 << "*Node";
			int knum = 0;
			for (int i = 0; i < all_nodes->size(); i++){
				for (int j = 0; j < all_nodes->at(i).size(); j++){
					spinemovement1 << endl << setw(8) << knum++ << setw(16) << all_nodes->at(i).at(j)->getCoordX() << setw(16) << all_nodes->at(i).at(j)->getCoordY() << setw(16) << all_nodes->at(i).at(j)->getCoordZ();
				}
			}
			spinemovement1 << endl << "*END";


			std::ofstream test("testingalpha.txt");
			// rotation of bones
			for (size_t i = cstore->size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
					for (size_t k = 0; k<all_nodes->at(j).size(); k++)
					{
						all_nodes->at(j)[k] = repo.perform_rotation(all_nodes->at(j)[k], rel_rotation*fracAngle[i], vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(2, 0, 0))); // comment here
						std::cout << j << "   " << i << std::endl;
					}
				}
			}

			std::ofstream spinemovement("spinemovement.k");
			spinemovement << "*Node";
			knum = 0;
			for (int i = 0; i < all_nodes->size(); i++){
				for (int j = 0; j < all_nodes->at(i).size(); j++){
					spinemovement << endl << setw(8) << knum++ << setw(16) << all_nodes->at(i).at(j)->getCoordX() << setw(16) << all_nodes->at(i).at(j)->getCoordY() << setw(16) << all_nodes->at(i).at(j)->getCoordZ();
				}
			}
			spinemovement << endl << "*END";


		}


		void MainRepositioning::NeckLateralFlexion(double angle, vector<NodePtr>* cstore, vector<vector<NodePtr> >* all_nodes, FEModel& fem1, Metadata& meta_ent){


			std::vector<hbm::Contour*> head;
			//meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			head = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (size_t i = 0; i<head.size(); i++)
			{
				vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					head.at(i)->initial_contour_points.push_back(**it);
				}


				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(2, 0, 0)));
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					head.at(i)->final_contour_points.push_back(**it);
				}
			}


			std::vector<hbm::Contour*> neck;
			neck = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			for (size_t i = 0; i<neck.size(); i++)
			{
				vector<NodePtr> cur_contour = neck.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					neck.at(i)->initial_contour_points.push_back(**it);
				}
				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, i*angle / meta_ent.m_hbm_contours.Neck.size(), vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, (neck.size() - i)*angle / neck.size(), vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(2, 0, 0)));

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					neck.at(i)->final_contour_points.push_back(**it);
				}
			}

			head.insert(head.end(), neck.begin(), neck.end());

			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;


			repo.write_delaunay_input_file_contourCL("Left_knee_contour.k", true, false, head, all_bones_initial);
			repo.write_delaunay_input_file_contourCL("Left_knee_contour_final_run.k", true, true, head, all_bones_final);
		}

		void MainRepositioning::NeckFlexionExtensionContourCl(double angle, vector<NodePtr>* cstore, vector<vector<NodePtr> >* all_nodes, FEModel& fem1, Metadata& meta_ent){


			std::vector<hbm::Contour*> head;
			//meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			head = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (size_t i = 0; i<head.size(); i++)
			{
				vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					head.at(i)->initial_contour_points.push_back(**it);
				}


				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					head.at(i)->final_contour_points.push_back(**it);
				}
			}


			std::vector<hbm::Contour*> neck;
			neck = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			for (int i = 0; i<neck.size(); i++)
			{
				vector<NodePtr> cur_contour = neck.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					neck.at(i)->initial_contour_points.push_back(**it);
				}
				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, i*angle / meta_ent.m_hbm_contours.Neck.size(), vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, (neck.size() - i)*angle / neck.size(), vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					neck.at(i)->final_contour_points.push_back(**it);
				}
			}

			head.insert(head.end(), neck.begin(), neck.end());

			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;


			repo.write_delaunay_input_file_contourCL("Left_knee_contour.k", true, false, head, all_bones_initial);
			repo.write_delaunay_input_file_contourCL("Left_knee_contour_final_run.k", true, true, head, all_bones_final);
		}

		

		void MainRepositioning::CervicalVertebraeTwist(double angle, vector<NodePtr>* cstore, vector<vector<NodePtr> >* all_nodes, FEModel& fem1, Metadata& meta_ent, string tmpPath){
			
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			VId c1ID, c2ID, c3ID, c4ID, c5ID, c6ID, c7ID, t1ID, skullID;
			meta_ent.entity("Skull").getEntityNodesIds(fem1, skullID);
			meta_ent.entity("Atlas").getEntityNodesIds(fem1, c1ID);
			meta_ent.entity("Axis").getEntityNodesIds(fem1, c2ID);
			meta_ent.entity("Third_cervical_vertebra").getEntityNodesIds(fem1, c3ID);
			meta_ent.entity("Fourth_cervical_vertebra").getEntityNodesIds(fem1, c4ID);
			meta_ent.entity("Fifth_cervical_vertebra").getEntityNodesIds(fem1, c5ID);
			meta_ent.entity("Sixth_cervical_vertebra").getEntityNodesIds(fem1, c6ID);
			meta_ent.entity("Seventh_cervical_vertebra").getEntityNodesIds(fem1, c7ID);
			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem1, t1ID);

			vector<NodePtr> skull;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;

			for (auto it = skullID.begin(); it != skullID.end(); it++){
				skull.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(skull));
			all_nodes->push_back(skull);

			// we load all the vertebrae
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c1));
			all_nodes->push_back(c1);

			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c2));
			all_nodes->push_back(c2);

			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c3));
			all_nodes->push_back(c3);

			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c4));
			all_nodes->push_back(c4);

			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c5));
			all_nodes->push_back(c5);

			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c6));
			all_nodes->push_back(c6);

			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c7));
			all_nodes->push_back(c7);

			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(t1));
			all_nodes->push_back(t1);

			/// storing all nodeids of vertebrae and skull in 
			c1ID.insert(c1ID.end(), c2ID.begin(), c2ID.end());
			c1ID.insert(c1ID.end(), c3ID.begin(), c3ID.end());
			c1ID.insert(c1ID.end(), c4ID.begin(), c4ID.end());
			c1ID.insert(c1ID.end(), c5ID.begin(), c5ID.end());
			c1ID.insert(c1ID.end(), c6ID.begin(), c6ID.end());
			c1ID.insert(c1ID.end(), c7ID.begin(), c7ID.end());
			c1ID.insert(c1ID.end(), t1ID.begin(), t1ID.end());
			c1ID.insert(c1ID.end(), skullID.begin(), skullID.end());

			for (size_t i = 0; i < c1ID.size(); i++){
				all_bones_initial.push_back(*fem1.get<Node>(c1ID.at(i)));
			}



/*			vector<double> fracAngle;
			fracAngle.push_back(1);
			fracAngle.push_back(3.2 / 4);
			fracAngle.push_back(0.5);
			fracAngle.push_back(0.9);
			fracAngle.push_back(0.8);
			fracAngle.push_back(1.1);
			fracAngle.push_back(1);
*/
			vector<double> fracAngle;
			fracAngle.push_back(8);
			fracAngle.push_back(1);
			fracAngle.push_back(10);
			fracAngle.push_back(11);
			fracAngle.push_back(11);
			fracAngle.push_back(7);
			fracAngle.push_back(6);
			fracAngle.push_back(4);


            for (size_t i = 0; i < cstore->size(); i++)
			{
				double y = 0;
				cstore->at(i)->setCoord(cstore->at(i)->getCoordX(), y, cstore->at(i)->getCoordZ());
			}
			double disfrac = 0;

            for (size_t i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			double rel_rotation = angle / disfrac;


			for (size_t i = 1; i <= fracAngle.size(); i++)
			{
				for (size_t j = 0; j <= i - 1; j++)
				{
					for (size_t k = 0; k<all_nodes->at(j).size(); k++)
					{
						all_nodes->at(j)[k] = repo.perform_rotation(all_nodes->at(j)[k], rel_rotation*fracAngle[i - 1], vectors(cstore->at(i)), vectors(cstore->at(i)).operator+(vectors(0, 0, 2))); // comment here

					}
				}
			}

			for (size_t i = 0; i < c1ID.size(); i++){
				all_bones_final.push_back(*fem1.get<Node>(c1ID.at(i)));
			}

			std::vector<hbm::Contour*> head;
			head = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (int i = 0; i<head.size(); i++)
			{
				vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					head.at(i)->initial_contour_points.push_back(**it);
				}

				Node a = head.at(i)->centroid_calculation();
				std::vector<double> abcd;
				abcd = repo.getAbcdOfContourPlane(*head.at(i));
				abcd.at(0) = abcd.at(0) / abcd.at(3);
				abcd.at(1) = abcd.at(1) / abcd.at(3);
				abcd.at(2) = abcd.at(2) / abcd.at(3);
				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(a), vectors(a).operator+(vectors(abcd.at(0), abcd.at(1), abcd.at(2))));

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					head.at(i)->final_contour_points.push_back(**it);
				}
			}

			std::vector<hbm::Contour*> neck;
			neck = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (int i = 0; i<neck.size() - 1; i++)
			{
				vector<NodePtr> cur_contour = neck.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					neck.at(i)->initial_contour_points.push_back(**it);
				}

				Node a = neck.at(i)->centroid_calculation();
				std::vector<double> abcd;
				abcd = repo.getAbcdOfContourPlane(*neck.at(i));
				abcd.at(0) = abcd.at(0) / abcd.at(3);
				abcd.at(1) = abcd.at(1) / abcd.at(3);
				abcd.at(2) = abcd.at(2) / abcd.at(3);

				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, (neck.size() - i)*angle / neck.size(), vectors(a), vectors(a).operator+(vectors(abcd.at(0), abcd.at(1), abcd.at(2))));

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					neck.at(i)->final_contour_points.push_back(**it);
				}
			}
			head.insert(head.end(), neck.begin(), neck.end());

			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_twist_contour.k", true, false, head, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_twist_contour_final_run.k", true, true, head, all_bones_final);

		}


		void MainRepositioning::CervicalVertebraeEntityLateral(double angle, vector<NodePtr>* cstore, vector<vector<NodePtr> >* all_nodes, FEModel &fem1, FEModel const &fem, Metadata& meta_ent, string tmpPath){

			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			VId c1ID, c2ID, c3ID, c4ID, c5ID, c6ID, c7ID, t1ID, skullID;
			meta_ent.entity("Skull").getEntityNodesIds(fem1, skullID);
			meta_ent.entity("Atlas").getEntityNodesIds(fem1, c1ID);
			meta_ent.entity("Axis").getEntityNodesIds(fem1, c2ID);
			meta_ent.entity("Third_cervical_vertebra").getEntityNodesIds(fem1, c3ID);
			meta_ent.entity("Fourth_cervical_vertebra").getEntityNodesIds(fem1, c4ID);
			meta_ent.entity("Fifth_cervical_vertebra").getEntityNodesIds(fem1, c5ID);
			meta_ent.entity("Sixth_cervical_vertebra").getEntityNodesIds(fem1, c6ID);
			meta_ent.entity("Seventh_cervical_vertebra").getEntityNodesIds(fem1, c7ID);
			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem1, t1ID);

			vector<NodePtr> skull;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;

			for (auto it = skullID.begin(); it != skullID.end(); it++){
				skull.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(skull));
			all_nodes->push_back(skull);

			// we load all the vertebrae
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c1));
			all_nodes->push_back(c1);

			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c2));
			all_nodes->push_back(c2);

			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c3));
			all_nodes->push_back(c3);

			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c4));
			all_nodes->push_back(c4);

			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c5));
			all_nodes->push_back(c5);

			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c6));
			all_nodes->push_back(c6);

			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c7));
			all_nodes->push_back(c7);

			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(t1));
			all_nodes->push_back(t1);

			/// storing all nodeids of vertebrae and skull in 
			c1ID.insert(c1ID.end(), c2ID.begin(), c2ID.end());
			c1ID.insert(c1ID.end(), c3ID.begin(), c3ID.end());
			c1ID.insert(c1ID.end(), c4ID.begin(), c4ID.end());
			c1ID.insert(c1ID.end(), c5ID.begin(), c5ID.end());
			c1ID.insert(c1ID.end(), c6ID.begin(), c6ID.end());
			c1ID.insert(c1ID.end(), c7ID.begin(), c7ID.end());
			c1ID.insert(c1ID.end(), t1ID.begin(), t1ID.end());
			c1ID.insert(c1ID.end(), skullID.begin(), skullID.end());

			for (size_t i = 0; i < c1ID.size(); i++){
				all_bones_initial.push_back(*fem1.get<Node>(c1ID.at(i)));
			}



			/*			vector<double> fracAngle;
			fracAngle.push_back(1);
			fracAngle.push_back(3.2 / 4);
			fracAngle.push_back(0.5);
			fracAngle.push_back(0.9);
			fracAngle.push_back(0.8);
			fracAngle.push_back(1.1);
			fracAngle.push_back(1);
			*/
			vector<double> fracAngle;
			fracAngle.push_back(0);
			fracAngle.push_back(1);
			fracAngle.push_back(10);
			fracAngle.push_back(11);
			fracAngle.push_back(11);
			fracAngle.push_back(7);
			fracAngle.push_back(6);
			fracAngle.push_back(4);


			for (size_t i = 0; i < cstore->size(); i++)
			{
				double y = 0;
				cstore->at(i)->setCoord(cstore->at(i)->getCoordX(), y, cstore->at(i)->getCoordZ());
			}
			double disfrac = 0;

			for (size_t i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			double rel_rotation = angle / disfrac;


			for (size_t i = 1; i <= fracAngle.size(); i++)
			{
				for (size_t j = 0; j <= i - 1; j++)
				{
					for (size_t k = 0; k<all_nodes->at(j).size(); k++)
					{
//						all_nodes->at(j)[k] = repo.perform_rotation(all_nodes->at(j)[k], rel_rotation*fracAngle[i - 1], vectors(cstore->at(i)), vectors(cstore->at(i)).operator+(vectors(2, 0, 0))); // comment here
						all_nodes->at(j)[k] = repo.perform_rotation(all_nodes->at(j)[k], rel_rotation*fracAngle[i - 1], vectors(cstore->at(cstore->size()-1)), vectors(cstore->at(cstore->size()-1)).operator+(vectors(2, 0, 0))); // comment here

					}
				}
			}

			for (size_t i = 0; i < c1ID.size(); i++){
				all_bones_final.push_back(*fem1.get<Node>(c1ID.at(i)));
			}


			/********************************ContourCL Movement***********************/


			std::vector<hbm::Contour*> head;
			//meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			head = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (size_t i = 0; i<head.size(); i++)
			{
				vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					head.at(i)->initial_contour_points.push_back(**it);
				}

				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(2, 0, 0)));
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					head.at(i)->final_contour_points.push_back(**it);
				}
			}


			std::vector<hbm::Contour*> neck;
			neck = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			for (size_t i = 0; i<neck.size(); i++)
			{
				vector<NodePtr> cur_contour = neck.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					neck.at(i)->initial_contour_points.push_back(**it);
				}
				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, i*angle / meta_ent.m_hbm_contours.Neck.size(), vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, (neck.size() - i)*angle / neck.size(), vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(2, 0, 0)));

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					neck.at(i)->final_contour_points.push_back(**it);
				}
			}

			head.insert(head.end(), neck.begin(), neck.end());


			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_lateral_contour.k", true, false, head, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_lateral_contour_final_run.k", true, true, head, all_bones_final);


		}

		void MainRepositioning::CervicalVertebraeEntityFlexion(double angle, vector<NodePtr>* cstore, vector<vector<NodePtr> >* all_nodes, FEModel &fem1, FEModel const &fem, Metadata& meta_ent, string tmpPath){
			


			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			VId c1ID, c2ID, c3ID, c4ID, c5ID, c6ID, c7ID, t1ID, skullID;
			meta_ent.entity("Skull").getEntityNodesIds(fem, skullID);
			meta_ent.entity("Atlas").getEntityNodesIds(fem, c1ID);
			meta_ent.entity("Axis").getEntityNodesIds(fem,	c2ID);
			meta_ent.entity("Third_cervical_vertebra").getEntityNodesIds(fem, c3ID);
			meta_ent.entity("Fourth_cervical_vertebra").getEntityNodesIds(fem, c4ID);
			meta_ent.entity("Fifth_cervical_vertebra").getEntityNodesIds(fem, c5ID);
			meta_ent.entity("Sixth_cervical_vertebra").getEntityNodesIds(fem, c6ID);
			meta_ent.entity("Seventh_cervical_vertebra").getEntityNodesIds(fem, c7ID);
			meta_ent.entity("First_thoracic_vertebra").getEntityNodesIds(fem, t1ID);

			vector<NodePtr> skull;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;

			for (auto it = skullID.begin(); it != skullID.end(); it++){
				skull.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(skull));
			all_nodes->push_back(skull);

			// we load all the vertebrae
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c1));
			all_nodes->push_back(c1);

			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c2));
			all_nodes->push_back(c2);

			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c3));
			all_nodes->push_back(c3);

			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c4));
			all_nodes->push_back(c4);

			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c5));
			all_nodes->push_back(c5);

			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c6));
			all_nodes->push_back(c6);

			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(c7));
			all_nodes->push_back(c7);

			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore->push_back(cent(t1));
			all_nodes->push_back(t1);

			/// storing all nodeids of vertebrae and skull in 
			c1ID.insert(c1ID.end(), c2ID.begin(), c2ID.end());
			c1ID.insert(c1ID.end(), c3ID.begin(), c3ID.end());
			c1ID.insert(c1ID.end(), c4ID.begin(), c4ID.end());
			c1ID.insert(c1ID.end(), c5ID.begin(), c5ID.end());
			c1ID.insert(c1ID.end(), c6ID.begin(), c6ID.end());
			c1ID.insert(c1ID.end(), c7ID.begin(), c7ID.end());
			c1ID.insert(c1ID.end(), t1ID.begin(), t1ID.end());
			c1ID.insert(c1ID.end(), skullID.begin(), skullID.end());

			for (size_t i = 0; i < c1ID.size(); i++){
				all_bones_initial.push_back(*fem.get<Node>(c1ID.at(i)));
			}

			
/*			vector<double> fracAngle;
			fracAngle.push_back(0);
			fracAngle.push_back(3.2 / 4);
			fracAngle.push_back(0.5);
			fracAngle.push_back(0.9);
			fracAngle.push_back(0.8);
			fracAngle.push_back(1.1);
			fracAngle.push_back(1);
*/
/*			vector<double> fracangle;
			fracangle.push_back(14);
			fracangle.push_back(12);
			fracangle.push_back(7);
			fracangle.push_back(13);
			fracangle.push_back(12);
			fracangle.push_back(15);
			fracangle.push_back(14);
			fracangle.push_back(10);
*/

			vector<double> fracangle;
			fracangle.push_back(0);
			fracangle.push_back(2);
			fracangle.push_back(12);
			fracangle.push_back(18);
			fracangle.push_back(20);
			fracangle.push_back(20);
			fracangle.push_back(15);
			fracangle.push_back(10);



			//setting the y coordinate as zero
			for (size_t i = 0; i < cstore->size(); i++)
			{
				double y = -10;
				cstore->at(i)->setCoord(cstore->at(i)->getCoordX(), y, cstore->at(i)->getCoordZ());
			}

			// disfrac was just used for testing purposes
			double disfrac = 0;

            for (size_t i = 0; i<fracangle.size(); i++)
			{
				disfrac += fracangle.at(i);
			}

			// rel_rot is fraction of angle to be distributed to different rotation
			double rel_rotation = angle / disfrac;

			// rotation of bones


			for (size_t i = 1; i <= fracangle.size(); i++)
			{
				for (size_t j = 0; j <= i-1; j++)
				{
                    for (size_t k = 0; k<all_nodes->at(j).size(); k++)
					{
						all_nodes->at(j)[k] = repo.perform_rotation(all_nodes->at(j)[k], rel_rotation*fracangle[i - 1], vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0))); // comment here

					}
				}
			}
			
			for (size_t i = 0; i < c1ID.size(); i++){
				all_bones_final.push_back(*fem.get<Node>(c1ID.at(i)));
			}

			/*****************ContourCL MOVEMENT*******************/

			std::vector<hbm::Contour*> head;
			head = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			for (size_t i = 0; i<head.size(); i++)
			{
				vector<NodePtr> cur_contour = head.at(i)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					head.at(i)->initial_contour_points.push_back(**it);
				}

				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					head.at(i)->final_contour_points.push_back(**it);
				}
			}

			std::vector<hbm::Contour*> neck;
			neck = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			for (int i = 0; i<neck.size(); i++)
			{
				vector<NodePtr> cur_contour = neck.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					neck.at(i)->initial_contour_points.push_back(**it);
				}
				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, i*angle / meta_ent.m_hbm_contours.Neck.size(), vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, (neck.size() - i)*angle / neck.size(), vectors(cstore->at(cstore->size() - 1)), vectors(cstore->at(cstore->size() - 1)).operator+(vectors(0, 2, 0)));

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					neck.at(i)->final_contour_points.push_back(**it);
				}
			}

			head.insert(head.end(), neck.begin(), neck.end());



			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_Flexion_Extension.k", true, false, head, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Neck_Flexion_Extension_final_run.k", true, true, head, all_bones_final);

		}


		//#define MODELWIDGET
		void MainRepositioning::NeckLateralContourCL(double angle, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, FEModel& fem1, Metadata& meta_ent, std::vector<hbm::NodePtr > cstore1, std::vector<std::vector<hbm::NodePtr> > all_nodes1){

				vector<NodePtr > cstore;
				// contains centroids of vertebrae
				vector<NodePtr > neck_flesh;
				vector<vector<NodePtr> > all_nodes;
				// all vertebrae nodes
				vector<NodePtr > cubicPart;
				//cubicPart not used here

				vector<NodePtr> oct;
				vector<NodePtr> c1;
				vector<NodePtr> c2;
				vector<NodePtr> c3;
				vector<NodePtr> c4;
				vector<NodePtr> c5;
				vector<NodePtr> c6;
				vector<NodePtr> c7;
				vector<NodePtr> t1;
				// we load all the vertebrae
				for (auto it = c1ID.begin(); it != c1ID.end(); it++)
				{
					c1.push_back(fem1.get<Node>(*it));
				}
				cstore.push_back(cent(c1));
				all_nodes.push_back(c1);
				for (auto it = c2ID.begin(); it != c2ID.end(); it++)
				{
					c2.push_back(fem1.get<Node>(*it));
				}
				cstore.push_back(cent(c2));
				all_nodes.push_back(c2);
				for (auto it = c3ID.begin(); it != c3ID.end(); it++)
				{
					c3.push_back(fem1.get<Node>(*it));
				}
				cstore.push_back(cent(c3));
				all_nodes.push_back(c3);
				for (auto it = c4ID.begin(); it != c4ID.end(); it++)
				{
					c4.push_back(fem1.get<Node>(*it));
				}
				cstore.push_back(cent(c4));
				all_nodes.push_back(c4);
				for (auto it = c5ID.begin(); it != c5ID.end(); it++)
				{
					c5.push_back(fem1.get<Node>(*it));
				}
				cstore.push_back(cent(c5));
				all_nodes.push_back(c5);
				for (auto it = c6ID.begin(); it != c6ID.end(); it++)
				{
					c6.push_back(fem1.get<Node>(*it));
				}
				cstore.push_back(cent(c6));
				all_nodes.push_back(c6);
				for (auto it = c7ID.begin(); it != c7ID.end(); it++)
				{
					c7.push_back(fem1.get<Node>(*it));
				}
				cstore.push_back(cent(c7));
				all_nodes.push_back(c7);
				for (auto it = t1ID.begin(); it != t1ID.end(); it++)
				{
					t1.push_back(fem1.get<Node>(*it));
				}
				cstore.push_back(cent(t1));
				all_nodes.push_back(t1);

				vector<double> fracAngle;
				/*		fracAngle.push_back(2 / 16);  //c1-c2
				fracAngle.push_back(1);  // c2-c3
				fracAngle.push_back(1 / 3.2);  // c3-c4
				fracAngle.push_back(1 / 3.1);  // c4-c5
				fracAngle.push_back(1 / 2.9);  // c5-c6
				fracAngle.push_back(1 / 3.1);  // c6-c7
				fracAngle.push_back(1 / 3);  // c7-t1


				fracAngle.push_back(1/61);
				fracAngle.push_back(10/61);
				fracAngle.push_back(11/61);
				fracAngle.push_back(11/61);
				fracAngle.push_back(8/61);
				fracAngle.push_back(7/61);
				fracAngle.push_back(5/61);//4
				*/


				fracAngle.push_back(0.016);
				fracAngle.push_back(0.164);
				fracAngle.push_back(0.18);
				fracAngle.push_back(0.18);
				fracAngle.push_back(0.13114);
				fracAngle.push_back(0.1147);
				fracAngle.push_back(0.065);

				//setting the y coordinate as zero
				for (int i = 0; i < cstore.size(); i++)
				{
					double y = 0;
					cstore[i]->setCoord(cstore[i]->getCoordX(), y, cstore[i]->getCoordZ());
				}

				// disfrac was just used for testing purposes
				double disfrac = 0;

				for (int i = 0; i<fracAngle.size(); i++)
				{
					disfrac += fracAngle[i];
				}
				// rel_rot is fraction of angle to be distributed to different rotation
				double rel_rotation = angle / disfrac;



				// rotation of bones
				for (size_t i = cstore.size() - 1; i>0; i--)
				{
					for (size_t j = i - 1; j >= 0; j--)
					{
						for (size_t k = 0; k<all_nodes[j].size(); k++)
						{
							all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0))); // comment here
						}
					}
				}



				std::vector<hbm::Contour*> head;
				//meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
				head = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
				for (size_t i = 0; i<head.size(); i++)
				{
					vector<NodePtr> cur_contour = head.at(i)->contour_points;
					for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						head.at(i)->initial_contour_points.push_back(**it);
					}


					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
					for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						//head_arr.push_back(**it);
						head.at(i)->final_contour_points.push_back(**it);
					}
				}


				std::vector<hbm::Contour*> neck;
				neck = meta_ent.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

				for (size_t i = 0; i<neck.size(); i++)
				{
					vector<NodePtr> cur_contour = neck.at(i)->contour_points;

					for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						//head_arr.push_back(**it);
						neck.at(i)->initial_contour_points.push_back(**it);
					}
					//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, i*angle / meta_ent.m_hbm_contours.Neck.size(), vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
					vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, (neck.size() - i)*angle / neck.size(), vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));

					for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						//head_arr.push_back(**it);
						neck.at(i)->final_contour_points.push_back(**it);
					}
				}

				head.insert(head.end(), neck.begin(), neck.end());

				std::vector<Node> all_bones_initial;
				std::vector<Node> all_bones_final;


				repo.write_delaunay_input_file_contourCL("Left_knee_contour.k", true, false, head, all_bones_initial);
				repo.write_delaunay_input_file_contourCL("Left_knee_contour_final_run.k", true, true, head, all_bones_final);
		}



		void MainRepositioning::generic_repos_hinge_joint(double flexion_angle, FEModel& fem, Metadata& meta_ent, std::vector<hbm::NodePtr> input_spline_points){

			/**
			* In full GHBMC Model initial angle of knee is 58.328 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which fibula/tibia makes with the traverse plane in anterior region.
			*/
			flexion_angle = 58.328 - flexion_angle;
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			std::vector<Node> flexion_nodes;
			std::vector<Node> flexion_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "flexion_axis_a_");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_b_f");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);


			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Bezier_pts_mat = repo.Control_pts_bezier(input_spline_points);

			size_t size_jcont;
			size_jcont = meta_ent.m_hbm_contours.joint_contours.size();
			std::vector<double> abcd_contplane;
			double tvalue, flex_axist;

			for (size_t j = 0; j < size_jcont; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.joint_contours.at(j)->contour_points;
				meta_ent.m_hbm_contours.joint_contours.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_nodes.push_back(**it);
					meta_ent.m_hbm_contours.joint_contours.at(j)->initial_contour_points.push_back(**it);
				}

				double centx = meta_ent.m_hbm_contours.joint_contours.at(j)->centroid.getCoordX();
				double centy = meta_ent.m_hbm_contours.joint_contours.at(j)->centroid.getCoordY();
				double centz = meta_ent.m_hbm_contours.joint_contours.at(j)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + femur_flexion_axis_b - femur_flexion_axis_a;

				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.joint_contours.at(j));

				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				flex_axist = repo.tvalforflexaxis(meta_ent);
				if (tvalue >= 0 && tvalue < 1){
					if (tvalue > flex_axist){
						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
						double angle_corr = flexion_angle - tvalue*flexion_angle;
						rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
						for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
							flexion_nodes_final.push_back(**it);
							meta_ent.m_hbm_contours.joint_contours.at(j)->final_contour_points.push_back(**it);
						}
					}
					else{
						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
							flexion_nodes_final.push_back(**it);
							meta_ent.m_hbm_contours.joint_contours.at(j)->final_contour_points.push_back(**it);
						}
					}
				}else if(tvalue >= 1){
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
					for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_nodes_final.push_back(**it);
						meta_ent.m_hbm_contours.joint_contours.at(j)->final_contour_points.push_back(**it);
					}
				}
				else{
					for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
						flexion_nodes_final.push_back(**it);
						meta_ent.m_hbm_contours.joint_contours.at(j)->final_contour_points.push_back(**it);
					}

				}

				
			}

			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			/// clearing of all vectors
			flexion_nodes.clear();
			flexion_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();
		}


		void MainRepositioning::Delaunay_Right_Leg_Repositioning(set<hbm::Id>* sidnodes, FEModel& fem, Metadata& meta_ent, bool del_map){


			/*******************************************Flesh Nodes*************************************************************************/


			std::cout << "a" << std::endl;

			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			std::map<Id, ModCoord> modify_cord;

			std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
			Left_dev_lower_leg_ids = *sidnodes;
			std::cout << "b" << std::endl;

			for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
				double cordiZ = fem.get<Node>(*it)->getCoordZ();
				double cordiX = fem.get<Node>(*it)->getCoordX();
				double cordiY = fem.get<Node>(*it)->getCoordY();
				ModCoord modcord(cordiX, cordiY, cordiZ, *it);
				modify_cord[*it] = modcord;
			}
			std::cout << "c" << std::endl;

			meta_ent.map_mod_coord = modify_cord;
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
			std::cout << "d" << std::endl;

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}

			std::cout << "e" << std::endl;

			std::ofstream tibia("tibiar.k");


			tibia << "*NODE";
			for (std::vector<NodePtr>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
				NodePtr a(new Node);
				a = *it;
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

		void MainRepositioning::Delaunay_Right_Foot_Repositioning(set<hbm::Id>* sidnodes, FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){


			/*******************************************Flesh Nodes*************************************************************************/



			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;
			std::map<Id, ModCoord> modcordin;
			std::map<Id, ModCoord> modify_cord;

			std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
			Left_dev_lower_leg_ids = *sidnodes;

			for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}

			//				meta_ent.modifiedcord = modify_cord;

			/*******************************************Flesh Nodes*************************************************************************/


			std::vector<point> vec_point;
			vec_point.clear();

			std::string tetgen_in_path = tmpPath + "/Right_foot_contour.node";
			std::string tetgen_out_path = tmpPath + "/Right_foot_contour_final_run.node";


			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);
			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);
			}

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


			*sidnodes = Left_dev_lower_leg_ids;
			Left_dev_lower_leg_ini.clear();
			Left_dev_lower_leg_ids.clear();
			sidnodes_Left_dev_lower_leg.clear();
			vec_point.clear();
		}

		void MainRepositioning::Delaunay_Left_Foot_Repositioning(set<hbm::Id>* sidnodes, FEModel& fem, Metadata& meta_ent, bool del_map, string tmpPath){


			/*******************************************Flesh Nodes*************************************************************************/



			std::vector<NodePtr> Left_dev_lower_leg_ini;
			std::set<Id> Left_dev_lower_leg_ids;

			std::set<Id> sidnodes_Left_dev_lower_leg; //stores node ids in a set
			Left_dev_lower_leg_ids = *sidnodes;

			for (auto it = Left_dev_lower_leg_ids.begin(); it != Left_dev_lower_leg_ids.end(); it++)
			{
				Left_dev_lower_leg_ini.push_back(fem.get<Node>(*it));
			}
			//				meta_ent.modifiedcord = modify_cord;

			/*******************************************Flesh Nodes*************************************************************************/


			std::vector<point> vec_point;
			vec_point.clear();

			std::string tetgen_in_path = tmpPath + "/Left_foot_contour.node";
			std::string tetgen_out_path = tmpPath + "/Left_foot_contour_final_run.node";

			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);
			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, Left_dev_lower_leg_ini);
			}

			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


			*sidnodes = Left_dev_lower_leg_ids;
			Left_dev_lower_leg_ini.clear();
			Left_dev_lower_leg_ids.clear();
			sidnodes_Left_dev_lower_leg.clear();
			vec_point.clear();
		}


		void MainRepositioning::Right_Leg_Repositioning(double flexion_angle, FEModel const& fem, Metadata& meta_ent, HBM_contours* m_hbm_contours){



			/*****************************************Step 1***************************************/

			flexion_angle = 58.328 - flexion_angle;
			flexion_angle = -flexion_angle;
			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size;



			/* using metadata */




			SId nid_content;

			//get landmark
			if (meta_ent.hasLandmark("femur_flexion_axis_a_right"))
			{
				nid_content.clear();

				VId idgroupe = meta_ent.landmark("femur_flexion_axis_a_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
                for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("femur_flexion_axis_b_right"))
			{
				nid_content.clear();
                VId idgroupe = meta_ent.landmark("femur_flexion_axis_b_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("femur_twist_axis_a_right"))
			{
				nid_content.clear();
                VId idgroupe = meta_ent.landmark("femur_twist_axis_a_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("femur_twist_axis_b_right"))
			{
				nid_content.clear();
                VId idgroupe = meta_ent.landmark("femur_twist_axis_b_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("calf_contours_twist_axis_a_right"))
			{
				nid_content.clear();
                VId idgroupe = meta_ent.landmark("calf_contours_twist_axis_a_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("calf_contours_twist_axis_b_right"))
			{
				nid_content.clear();
                VId idgroupe = meta_ent.landmark("calf_contours_twist_axis_b_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("femur_anatomical_axis_a_right"))
			{
				nid_content.clear();
                VId idgroupe = meta_ent.landmark("femur_anatomical_axis_a_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("femur_anatomical_axis_b_right"))
			{
				nid_content.clear();
                VId idgroupe = meta_ent.landmark("femur_anatomical_axis_b_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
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

			size = m_hbm_contours->Right_Ankle_to_Calf.size();

			for (int j = 0; j<size; j++){

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					m_hbm_contours->Right_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
				}

			}





			/***********************************Step 13*******************************************************/
			/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/


			size = m_hbm_contours->Right_Ankle_to_Calf.size();

			for (int iterContour = 0; iterContour<num_femur_cont_parallel - 3; iterContour++){

				angle = flexion_angle / 3.0*(num_femur_cont_parallel - 3 - iterContour) / num_femur_cont_parallel;





				int pid = m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->planeid;
//				Plane* plane_t = contour_plane_new[pid];
				vector<NodePtr> plane_temp;
				m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->get_points_for_plane();
				plane_temp = m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->plane_points;
//				plane_temp = plane_t->get_3points();
				vectors CC = vectors();
				for (int i = 0; i < plane_temp.size(); i++){
				}
				CC = repo.line_plane_intersect(plane_temp, calf_contours_twist_axis_a_right, calf_contours_twist_axis_b_right);

				contours_parallel_axis_a = CC;
				contours_parallel_axis_b = CC + femur_flexion_axis_b_right - femur_flexion_axis_a_right;


				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;



			}



			size = m_hbm_contours->Right_Ankle_to_Calf.size();

			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points;

				cur_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
				//					m_hbm_contours->Right_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {


					flexion_lknee_nodes_final.push_back(**it);
					m_hbm_contours->Right_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
				}
			}




			/***********************************Step 13*******************************************************/
			/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/





			/***********************************Step 4*******************************************************/
			/******************************* Transform Right Foot Contours **********************************/

			size = m_hbm_contours->Right_Foot.size();

			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Foot.at(j)->contour_points;
				m_hbm_contours->Right_Foot.at(j)->modified_contour_points = rotated_contour;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					m_hbm_contours->Right_Foot.at(j)->initial_contour_points.push_back(**it);
				}


				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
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
			size = m_hbm_contours->Right_Thigh.size();

			for (int j = 0; j<size; j++){
				std::vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = m_hbm_contours->Right_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				m_hbm_contours->Right_Thigh.at(j)->modified_contour_points = cur_contour;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					m_hbm_contours->Right_Thigh.at(j)->initial_contour_points.push_back(**it);
				}


			}

			/***********************************Step 2*******************************************************/
			/******************************* Transform the contours (flexion) Thigh Region ********************************************/








			/***********************************Step 12*******************************************************/
			/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/






			// Femur contours parallelization
			size = m_hbm_contours->Right_Thigh.size();

			for (size_t iterContour = size - 1; iterContour>size - 1 - num_femur_cont_parallel + 2; iterContour--){

				if (flexion_angle < -16.67){ // for flexion 75degrees
					angle = -(flexion_angle) / 3.0*(1.0 - (size - 1 + 2 - iterContour) / num_femur_cont_parallel);
				}
				else{
					angle = -(flexion_angle) / 5.0*(1.0 - (size - 1 + 2 - iterContour) / num_femur_cont_parallel);
				}


//				int pid = m_hbm_contours->Right_Thigh.at(iterContour)->planeid;
//				Plane* plane_t = contour_plane_new[pid];
				vector<NodePtr> plane_temp;
				m_hbm_contours->Right_Thigh.at(iterContour)->get_points_for_plane();
				plane_temp = m_hbm_contours->Right_Thigh.at(iterContour)->plane_points;
//				plane_temp = plane_t->get_3points();
				vectors CC = vectors();
				for (int i = 0; i < plane_temp.size(); i++){
				}
				CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a_right, femur_anatomical_axis_b_right);

				contours_parallel_axis_a = CC;
				contours_parallel_axis_b = CC + femur_flexion_axis_b_right - femur_flexion_axis_a_right;


				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
				m_hbm_contours->Right_Thigh.at(iterContour)->contour_points = rotated_contour;



			}


			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = m_hbm_contours->Right_Thigh.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					m_hbm_contours->Right_Thigh.at(j)->final_contour_points.push_back(**it);
				}
			}



			/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/
			/***********************************Step 12*******************************************************/










			/***********************************Step 3*******************************************************/
			/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/

			size = m_hbm_contours->Right_Knee_lower.size();

			for (int j = 0; j<2; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;
				m_hbm_contours->Right_Knee_lower.at(j)->modified_contour_points = rotated_contour;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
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

			size = m_hbm_contours->Right_Knee_lower.size();

			for (int j = 2; j < size; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					m_hbm_contours->Right_Knee_lower.at(j)->initial_contour_points.push_back(**it);

				}


			}

			/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/
			/***********************************Step 5*******************************************************/

















			std::vector<NodePtr> cur_contour, rotated_contour;
			Node* raw_ptr = new Node;
			raw_ptr = &meta_ent.m_hbm_contours.Right_Knee_lower[0]->centroid;    /*!< Centroid of First knee contour from femur side */
			NodePtr a1(raw_ptr);
			raw_ptr = &meta_ent.m_hbm_contours.Right_Knee_lower[1]->centroid;    /*!< Centroid of Second knee contour from femur side */
			NodePtr a2(raw_ptr);
			//			NodePtr a1 = &meta_ent.m_hbm_contours.Left_Knee_lower[0]->centroid;	/*!< Centroid of First knee contour from femur side */
			//			NodePtr a2 = &meta_ent.m_hbm_contours.Left_Knee_lower[1]->centroid;	/*!< Centroid of Second knee contour from femur side */

//			NodePtr a1 = &m_hbm_contours->Right_Knee_lower[0]->centroid;
//			NodePtr a2 = &m_hbm_contours->Right_Knee_lower[1]->centroid;
			vectors a3 = m_hbm_contours->Right_Knee_lower[2]->centroid;
			vectors a4 = m_hbm_contours->Right_Knee_lower[3]->centroid;
			vectors a5 = m_hbm_contours->Right_Knee_lower[4]->centroid;


			vectors Knee_C2_axis_a1_transformed = vectors(a2->getCoordX(), a2->getCoordY(), a2->getCoordZ());
			vectors Knee_C1_axis_a1_transformed = vectors(a1->getCoordX(), a1->getCoordY(), a1->getCoordZ());

			//				vectors Knee_C1_axis_a1 = point(-393.898, 123.776, 58.449);
			//point Knee_C1_axis_b1=point(443.282656,-131.509189,-59.60901);

			//				point Knee_C2_axis_a1 = point(-405.114, 128.65, 55.5105);
			//point Knee_C2_axis_b1=point(355.790399,-121.68021,-59.82144);


			//				NodePtr Knee_C1_axis_a1_transformed = repo.perform_rotation(a1, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
			//Knee_C1_axis_a1_transformed = processor.perform_rotation(Knee_C1_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

			contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

			angle = (-flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

			cur_contour = m_hbm_contours->Right_Knee_lower[0]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			m_hbm_contours->Right_Knee_lower[0]->contour_points = rotated_contour;



			//				NodePtr Knee_C2_axis_a1_transformed = repo.perform_rotation(a2, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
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
























			size = m_hbm_contours->Right_Knee_lower.size();

			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;

				// Flexion the contour
				if (j >= 2){
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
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

		void MainRepositioning::Delaunay_Right_Leg_Repositioning_child(double flexion_angle, set<Id>* sidnodes, FEModel const& fem, FEModel& fem1, Metadata const& meta_ent, std::vector<piper::hbm::Contour*>* contour_poly, HBM_contours* m_hbm_contours, std::map<int, Plane*> contour_plane_new, std::map<Id, ModCoord>* modcords, bool del_map){


			/*******************************************Flesh Nodes*************************************************************************/




			std::vector<NodePtr> Left_dev_lower_leg_ini;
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
                NodePtr p = fem1.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}


			std::ofstream tibia("tibiar.k");


			tibia << "*NODE";
			for (std::vector<NodePtr>::iterator it = Left_dev_lower_leg_ini.begin(); it != Left_dev_lower_leg_ini.end(); ++it) {
				NodePtr a(new Node);
				a = *it;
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

		void MainRepositioning::Right_Leg_Repositioning_child(double flexion_angle, FEModel const& fem, Metadata& meta_ent, HBM_contours* m_hbm_contours){



			/*****************************************Step 1***************************************/

			flexion_angle = 58.86 - flexion_angle;
			flexion_angle = -flexion_angle;
			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;
			size_t size;

			/* using metadata */



			//get landmark
			SId nid_content;
			if (meta_ent.hasLandmark("femur_flexion_axis_a_right"))
			{
                VId idgroupe = meta_ent.landmark("femur_flexion_axis_a_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
            }
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a_right(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("femur_flexion_axis_b_right"))
			{
                VId idgroupe = meta_ent.landmark("femur_flexion_axis_b_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("femur_twist_axis_a_right"))
			{
                VId idgroupe = meta_ent.landmark("femur_twist_axis_a_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_a_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("femur_twist_axis_b_right"))
			{
                VId idgroupe = meta_ent.landmark("femur_twist_axis_b_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
                    nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_twist_axis_b_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("calf_contours_twist_axis_a_right"))
			{
                VId idgroupe = meta_ent.landmark("calf_contours_twist_axis_a_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_a_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("calf_contours_twist_axis_b_right"))
			{
                VId idgroupe = meta_ent.landmark("calf_contours_twist_axis_b_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors calf_contours_twist_axis_b_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("femur_anatomical_axis_a_right"))
			{
                VId idgroupe = meta_ent.landmark("femur_anatomical_axis_a_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_a_right(coord[0], coord[1], coord[2]);

			//get landmark
			if (meta_ent.hasLandmark("femur_anatomical_axis_b_right"))
			{
                VId idgroupe = meta_ent.landmark("femur_anatomical_axis_b_right").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_anatomical_axis_b_right(coord[0], coord[1], coord[2]);


			/* using metadata */







			static vectors patella_flexion_axis_a = femur_flexion_axis_a_right;
			static vectors patella_flexion_axis_b = femur_flexion_axis_b_right;








			// Number of Femur contours involved in contour parallelization
			size_t num_femur_cont_parallel = m_hbm_contours->Right_Thigh.size() / 2;
			std::cout << num_femur_cont_parallel;
			double angle;










			/***********************************Step 1*******************************************************/
			/******************************* Transform the contours (flexion) Ankle_to_Calf Region ********************************************/

			size = m_hbm_contours->Right_Ankle_to_Calf.size();

			for (int j = 0; j<size; j++){

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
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
			vector<NodePtr> plane_temp;
			plane_temp = plane_t->get_3points();
			vectors CC = vectors();
			for (int i = 0; i < plane_temp.size(); i++){
			}
			CC = repo.line_plane_intersect(plane_temp, calf_contours_twist_axis_a_right, calf_contours_twist_axis_b_right);

			contours_parallel_axis_a = CC;
			contours_parallel_axis_b = CC + femur_flexion_axis_b_right - femur_flexion_axis_a_right;


			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			m_hbm_contours->Right_Ankle_to_Calf.at(iterContour)->contour_points = rotated_contour;



			}
			*/


			size = m_hbm_contours->Right_Ankle_to_Calf.size();

			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = m_hbm_contours->Right_Ankle_to_Calf.at(j)->contour_points;

				cur_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right); // "modi: " << cur_contour.at(1)->getCoordX() : -62.0894
				//					m_hbm_contours->Right_Ankle_to_Calf.at(j)->modified_contour_points = cur_contour;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {


					flexion_lknee_nodes_final.push_back(**it);
					m_hbm_contours->Right_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
				}
			}




			/***********************************Step 13*******************************************************/
			/****************************** Tibia contours parallelization (back rotation) to remove penetrations *********************/





			/***********************************Step 4*******************************************************/
			/******************************* Transform Right Foot Contours **********************************/

			size = m_hbm_contours->Right_Foot.size();

			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Foot.at(j)->contour_points;
				m_hbm_contours->Right_Foot.at(j)->modified_contour_points = rotated_contour;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					m_hbm_contours->Right_Foot.at(j)->initial_contour_points.push_back(**it);
				}


				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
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
			size = m_hbm_contours->Right_Thigh.size();

			for (int j = 0; j<size; j++){
				std::vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = m_hbm_contours->Right_Thigh.at(j)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
				m_hbm_contours->Right_Thigh.at(j)->modified_contour_points = cur_contour;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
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
			vector<NodePtr> plane_temp;
			plane_temp = plane_t->get_3points();
			vectors CC = vectors();
			for (int i = 0; i < plane_temp.size(); i++){
			}
			CC = repo.line_plane_intersect(plane_temp, femur_anatomical_axis_a_right, femur_anatomical_axis_b_right);

			contours_parallel_axis_a = CC;
			contours_parallel_axis_b = CC + femur_flexion_axis_b_right - femur_flexion_axis_a_right;


			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = m_hbm_contours->Right_Thigh.at(iterContour)->contour_points;  //  "current: " << cur_contour.at(1)->getCoordX() : -315.171
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			m_hbm_contours->Right_Thigh.at(iterContour)->contour_points = rotated_contour;



			}

			*/
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = m_hbm_contours->Right_Thigh.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					m_hbm_contours->Right_Thigh.at(j)->final_contour_points.push_back(**it);
				}
			}



			/****************************** Femur contours parallelization (back rotation) to remove penetrations *********************/
			/***********************************Step 12*******************************************************/










			/***********************************Step 3*******************************************************/
			/******************************* Transform (rotate) knee region contour (first two from femur side) **********************************/

			size = m_hbm_contours->Right_Knee_lower.size();

			for (int j = 0; j<2; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;
				m_hbm_contours->Right_Knee_lower.at(j)->modified_contour_points = rotated_contour;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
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

			size = m_hbm_contours->Right_Knee_lower.size();

			for (int j = 2; j < size; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					m_hbm_contours->Right_Knee_lower.at(j)->initial_contour_points.push_back(**it);

				}


			}

			/******************************* Transform (rotate) knee region contour (last three from tibia side) **********************************/
			/***********************************Step 5*******************************************************/

















			std::vector<NodePtr> cur_contour, rotated_contour;
			Node* raw_ptr = new Node;
			raw_ptr = &meta_ent.m_hbm_contours.Right_Knee_lower[0]->centroid;    /*!< Centroid of First knee contour from femur side */
			NodePtr a1(raw_ptr);
			raw_ptr = &meta_ent.m_hbm_contours.Right_Knee_lower[1]->centroid;    /*!< Centroid of Second knee contour from femur side */
			NodePtr a2(raw_ptr);

//			NodePtr a1 = &m_hbm_contours->Right_Knee_lower[0]->centroid;
//			NodePtr a2 = &m_hbm_contours->Right_Knee_lower[1]->centroid;
			vectors a3 = m_hbm_contours->Right_Knee_lower[2]->centroid;
			vectors a4 = m_hbm_contours->Right_Knee_lower[3]->centroid;
			vectors a5 = m_hbm_contours->Right_Knee_lower[4]->centroid;


			vectors Knee_C2_axis_a1_transformed = vectors(a2->getCoordX(), a2->getCoordY(), a2->getCoordZ());
			vectors Knee_C1_axis_a1_transformed = vectors(a1->getCoordX(), a1->getCoordY(), a1->getCoordZ());

			//				vectors Knee_C1_axis_a1 = point(-393.898, 123.776, 58.449);
			//point Knee_C1_axis_b1=point(443.282656,-131.509189,-59.60901);

			//				point Knee_C2_axis_a1 = point(-405.114, 128.65, 55.5105);
			//point Knee_C2_axis_b1=point(355.790399,-121.68021,-59.82144);


			//				NodePtr Knee_C1_axis_a1_transformed = repo.perform_rotation(a1, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
			//Knee_C1_axis_a1_transformed = processor.perform_rotation(Knee_C1_axis_a1_transformed,twist_angle,femur_twist_axis_a,femur_twist_axis_b);

			contours_parallel_axis_a = Knee_C1_axis_a1_transformed;
			contours_parallel_axis_b = contours_parallel_axis_a + femur_flexion_axis_b_right - femur_flexion_axis_a_right;

			angle = (-flexion_angle + 2) / 2.0*(1.0 - 4.0 / num_femur_cont_parallel);

			cur_contour = m_hbm_contours->Right_Knee_lower[0]->contour_points;
			rotated_contour = repo.rotate_this_contour(&cur_contour, -angle, contours_parallel_axis_a, contours_parallel_axis_b);
			m_hbm_contours->Right_Knee_lower[0]->contour_points = rotated_contour;



			//				NodePtr Knee_C2_axis_a1_transformed = repo.perform_rotation(a2, -flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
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
























			size = m_hbm_contours->Right_Knee_lower.size();

			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = m_hbm_contours->Right_Knee_lower.at(j)->contour_points;

				// Flexion the contour
				if (j >= 2){
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, femur_flexion_axis_a_right, femur_flexion_axis_b_right);
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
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

		void MainRepositioning::Left_Hip_Repositioning(double angle, std::vector<hbm::NodePtr> vec_spline_new, set<hbm::Id> sidnodes, set<hbm::Id> tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent){

			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			typedef std::set<Id>::iterator it;
			it iter;
			for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++){
				double cordY = fem.get<Node>(*iter)->getCoordY();
				if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
					max_y = sqrt(cordY*cordY);
			}
			// calculte max_y
			int f = 1, k = 1;  //hip


			std::vector<Node> pleft, pright;



			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
                VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
                VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);










			/*				xa = 68.576805;
			ya = -121.11000;
			za = -113.40199;

			NodePtr newnode(new Node);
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
			NodePtr newnode(new Node);
			Id id = newnode->getId(); //piper id attributed to the new node
			newnode->setCoord(xa, ya, za);
			legnode = *newnode;
			pleft.push_back(legnode);
			newnode = NULL;
			delete newnode;

			xa = 113.95000;
			ya = -12.376300;
			za = -45.900688;
			newnode;
			id = newnode->getId(); //piper id attributed to the new node
			newnode->setCoord(xa, ya, za);
			legnode = *newnode;
			pleft.push_back(legnode);
			newnode = NULL;
			delete newnode;



			xa = 95.561104;
			ya = 31.687700;
			za = -94.370689;
			newnode;
			id = newnode->getId(); //piper id attributed to the new node
			newnode->setCoord(xa, ya, za);
			legnode = *newnode;
			pright.push_back(legnode);
			newnode = NULL;
			delete newnode;

			xa = 129.58899;
			ya = 95.573700;
			za = 84.057014;
			newnode;
			id = newnode->getId(); //piper id attributed to the new node
			newnode->setCoord(xa, ya, za);
			legnode = *newnode;
			pright.push_back(legnode);
			newnode = NULL;
			delete newnode;

			xa = 67.230209;
			ya = 159.22900;
			za = -95.372795;
			newnode;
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
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselector.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselector[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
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
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}

			//////////////////////////////////////////////   added ////////////////////////////////////////







			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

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
				NodePtr it(new Node);
				it = fem1.get<Node>(*iter);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
			{
				NodePtr it(new Node);
				it = fem1.get<Node>(*iter);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			set<Id> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg
			for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
			{
				NodePtr m(new Node);
				m = fem1.get<Node>(*iter);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
				{
					tempnodes3.insert(*iter);
				}
			}
			for (auto iter = sidnodes2.begin(); iter != sidnodes2.end(); iter++)
			{
				NodePtr m(new Node);
				m = fem1.get<Node>(*iter);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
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
					NodePtr m(new Node);
					m = fem1.get<Node>(*iter);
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


					lselector[i] = repo.perform_rotation(lselector[i], angle*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));//parallelization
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
					NodePtr n(new Node);
					n = fem1.get<Node>(*iter);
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



					rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));//parallelization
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



				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);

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
						a = repo.perform_rotation(a, (angle)*final / 3, flexion_axis_hip_a, flexion_axis_hip_b);//rigid


						a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallelization

					}
					else{
						a = repo.perform_rotation(a, (angle)*final, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
						a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);//parallilization
					}
				}


				f++;
				k++;

			}


		}

		void MainRepositioning::HipContourRepos(double angle, std::vector<hbm::NodePtr> vec_spline_new, set<hbm::Id> sidnodes, set<hbm::Id> tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent){

			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			typedef std::set<Id>::iterator it;
			it iter;
			
			int f = 1, k = 1;  //hip


			std::vector<Node> pleft, pright;



			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
                VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
                VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);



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
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselector.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselector[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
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
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}
			//////////////////////////////////////////////   added ////////////////////////////////////////

			

























			
			vector<NodePtr> lead_hip,lead_left,lead_right;
			for (auto i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j< meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
				{
					NodePtr newnode(new Node);
					Id id = newnode->getId(); //piper id attributed to the new node
					newnode->setCoord(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX(), meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY(), meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ());
					if ((((vectors(lselector[0]).operator-(vectors(pleft[0]))).dot((vectors(pleft[1]).operator-(pleft[0])).cross(vectors(pleft[2]).operator-(pleft[0]))))*((vectors(*newnode).operator-(vectors(pleft[0]))).dot((vectors(pleft[1]).operator-(pleft[0])).cross(vectors(pleft[2]).operator-(pleft[0])))) <= 0 && newnode->getCoordY() <= 0)
						|| (((vectors(rselector[0]).operator-(vectors(pright[0]))).dot((vectors(pright[1]).operator-(pright[0])).cross(vectors(pright[2]).operator-(pright[0]))))*((vectors(*newnode).operator-(vectors(pright[0]))).dot((vectors(pright[1]).operator-(pright[0])).cross(vectors(pright[2]).operator-(pright[0])))) <= 0 && newnode->getCoordY() >= 0))
						lead_hip.push_back(newnode);
					else
					{
						if (newnode->getCoordY() <= 0)
							lead_left.push_back(newnode);
						else if (newnode->getCoordY() > 0)
							lead_right.push_back(newnode);
					}
				};
				//vector<NodePtr> lead_hip meta_ent.m_hbm_contours.Hip.at(1)->contour_points()
			}

			for (int i = 0; i<lead_hip.size();i++)
			{
				double cordZ = lead_hip[i]->getCoordY();
				if (sqrt(cordZ*cordZ)>sqrt(max_y*max_y))
					max_y = sqrt(cordZ*cordZ);
			}
			

			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin(), meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin(), meta_ent.m_hbm_contours.Right_Thigh.end());

			for (auto i = 0; i < base.size(); i++)
			{
				cout << base.at(i)->contour_points.size() << "  is the size for : " << i << endl;
				for (int j = 0; j< base.at(i)->contour_points.size(); j++)
				{
					NodePtr newnode(new Node);
					Id id = newnode->getId(); //piper id attributed to the new node
					newnode->setCoord(base.at(i)->contour_points.at(j)->getCoordX(), base.at(i)->contour_points.at(j)->getCoordY(), base.at(i)->contour_points.at(j)->getCoordZ());
					if (newnode->getCoordY() <= 0)
							lead_left.push_back(newnode);
					else if (newnode->getCoordY() > 0)
							lead_right.push_back(newnode);
					
				};
				//vector<NodePtr> lead_hip meta_ent.m_hbm_contours.Hip.at(1)->contour_points()
			}

			cout << " left leg size : " << lead_left.size() << endl;
			cout << " right leg size : " << lead_right.size() << endl;
			cout << " hip size : " << lead_hip.size() << endl;

			lselector = lead_left;
			rselector = lead_right;

			std::vector<int> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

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

			for (int i = 0; i<lead_hip.size(); i++)
			{
				NodePtr it(new Node);
				it = lead_hip[i];
				if (it->getCoordY() >= 0)
					plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			for (int i = 0; i<lead_hip.size(); i++)
			{
				NodePtr it(new Node);
				it = lead_hip[i];
				if (it->getCoordY()<=0)
					plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			set<Id> tempnodes3, tempnodes4;
			for (int i = 0; i<lead_hip.size(); i++)
			{
				NodePtr m(new Node);
				m = lead_hip[i];
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.3*plane_disl)
				{
					tempnodes3.insert(*iter);
				}
			}
			for (int i = 0; i<lead_hip.size(); i++)
			{
				NodePtr m(new Node);
				m = lead_hip[i];
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.3*plane_disr)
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
					NodePtr m(new Node);
					m = fem1.get<Node>(*iter);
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
					NodePtr n(new Node);
					n = fem1.get<Node>(*iter);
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
			std::vector<NodePtr> hipcont_node;
			hipcont_node = lead_hip;
			for (int i = 0; i<lead_hip.size(); i++)
			{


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




				int flaggy = 0;
				if (flaggy == 0)
				{
					if (fem1.get<Node>(*iter)->getCoordY()>0){
						hipcont_node[i] = repo.perform_rotation(hipcont_node[i], (angle)*final / 3, flexion_axis_hip_a, flexion_axis_hip_b);


						hipcont_node[i] = repo.perform_rotation(hipcont_node[i], (angle / 3)*final*(1 - hipcont_node[i]->getCoordY() / max_y)*(1 - hipcont_node[i]->getCoordY() / max_y)*(1 - hipcont_node[i]->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);

					}
					else{
						hipcont_node[i] = repo.perform_rotation(hipcont_node[i], (angle)*final, flexion_axis_hip_a, flexion_axis_hip_b);
						hipcont_node[i] = repo.perform_rotation(hipcont_node[i], (angle / 3)*final*(1 + hipcont_node[i]->getCoordY() / max_y)*(1 + hipcont_node[i]->getCoordY() / max_y)*(1 + hipcont_node[i]->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);
					}
				}


				f++;
				k++;

			}

			int num = 0;
	
			std::ofstream output_file("hippo.k");
			output_file << "*NODE";
			for (int j = 0; j<lead_hip.size(); j++)
			{
				output_file << std::endl << setw(8) << num++ << setw(16) << lead_hip.at(j)->getCoordX() << setw(16) << lead_hip.at(j)->getCoordY() << setw(16) << lead_hip.at(j)->getCoordZ();
			}
			for (int j = 0; j<lead_right.size(); j++)
			{
				output_file << std::endl << setw(8) << num++ << setw(16) << lead_right.at(j)->getCoordX() << setw(16) << lead_right.at(j)->getCoordY() << setw(16) << lead_right.at(j)->getCoordZ();
			}
			for (int j = 0; j<lead_left.size(); j++)
			{
				output_file << std::endl << setw(8) << num++ << setw(16) << lead_left.at(j)->getCoordX() << setw(16) << lead_left.at(j)->getCoordY() << setw(16) << lead_left.at(j)->getCoordZ();
			}
			output_file << std::endl << "*END";


		}

		void MainRepositioning::ReposContourHip(double angle, std::vector<hbm::NodePtr> vec_spline_new, set<hbm::Id> sidnodes, set<hbm::Id> tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent){


			std::vector<Node> initial_hip;

			std::ofstream hip_result("hip_result.txt");
			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			typedef std::set<Id>::iterator it;
			it iter;
			hip_result << "1";
			// calculte max_y
			/**
			* Calculate max y for hip contours nodes 
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}

			hip_result << "max_y" << max_y << std::endl;

			int f = 1, k = 1;  //hip





			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
                VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
                VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);














			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin()+1, meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin()+1, meta_ent.m_hbm_contours.Right_Thigh.end());


			hip_result << "base size" << base.size() << std::endl;
			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}
			hip_result << "lselector size" << lselector.size() << std::endl;
			hip_result << "rselector size" << rselector.size() << std::endl;


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}

			hip_result << "hipn size" << hipn.size() << std::endl;


			std::vector<Node> pleft, pright;



			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}


			hip_result << "pleft size" << pleft.size() << std::endl;
			hip_result << "pright size" << pright.size() << std::endl;

			//////////////////////////////////////////////   added ////////////////////////////////////////







			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

			};

			hip_result << "mapld size" << mapld.size() << std::endl;
			hip_result << "maprd size" << maprd.size() << std::endl;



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

			hip_result << "rmin" << rmin << std::endl;
			hip_result << "rmax" << rmax << std::endl;
			hip_result << "lmin" << lmin << std::endl;
			hip_result << "lmax" << lmax << std::endl;


			float final;
			double theta;
			set<Id> sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
				{
					NodePtr it(new Node);
					it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
					plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
				}
			}
*/
			hip_result << "plane_disr" << plane_disr << std::endl;

			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
				{
					NodePtr it(new Node);
					it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
					plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
				}
			}

*/
			hip_result << "plane_disl" << plane_disl << std::endl;

			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.05*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
				{
					NodePtr m(new Node);
					m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
					if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
					{
						tempnodes3.push_back(m);
					}
				}
			}
*/


			hip_result << "tempnodes3 size" << tempnodes3.size() << std::endl;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.05*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
				{
					NodePtr m(new Node);
					m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
					if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
					{
						tempnodes4.push_back(m);
					}
				}
			}
*/
			hip_result << "tempnodes4 size" << tempnodes4.size() << std::endl;
			hip_result << "hey size is " << lselector.size() << std::endl;

			for (int i = 0; i<lselector.size(); i++)
			{
				hip_result << "in";
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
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


					lselector[i] = repo.perform_rotation(lselector[i], angle*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], angle, flexion_axis_hip_a, flexion_axis_hip_b);
				}
				hip_result << "out";
			}// replaced 185 by max_y
			hip_result << "rselector" << std::endl;
			for (int i = 0; i<rselector.size(); i++)
			{
				hip_result << "in";

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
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



					rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], angle / 3, flexion_axis_hip_a, flexion_axis_hip_b);
				}

				hip_result << "out";
			}// replaced 185 by max_y 
			// hip rotation

			hip_result << "hipn" << std::endl;
			for (int i = 0; i < hipn.size(); i++){

				hip_result << "in";

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}



				/////// Done ///////////////



				NodePtr a(new Node);
				a = hipn.at(i);

					if (hipn.at(i)->getCoordY()>0){
						a = repo.perform_rotation(a, (angle)*final / 3, flexion_axis_hip_a, flexion_axis_hip_b);//rigid


						a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallelization

					}
					else{
						a = repo.perform_rotation(a, (angle)*final, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
						a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);//parallilization
					}


				f++;
				k++;


				hip_result << "out";
			}



			std::vector<Node> final_hip;


			int num = 0;

			std::ofstream contour_after_hip("contour_after_hip.k");
			contour_after_hip << "*NODE";
			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << hipn.at(j)->getCoordX() << setw(16) << hipn.at(j)->getCoordY() << setw(16) << hipn.at(j)->getCoordZ();
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << lselector.at(j)->getCoordX() << setw(16) << lselector.at(j)->getCoordY() << setw(16) << lselector.at(j)->getCoordZ();
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << rselector.at(j)->getCoordX() << setw(16) << rselector.at(j)->getCoordY() << setw(16) << rselector.at(j)->getCoordZ();
			}
			contour_after_hip << std::endl << "*END";


			repo.write_delaunay_input_file_hip("hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip("hip_final_contours.k", true, final_hip);






/*			size_t = meta_ent.m_hbm_contours.Left_Thigh.size();

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;

				// Flexion the contour

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Left_Thigh.at(j)->final_contour_points.push_back(**it);
				}

			}

			size_t = meta_ent.m_hbm_contours.Right_Thigh.size();

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = meta_ent.m_hbm_contours.Right_Thigh.at(j)->contour_points;

				// Flexion the contour

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Right_Thigh.at(j)->final_contour_points.push_back(**it);
				}

			}
			size_t = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.size();

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->contour_points;

				// Flexion the contour

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
				}

			}

			size_t = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.size();

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->contour_points;

				// Flexion the contour

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
				}

			}
			size_t = meta_ent.m_hbm_contours.Right_Knee_lower.size();

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = meta_ent.m_hbm_contours.Right_Knee_lower.at(j)->contour_points;

				// Flexion the contour

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Right_Knee_lower.at(j)->final_contour_points.push_back(**it);
				}

			}
			size_t = meta_ent.m_hbm_contours.Left_Knee_lower.size();

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;

				// Flexion the contour

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
				}

			}
			size_t = meta_ent.m_hbm_contours.Right_Foot.size();

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = meta_ent.m_hbm_contours.Right_Foot.at(j)->contour_points;

				// Flexion the contour

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Right_Foot.at(j)->final_contour_points.push_back(**it);
				}

			}
			size_t = meta_ent.m_hbm_contours.Left_Foot.size();

			for (int j = 0; j<size_t; j++){
				vector<NodePtr> cur_contour, rotated_contour;

				cur_contour = meta_ent.m_hbm_contours.Left_Foot.at(j)->contour_points;

				// Flexion the contour

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Left_Foot.at(j)->final_contour_points.push_back(**it);
				}

			}



			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, m_hbm_contours, all_bones_initial);
			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, m_hbm_contours, all_bones_final);

			*/



		}

		void MainRepositioning::ReposContourHip2(double angle, std::vector<hbm::NodePtr> vec_spline_new, VId sidnodes, VId tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent, string tmpPath){


			std::vector<Node> initial_hip;

			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			typedef VId it;
			it iter;
			// calculte max_y
			/**
			* Calculate max y for hip contours nodes
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}


			int f = 1, k = 1;  //hip





			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);














			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());


			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}



			std::vector<Node> pleft, pright;



			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (auto iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}



			//////////////////////////////////////////////   added ////////////////////////////////////////







			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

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
			VId sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/

			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/

			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/





			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/

			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (!mapld[i])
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


					lselector[i] = repo.perform_rotation(lselector[i], angle*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (2 * angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));//parallelization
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
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (0)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], 0, flexion_axis_hip_a, flexion_axis_hip_b);
				}

			}// replaced 185 by max_y 
			// hip rotation
			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}


				/////// Done ///////////////



				NodePtr a(new Node);
				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, (0)*final / 3, flexion_axis_hip_a, flexion_axis_hip_b);//rigid


					a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (angle)*final, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, (2 * angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);//parallilization
				}


				f++;
				k++;


			}



			std::vector<Node> final_hip;


			int num = 0;

			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));
			}

			repo.write_delaunay_input_file_hip(tmpPath + "/hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip(tmpPath + "/hip_final_contours.k", true, final_hip);



		}


		void MainRepositioning::ReposContourHipRightFlexion(double angle, std::vector<hbm::NodePtr> vec_spline_new, VId sidnodes, VId tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent, string tmpPath){


			std::vector<Node> initial_hip;

			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			// calculte max_y
			/**
			* Calculate max y for hip contours nodes
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}


			int f = 1, k = 1;  //hip





			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);














			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());


			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}



			std::vector<Node> pleft, pright;



			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (auto iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}



			//////////////////////////////////////////////   added ////////////////////////////////////////

			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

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
			VId sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/

			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/

			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/





			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/

			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (!mapld[i])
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


					lselector[i] = repo.perform_rotation(lselector[i], (0)*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], 0, flexion_axis_hip_a, flexion_axis_hip_b);
				}
			}// replaced 185 by max_y
			for (int i = 0; i<rselector.size(); i++)
			{

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (angle)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					rselector[i] = repo.perform_rotation(rselector[i], (2 * angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), flexion_axis_hip_b, flexion_axis_hip_a);//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], angle, flexion_axis_hip_a, flexion_axis_hip_b);
				}

			}// replaced 185 by max_y 
			// hip rotation
			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}


				/////// Done ///////////////



				NodePtr a(new Node);
				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, (angle)*final, flexion_axis_hip_a, flexion_axis_hip_b);//rigid


					a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (0)*final, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, (2 * angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallilization
				}


				f++;
				k++;


			}



			std::vector<Node> final_hip;


			int num = 0;

			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));
			}

			repo.write_delaunay_input_file_hip(tmpPath + "/hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip(tmpPath + "/hip_final_contours.k", true, final_hip);


		}

		void MainRepositioning::ReposContourHipTwistLeft(double angle, std::vector<hbm::NodePtr> vec_spline_new, VId sidnodes, VId tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent, string tmpPath){


			std::vector<Node> initial_hip;

			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;

			vectors lpatella(429.139, -145.256, -123.614);
			vectors rpatella(429.139, 145.256, -123.614);
			double max_y = 0;
			/**
			* Calculate max y for hip contours nodes
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}

			int f = 1, k = 1;  //hip

			//get landmark
			SId nid_content;
			double totallast = 0;

			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);


			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;

			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());

			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}


			std::vector<Node> pleft, pright;

			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (auto iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}


			//////////////////////////////////////////////   added ////////////////////////////////////////


			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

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
			VId sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/

			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/
			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/
			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/
			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (!mapld[i])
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


					lselector[i] = repo.perform_rotation(lselector[i], angle*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_b, lpatella);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (2 * angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), lpatella, flexion_axis_hip_b);//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], angle, flexion_axis_hip_b, lpatella);
				}
			}// replaced 185 by max_y
			for (int i = 0; i<rselector.size(); i++)
			{

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (0)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, rpatella);//rigid
					rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), flexion_axis_hip_a, rpatella);//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], 0, flexion_axis_hip_a, rpatella);
				}

			}// replaced 185 by max_y 
			// hip rotation
			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}
				/////// Done ///////////////



				NodePtr a(new Node);
				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, 0, flexion_axis_hip_a, rpatella);//rigid


					a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, rpatella);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (angle)*final, flexion_axis_hip_b, lpatella);//rigid
					a = repo.perform_rotation(a, 2 * (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), lpatella, flexion_axis_hip_b);//parallilization
				}


				f++;
				k++;


			}



			std::vector<Node> final_hip;


			int num = 0;

			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));
			}

			repo.write_delaunay_input_file_hip(tmpPath + "/hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip(tmpPath + "/hip_final_contours.k", true, final_hip);


		}

		void MainRepositioning::ReposContourHipRightTwisting(double angle, std::vector<hbm::NodePtr> vec_spline_new, VId sidnodes, VId tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent, std::string tmpPath){


			std::vector<Node> initial_hip;

			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;

			vectors lpatella(429.139, -145.256, -123.614);
			vectors rpatella(429.139, 145.256, -123.614);
			double max_y = 0;
			// calculate the max_y
			/**
			* Calculate max y for hip contours nodes
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}
			int f = 1, k = 1;  //hip


			//get landmark
			SId nid_content;
			double totallast = 0;

			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);














			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());

			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}


			std::vector<Node> pleft, pright;

			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (auto iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}

			//////////////////////////////////////////////   added ////////////////////////////////////////







			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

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
			VId sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/

			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/

			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/


			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/

			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (!mapld[i])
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


					lselector[i] = repo.perform_rotation(lselector[i], (0)*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_b, lpatella);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), flexion_axis_hip_b, lpatella);//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], 0, flexion_axis_hip_b, lpatella);
				}
			}// replaced 185 by max_y
			for (int i = 0; i<rselector.size(); i++)
			{

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (angle)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, rpatella);//rigid
					rselector[i] = repo.perform_rotation(rselector[i], 2 * (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), rpatella, flexion_axis_hip_a);//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], angle, flexion_axis_hip_a, rpatella);
				}

			}// replaced 185 by max_y 
			// hip rotation
			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}

				/////// Done ///////////////

				NodePtr a(new Node);
				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, (angle)*final, flexion_axis_hip_a, rpatella);//rigid


					a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), rpatella, flexion_axis_hip_a);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (0)*final, flexion_axis_hip_b, lpatella);//rigid
					a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, lpatella);//parallilization
				}


				f++;
				k++;


			}



			std::vector<Node> final_hip;


			int num = 0;

			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));
			}

			repo.write_delaunay_input_file_hip(tmpPath + "/hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip(tmpPath + "/hip_final_contours.k", true, final_hip);


		}

		void MainRepositioning::ReposContourHipAbductionRight(double angle, std::vector<hbm::NodePtr> vec_spline_new, VId sidnodes, VId tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent, std::string tmpPath){


			std::vector<Node> initial_hip;

			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			/**
			* Calculate max y for hip contours nodes
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}


			int f = 1, k = 1;  //hip





			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);
			vectors pata(25, 0, 0);

			vectors lpatella = flexion_axis_hip_b.operator+(pata);
			vectors rpatella = flexion_axis_hip_a.operator+(pata);












			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());


			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}


			std::vector<Node> pleft, pright;



			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (auto iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}


			//////////////////////////////////////////////   added ////////////////////////////////////////


			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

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
			VId sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/
			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/

			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/
			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (!mapld[i])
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


					lselector[i] = repo.perform_rotation(lselector[i], 0 * final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_b, lpatella);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (1 * angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), lpatella, flexion_axis_hip_b);//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], 0, flexion_axis_hip_b, lpatella);
				}
			}// replaced 185 by max_y
			for (int i = 0; i<rselector.size(); i++)
			{

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (angle)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, rpatella);//rigid
					rselector[i] = repo.perform_rotation(rselector[i], 2 * (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), flexion_axis_hip_a, rpatella);//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], angle, flexion_axis_hip_a, rpatella);
				}

			}// replaced 185 by max_y 
			// hip rotation
			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}


				/////// Done ///////////////



				NodePtr a(new Node);
				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, (angle)*final / 3, flexion_axis_hip_a, rpatella);//rigid


					a = repo.perform_rotation(a, 2 * (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, rpatella);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (0)*final, flexion_axis_hip_b, lpatella);//rigid
					a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), lpatella, flexion_axis_hip_b);//parallilization
				}


				f++;
				k++;


			}



			std::vector<Node> final_hip;


			int num = 0;

			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));
			}

			repo.write_delaunay_input_file_hip(tmpPath + "/hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip(tmpPath + "/hip_final_contours.k", true, final_hip);


		}
		void MainRepositioning::ReposContourHipAbductionLeft(double angle, std::vector<hbm::NodePtr> vec_spline_new, VId sidnodes, VId tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent, std::string tmpPath){


			std::vector<Node> initial_hip;

			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			/**
			* Calculate max y for hip contours nodes
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}


			int f = 1, k = 1;  //hip





			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);
			vectors pata(25, 0, 0);

			vectors lpatella = flexion_axis_hip_b.operator+(pata);
			vectors rpatella = flexion_axis_hip_a.operator+(pata);












			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());


			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}


			std::vector<Node> pleft, pright;



			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (auto iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}


			//////////////////////////////////////////////   added ////////////////////////////////////////


			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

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
			VId sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/
			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/

			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/
			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (!mapld[i])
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


					lselector[i] = repo.perform_rotation(lselector[i], angle*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_b, lpatella);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (2 * angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), lpatella, flexion_axis_hip_b);//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], angle, flexion_axis_hip_b, lpatella);
				}
			}// replaced 185 by max_y
			for (int i = 0; i<rselector.size(); i++)
			{

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (0)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, rpatella);//rigid
					rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), flexion_axis_hip_a, rpatella);//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], 0, flexion_axis_hip_a, rpatella);
				}

			}// replaced 185 by max_y 
			// hip rotation
			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}


				/////// Done ///////////////



				NodePtr a(new Node);
				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, (0)*final / 3, flexion_axis_hip_a, rpatella);//rigid


					a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, rpatella);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (angle)*final, flexion_axis_hip_b, lpatella);//rigid
					a = repo.perform_rotation(a, (2 * angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), lpatella, flexion_axis_hip_b);//parallilization
				}


				f++;
				k++;


			}



			std::vector<Node> final_hip;


			int num = 0;

			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));
			}

			repo.write_delaunay_input_file_hip(tmpPath + "/hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip(tmpPath + "/hip_final_contours.k", true, final_hip);


		}

		void MainRepositioning::ReposContourFlexion(double angle, std::vector<hbm::NodePtr> vec_spline_new, set<hbm::Id> sidnodes, set<hbm::Id> tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent){


			std::vector<Node> initial_hip;

			std::ofstream hip_result("hip_result.txt");
			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			typedef std::set<Id>::iterator it;
			it iter;
			// calculte max_y
			/**
			* Calculate max y for hip contours nodes
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}

			hip_result << "max_y" << max_y << std::endl;

			int f = 1, k = 1;  //hip





			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);














			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
//			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
//			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
//			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
//			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
//			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
//			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());


			hip_result << "base size" << base.size() << std::endl;
			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}
			hip_result << "lselector size" << lselector.size() << std::endl;
			hip_result << "rselector size" << rselector.size() << std::endl;


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}

			hip_result << "hipn size" << hipn.size() << std::endl;


			std::vector<Node> pleft, pright;



			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}


			hip_result << "pleft size" << pleft.size() << std::endl;
			hip_result << "pright size" << pright.size() << std::endl;

			//////////////////////////////////////////////   added ////////////////////////////////////////







			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

			};



			hip_result << "mapld size" << mapld.size() << std::endl;
			hip_result << "maprd size" << maprd.size() << std::endl;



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

			hip_result << "rmin" << rmin << std::endl;
			hip_result << "rmax" << rmax << std::endl;
			hip_result << "lmin" << lmin << std::endl;
			hip_result << "lmax" << lmax << std::endl;


			float final;
			double theta;
			set<Id> sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/
			hip_result << "plane_disr" << plane_disr << std::endl;

			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it(new Node);
			it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/
			hip_result << "plane_disl" << plane_disl << std::endl;

			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node) = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/


			hip_result << "tempnodes3 size" << tempnodes3.size() << std::endl;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m(new Node);
			m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/
			hip_result << "tempnodes4 size" << tempnodes4.size() << std::endl;
			hip_result << "hey size is " << lselector.size() << std::endl;

			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (!mapld[i])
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


					lselector[i] = repo.perform_rotation(lselector[i], angle*final + angle*(mapld[i] - lmin)*(1 - final) / (lmax / 6 - lmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], angle, flexion_axis_hip_a, flexion_axis_hip_b);
				}
			}// replaced 185 by max_y
			hip_result << "rselector" << std::endl;
			for (int i = 0; i<rselector.size(); i++)
			{

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*final + (angle / 3)*(maprd[i] - rmin)*(1 - final) / (rmax / 6 - rmin), flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], angle / 3, flexion_axis_hip_a, flexion_axis_hip_b);
				}

			}// replaced 185 by max_y 
			// hip rotation
			std::cout << "hipnsize" << hipn.size() << std::endl;
			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}

				std::cout << "kl";

				/////// Done ///////////////



				NodePtr a(new Node);
				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, (angle)*final / 3, flexion_axis_hip_a, flexion_axis_hip_b);//rigid


					a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (angle)*final, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);//parallilization
				}


				f++;
				k++;


			}



			std::vector<Node> final_hip;


			int num = 0;

			std::ofstream contour_after_hip("contour_after_hip.k");
			contour_after_hip << "*NODE";
			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << hipn.at(j)->getCoordX() << setw(16) << hipn.at(j)->getCoordY() << setw(16) << hipn.at(j)->getCoordZ();
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << lselector.at(j)->getCoordX() << setw(16) << lselector.at(j)->getCoordY() << setw(16) << lselector.at(j)->getCoordZ();
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << rselector.at(j)->getCoordX() << setw(16) << rselector.at(j)->getCoordY() << setw(16) << rselector.at(j)->getCoordZ();
			}
			contour_after_hip << std::endl << "*END";

			repo.write_delaunay_input_file_hip("hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip("hip_final_contours.k", true, final_hip);






			/*			size_t = meta_ent.m_hbm_contours.Left_Thigh.size();

			for (int j = 0; j<size_t; j++){
			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = meta_ent.m_hbm_contours.Left_Thigh.at(j)->contour_points;

			// Flexion the contour

			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			meta_ent.m_hbm_contours.Left_Thigh.at(j)->final_contour_points.push_back(**it);
			}

			}

			size_t = meta_ent.m_hbm_contours.Right_Thigh.size();

			for (int j = 0; j<size_t; j++){
			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = meta_ent.m_hbm_contours.Right_Thigh.at(j)->contour_points;

			// Flexion the contour

			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			meta_ent.m_hbm_contours.Right_Thigh.at(j)->final_contour_points.push_back(**it);
			}

			}
			size_t = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.size();

			for (int j = 0; j<size_t; j++){
			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->contour_points;

			// Flexion the contour

			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			meta_ent.m_hbm_contours.Left_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
			}

			}

			size_t = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.size();

			for (int j = 0; j<size_t; j++){
			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->contour_points;

			// Flexion the contour

			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
			}

			}
			size_t = meta_ent.m_hbm_contours.Right_Knee_lower.size();

			for (int j = 0; j<size_t; j++){
			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = meta_ent.m_hbm_contours.Right_Knee_lower.at(j)->contour_points;

			// Flexion the contour

			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			meta_ent.m_hbm_contours.Right_Knee_lower.at(j)->final_contour_points.push_back(**it);
			}

			}
			size_t = meta_ent.m_hbm_contours.Left_Knee_lower.size();

			for (int j = 0; j<size_t; j++){
			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->contour_points;

			// Flexion the contour

			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			meta_ent.m_hbm_contours.Left_Knee_lower.at(j)->final_contour_points.push_back(**it);
			}

			}
			size_t = meta_ent.m_hbm_contours.Right_Foot.size();

			for (int j = 0; j<size_t; j++){
			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = meta_ent.m_hbm_contours.Right_Foot.at(j)->contour_points;

			// Flexion the contour

			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			meta_ent.m_hbm_contours.Right_Foot.at(j)->final_contour_points.push_back(**it);
			}

			}
			size_t = meta_ent.m_hbm_contours.Left_Foot.size();

			for (int j = 0; j<size_t; j++){
			vector<NodePtr> cur_contour, rotated_contour;

			cur_contour = meta_ent.m_hbm_contours.Left_Foot.at(j)->contour_points;

			// Flexion the contour

			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			meta_ent.m_hbm_contours.Left_Foot.at(j)->final_contour_points.push_back(**it);
			}

			}



			repo.write_delaunay_input_file_2("Left_knee_contour.k", true, false, m_hbm_contours, all_bones_initial);
			repo.write_delaunay_input_file_2("Left_knee_contour_final_run.k", true, true, m_hbm_contours, all_bones_final);

			*/



		}

		
		void MainRepositioning::DelaunayPersonalizationHip(VId* sidnodes, FEModel& fem1, std::map<Id, ModCoord>* modcords, bool del_map, string tmpPath){




			vector<NodePtr> list_hip_ini;
			list_hip_ini.clear(); 



			for (auto it = sidnodes->begin(); it != sidnodes->end(); it++)
			{
				list_hip_ini.push_back(fem1.get<Node>(*it));

			}





			/*******************************************Flesh Nodes*************************************************************************/
			std::vector<point> vec_point;
			vec_point.clear();

			std::string tetgen_in_path = tmpPath + "/hip_initial_contours.node";
			std::string tetgen_out_path = tmpPath + "/hip_final_contours.node";

			if (del_map == true){
				vec_point = dmp.call_delaunay(tetgen_in_path, tetgen_out_path, list_hip_ini);
			}
			else{
				vec_point = dmp.call_delaunay_2(tetgen_in_path, tetgen_out_path, list_hip_ini);
			}
			for (int i = 0; i < vec_point.size(); i++){
                NodePtr p = fem1.get<Node>(vec_point.at(i).point_id);
				double x = vec_point.at(i).p_x;
				double y = vec_point.at(i).p_y;
				double z = vec_point.at(i).p_z;
				p->setCoord(x, y, z);
			}

		}

		void MainRepositioning::curve_fitting(FEModel& fem, Metadata& meta_ent){

			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getGenericMetadata(fem, meta_ent, "Right_KneeFlesh");
			std::cout << nid_content.size();
			std::ofstream matresult("matresult.txt");





			// First example
/*			long double x[] = { 0, 1, 2, 3, 5 };
			long double y[] = { 0, 1.4, 2.2, 3.5, 4.4 };
			LnReg StLn(5);
			cout << " Number of instances = " << StLn.getCountInstances() << endl;
			int i;
			long double a, b;
			for (i = 0; i<5; i++)
				StLn.SetData(i, x[i], y[i]);
			StLn.Solv(a, b);
			cout << "Solution: " << endl;
			cout << "a = " << a << endl
				<< "b = " << b << endl;
			cout << " or " << endl;
			cout << " y = " << a << "*x " << "+ " << b << endl;
			*/

			long double x[] = { 15, 20, 25, 30, 40, 50, 60, 70 };
			long double y[] = { 23, 27, 32, 37.5, 52.5, 73.5, 103, 144 };
			LnReg StLn(8);
			cout << " Number of instances = " << StLn.getCountInstances() << endl;
			int i;
			long double a, b;
			for (i = 0; i<8; i++)
				StLn.SetData(i, x[i], logl(y[i]));
			StLn.Solv(a, b);
			long double alpha = expl(b);
			long double beta = a;
			cout << "Solution: ";
			cout << "alpha = " << alpha << endl;
			cout << "beta = " << beta << endl;
			cout << " or" << endl;
			cout << "y = " << alpha << "exp( " << beta << " x )" << endl;
			cout << "Stopping distance at 90 mi/hr = ";
			cout << alpha*exp(beta*(90)) << " feet" << endl;
			cout << endl;
			cout << "speed stopping distance actual stopping distance " << endl;
			for (i = 0; i < 8; i++)
			{
				cout << x[i];
				cout.width(20); cout.precision(5); cout.left;
				cout << alpha*expl(beta*x[i]);
				cout.width(15); cout.precision(5); cout.left;
				cout << " " << y[i] << endl;

			}


/*			std::vector<Node> list_knee_ini;

			for (auto it = nid_content.begin(); it != nid_content.end(); it++)
			{
				list_knee_ini.push_back(*fem.get<Node>(*it));
				if (list_knee_ini.size() > 4){
					break;
				}
			}

			
		

			int iterates = 0;
			vector<float> final_coeff;
			for (int i = 0; i < list_knee_ini.size(); i++)
			{
				double t_temp = list_knee_ini.at(i).getCoordY();
				list_knee_ini.at(i).getCoordY() = list_knee_ini.at(i).getCoordZ();
				list_knee_ini.at(i).getCoordZ() = t_temp;
			}

//				if (list_knee_ini.size() < 6)
//					break;
				Eigen::Matrix2d y(4, 1);
				matresult  << "Matrix y------ \n";
				for (int i = 0; i < 4; i++){
					y(i, 0) = 0;
					for (int j = 0; j < list_knee_ini.size(); j++){
						y(i, 0) += list_knee_ini[j].getCoordY()*pow(list_knee_ini[j].getCoordX(), i);
					}
					matresult << y(i, 0) << std::endl;
				}

*/				
/*				Eigen::Matrix2d x(4, 4);
				matresult << "Matrix x ------ \n";
				for (int i = 0; i < 4; i++){
					for (int j = 0; j < 4; j++){
						x(i, j) = 0;
						for (int k = 0; k < list_knee_ini.size(); k++){
							x(i, j) += pow(list_knee_ini[k].getCoordX(), (i + j));
						}
					}
				}
				
*/			/*	Eigen::Matrix2d xinv(4, 4);
				xinv = x.inverse();
				matresult << "Inverse x ----- \n";
				for (int i = 0; i < 4; i++){
					for (int j = 0; j < 4; j++){
						matresult << xinv(i, j) << '\t';
					}
					matresult << std::endl;
				}

				Eigen::Matrix2d a(4, 1);
				for (int i = 0; i < 4; i++)
					a(i, 0) = 0;

				for (int i = 0; i < 4; i++){
					for (int j = 0; j < 4; j++){
						a(i, 0) += xinv(i, j)*y(j, 0);
					}
				}
				*/
				/*
				// testing new algo
				std::vector<Node> valids;
				for (int k = 0; k < list_knee_ini.size(); k++)
				{
					Node tp;
					double x1 = list_knee_ini[k].getCoordX();
					double y1 = 0;
					double z1 = x1 + y1;
					tp.setCoord(x1, y1, z1);
					for (int i = 0; i < 4; i++)
						tp.getCoordY() += a(i, 0)*pow(tp.getCoordY(), i);

					vectors a1 = vectors(0, list_knee_ini[k].getCoordY() - tp.getCoordY(), 0); // angle pi/2
					vectors a2 = vectors(1, 3 * a(3, 0)*pow(tp.getCoordX(), 2) + 2 * a(2, 0)*pow(tp.getCoordX(), 1) + a(1, 0), 0); // angle of the tangent
					double nang = acos(a1.dot(a2) / (a1.mod()*a2.mod()));
					if (nang > 3.14159 / 2)
					{
						valids.push_back(list_knee_ini[k]);
					}

				list_knee_ini.clear();
				list_knee_ini = valids;
				iterates++;
				final_coeff.push_back(a(0, 0));
				final_coeff.push_back(a(1, 0));
				final_coeff.push_back(a(2, 0));
				final_coeff.push_back(a(3, 0));
				valids.clear();
			}
			for (int i = 0; i < list_knee_ini.size(); i++)
			{
				double t_temp = list_knee_ini[i].getCoordY();
				list_knee_ini[i].getCoordY() = list_knee_ini[i].getCoordZ();
				list_knee_ini[i].getCoordZ() = t_temp;
			}

			std::ofstream coeff("coeff.txt");
			for (int i = 0; i < final_coeff.size(); i++){

				coeff << "a" << i << " " << final_coeff.at(i) << std::endl;
			}
			*/
		}
			//			return final_coeff;

		void MainRepositioning::curve_fitting_2(FEModel& fem, Metadata& meta_ent){


			int i, j, k;
			const int n = 3;
			const int N = 7;
			long double x[] = { 15, 20, 25, 30, 40, 50, 60, 70 };
			long double y[] = { 23, 27, 32, 37.5, 52.5, 73.5, 103, 144 };

			cout.precision(4);                        //set precision
			cout.setf(ios::fixed);
//			cout << "\nEnter the no. of data pairs to be entered:\n";        //To find the size of arrays that will store x,y, and z values
//			N = 3;
//			double x[N], y[N];
//			cout << "\nEnter the x-axis values:\n";                //Input x-values
//			for (i = 0; i<N; i++)
//				cin >> x[i];
//			cout << "\nEnter the y-axis values:\n";                //Input y-values
//			for (i = 0; i<N; i++)
//				cin >> y[i];
//			cout << "\nWhat degree of Polynomial do you want to use for the fit?\n";
//			cin >> n;                                // n is the degree of Polynomial 
			double X[2 * n + 1];                        //Array that will store the values of sigma(xi),sigma(xi^2),sigma(xi^3)....sigma(xi^2n)
			for (i = 0; i<2 * n + 1; i++)
			{
				X[i] = 0;
				for (j = 0; j<N; j++)
					X[i] = X[i] + pow(x[j], i);        //consecutive positions of the array will store N,sigma(xi),sigma(xi^2),sigma(xi^3)....sigma(xi^2n)
			}
			double B[n + 1][n + 2], a[n + 1];            //B is the Normal matrix(augmented) that will store the equations, 'a' is for value of the final coefficients
			for (i = 0; i <= n; i++)
				for (j = 0; j <= n; j++)
					B[i][j] = X[i + j];            //Build the Normal matrix by storing the corresponding coefficients at the right positions except the last column of the matrix
			double Y[n + 1];                    //Array to store the values of sigma(yi),sigma(xi*yi),sigma(xi^2*yi)...sigma(xi^n*yi)
			for (i = 0; i<n + 1; i++)
			{
				Y[i] = 0;
				for (j = 0; j<N; j++)
					Y[i] = Y[i] + pow(x[j], i)*y[j];        //consecutive positions will store sigma(yi),sigma(xi*yi),sigma(xi^2*yi)...sigma(xi^n*yi)
			}
			for (i = 0; i <= n; i++)
				B[i][n + 1] = Y[i];                //load the values of Y as the last column of B(Normal Matrix but augmented)
			const int n1 = n + 1;                //n is made n+1 because the Gaussian Elimination part below was for n equations, but here n is the degree of polynomial and for n degree we get n+1 equations
			cout << "\nThe Normal(Augmented Matrix) is as follows:\n";
			for (i = 0; i<n1; i++)            //print the Normal-augmented matrix
			{
				for (j = 0; j <= n1; j++)
					cout << B[i][j] << setw(16);
				cout << "\n";
			}
			for (i = 0; i<n1; i++)                    //From now Gaussian Elimination starts(can be ignored) to solve the set of linear equations (Pivotisation)
				for (k = i + 1; k<n1; k++)
					if (B[i][i]<B[k][i])
						for (j = 0; j <= n1; j++)
						{
							double temp = B[i][j];
							B[i][j] = B[k][j];
							B[k][j] = temp;
						}

			for (i = 0; i<n1 - 1; i++)            //loop to perform the gauss elimination
				for (k = i + 1; k<n1; k++)
				{
					double t = B[k][i] / B[i][i];
					for (j = 0; j <= n1; j++)
						B[k][j] = B[k][j] - t*B[i][j];    //make the elements below the pivot elements equal to zero or elimnate the variables
				}
			for (i = n1 - 1; i >= 0; i--)                //back-substitution
			{                        //x is an array whose values correspond to the values of x,y,z..
				a[i] = B[i][n1];                //make the variable to be calculated equal to the rhs of the last equation
				for (j = 0; j<n1; j++)
					if (j != i)            //then subtract all the lhs values except the coefficient of the variable whose value                                   is being calculated
						a[i] = a[i] - B[i][j] * a[j];
				a[i] = a[i] / B[i][i];            //now finally divide the rhs by the coefficient of the variable to be calculated
			}
			cout << "\nThe values of the coefficients are as following:\n";
			for (i = 0; i<n1; i++)
				cout << "x^" << i << "=" << a[i] << endl;            // Print the values of x^0,x^1,x^2,x^3,....    
			cout << "\nHence the fitted Polynomial is given by:\ny=";
			for (i = 0; i<n1; i++)
				cout << " + (" << a[i] << ")" << "x^" << i;
			cout << "\n";

		}


		void MainRepositioning::convxhull_detection(FEModel& fem, Metadata& meta_ent){

			SId nid_content = repo.getLandmarks(fem, meta_ent, "Right_KneeFlesh");
			std::cout << nid_content.size();
			std::ofstream convhullpoints("conv_hull.k");
			std::ofstream knee_test("tknee_test.k");
			vector<Node> list_knee_ini;
			list_knee_ini.clear();

			int iterates = 0;
			vector<float> final_coeff;

			for (auto it = nid_content.begin(); it != nid_content.end(); it++)
			{
				list_knee_ini.push_back(*fem.get<Node>(*it));
			}

			for (int i = 0; i < list_knee_ini.size(); i++)
			{
				double t_temp = list_knee_ini.at(i).getCoordY();
				list_knee_ini.at(i).getCoordY() = list_knee_ini.at(i).getCoordZ();
				list_knee_ini.at(i).getCoordZ() = t_temp;
				list_knee_ini.at(i).getCoordX();
			}

			std::vector<Node> conv_hull;
			conv_hull = repo.convexHull(list_knee_ini);

			for (int i = 0; i < conv_hull.size(); i++)
			{
				double t_temp = conv_hull[i].getCoordY();
				conv_hull[i].getCoordY() = 0;
				conv_hull[i].getCoordZ() = t_temp;
			}

			for (int i = 0; i < list_knee_ini.size(); i++)
			{
				double t_temp = list_knee_ini[i].getCoordY();
				list_knee_ini[i].getCoordY() = list_knee_ini[i].getCoordZ();
				list_knee_ini[i].getCoordZ() = t_temp;
			}
			convhullpoints << "*Node";
			int knum = 0;
			for (int j = 0; j < conv_hull.size(); j++)
			{
				convhullpoints << endl << setw(8) << knum++ << setw(16) << conv_hull.at(j).getCoordX() << setw(16) << conv_hull.at(j).getCoordY() << setw(16) << conv_hull.at(j).getCoordZ();

			}
			convhullpoints << endl << "*End";

			knee_test << "*Node";
			knum = 0;
			for (int j = 0; j < list_knee_ini.size(); j++)
			{
				knee_test << endl << setw(8) << knum++ << setw(16) << list_knee_ini.at(j).getCoordX() << setw(16) << list_knee_ini.at(j).getCoordY() << setw(16) << list_knee_ini.at(j).getCoordZ();

			}
			knee_test << endl << "*End";

		}

		void MainRepositioning::tetgenerationop(){

			const int MAXLEN = 512;
			char line[MAXLEN];

			ifstream kuldeep("kuldeep.txt");
			int id;
			double x;
			double y;
			double z;
			std::ofstream kuldeep_node("kuldeep.node");

//			kuldeep_node << "5";
			while (!kuldeep.eof()){
				kuldeep.getline(line, MAXLEN, '\n');
				istringstream iss_line(line);
				kuldeep >> id >> x >> y >> z;
				if (id == 0){
					kuldeep_node << "5";
				}
				kuldeep_node << endl << id << " " << x << " " << y << " " << z;
			}
			kuldeep.close();
			kuldeep_node.close();
			dmp.tetgentesting("kuldeep.node");
		}

		HBM_contours MainRepositioning::readContour(std::string filename, std::map<int, piper::hbm::Contour*>* cmap, std::vector<NodePtr>* vec_spline)
		{

			const int MAXLEN = 512;
			char line[MAXLEN];
			std::ifstream k_file(filename);
			HBM_contours m_hbm_contours;
			//	std::ofstream keyword_file("keyword_file.k");
			//	keyword_file << "*NODE";

			//	std::ofstream knee_contour_oids("knee_contour_oids.txt");
			//	std::ofstream contour_data("contour_data.txt");
			//	contour_data << "hey";
			enum parser_state_t { INIT, READPOINT, READPLANE, READSPLINE, READCOORD, READCIRCLE, READPOLY, READCUBIC, READAXIS };
			enum parser_state_t parser_state = INIT;
			std::map<int, NodePtr> hash_point;
			std::map<int, Plane*> contour_plane;
			std::map<int, Contour*> poly_cont;
			std::map<int, Contour*> spline_cont;
			std::map<int, Contour*> circle_cont;
			//std::ofstream poly_id("poly_id.txt");
			std::vector<NodePtr> p_vec;
			std::vector<Plane*> plane_vec;
			std::vector<NodePtr> node_vec;
			std::vector<NodePtr> spline_vec;
			std::vector<Contour*> circle_contour;
			std::vector<unsigned int> frames_vec;
			std::streampos pos;
			bool poly = false;
			while (!k_file.eof())
			{
				if (poly)
				{
					k_file.seekg(pos);
					p_vec.clear();
				}
				k_file.getline(line, MAXLEN, '\n');

				if (line[0] == '*') {				// state change (new section)
					poly = false;
					if (!strcmp(line + 1, "POINT"))
					{
						parser_state = READPOINT;
					}
					else if (!strcmp(line + 1, "PLANE"))
					{
						parser_state = READPLANE;
					}
					else if (!strcmp(line + 1, "SPLINE_POINTS"))
					{
						parser_state = READSPLINE;
					}

					else if (!strcmp(line + 1, "COORDINATE_SYSTEM"))
					{
						parser_state = READCOORD;
					}
					else if (!strcmp(line + 1, "CIRCLE_CONTOUR"))
					{
						parser_state = READCIRCLE;
					}
					else if (!strcmp(line + 1, "POLYLINE_CONTOUR"))
					{
						parser_state = READPOLY;
					}
					else if (!strcmp(line + 1, "CUBIC_INTERP_SPLINE_CONTOUR"))
					{
						parser_state = READCUBIC;
					}
					else if (!strcmp(line + 1, "AXIS"))
					{
						parser_state = READAXIS;
					}
					else
					{
						parser_state = INIT;
					}

				}
				else if (line[0] == '$')
				{		// comments (ignore)


				}
				else {							// read data
					switch (parser_state)
					{
					case READPOINT:
					{
						int point_id;
						double x, y, z;
						std::istringstream iss_line(line);

						iss_line >> point_id >> x >> y >> z;
						x = -x;
						z = -z;

						NodePtr newnode(new Node);
						newnode->setCoord(x, y, z);
						node_vec.push_back(newnode);
						hash_point.insert(std::pair<int, NodePtr>(point_id, newnode));

						//				keyword_file << std::endl << std::setw(8) << point_id << std::setw(16) << x << std::setw(16) << y << std::setw(16) << z;
						break;
					}
					case READSPLINE:
					{
						int point_id;
						double x, y, z;
						std::istringstream iss_line(line);
						iss_line >> point_id >> x >> y >> z;
						NodePtr newnode(new Node);
						newnode->setCoord(x, y, z);
						spline_vec.push_back(newnode);
						break;
					}
					case READPLANE:
					{
						int pid, p1, p2, p3;

						std::istringstream iss_line(line);
						iss_line >> pid >> p1 >> p2 >> p3;
						NodePtr a(new Node);
						a = hash_point[p1];
						NodePtr b(new Node);
						b = hash_point[p2];
						NodePtr c(new Node);
						c = hash_point[p3];

						Plane* newplane = new Plane(pid, a, b, c);

						contour_plane[pid] = newplane;

						break;
					}
					case READCIRCLE:
					{
						int cid, s_no, centre, region, plane_id, lcs_id;
						double R1, R2;

						std::istringstream iss_line3(line);
						iss_line3 >> cid >> s_no >> region >> centre >> plane_id >> lcs_id >> R1 >> R2;
						NodePtr a(new Node);
						a = hash_point[centre];
						int n = 50;
						Contour* circle_cont = new Contour(cid, s_no, region, a, plane_id, R1, R2, n);
						poly_cont[cid] = circle_cont;

						circle_contour.push_back(circle_cont);

						break;
					}

					case READPOLY:
					{
						int cid, region, plane_id, lcs_id;
						unsigned int s_no;
						std::istringstream iss_line4(line);
						iss_line4 >> cid >> s_no >> region >> plane_id >> lcs_id;
						while (line[0] != '*')
						{
							poly = true;
							int p1;
							pos = k_file.tellg();
							k_file.getline(line, MAXLEN, '\n');
							if (line[0] == '$')
							{
							}
							else if (line[0] == '*')
							{
							}
							else
							{
								std::istringstream iss_line5(line);
								for (int k = 0; k <= 7; k++)
								{
									iss_line5 >> p1;
									if ((p1 != 0) & (p1 <= 99999999))
									{
										NodePtr a(new Node);
										a = hash_point[p1];
										p_vec.push_back(a);
									}
								}

								Contour* poly_contour = new Contour(cid, s_no, region, plane_id, lcs_id, &p_vec);
								poly_cont[cid] = poly_contour;



								/************************** contour sequencing testing*********************/




								/************************** contour sequencing testing*********************/



							}


						}

						break;
					}
					case READCUBIC:
					{
						int cid, s_no, region, plane_id, lcs_id, num;

						std::istringstream iss_line3(line);
						iss_line3 >> cid >> s_no >> region >> plane_id >> lcs_id >> num;



						k_file.getline(line, MAXLEN, '\n');
						int a;
						double b;
						std::vector<NodePtr> point_temp;
						std::vector<double> u;
						if (line[0] == '$')
						{
							k_file.getline(line, MAXLEN, '\n');
							std::istringstream iss_line4(line);
							for (int i = 0; i<4; i++)
							{
								iss_line4 >> a;
								point_temp.push_back(hash_point[a]);
							}
						}
						else
						{
							std::istringstream iss_line4(line);
							for (int i = 0; i<4; i++)
							{
								iss_line4 >> a;
								point_temp.push_back(hash_point[a]);
							}
						}

						k_file.getline(line, MAXLEN, '\n');
						if (line[0] == '$')
						{
							k_file.getline(line, MAXLEN, '\n');
							std::istringstream iss_line4(line);
							for (int i = 0; i<4; i++)
							{
								iss_line4 >> b;
								u.push_back(b);
							}
						}
						else
						{
							std::istringstream iss_line4(line);
							for (int i = 0; i<4; i++)
							{
								iss_line4 >> b;
								u.push_back(b);
							}
						}
						Contour* spline_cont = new Contour(cid, s_no, region, plane_id, lcs_id, &point_temp, &u, num);
						poly_cont[cid] = spline_cont;

						break;
					}
					case READAXIS:{

						/*						unsigned int axis_id;
						double first_dir, second_dir;

						std::istringstream iss_line5(line);
						iss_line5 >> axis_id >> first_dir >> second_dir;
						Frame* p = new Frame();

						p->setId(axis_id);
						p->setOrigin(0.00);
						p->setFirstDirection(first_dir);
						p->setSecondDirection(second_dir);

						m_frames.setEntity(p);

						frames_vec.push_back(axis_id);
						*/
						break;
					}


					}

				}
			}











			//	keyword_file << std::endl << "*END";

			//poly_id.close();
			//std::cout<<50 << std::endl;
			//contour_data.close();






			/********************generating circle contour ***************************************/



			//	std::ofstream circle_contours("circle_contours.k");
			//	circle_contours << "*NODE";


			for (int l = 0; l < circle_contour.size(); l++){

				double  A1, B1, C1, x1, y1, z1, magN, magU;
				NodePtr centroid(new Node);
				NodePtr  n1(new Node);
				NodePtr  n2(new Node);
				NodePtr  n3(new Node);
				centroid = circle_contour.at(l)->centre;

				int pid = circle_contour.at(l)->planeid;
				Plane* plane_t = contour_plane[pid];
				std::vector<NodePtr> plane_temp;
				plane_temp = plane_t->get_3points();

				n1 = plane_temp.at(0);
				n2 = plane_temp.at(1);
				n3 = plane_temp.at(2);

				std::vector<double> plane_coeff;
				plane_coeff = plane_t->generate_abcd(n1, n2, n3);
				A1 = plane_coeff.at(0);
				B1 = plane_coeff.at(1);
				C1 = plane_coeff.at(2);

				x1 = (n1->getCoordX() + n2->getCoordX()) / 2;
				y1 = (n1->getCoordY() + n2->getCoordY()) / 2;
				z1 = (n1->getCoordZ() + n2->getCoordZ()) / 2;

				x1 = x1 - centroid->getCoordX();
				y1 = y1 - centroid->getCoordY();
				z1 = z1 - centroid->getCoordZ();

				magN = sqrt(A1*A1 + B1*B1 + C1*C1);
				A1 = A1 / magN;
				B1 = B1 / magN;
				C1 = C1 / magN;
				magU = sqrt(x1*x1 + y1*y1 + z1*z1);
				x1 = x1 / magU;
				y1 = y1 / magU;
				z1 = z1 / magU;

				double R1 = circle_contour.at(l)->radius1, R2 = circle_contour.at(l)->radius2, x, y, z;

				for (int i = 0; i < 360;)
				{
					x = B1*z1 - C1*y1;
					y = C1*x1 - A1*z1;
					z = A1*y1 - B1*x1;
					NodePtr n(new Node);
					double nx, ny, nz;

					nx = (R1*cos(i*PI / 180)*x1) + (R2*sin(i*PI / 180)*x) + centroid->getCoordX();
					ny = (R1*cos(i*PI / 180)*y1) + (R2*sin(i*PI / 180)*y) + centroid->getCoordY();
					nz = (R1*cos(i*PI / 180)*z1) + (R2*sin(i*PI / 180)*z) + centroid->getCoordZ();

					n->setCoord(nx, ny, nz);
					circle_contour.at(l)->contour_points.push_back(n);

					i = i + 3;
				}


			}
			int	m = 0;

			/*	for (int l = 0; l < circle_contour.size(); l++){
			for (int j = 0; j < circle_contour.at(l)->contour_points.size(); j++){
			m = m + 1;
			circle_contours << std::endl << std::setw(8) << m << std::setw(16) << circle_contour.at(l)->contour_points.at(j)->getCoordX() << std::setw(16) << circle_contour.at(l)->contour_points.at(j)->getCoordY() << std::setw(16) << circle_contour.at(l)->contour_points.at(j)->getCoordZ();
			}
			}


			circle_contours << std::endl << "*END";
			*/



			/********************generating circle contour ***************************************/


			*cmap = poly_cont;
			*vec_spline = spline_vec;

			int u234 = 0;
			//	std::ofstream centroid("contour_centroid.k");
			//	centroid << "*NODE";
			Contour* jx;
			typedef std::map<int, Contour*>::iterator it_type;
			for (it_type iterator = poly_cont.begin(); iterator != poly_cont.end(); iterator++){
				jx = iterator->second;

				for (int j = 0; j < jx->contour_points.size(); j++){
					jx->centroid = jx->centroid_calculation();
					//			centroid << std::endl << std::setw(8) << u234 << std::setw(16) << jx->centroid.getCoordX() << std::setw(16) << jx->centroid.getCoordY() << std::setw(16) << jx->centroid.getCoordZ();
					u234++;
				}
			}
			//	centroid << std::endl << "*END";


			int region = 0;
			m_hbm_contours.clear();


			typedef std::map<int, Contour*>::iterator it_type;
			for (it_type iterator = poly_cont.begin(); iterator != poly_cont.end(); iterator++)
			{
				region = iterator->second->get_body_region();
				switch (region)
				{
				case 1:
				{
					m_hbm_contours.Right_Foot.push_back(iterator->second);
					break;
				}
				case 2:
				{
					m_hbm_contours.Left_Foot.push_back(iterator->second);
					break;
				}
				case 3:
				{
					m_hbm_contours.Right_Ankle_to_Calf.push_back(iterator->second);
					break;
				}
				case 4:
				{
					m_hbm_contours.Left_Ankle_to_Calf.push_back(iterator->second);
					break;
				}
				case 5:
				{
					m_hbm_contours.Right_Knee_lower.push_back(iterator->second);
					break;
				}
				case 6:
				{
					m_hbm_contours.Left_Knee_lower.push_back(iterator->second);
					break;
				}
				case 7:
				{
					m_hbm_contours.Right_Knee_upper.push_back(iterator->second);
					break;
				}
				case 8:
				{
					m_hbm_contours.Left_Knee_upper.push_back(iterator->second);
					break;
				}
				case 9:
				{
					m_hbm_contours.Right_Thigh.push_back(iterator->second);
					break;
				}
				case 10:
				{
					m_hbm_contours.Left_Thigh.push_back(iterator->second);
					break;
				}
				case 11:
				{
					m_hbm_contours.Hip.push_back(iterator->second);
					break;
				}
				case 12:
				{
					m_hbm_contours.Abdomen.push_back(iterator->second);
					break;
				}
				case 13:
				{
					m_hbm_contours.Thorax.push_back(iterator->second);
					break;
				}
				case 14:
				{
					m_hbm_contours.Neck.push_back(iterator->second);
					break;
				}
				case 15:
				{
					m_hbm_contours.Head.push_back(iterator->second);
					break;
				}
				case 16:
				{
					m_hbm_contours.Right_Palm.push_back(iterator->second);
					break;
				}
				case 17:
				{
					m_hbm_contours.Left_Palm.push_back(iterator->second);
					break;
				}
				case 18:
				{
					m_hbm_contours.Right_Forearm.push_back(iterator->second);
					break;
				}
				case 19:
				{
					m_hbm_contours.Left_Forearm.push_back(iterator->second);
					break;
				}
				case 20:
				{
					m_hbm_contours.Right_Elbow_lower.push_back(iterator->second);
					break;
				}
				case 21:
				{
					m_hbm_contours.Left_Elbow_lower.push_back(iterator->second);
					break;
				}
				case 22:
				{
					m_hbm_contours.Right_Elbow_upper.push_back(iterator->second);
					break;
				}
				case 23:
				{
					m_hbm_contours.Left_Elbow_upper.push_back(iterator->second);
					break;
				}
				case 24:
				{
					m_hbm_contours.Right_Biceps.push_back(iterator->second);
					break;
				}
				case 25:
				{
					m_hbm_contours.Left_Biceps.push_back(iterator->second);
					break;
				}
				case 26:
				{
					m_hbm_contours.Right_biceps_to_shoulder.push_back(iterator->second);
					break;
				}
				case 27:
				{
					m_hbm_contours.Left_biceps_to_shoulder.push_back(iterator->second);
					break;
				}
				case 28:
				{
					m_hbm_contours.Hip_right.push_back(iterator->second);
					break;
				}
				case 29:
				{
					m_hbm_contours.Hip_left.push_back(iterator->second);
					break;
				}
				case 30:
				{
					m_hbm_contours.Keypoints.push_back(iterator->second);
					break;
				}
				case 31:
				{
					m_hbm_contours.Right_Abdomen.push_back(iterator->second);
					break;
				}
				case 32:
				{
					m_hbm_contours.Left_Abdomen.push_back(iterator->second);
					break;
				}
				case 33:
				{
					m_hbm_contours.Right_Thorax.push_back(iterator->second);
					break;
				}
				case 34:
				{
					m_hbm_contours.Left_Thorax.push_back(iterator->second);
					break;
				}

				}
			}



			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Palm);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Palm);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Foot);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Thigh);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Foot);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Ankle_to_Calf);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Ankle_to_Calf);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Knee_lower);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Knee_lower);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Knee_upper);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Knee_upper);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Thigh);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Hip);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Abdomen);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Thorax);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Neck);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Head);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Forearm);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Forearm);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Elbow_lower);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Elbow_lower);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Elbow_upper);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Elbow_upper);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Biceps);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Biceps);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_biceps_to_shoulder);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_biceps_to_shoulder);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Hip_right);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Hip_left);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Keypoints);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Abdomen);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Abdomen);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Right_Thorax);
			m_hbm_contours.full_body.push_back(m_hbm_contours.Left_Thorax);

			/*
			cout << "m_hbm_contours.Right_Ankle_to_Calf.size() " << m_hbm_contours.Right_Ankle_to_Calf.size() << endl;  // size : 62
			cout << "m_hbm_contours.Left_Ankle_to_Calf.size() " << m_hbm_contours.Left_Ankle_to_Calf.size() << endl;   // size : 62
			cout << "m_hbm_contours.Right_Foot.size() " << m_hbm_contours.Right_Foot.size() << endl;  // size : 15
			cout << "m_hbm_contours.Left_Foot.size() " << m_hbm_contours.Left_Foot.size() << endl;  // size : 15
			cout << "m_hbm_contours.Right_Knee_lower.size() " << m_hbm_contours.Right_Knee_lower.size() << endl;    ///  size  : 5
			cout << "m_hbm_contours.Left_Knee_lower.size() " << m_hbm_contours.Left_Knee_lower.size() << endl;      /// size : 5
			cout << "m_hbm_contours.Right_Thigh.size() " << m_hbm_contours.Left_Knee_lower.size() << endl;        
			cout << "m_hbm_contours.Left_Thigh.size()" << m_hbm_contours.Left_Knee_lower.size() << endl;
			cout << "m_hbm_contours.Right_Palm.size()" << m_hbm_contours.Right_Palm.size() << endl;             /// size : 0
			cout << "m_hbm_contours.Left_Palm.size()" << m_hbm_contours.Left_Palm.size() << endl;               /// size : 0
			cout << "m_hbm_contours.Right_Abdomen.size()" << m_hbm_contours.Right_Abdomen.size() << std::endl;     /// size : 7
			cout << "m_hbm_contours.Left_Abdomen.size()" << m_hbm_contours.Left_Abdomen.size() << std::endl;     
			cout << "m_hbm_contours.Right_Biceps.size()" << m_hbm_contours.Right_Biceps.size() << endl;          /// size: 10
			cout << "m_hbm_contours.Right_biceps_to_shoulder.size()" << m_hbm_contours.Right_biceps_to_shoulder.size() << endl;     /// size : 14
			cout << "m_hbm_contours.Hip.size() " << m_hbm_contours.Hip.size() << endl;             /// size : 13 
			cout << "m_hbm_contours.Abdomen.size() " << m_hbm_contours.Abdomen.size() << endl;         /// size : 0
			cout << "m_hbm_contours.Thorax.size() " << m_hbm_contours.Thorax.size() << endl;          /// size:0
			cout << "m_hbm_contours.Neck.size() " << m_hbm_contours.Neck.size() << endl;            /// size: 4
			cout << "m_hbm_contours.Head.size() " << m_hbm_contours.Head.size() << endl;           /// size: 21
			cout << "m_hbm_contours.Right_Palm.size() " << m_hbm_contours.Right_Palm.size() << endl;         /// size: 0
			cout << "m_hbm_contours.Left_Palm.size() " << m_hbm_contours.Left_Palm.size() << endl;           /// size: 0
			cout << "m_hbm_contours.Right_Forearm.size() " << m_hbm_contours.Right_Forearm.size() << endl;    /// size: 28
			cout << "m_hbm_contours.Left_Forearm.size() " << m_hbm_contours.Left_Forearm.size() << endl;       /// size: 28
			cout << "m_hbm_contours.Right_Elbow_lower.size() " << m_hbm_contours.Right_Elbow_lower.size() << endl;   /// size: 3  
			cout << "m_hbm_contours.Left_Elbow_lower.size() " << m_hbm_contours.Left_Elbow_lower.size() << endl;      ///size: 3
			cout << "m_hbm_contours.Left_Elbow_upper.size() " << m_hbm_contours.Left_Elbow_upper.size() << endl;  /// size: 0
			cout << "m_hbm_contours.Right_Elbow_upper.size() " << m_hbm_contours.Right_Elbow_upper.size() << endl;    /// size: 0
			cout << "m_hbm_contours.Right_Biceps.size() " << m_hbm_contours.Right_Biceps.size() << endl;           /// size: 10
			cout << "m_hbm_contours.Left_Biceps.size() " << m_hbm_contours.Left_Biceps.size() << endl;             /// size: 10  
			cout << "m_hbm_contours.Right_biceps_to_shoulder.size() " << m_hbm_contours.Right_biceps_to_shoulder.size() << endl;   ///size: 14
			cout << "m_hbm_contours.Left_biceps_to_shoulder.size() " << m_hbm_contours.Left_biceps_to_shoulder.size() << endl;     ///size: 14
			cout << "m_hbm_contours.Hip_left.size() " << m_hbm_contours.Hip_left.size() << endl;    ///size: 0
			cout << "m_hbm_contours.Hip_right.size() " << m_hbm_contours.Hip_left.size() << endl;   /// size: 0
			cout << "m_hbm_contours.Left_Abdomen.size() " << m_hbm_contours.Left_Abdomen.size() << endl;  /// size: 7
			cout << "m_hbm_contours.Right_Abdomen.size() " << m_hbm_contours.Right_Abdomen.size() << endl;   /// size: 7
			cout << "m_hbm_contours.Right_Thorax.size() " << m_hbm_contours.Right_Thorax.size() << endl;   /// size: 9
			cout << "m_hbm_contours.Left_Thorax.size() " << m_hbm_contours.Left_Thorax.size() << endl;     /// size: 9 
			cout << "m_hbm_contours.Keypoints.size() " << m_hbm_contours.Keypoints.size() << endl;   /// size: 0
			*/
			/*
			
				EXPECT_TRUE(m_hbm.Left_Ankle_to_Calf.size() != 0);
	EXPECT_TRUE(m_hbm.Right_Ankle_to_Calf.size() != 0);
	EXPECT_TRUE(m_hbm.Right_Foot.size() != 0);
	EXPECT_TRUE(m_hbm.Left_Foot.size() != 0);
	EXPECT_TRUE(m_hbm.Right_Knee_lower.size() != 0);
	EXPECT_TRUE(m_hbm.Left_Knee_lower.size() != 0);
	EXPECT_TRUE(m_hbm.Right_Knee_upper.size() == 0);
	EXPECT_TRUE(m_hbm.Left_Knee_upper.size() == 0);
	EXPECT_TRUE(m_hbm.Left_Thigh.size() != 0);
	EXPECT_TRUE(m_hbm.Right_Thigh.size() != 0);
	EXPECT_TRUE(m_hbm.Hip.size() != 0);
	EXPECT_TRUE(m_hbm.Abdomen.size() != 0);
			*/

			return m_hbm_contours;


		}


		void MainRepositioning::Left_Foot_Repos(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent){

			Eigen::Matrix4d M;
			Eigen::Matrix4d N;
			Eigen::MatrixXd P(4, 3);
			Eigen::MatrixXd B(4, 3);
			Eigen::MatrixXd A(4, 3);
			N << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;
			M << 2, -2, 1, 1
				, -3, 3, -2, -1
				, 0, 0, 1, 0
				, 1, 0, 0, 0;

			std::ofstream left_foot_conti("left_foot_conti.k");
			size_t size = meta_ent.m_hbm_contours.Left_Foot.size();
			meta_ent.m_hbm_contours.Left_Foot.at(0);
			int knum = 0;
			left_foot_conti << "*NODE";
			for (int i = 0; i < meta_ent.m_hbm_contours.Left_Foot.at(size - 1)->contour_points.size(); i++){
				left_foot_conti << endl << setw(8) << knum++ << setw(16) << meta_ent.m_hbm_contours.Left_Foot.at(size - 1)->contour_points.at(i)->getCoordX() << setw(16) << meta_ent.m_hbm_contours.Left_Foot.at(size - 1)->contour_points.at(i)->getCoordY() << setw(16) << meta_ent.m_hbm_contours.Left_Foot.at(size - 1)->contour_points.at(i)->getCoordZ();
			}
			left_foot_conti << endl << "*END";

			std::ofstream right_foot_results("right_foot_results.k");
			double t1x, t1y, t1z, p2x, p2y, p2z , t2x,t2y,t2z,t2sqrt , p1x , p1y , p1z;
			
			t2x = meta_ent.m_hbm_contours.Right_Foot.at(0)->centroid.getCoordX() - meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordX();
			t2y = meta_ent.m_hbm_contours.Right_Foot.at(0)->centroid.getCoordY() - meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordY();
			t2z = meta_ent.m_hbm_contours.Right_Foot.at(0)->centroid.getCoordZ() - meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordZ();

			t2sqrt = t2x*t2x + t2y*t2y + t2z*t2z;
			t2sqrt = sqrt(t2sqrt);
			t2x = t2x / t2sqrt;
			t2y = t2y / t2sqrt;
			t2z = t2z / t2sqrt;

			p1x = meta_ent.m_hbm_contours.Right_Foot.at(size - 1)->centroid.getCoordX();
			p1y = meta_ent.m_hbm_contours.Right_Foot.at(size - 1)->centroid.getCoordY();
			p1z = meta_ent.m_hbm_contours.Right_Foot.at(size - 1)->centroid.getCoordZ();



			size_t size1 = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.size();
			Node ar = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(size1 - 2)->centroid_calculation();
			p1x = ar.getCoordX();
			p1y = ar.getCoordY();
			p1z = ar.getCoordZ();

			p2x = meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordX();
			p2y = meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordY();
			p2z = meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordZ();
//			269.589, 27.377, 280.284
			t1x = 0.69152;
			t1y = 0.07022;
			t1z = 0.7189;



			P << p1x , p1y , p1z
				, p2x , p2y , p2z
				, t1x * 100 , t1y * 100 , t1z * 100
				, t2x * 140 , t2y * 140 , t2z * 140;

			A = M*P;
			std::cout << "matrix a " << A << endl << endl;
			std::cout << "matrix m " << M << endl << endl;
			std::cout << "matrix n " << N << endl << endl;
			std::cout << "matrix p " << P << endl << endl;

			std::cout << endl << endl;

			B = N.inverse()*M*P;

			std::cout << "bezier points" << B;

			std::cout << endl;


			Eigen::MatrixXd U(4, 1);


			Eigen::MatrixXd Bx(4, 1);
			Eigen::MatrixXd By(4, 1);
			Eigen::MatrixXd Bz(4, 1);

			Bx << B(0, 0)
				, B(1, 0)
				, B(2, 0)
				, B(3, 0);

			By << B(0, 1)
				, B(1, 1)
				, B(2, 1)
				, B(3, 1);

			Bz << B(0, 2)
				, B(1, 2)
				, B(2, 2)
				, B(3, 2);

			std::vector<NodePtr> foot_spline;

			double t = 0;
			while (t <= 1){
				NodePtr n1(new Node);

				Eigen::MatrixXd xt(1, 1), yt(1, 1), zt(1, 1);
				Eigen::MatrixXd Ut(1, 4);
				Ut << t*t*t, t*t, t, 1;
				xt = Ut*N*Bx;
				yt = Ut*N*By;
				zt = Ut*N*Bz;
				n1->setCoord(xt(0, 0), yt(0, 0), zt(0, 0));
				foot_spline.push_back(n1);
				t = t + .0625;


			}

			std::ofstream foot_us("footus.k");
			foot_us << "*NODE";
			knum = 0;
			for (int j = 0; j < foot_spline.size(); j++){
				foot_us << endl << setw(8) << knum++ << setw(16) << foot_spline.at(j)->getCoordX() << setw(16) << foot_spline.at(j)->getCoordY() << setw(16) << foot_spline.at(j)->getCoordZ();
			}
			foot_us << endl << "*END";


			size = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.size();
			std::cout << size << endl;
			Node a = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(0)->centroid_calculation();
			std::cout << "cx" << a.getCoordX();
//			p1y = meta_ent.m_hbm_contours.Right_Foot.at(size - 1)->centroid.getCoordY();
//			p1z = meta_ent.m_hbm_contours.Right_Foot.at(size - 1)->centroid.getCoordZ();

//			std::cout << size << "     " << p1x << "      " << p1y << "     " << p1z << endl;



		}



		void MainRepositioning::rightFootRepos(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent) {


			/**
			* In full GHBMC Model initial angle of foot is 0 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which foot makes with the traverse plane in anterior region. current(0degree)
			*/
//			flexion_angle = 58.328 - flexion_angle;
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_a_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_a_right(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_b_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_b_right(coord[0], coord[1], coord[2]);

            
			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);



			double t1x, t1y, t1z, p2x, p2y, p2z, t2x, t2y, t2z, t2sqrt, p1x, p1y, p1z;

			t2x = meta_ent.m_hbm_contours.Right_Foot.at(0)->centroid.getCoordX() - meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordX();
			t2y = meta_ent.m_hbm_contours.Right_Foot.at(0)->centroid.getCoordY() - meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordY();
			t2z = meta_ent.m_hbm_contours.Right_Foot.at(0)->centroid.getCoordZ() - meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordZ();

			t2sqrt = t2x*t2x + t2y*t2y + t2z*t2z;
			t2sqrt = sqrt(t2sqrt);
			t2x = t2x / t2sqrt * 140;
			t2y = t2y / t2sqrt * 140;
			t2z = t2z / t2sqrt * 140;

//			int size = meta_ent.m_hbm_contours.Right_Foot.size();
//			p1x = meta_ent.m_hbm_contours.Right_Foot.at(size - 1)->centroid.getCoordX();
//			p1y = meta_ent.m_hbm_contours.Right_Foot.at(size - 1)->centroid.getCoordY();
//			p1z = meta_ent.m_hbm_contours.Right_Foot.at(size - 1)->centroid.getCoordZ();


			size_t size = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.size();
			Node ar = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(size - 2)->centroid_calculation();
			p1x = ar.getCoordX();
			p1y = ar.getCoordY();
			p1z = ar.getCoordZ();

			std::cout << size << "     " << p1x << "      " << p1y << "     " << p1z << endl;

			p2x = meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordX();
			p2y = meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordY();
			p2z = meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid.getCoordZ();
			//			269.589, 27.377, 280.284
			t1x = 0.69152 * 100;
			t1y = 0.07022 * 100;
			t1z = 0.7189 * 100 ;

			NodePtr tangent1(new Node);
			tangent1->setCoord(t1x, t1y, t1z);

			NodePtr tangent2(new Node);
			tangent2->setCoord(t2x, t2y, t2z);

			std::vector<NodePtr> bezier_vector_pts;

			Node* raw_ptr = new Node;
			raw_ptr = &meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(size - 2)->centroid;    /*!< Centroid of First knee contour from femur side */
			NodePtr a1(raw_ptr);
			raw_ptr = &meta_ent.m_hbm_contours.Right_Foot.at(7)->centroid;    /*!< Centroid of Second knee contour from femur side */
			NodePtr a2(raw_ptr);

			bezier_vector_pts.push_back(a1);
			bezier_vector_pts.push_back(a2);
			bezier_vector_pts.push_back(tangent1);
			bezier_vector_pts.push_back(tangent2);




			Bezier_pts_mat = repo.Control_pts_bezier1(bezier_vector_pts);



			std::ofstream Node_info("Node_info_for_foot.txt");
			Node_info << bezier_vector_pts.at(0)->getCoordX() << "   " << bezier_vector_pts.at(0)->getCoordY() << "   " << bezier_vector_pts.at(0)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(1)->getCoordX() << "   " << bezier_vector_pts.at(1)->getCoordY() << "   " << bezier_vector_pts.at(1)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(2)->getCoordX() << "   " << bezier_vector_pts.at(2)->getCoordY() << "   " << bezier_vector_pts.at(2)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(3)->getCoordX() << "   " << bezier_vector_pts.at(3)->getCoordY() << "   " << bezier_vector_pts.at(3)->getCoordZ() << std::endl;

			Node_info << endl << "bezier pts" << Bezier_pts_mat << endl;


			/**
			* Step 1 :
			* adityachhabra
			*/


			std::ofstream uparam("tvalue_fr_foot.txt");




	
			std::vector<double> abcd_contplane;
			double tvalue;
			std::ofstream angles_knee("angles_foot.txt");
	

			std::ofstream test_abcd("abcd_fr_foot.txt");
			Eigen::Matrix4d bezier_mat;  // N
			bezier_mat << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;






			size_t size_right_ankle = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.size();		/*!< Size of Left Foot Contours */
			for (size_t j = size_right_ankle - 4; j<size_right_ankle; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->contour_points;
				meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->initial_contour_points.push_back(**it);
				}

				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j));
				test_abcd << "abcd_contplane right_ankle" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "Right_ankle : " << endl;
				uparam << j << "  " << tvalue << endl;
				Node arac = meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->centroid_calculation();
				double centxrac = arac.getCoordX();
				double centyrac = arac.getCoordY();
				double centzrac = arac.getCoordZ();
				vectors contours_parallel_axis_a1rac(centxrac, centyrac, centzrac);
				vectors contours_parallel_axis_b1rac = contours_parallel_axis_a1rac + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
				angles_knee << "Right_ankle:" << j << "   " << tvalue*flexion_angle << endl;
				if (tvalue >= 0 && tvalue <= 1){
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1rac, contours_parallel_axis_b1rac);
				}

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.Right_Ankle_to_Calf.at(j)->modified_contour_points = rotated_contour;

			}


			

			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Knee Lower Contours  )
			* Transform (rotate) Knee Lower region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Lower Contours  )
			*/
			size = meta_ent.m_hbm_contours.Right_Foot.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size; j++){

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.Right_Foot.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					meta_ent.m_hbm_contours.Right_Foot.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.Right_Foot.at(j));
				test_abcd << "abcd_contplane0" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "Foot : " << endl;
				uparam << j << "  " << tvalue << endl;
				if (tvalue >= 0 && tvalue <= 1){
					double centx = meta_ent.m_hbm_contours.Right_Foot.at(j)->centroid.getCoordX();
					double centy = meta_ent.m_hbm_contours.Right_Foot.at(j)->centroid.getCoordY();
					double centz = meta_ent.m_hbm_contours.Right_Foot.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + foot_flexion_axis_b_right - foot_flexion_axis_a_right;

					if (j > 11){
						Eigen::MatrixXd tvaluemat(1, 4);
						tvaluemat << tvalue*tvalue*tvalue, tvalue*tvalue, tvalue, 1;
						pointx = tvaluemat*bezier_mat*Bezier_pts_mat;
						double ax = pointx(0, 0);
						double ay = pointx(0, 1);
						double az = pointx(0, 2);
						vectors CC(ax, ay, az);
						contours_parallel_axis_b = CC + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						angles_knee << "foot_upper:" << j << "   " << tvalue*flexion_angle << endl;

					}
					if(j == 8 ||j == 9 || j == 10 || j ==11){

						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
						double angle_corr = flexion_angle - tvalue*flexion_angle;
						rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
						angles_knee << "knee_middle:" << j << "   " << tvalue*flexion_angle << endl;

					}
				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
					angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					meta_ent.m_hbm_contours.Right_Foot.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.Right_Foot.at(j)->modified_contour_points = rotated_contour;
			}

					
			
	





			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
			repo.write_delaunay_input_file_2("Right_foot_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			repo.write_delaunay_input_file_2("Right_foot_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();

		}

		void MainRepositioning::leftFootReposContourCl(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath) {
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			Id id;
			std::string name;
			std::vector<hbm::Contour*> ankle_to_calf, ankle, foot;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			ankle_to_calf = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
//			std::cout << name << " contour count: " << ankle_to_calf.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->name;
			ankle = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointcont;
//			std::cout << name << " contour count: " << ankle.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			foot = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
//			std::cout << name << " contour count: " << foot.size() << std::endl;



			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfl_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors ankletocalfr_distal_vec(coord[0], coord[1], coord[2]);

			NodePtr ankletocalfr_distal_node(new Node);
			id = ankletocalfr_distal_node->getId(); //piper id attributed to the new node
			ankletocalfr_distal_node->setCoord(ankletocalfr_distal_vec.a[0], ankletocalfr_distal_vec.a[1], ankletocalfr_distal_vec.a[2]);


			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfl_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors ankletocalfr_proximal_vec(coord[0], coord[1], coord[2]);

			double diffx, diffy, diffz;
			diffx = ankletocalfr_distal_vec.a[0] - ankletocalfr_proximal_vec.a[0];
			diffx = ankletocalfr_distal_vec.a[1] - ankletocalfr_proximal_vec.a[1];
			diffx = ankletocalfr_distal_vec.a[2] - ankletocalfr_proximal_vec.a[2];


			NodePtr tangent1_node(new Node);
			id = tangent1_node->getId(); //piper id attributed to the new node
			tangent1_node->setCoord(diffx, diffy, diffz);
//			std::cout << "femur_anatom" << tangent1_node->getCoordX() << std::endl;



			///
			/// tibia_anatomical_axis : b-knee , a-foot
			///

			nid_content = repo.getLandmarks(fem, meta_ent, "footl_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors footr_distal_vec(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "footl_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors footr_proximal_vec(coord[0], coord[1], coord[2]);


			diffx = footr_distal_vec.a[0] - footr_proximal_vec.a[0];
			diffx = footr_distal_vec.a[1] - footr_proximal_vec.a[1];
			diffx = footr_distal_vec.a[2] - footr_proximal_vec.a[2];


			NodePtr footr_proximal_node(new Node);
			id = footr_proximal_node->getId(); //piper id attributed to the new node
			footr_proximal_node->setCoord(footr_proximal_vec.a[0], footr_proximal_vec.a[1], footr_proximal_vec.a[2]);

			NodePtr tangent2_node(new Node);
			id = tangent2_node->getId(); //piper id attributed to the new node
			tangent2_node->setCoord(diffx, diffy, diffz);


			/**
			* In full GHBMC Model initial angle of foot is 0 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which foot makes with the traverse plane in anterior region. current(0degree)
			*/
			//			flexion_angle = 58.328 - flexion_angle;

			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_a_left");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_a_right(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_b_left");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_b_right(coord[0], coord[1], coord[2]);


			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);





			std::vector<NodePtr> bezier_vector_pts;
			bezier_vector_pts.push_back(ankletocalfr_distal_node);
			bezier_vector_pts.push_back(footr_proximal_node);
			bezier_vector_pts.push_back(tangent1_node);
			bezier_vector_pts.push_back(tangent1_node);




			Bezier_pts_mat = repo.Control_pts_bezier1(bezier_vector_pts);



/*			std::ofstream Node_info("Node_info_for_foot.txt");
			Node_info << bezier_vector_pts.at(0)->getCoordX() << "   " << bezier_vector_pts.at(0)->getCoordY() << "   " << bezier_vector_pts.at(0)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(1)->getCoordX() << "   " << bezier_vector_pts.at(1)->getCoordY() << "   " << bezier_vector_pts.at(1)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(2)->getCoordX() << "   " << bezier_vector_pts.at(2)->getCoordY() << "   " << bezier_vector_pts.at(2)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(3)->getCoordX() << "   " << bezier_vector_pts.at(3)->getCoordY() << "   " << bezier_vector_pts.at(3)->getCoordZ() << std::endl;

			Node_info << endl << "bezier pts" << Bezier_pts_mat << endl;
*/

			/**
			* Step 1 :
			* adityachhabra
			*/


//			std::ofstream uparam("tvalue_fr_foot.txt");





			std::vector<double> abcd_contplane;
			double tvalue;
//			std::ofstream angles_knee("angles_foot.txt");


//			std::ofstream test_abcd("abcd_fr_foot.txt");
			Eigen::Matrix4d bezier_mat;  // N
			bezier_mat << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;






			size_t size_right_ankle = ankle_to_calf.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<5; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle_to_calf.at(j)->contour_points;
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle_to_calf.at(j)->initial_contour_points.push_back(**it);
				}

				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
//				test_abcd << "abcd_contplane right_ankle" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "Right_ankle : " << endl;
//				uparam << j << "  " << tvalue << endl;
				Node arac = ankle_to_calf.at(j)->centroid_calculation();
				double centxrac = arac.getCoordX();
				double centyrac = arac.getCoordY();
				double centzrac = arac.getCoordZ();
				vectors contours_parallel_axis_a1rac(centxrac, centyrac, centzrac);
				vectors contours_parallel_axis_b1rac = contours_parallel_axis_a1rac + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
				//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
//				angles_knee << "Right_ankle:" << j << "   " << tvalue*flexion_angle << endl;
				if (tvalue >= 0 && tvalue <= 1){
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1rac, contours_parallel_axis_b1rac);
				}

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle_to_calf.at(j)->final_contour_points.push_back(**it);
				}
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
//				std::cout << "hey6" << endl;

			}

//			std::cout << "hey5" << endl;



			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Knee Lower Contours  )
			* Transform (rotate) Knee Lower region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Lower Contours  )
			*/
			size_t size = ankle.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<size; j++){
//				std::cout << "hey3" << endl;

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle.at(j)->initial_contour_points.push_back(**it);
				}
//				std::cout << "hey4" << endl;
				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
//				test_abcd << "abcd_contplane0" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "Foot : " << endl;
//				uparam << j << "  " << tvalue << endl;
				/*				if (tvalue >= 0 && tvalue <= 1){
				double centx = ankle.at(j)->centroid.getCoordX();
				double centy = ankle.at(j)->centroid.getCoordY();
				double centz = ankle.at(j)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + foot_flexion_axis_b_right - foot_flexion_axis_a_right;

				if (j < 4){
				Eigen::MatrixXd tvaluemat(1, 4);
				tvaluemat << tvalue*tvalue*tvalue, tvalue*tvalue, tvalue, 1;
				pointx = tvaluemat*bezier_mat*Bezier_pts_mat;
				double ax = pointx(0, 0);
				double ay = pointx(0, 1);
				double az = pointx(0, 2);
				vectors CC(ax, ay, az);
				contours_parallel_axis_b = CC + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
				rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
				//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
				angles_knee << "foot_upper:" << j << "   " << tvalue*flexion_angle << endl;

				}
				else{

				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
				double angle_corr = flexion_angle - tvalue*flexion_angle;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
				angles_knee << "knee_middle:" << j << "   " << tvalue*flexion_angle << endl;

				}
				}
				*/
				//				else{
				//					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
				//					angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				//				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*j / 7, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
//				angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle.at(j)->final_contour_points.push_back(**it);
				}
				ankle.at(j)->modified_contour_points = rotated_contour;
			}


			ankle.insert(ankle.end(), ankle_to_calf.begin(), ankle_to_calf.end());

			size = foot.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<size; j++){
//				std::cout << "hey3" << endl;

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = foot.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					foot.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
//				angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					foot.at(j)->final_contour_points.push_back(**it);
				}
				foot.at(j)->modified_contour_points = rotated_contour;
			}

			ankle.insert(ankle.end(), foot.begin(), foot.end());
			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/



			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_foot_contour.k", true, false, ankle, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_foot_contour_final_run.k", true, true, ankle, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();

		}

		void MainRepositioning::leftFootTwistContourCl(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath) {
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			Id id;
			std::string name;
			std::vector<hbm::Contour*> ankle_to_calf, ankle, foot;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			ankle_to_calf = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->name;
			ankle = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointcont;

			name = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			foot = meta_ent.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;



			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfl_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors ankletocalfr_distal_vec(coord[0], coord[1], coord[2]);

			NodePtr ankletocalfr_distal_node(new Node);
			id = ankletocalfr_distal_node->getId(); //piper id attributed to the new node
			ankletocalfr_distal_node->setCoord(ankletocalfr_distal_vec.a[0], ankletocalfr_distal_vec.a[1], ankletocalfr_distal_vec.a[2]);


			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfl_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors ankletocalfr_proximal_vec(coord[0], coord[1], coord[2]);

			double diffx, diffy, diffz;
			diffx = ankletocalfr_distal_vec.a[0] - ankletocalfr_proximal_vec.a[0];
			diffx = ankletocalfr_distal_vec.a[1] - ankletocalfr_proximal_vec.a[1];
			diffx = ankletocalfr_distal_vec.a[2] - ankletocalfr_proximal_vec.a[2];


			NodePtr tangent1_node(new Node);
			id = tangent1_node->getId(); //piper id attributed to the new node
			tangent1_node->setCoord(diffx, diffy, diffz);
			std::cout << "femur_anatom" << tangent1_node->getCoordX() << std::endl;



			///
			/// tibia_anatomical_axis : b-knee , a-foot
			///

			nid_content = repo.getLandmarks(fem, meta_ent, "footl_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors footr_distal_vec(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "footl_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors footr_proximal_vec(coord[0], coord[1], coord[2]);


			diffx = footr_distal_vec.a[0] - footr_proximal_vec.a[0];
			diffx = footr_distal_vec.a[1] - footr_proximal_vec.a[1];
			diffx = footr_distal_vec.a[2] - footr_proximal_vec.a[2];


			NodePtr footr_proximal_node(new Node);
			id = footr_proximal_node->getId(); //piper id attributed to the new node
			footr_proximal_node->setCoord(footr_proximal_vec.a[0], footr_proximal_vec.a[1], footr_proximal_vec.a[2]);

			NodePtr tangent2_node(new Node);
			id = tangent2_node->getId(); //piper id attributed to the new node
			tangent2_node->setCoord(diffx, diffy, diffz);


			/**
			* In full GHBMC Model initial angle of foot is 0 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which foot makes with the traverse plane in anterior region. current(0degree)
			*/
			//			flexion_angle = 58.328 - flexion_angle;

			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_b_left");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_a_right(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_a_left");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_mid(coord[0], coord[1], coord[2]);

			foot_flexion_axis_a_right.a[0] = (foot_flexion_axis_a_right.a[0] + foot_flexion_axis_mid.a[0]) / 2;
			foot_flexion_axis_a_right.a[1] = (foot_flexion_axis_a_right.a[1] + foot_flexion_axis_mid.a[1]) / 2;
			foot_flexion_axis_a_right.a[2] = (foot_flexion_axis_a_right.a[2] + foot_flexion_axis_mid.a[2]) / 2;

			nid_content = repo.getLandmarks(fem, meta_ent, "foot_twist_axis_b_left");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_b_right(coord[0], coord[1], coord[2]);


			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);





			std::vector<NodePtr> bezier_vector_pts;
			bezier_vector_pts.push_back(ankletocalfr_distal_node);
			bezier_vector_pts.push_back(footr_proximal_node);
			bezier_vector_pts.push_back(tangent1_node);
			bezier_vector_pts.push_back(tangent1_node);




			Bezier_pts_mat = repo.Control_pts_bezier1(bezier_vector_pts);



//			std::ofstream Node_info("Node_info_for_foot.txt");
/*			Node_info << bezier_vector_pts.at(0)->getCoordX() << "   " << bezier_vector_pts.at(0)->getCoordY() << "   " << bezier_vector_pts.at(0)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(1)->getCoordX() << "   " << bezier_vector_pts.at(1)->getCoordY() << "   " << bezier_vector_pts.at(1)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(2)->getCoordX() << "   " << bezier_vector_pts.at(2)->getCoordY() << "   " << bezier_vector_pts.at(2)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(3)->getCoordX() << "   " << bezier_vector_pts.at(3)->getCoordY() << "   " << bezier_vector_pts.at(3)->getCoordZ() << std::endl;

			Node_info << endl << "bezier pts" << Bezier_pts_mat << endl;
			*/

			/**
			* Step 1 :
			* adityachhabra
			*/







			std::vector<double> abcd_contplane;
			double tvalue;


			Eigen::Matrix4d bezier_mat;  // N
			bezier_mat << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;






			size_t size_right_ankle = ankle_to_calf.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<5; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle_to_calf.at(j)->contour_points;
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle_to_calf.at(j)->initial_contour_points.push_back(**it);
				}

				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				Node arac = ankle_to_calf.at(j)->centroid_calculation();
				double centxrac = arac.getCoordX();
				double centyrac = arac.getCoordY();
				double centzrac = arac.getCoordZ();
				vectors contours_parallel_axis_a1rac(centxrac, centyrac, centzrac);
				vectors contours_parallel_axis_b1rac = contours_parallel_axis_a1rac + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
				//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
				if (tvalue >= 0 && tvalue <= 1){
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1rac, contours_parallel_axis_b1rac);
				}

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle_to_calf.at(j)->final_contour_points.push_back(**it);
				}
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;

			}




			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Knee Lower Contours  )
			* Transform (rotate) Knee Lower region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Lower Contours  )
			*/
			size_t size = ankle.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<size; j++){

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				/*				if (tvalue >= 0 && tvalue <= 1){
				double centx = ankle.at(j)->centroid.getCoordX();
				double centy = ankle.at(j)->centroid.getCoordY();
				double centz = ankle.at(j)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + foot_flexion_axis_b_right - foot_flexion_axis_a_right;

				if (j < 4){
				Eigen::MatrixXd tvaluemat(1, 4);
				tvaluemat << tvalue*tvalue*tvalue, tvalue*tvalue, tvalue, 1;
				pointx = tvaluemat*bezier_mat*Bezier_pts_mat;
				double ax = pointx(0, 0);
				double ay = pointx(0, 1);
				double az = pointx(0, 2);
				vectors CC(ax, ay, az);
				contours_parallel_axis_b = CC + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
				rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
				//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
				angles_knee << "foot_upper:" << j << "   " << tvalue*flexion_angle << endl;

				}
				else{

				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
				double angle_corr = flexion_angle - tvalue*flexion_angle;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
				angles_knee << "knee_middle:" << j << "   " << tvalue*flexion_angle << endl;

				}
				}
				*/
				//				else{
				//					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
				//					angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				//				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*j / 7, foot_flexion_axis_a_right, foot_flexion_axis_b_right);

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle.at(j)->final_contour_points.push_back(**it);
				}
				ankle.at(j)->modified_contour_points = rotated_contour;
			}


			ankle.insert(ankle.end(), ankle_to_calf.begin(), ankle_to_calf.end());

			size = foot.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<size; j++){

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = foot.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					foot.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					foot.at(j)->final_contour_points.push_back(**it);
				}
				foot.at(j)->modified_contour_points = rotated_contour;
			}

			ankle.insert(ankle.end(), foot.begin(), foot.end());
			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/



			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_foot_contour.k", true, false, ankle, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Left_foot_contour_final_run.k", true, true, ankle, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();

		}

		void MainRepositioning::rightFootTwistContourCl(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath) {
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			Id id;
			std::string name;
			std::vector<hbm::Contour*> ankle_to_calf, ankle, foot;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			ankle_to_calf = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			//			std::cout << name << " contour count: " << ankle_to_calf.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->name;
			ankle = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointcont;
			//			std::cout << name << " contour count: " << ankle.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			foot = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
			//			std::cout << name << " contour count: " << foot.size() << std::endl;


			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfr_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors ankletocalfr_distal_vec(coord[0], coord[1], coord[2]);

			NodePtr ankletocalfr_distal_node(new Node);
			id = ankletocalfr_distal_node->getId(); //piper id attributed to the new node
			ankletocalfr_distal_node->setCoord(ankletocalfr_distal_vec.a[0], ankletocalfr_distal_vec.a[1], ankletocalfr_distal_vec.a[2]);


			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfr_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors ankletocalfr_proximal_vec(coord[0], coord[1], coord[2]);

			double diffx, diffy, diffz;
			diffx = ankletocalfr_distal_vec.a[0] - ankletocalfr_proximal_vec.a[0];
			diffx = ankletocalfr_distal_vec.a[1] - ankletocalfr_proximal_vec.a[1];
			diffx = ankletocalfr_distal_vec.a[2] - ankletocalfr_proximal_vec.a[2];


			NodePtr tangent1_node(new Node);
			id = tangent1_node->getId(); //piper id attributed to the new node
			tangent1_node->setCoord(diffx, diffy, diffz);
			std::cout << "femur_anatom" << tangent1_node->getCoordX() << std::endl;



			///
			/// tibia_anatomical_axis : b-knee , a-foot
			///

			nid_content = repo.getLandmarks(fem, meta_ent, "footr_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors footr_distal_vec(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "footr_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors footr_proximal_vec(coord[0], coord[1], coord[2]);


			diffx = footr_distal_vec.a[0] - footr_proximal_vec.a[0];
			diffx = footr_distal_vec.a[1] - footr_proximal_vec.a[1];
			diffx = footr_distal_vec.a[2] - footr_proximal_vec.a[2];


			NodePtr footr_proximal_node(new Node);
			id = footr_proximal_node->getId(); //piper id attributed to the new node
			footr_proximal_node->setCoord(footr_proximal_vec.a[0], footr_proximal_vec.a[1], footr_proximal_vec.a[2]);

			NodePtr tangent2_node(new Node);
			id = tangent2_node->getId(); //piper id attributed to the new node
			tangent2_node->setCoord(diffx, diffy, diffz);


			/**
			* In full GHBMC Model initial angle of foot is 0 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which foot makes with the traverse plane in anterior region. current(0degree)
			*/
			//			flexion_angle = 58.328 - flexion_angle;

			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_a_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_a_right(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_b_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_mid(coord[0], coord[1], coord[2]);

			foot_flexion_axis_a_right.a[0] = (foot_flexion_axis_a_right.a[0] + foot_flexion_axis_mid.a[0]) / 2;
			foot_flexion_axis_a_right.a[1] = (foot_flexion_axis_a_right.a[1] + foot_flexion_axis_mid.a[1]) / 2;
			foot_flexion_axis_a_right.a[2] = (foot_flexion_axis_a_right.a[2] + foot_flexion_axis_mid.a[2]) / 2;

			nid_content = repo.getLandmarks(fem, meta_ent, "foot_twist_axis_b_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_b_right(coord[0], coord[1], coord[2]);


			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);





			std::vector<NodePtr> bezier_vector_pts;
			bezier_vector_pts.push_back(ankletocalfr_distal_node);
			bezier_vector_pts.push_back(footr_proximal_node);
			bezier_vector_pts.push_back(tangent1_node);
			bezier_vector_pts.push_back(tangent1_node);




			Bezier_pts_mat = repo.Control_pts_bezier1(bezier_vector_pts);



			//			std::ofstream Node_info("Node_info_for_foot.txt");
			/*			Node_info << bezier_vector_pts.at(0)->getCoordX() << "   " << bezier_vector_pts.at(0)->getCoordY() << "   " << bezier_vector_pts.at(0)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(1)->getCoordX() << "   " << bezier_vector_pts.at(1)->getCoordY() << "   " << bezier_vector_pts.at(1)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(2)->getCoordX() << "   " << bezier_vector_pts.at(2)->getCoordY() << "   " << bezier_vector_pts.at(2)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(3)->getCoordX() << "   " << bezier_vector_pts.at(3)->getCoordY() << "   " << bezier_vector_pts.at(3)->getCoordZ() << std::endl;

			Node_info << endl << "bezier pts" << Bezier_pts_mat << endl;
			*/

			/**
			* Step 1 :
			* adityachhabra
			*/


			std::ofstream uparam("tvalue_fr_foot.txt");





			std::vector<double> abcd_contplane;
			double tvalue;
			std::ofstream angles_knee("angles_foot.txt");


			std::ofstream test_abcd("abcd_fr_foot.txt");
			Eigen::Matrix4d bezier_mat;  // N
			bezier_mat << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;






			size_t size_right_ankle = ankle_to_calf.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<5; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle_to_calf.at(j)->contour_points;
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle_to_calf.at(j)->initial_contour_points.push_back(**it);
				}

				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
				test_abcd << "abcd_contplane right_ankle" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "Right_ankle : " << endl;
				uparam << j << "  " << tvalue << endl;
				Node arac = ankle_to_calf.at(j)->centroid_calculation();
				double centxrac = arac.getCoordX();
				double centyrac = arac.getCoordY();
				double centzrac = arac.getCoordZ();
				vectors contours_parallel_axis_a1rac(centxrac, centyrac, centzrac);
				vectors contours_parallel_axis_b1rac = contours_parallel_axis_a1rac + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
				//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
				angles_knee << "Right_ankle:" << j << "   " << tvalue*flexion_angle << endl;
				if (tvalue >= 0 && tvalue <= 1){
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1rac, contours_parallel_axis_b1rac);
				}

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle_to_calf.at(j)->final_contour_points.push_back(**it);
				}
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;

			}




			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Knee Lower Contours  )
			* Transform (rotate) Knee Lower region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Lower Contours  )
			*/
			size_t size = ankle.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<size; j++){
				std::cout << "hey3" << endl;

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle.at(j)->initial_contour_points.push_back(**it);
				}
				std::cout << "hey4" << endl;
				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
				test_abcd << "abcd_contplane0" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
				uparam << "Foot : " << endl;
				uparam << j << "  " << tvalue << endl;
				/*				if (tvalue >= 0 && tvalue <= 1){
				double centx = ankle.at(j)->centroid.getCoordX();
				double centy = ankle.at(j)->centroid.getCoordY();
				double centz = ankle.at(j)->centroid.getCoordZ();
				vectors contours_parallel_axis_a1(centx, centy, centz);
				vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + foot_flexion_axis_b_right - foot_flexion_axis_a_right;

				if (j < 4){
				Eigen::MatrixXd tvaluemat(1, 4);
				tvaluemat << tvalue*tvalue*tvalue, tvalue*tvalue, tvalue, 1;
				pointx = tvaluemat*bezier_mat*Bezier_pts_mat;
				double ax = pointx(0, 0);
				double ay = pointx(0, 1);
				double az = pointx(0, 2);
				vectors CC(ax, ay, az);
				contours_parallel_axis_b = CC + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
				rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
				//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
				angles_knee << "foot_upper:" << j << "   " << tvalue*flexion_angle << endl;

				}
				else{

				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
				double angle_corr = flexion_angle - tvalue*flexion_angle;
				rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
				angles_knee << "knee_middle:" << j << "   " << tvalue*flexion_angle << endl;

				}
				}
				*/
				//				else{
				//					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
				//					angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				//				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*j / 7, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
				angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle.at(j)->final_contour_points.push_back(**it);
				}
				ankle.at(j)->modified_contour_points = rotated_contour;
			}


			ankle.insert(ankle.end(), ankle_to_calf.begin(), ankle_to_calf.end());

			size = foot.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<size; j++){
				std::cout << "hey3" << endl;

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = foot.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					foot.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
				angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					foot.at(j)->final_contour_points.push_back(**it);
				}
				foot.at(j)->modified_contour_points = rotated_contour;
			}

			ankle.insert(ankle.end(), foot.begin(), foot.end());
			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/



			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_foot_contour.k", true, false, ankle, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_foot_contour_final_run.k", true, true, ankle, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();

		}


		void MainRepositioning::rightFootReposContourCl(double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, string tmpPath) {
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			Id id;
			std::string name;
			std::vector<hbm::Contour*> ankle_to_calf, ankle, foot;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			ankle_to_calf = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
//			std::cout << name << " contour count: " << ankle_to_calf.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->name;
			ankle = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointcont;
//			std::cout << name << " contour count: " << ankle.size() << std::endl;

			name = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
			foot = meta_ent.ctrl_line.root->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
//			std::cout << name << " contour count: " << foot.size() << std::endl;



			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfr_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors ankletocalfr_distal_vec(coord[0], coord[1], coord[2]);

			NodePtr ankletocalfr_distal_node(new Node);
			id = ankletocalfr_distal_node->getId(); //piper id attributed to the new node
			ankletocalfr_distal_node->setCoord(ankletocalfr_distal_vec.a[0], ankletocalfr_distal_vec.a[1], ankletocalfr_distal_vec.a[2]);


			nid_content = repo.getLandmarks(fem, meta_ent, "ankletocalfr_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors ankletocalfr_proximal_vec(coord[0], coord[1], coord[2]);

			double diffx, diffy, diffz;
			diffx = ankletocalfr_distal_vec.a[0] - ankletocalfr_proximal_vec.a[0];
			diffx = ankletocalfr_distal_vec.a[1] - ankletocalfr_proximal_vec.a[1];
			diffx = ankletocalfr_distal_vec.a[2] - ankletocalfr_proximal_vec.a[2];


			NodePtr tangent1_node(new Node);
			id = tangent1_node->getId(); //piper id attributed to the new node
			tangent1_node->setCoord(diffx, diffy, diffz);
//			std::cout << "femur_anatom" << tangent1_node->getCoordX() << std::endl;



			///
			/// tibia_anatomical_axis : b-knee , a-foot
			///

			nid_content = repo.getLandmarks(fem, meta_ent, "footr_distal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors footr_distal_vec(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "footr_proximal");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors footr_proximal_vec(coord[0], coord[1], coord[2]);


			diffx = footr_distal_vec.a[0] - footr_proximal_vec.a[0];
			diffx = footr_distal_vec.a[1] - footr_proximal_vec.a[1];
			diffx = footr_distal_vec.a[2] - footr_proximal_vec.a[2];


			NodePtr footr_proximal_node(new Node);
			id = footr_proximal_node->getId(); //piper id attributed to the new node
			footr_proximal_node->setCoord(footr_proximal_vec.a[0], footr_proximal_vec.a[1], footr_proximal_vec.a[2]);

			NodePtr tangent2_node(new Node);
			id = tangent2_node->getId(); //piper id attributed to the new node
			tangent2_node->setCoord(diffx, diffy, diffz);


			/**
			* In full GHBMC Model initial angle of foot is 0 degrees with respect to the traverse plane in the anterior region of Human Body.
			* flexion angle variable is therefore the variable which denotes the aboslute angle which foot makes with the traverse plane in anterior region. current(0degree)
			*/
			//			flexion_angle = 58.328 - flexion_angle;
			
			std::vector<Node> flexion_lknee_nodes;
			std::vector<Node> flexion_lknee_nodes_final;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;

			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_b_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_a_right(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "foot_flexion_axis_a_right");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors foot_flexion_axis_b_right(coord[0], coord[1], coord[2]);


			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);





			std::vector<NodePtr> bezier_vector_pts;
			bezier_vector_pts.push_back(ankletocalfr_distal_node);
			bezier_vector_pts.push_back(footr_proximal_node);
			bezier_vector_pts.push_back(tangent1_node);
			bezier_vector_pts.push_back(tangent1_node);




			Bezier_pts_mat = repo.Control_pts_bezier1(bezier_vector_pts);



/*			std::ofstream Node_info("Node_info_for_foot.txt");
			Node_info << bezier_vector_pts.at(0)->getCoordX() << "   " << bezier_vector_pts.at(0)->getCoordY() << "   " << bezier_vector_pts.at(0)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(1)->getCoordX() << "   " << bezier_vector_pts.at(1)->getCoordY() << "   " << bezier_vector_pts.at(1)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(2)->getCoordX() << "   " << bezier_vector_pts.at(2)->getCoordY() << "   " << bezier_vector_pts.at(2)->getCoordZ() << std::endl;
			Node_info << bezier_vector_pts.at(3)->getCoordX() << "   " << bezier_vector_pts.at(3)->getCoordY() << "   " << bezier_vector_pts.at(3)->getCoordZ() << std::endl;

			Node_info << endl << "bezier pts" << Bezier_pts_mat << endl;
			*/

			/**
			* Step 1 :
			* 
			*/


//			std::ofstream uparam("tvalue_fr_foot.txt");





			std::vector<double> abcd_contplane;
			double tvalue;
//			std::ofstream angles_knee("angles_foot.txt");


//			std::ofstream test_abcd("abcd_fr_foot.txt");
			Eigen::Matrix4d bezier_mat;  // N
			bezier_mat << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;






			size_t size_right_ankle = ankle_to_calf.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<3; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle_to_calf.at(j)->contour_points;
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle_to_calf.at(j)->initial_contour_points.push_back(**it);
				}

				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
//				test_abcd << "abcd_contplane right_ankle" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "Right_ankle : " << endl;
//				uparam << j << "  " << tvalue << endl;
				Node arac = ankle_to_calf.at(j)->centroid_calculation();
				double centxrac = arac.getCoordX();
				double centyrac = arac.getCoordY();
				double centzrac = arac.getCoordZ();
				vectors contours_parallel_axis_a1rac(centxrac, centyrac, centzrac);
				vectors contours_parallel_axis_b1rac = contours_parallel_axis_a1rac + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
				//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
//				angles_knee << "Right_ankle:" << j << "   " << tvalue*flexion_angle << endl;
				if (tvalue >= 0 && tvalue <= 1){
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1rac, contours_parallel_axis_b1rac);
				}

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle_to_calf.at(j)->final_contour_points.push_back(**it);
				}
				ankle_to_calf.at(j)->modified_contour_points = rotated_contour;
//				std::cout << "hey6" << endl;

			}

//			std::cout << "hey5" << endl;



			/**
			* Step 7
			* All contours in initial state are saved in initial_contour_points member variable of contour class ( Left Knee Lower Contours  )
			* Transform (rotate) Knee Lower region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class ( Left Knee Lower Contours  )
			*/
			size_t size = ankle.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<size; j++){
//				std::cout << "hey3" << endl;

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = ankle.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					ankle.at(j)->initial_contour_points.push_back(**it);
				}
//				std::cout << "hey4" << endl;
				abcd_contplane = repo.getAbcdOfContourPlane(*ankle_to_calf.at(j));
//				test_abcd << "abcd_contplane0" << abcd_contplane.at(0) << "    1:" << abcd_contplane.at(1) << "    2:" << abcd_contplane.at(2) << "      3:" << abcd_contplane.at(3) << endl;
				tvalue = repo.tparam_forrepos(Bezier_pts_mat, abcd_contplane);
//				uparam << "Foot : " << endl;
//				uparam << j << "  " << tvalue << endl;
/*				if (tvalue >= 0 && tvalue <= 1){
					double centx = ankle.at(j)->centroid.getCoordX();
					double centy = ankle.at(j)->centroid.getCoordY();
					double centz = ankle.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + foot_flexion_axis_b_right - foot_flexion_axis_a_right;

					if (j < 4){
						Eigen::MatrixXd tvaluemat(1, 4);
						tvaluemat << tvalue*tvalue*tvalue, tvalue*tvalue, tvalue, 1;
						pointx = tvaluemat*bezier_mat*Bezier_pts_mat;
						double ax = pointx(0, 0);
						double ay = pointx(0, 1);
						double az = pointx(0, 2);
						vectors CC(ax, ay, az); 
						contours_parallel_axis_b = CC + foot_flexion_axis_b_right - foot_flexion_axis_a_right;
						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						//						rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
						angles_knee << "foot_upper:" << j << "   " << tvalue*flexion_angle << endl;

					}
					else{

						rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
						double angle_corr = flexion_angle - tvalue*flexion_angle;
						rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
						angles_knee << "knee_middle:" << j << "   " << tvalue*flexion_angle << endl;

					}
				}
				*/
				//				else{
				//					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
				//					angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				//				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle*j/7, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
//				angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					ankle.at(j)->final_contour_points.push_back(**it);
				}
				ankle.at(j)->modified_contour_points = rotated_contour;
			}


			ankle.insert(ankle.end(), ankle_to_calf.begin(), ankle_to_calf.end());

			size = foot.size();		/*!< Size of Left Foot Contours */
			for (size_t j = 0; j<size; j++){
//				std::cout << "hey3" << endl;

				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = foot.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes.push_back(**it);
					foot.at(j)->initial_contour_points.push_back(**it);
				}
				rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, foot_flexion_axis_a_right, foot_flexion_axis_b_right);
//				angles_knee << "knee_lower:" << j << "   " << flexion_angle << endl;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					flexion_lknee_nodes_final.push_back(**it);
					foot.at(j)->final_contour_points.push_back(**it);
				}
				ankle.at(j)->modified_contour_points = rotated_contour;
			}
			
			ankle.insert(ankle.end(), foot.begin(), foot.end());
			/**
			* Step 9
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
			


			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_foot_contour.k", true, false, ankle, all_bones_initial);
			repo.write_delaunay_input_file_contourCL(tmpPath + "/Right_foot_contour_final_run.k", true, true, ankle, all_bones_final);
			/// clearing of all vectors
			flexion_lknee_nodes.clear();
			flexion_lknee_nodes_final.clear();
			all_bones_initial.clear();
			all_bones_final.clear();

		}


		void MainRepositioning::CubicBezier(FEModel& fem, Metadata& meta_ent){

			double rx0, rx1, rx2, rx3, rm1, rm2;
			rx0 = 289.937;
			rx3 = 423.08;
			rm1 = 289.937 - 128.488;
			rm2 = 692.669 - 423.08;
			rx1 = (3 * rx0 + rm1) / 3;
			rx2 = (3 * rx3 - rm2) / 3;
			cout << "rx0:" << rx0 << endl;
			cout << "rx1:" << rx1 << endl;
			cout << "rx2:" << rx2 << endl;
			cout << "rx3:" << rx3 << endl;
			Eigen::Matrix4d M;
			Eigen::Matrix4d N;
			Eigen::MatrixXd P(4, 3);
			Eigen::MatrixXd B(4, 3);
			Eigen::MatrixXd A(4, 3);
			N << -1, 3, -3, 1
				, 3, -6, 3, 0
				, -3, 3, 0, 0
				, 1, 0, 0, 0;
			M << 2, -2, 1, 1
				, -3, 3, -2, -1
				, 0, 0, 1, 0
				, 1, 0, 0, 0;

			double aglx;
			aglx = (269.589*269.589) + (27.377*27.377) + (280.284*280.284);
			aglx = sqrt(aglx);

			/*			P << 289.937 - 161.449 / 3, -128.271 + 0.357 / 3, -68.875 + 34.948 / 3   // p0
			, 423.08 + 269.589 / 3, -138.72 + 27.377 / 3, -51.689 + 280.284 / 3   //p1
			, 161.449 * 4.8, -0.357 * 4.8, -34.948 * 4.8    //p'0
			, 269.589 , 27.377   , 280.284   ;   //p'1
			*/


			P << 434.65955 - 457.04715 / 4, -109.00997 + 30.77372 / 4, -57.960609 + 56.682649 / 4
				, 451.62830 + 206.63 / 6, -136.33018 + 15.3426 / 6, -22.662910 + 235.45 / 6
				, 457.04715 / 1.5, -30.77372 / 1.5, -56.682649 / 1.5
				, +206.63 / 1.2, +15.3426 / 1.2, 235.45 / 1.2;

			A = M*P;
			std::cout << "matrix a " << A << endl << endl;
			std::cout << "matrix m " << M << endl << endl;
			std::cout << "matrix n " << N << endl << endl;
			std::cout << "matrix p " << P << endl << endl;

			std::cout << endl << endl;

			B = N.inverse()*M*P;

			std::cout << "bezier points" << B;

			std::cout << endl;

			vector<NodePtr> plane_temp;
			meta_ent.m_hbm_contours.Left_Knee_lower.at(0)->get_points_for_plane();
			plane_temp = meta_ent.m_hbm_contours.Left_Knee_lower.at(0)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
			std::vector<double> abcd;
			abcd = repo.generate_abcd(plane_temp.at(0), plane_temp.at(1), plane_temp.at(2));
			std::cout << "a:" << abcd.at(0) << "    ";
			std::cout << "b:" << abcd.at(1) << "    ";
			std::cout << "c:" << abcd.at(2) << "    ";
			std::cout << "d:" << abcd.at(3) << "    ";
			double aod, bod, cod;
			aod = abcd.at(0) / abcd.at(3);
			bod = abcd.at(1) / abcd.at(3);
			cod = abcd.at(2) / abcd.at(3);

			Eigen::MatrixXd U(4, 1);


			Eigen::MatrixXd Bx(4, 1);
			Eigen::MatrixXd By(4, 1);
			Eigen::MatrixXd Bz(4, 1);

			Bx << B(0, 0)
				, B(1, 0)
				, B(2, 0)
				, B(3, 0);

			By << B(0, 1)
				, B(1, 1)
				, B(2, 1)
				, B(3, 1);

			Bz << B(0, 2)
				, B(1, 2)
				, B(2, 2)
				, B(3, 2);

			Eigen::MatrixXd Ax, Ay, Az;

			Ax = abcd.at(0)*N*Bx;
			Ay = abcd.at(1)*N*By;
			Az = abcd.at(2)*N*Bz;

			double u3, u2, u1, u0;

			u3 = Ax(0, 0) + Ay(0, 0) + Az(0, 0);
			u2 = Ax(1, 0) + Ay(1, 0) + Az(1, 0);
			u1 = Ax(2, 0) + Ay(2, 0) + Az(2, 0);
			u0 = Ax(3, 0) + Ay(3, 0) + Az(3, 0);

			u0 = u0 + abcd.at(3);

			std::cout << endl;

			/**********************Cubic Equation**************/

			std::vector<NodePtr> knee_spline;

			std::cout << u3 << "u^3+" << u2 << "u^2+" << u1 << "u+" << u0 << endl;
			double t = 0;
			while (t <= 1){
				NodePtr n1(new Node);

				Eigen::MatrixXd xt(1, 1), yt(1, 1), zt(1, 1);
				Eigen::MatrixXd Ut(1, 4);
				Ut << t*t*t, t*t, t, 1;
				xt = Ut*N*Bx;
				yt = Ut*N*By;
				zt = Ut*N*Bz;
				n1->setCoord(xt(0, 0), yt(0, 0), zt(0, 0));
				knee_spline.push_back(n1);
				t = t + .0625;


			}

			/* solve cubic equation */
			double x11 = u2 / u3;
			double x22 = u1 / u3;
			double x33 = u0 / u3;
			double q[3];
			int result;
			std::cout << "original coeff" << u3 << "  " << u2 << "  " << u1 << "  " << u0 << endl;
			std::cout << "coefficients " << "u3/u0:" << x11 << ", u2/u0: " << x22 << ", u1/u0  " << x33;
			result = SolveP3(q, x11, x22, x33);
			std::cout << "result  " << result << endl;
			std::cout << "x values   " << q[0] << "  " << q[1] << "   " << q[2] << endl;

			/* solve cubic equation */


			//			meta_ent.m_hbm_contours.Left_Knee_lower.push_back(knee_spline);

			/*			double xuderv , yuderv , zuderv;
			double p0, p1, p2, p3,tvl;
			xuderv = (-3 * (1 - tvl)* (1 - tvl)*p0) + (3 * (1 - tvl)* (1 - tvl)*p1) - (6 * tvl* (1 - tvl)*p1) - (3 * tvl*tvl*p2) + (6 * tvl* (1 - tvl)*p2) + (3 * tvl*tvl*p3);
			*/
			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */
			Coord coord;	/*!< To store the coordinates of a Node */
			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_a");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_a(coord[0], coord[1], coord[2]);

			nid_content = repo.getLandmarks(fem, meta_ent, "femur_flexion_axis_b");
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors femur_flexion_axis_b(coord[0], coord[1], coord[2]);

			std::ofstream cubic_tester("cubic_tester.k");
			vector<NodePtr> rotated_contour, cur_contour;
			cubic_tester << "*NODE";
			int knum = 0;

			double xuderv, yuderv, zuderv, duderv;
			double flexion_angle = 28.8;
			double ut = 0;

			// landmark of leg skin
			SId nid_content_leg_skin;
			if (meta_ent.hasLandmark("lower_leg_skin_left_half"))
			{




				VId idgroupe = meta_ent.landmark("lower_leg_skin_left_half").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content_leg_skin.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}

			std::ofstream dist_op("distance.txt");
			vector<NodePtr> leg_skin_nodes;
			leg_skin_nodes.clear();
			// landmark of leg skin

			// vector of leg skin
			for (auto it = nid_content_leg_skin.begin(); it != nid_content_leg_skin.end(); it++)
			{
				leg_skin_nodes.push_back(fem.get<Node>(*it));

			}
			// vector of leg skin
			std::vector<NodePtr> projected_nodes;

			for (int j = 0; j<knee_spline.size(); j++)
			{
				// Rotation of the curve about flexion axis
				cur_contour = knee_spline;
				cubic_tester << endl << setw(8) << knum++ << setw(16) << knee_spline.at(j)->getCoordX() << setw(16) << knee_spline.at(j)->getCoordY() << setw(16) << knee_spline.at(j)->getCoordZ();
				//				knee_spline.at(j) = repo.perform_rotation(knee_spline.at(j), ut*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				//				cubic_tester << endl << setw(8) << knum++ << setw(16) << knee_spline.at(j)->getCoordX() << setw(16) << knee_spline.at(j)->getCoordY() << setw(16) << knee_spline.at(j)->getCoordZ();
				// Rotation of the curve about flexion axis

				// Plane coefficients a,b,c,d
				xuderv = (-3 * (1 - ut)* (1 - ut)*Bx(0, 0)) + (3 * (1 - ut)* (1 - ut)*Bx(1, 0)) - (6 * ut* (1 - ut)*Bx(1, 0)) - (3 * ut*ut*Bx(2, 0)) + (6 * ut* (1 - ut)*Bx(2, 0)) + (3 * ut*ut*Bx(3, 0));
				yuderv = (-3 * (1 - ut)* (1 - ut)*By(0, 0)) + (3 * (1 - ut)* (1 - ut)*By(1, 0)) - (6 * ut* (1 - ut)*By(1, 0)) - (3 * ut*ut*By(2, 0)) + (6 * ut* (1 - ut)*By(2, 0)) + (3 * ut*ut*By(3, 0));
				zuderv = (-3 * (1 - ut)* (1 - ut)*Bz(0, 0)) + (3 * (1 - ut)* (1 - ut)*Bz(1, 0)) - (6 * ut* (1 - ut)*Bz(1, 0)) - (3 * ut*ut*Bz(2, 0)) + (6 * ut* (1 - ut)*Bz(2, 0)) + (3 * ut*ut*Bz(3, 0));
				duderv = xuderv*knee_spline.at(j)->getCoordX() + yuderv*knee_spline.at(j)->getCoordY() + zuderv*knee_spline.at(j)->getCoordZ();
				// Plane coefficients a,b,c,d

				for (int i = 0; i < leg_skin_nodes.size(); i++){

					double pax, pay, paz;
					double modn;
					pax = leg_skin_nodes.at(i)->getCoordX() - knee_spline.at(j)->getCoordX();
					pay = leg_skin_nodes.at(i)->getCoordY() - knee_spline.at(j)->getCoordY();
					paz = leg_skin_nodes.at(i)->getCoordZ() - knee_spline.at(j)->getCoordZ();
					Eigen::Vector3d v(pax, pay, paz);
					Eigen::Vector3d w(xuderv, yuderv, zuderv);
					modn = xuderv*xuderv + yuderv*yuderv + zuderv*zuderv;
					modn = sqrt(modn);
					double distance;
					distance = v.dot(w);
					Eigen::Vector3d wunit(xuderv / modn, yuderv / modn, zuderv / modn);
					distance = distance / modn;
					//					distance = abs(distance);
					dist_op << j << "   " << i << "   " << distance << endl;
					if (fabs(distance) > -10 && distance <= 0){
						dist_op << "selected   :" << distance << endl;
						NodePtr newnode(new Node);
						double projx, projy, projz;
						projx = leg_skin_nodes.at(i)->getCoordX() - distance*fabs(wunit(0, 0));
						projy = leg_skin_nodes.at(i)->getCoordY() - distance*fabs(wunit(1, 0));
						projz = leg_skin_nodes.at(i)->getCoordZ() - distance*fabs(wunit(2, 0));
						newnode->setCoord(projx, projy, projz);
						projected_nodes.push_back(newnode);
					}
				}

				ut = ut + 0.0625;

			}


			/*			for (int j = 0; j<knee_spline.size(); j++)
			{
			cubic_tester << endl << setw(8) << knum++ << setw(16) << knee_spline.at(j)->getCoordX() << setw(16) << knee_spline.at(j)->getCoordY() << setw(16) << knee_spline.at(j)->getCoordZ();

			}
			*/			cubic_tester << endl << "*END";

			std::ofstream proj_nodes("proj_nodes.k");
			proj_nodes << "*NODE";

			int pnum = 0;
			for (int p = 0; p < projected_nodes.size(); p++){
				proj_nodes << endl << setw(8) << pnum++ << setw(16) << projected_nodes.at(p)->getCoordX() << setw(16) << projected_nodes.at(p)->getCoordY() << setw(16) << projected_nodes.at(p)->getCoordZ();

			}

			proj_nodes << endl << "*END";

			std::ofstream rotated_spline("rotated_spline.txt");
			rotated_spline << "*NODE";
			ut = 0;
			for (int j = 0; j < knee_spline.size(); j++)
			{
				knee_spline.at(j) = repo.perform_rotation(knee_spline.at(j), ut*flexion_angle, femur_flexion_axis_a, femur_flexion_axis_b);
				rotated_spline << endl << setw(8) << knum++ << setw(16) << knee_spline.at(j)->getCoordX() << setw(16) << knee_spline.at(j)->getCoordY() << setw(16) << knee_spline.at(j)->getCoordZ();
				ut = ut + .0625;
			}
			rotated_spline << endl << "*END";
			/*			double xau, yau, zau;



			for (int j = 0; j<knee_spline.size(); j++)
			{

			xuderv = (-3 * (1 - tvl)* (1 - tvl)*Bx(0, 0)) + (3 * (1 - tvl)* (1 - tvl)*Bx(1, 0)) - (6 * tvl* (1 - tvl)*Bx(1, 0)) - (3 * tvl*tvl*Bx(2, 0)) + (6 * tvl* (1 - tvl)*Bx(2, 0)) + (3 * tvl*tvl*Bx(3, 0));
			yuderv = (-3 * (1 - tvl)* (1 - tvl)*By(0, 0)) + (3 * (1 - tvl)* (1 - tvl)*By(1, 0)) - (6 * tvl* (1 - tvl)*By(1, 0)) - (3 * tvl*tvl*By(2, 0)) + (6 * tvl* (1 - tvl)*By(2, 0)) + (3 * tvl*tvl*By(3, 0));
			zuderv = (-3 * (1 - tvl)* (1 - tvl)*Bz(0, 0)) + (3 * (1 - tvl)* (1 - tvl)*Bz(1, 0)) - (6 * tvl* (1 - tvl)*Bz(1, 0)) - (3 * tvl*tvl*Bz(2, 0)) + (6 * tvl* (1 - tvl)*Bz(2, 0)) + (3 * tvl*tvl*Bz(3, 0));




			double  A1, B1, C1, x1, y1, z1, magN, magU;
			NodePtr centroid(new Node);
			NodePtr  n1(new Node);
			NodePtr  n2(new Node);
			NodePtr  n3(new Node);

			A1 = xuderv;
			B1 = yuderv;
			C1 = zuderv;

			x1 = (n1->getCoordX() + n2->getCoordX()) / 2;
			y1 = (n1->getCoordY() + n2->getCoordY()) / 2;
			z1 = (n1->getCoordZ() + n2->getCoordZ()) / 2;

			x1 = x1 - centroid->getCoordX();
			y1 = y1 - centroid->getCoordY();
			z1 = z1 - centroid->getCoordZ();

			magN = sqrt(A1*A1 + B1*B1 + C1*C1);
			A1 = A1 / magN;
			B1 = B1 / magN;
			C1 = C1 / magN;
			magU = sqrt(x1*x1 + y1*y1 + z1*z1);
			x1 = x1 / magU;
			y1 = y1 / magU;
			z1 = z1 / magU;

			cubic_tester << endl << setw(8) << knum++ << setw(16) << knee_spline.at(j)->getCoordX() << setw(16) << knee_spline.at(j)->getCoordY() << setw(16) << knee_spline.at(j)->getCoordZ();
			}
			cubic_tester << endl << "*END";

			*/
			/*			double a, b, c, d, value;
			double f, g, h;
			double i, j, k, l, m, n, p, po;
			double r, s, t, u;
			double x1, x2, x2re, x2im, x3re, x3im, x3;

			a = u3;
			b = u2;
			c = u1;
			d = u0;
			cout << "CUBIC EQUATION : " << a << " x^3 + " << b << " x^2 + " << c << " x + " << d << " = 0" << endl;

			f = ((3 * c / a) - ((b*b) / (a*a))) / 3;
			g = ((2 * (b*b*b) / (a*a*a)) - (9 * b*c / (a*a)) + (27 * d / a)) / 27;
			h = ((g*g) / 4) + ((f*f*f) / 27);

			if (f == 0 && g == 0 && h == 0){     // all roots are real and equal
			x1 = pow((d / a), 0.33333333333333333333333333333333);
			x2 = pow((d / a), 0.33333333333333333333333333333333);
			x3 = pow((d / a), 0.33333333333333333333333333333333);
			cout << "x = " << x1 << endl;
			cout << "x = " << x2 << endl;
			cout << "x = " << x3 << endl;
			}
			else if (h <= 0){         // all 3 roots are real
			i = pow((((g*g) / 4) - h), 0.5);
			j = pow(i, 0.33333333333333333333333333333333);
			k = acos((g / (2 * i))*-1);
			l = j * -1;
			m = cos(k / 3);
			n = sqrt(3) * sin(k / 3);
			p = (b / (3 * a))*-1;
			x1 = (2 * j)*m - (b / (3 * a));
			cout << "x = " << x1 << endl;
			x2 = l * (m + n) + p;
			cout << "x = " << x2 << endl;
			x3 = l * (m - n) + p;
			cout << "x = " << x3 << endl;
			}
			else if (h>0){        // only 1 root is real
			r = ((g / 2)*-1) + pow(h, 0.5);
			s = pow(r, 0.33333333333333333333333333333333);
			t = ((g / 2)*-1) - pow(h, 0.5);
			u = pow((t), 0.33333333333333333333333333333333);
			x1 = (s + u) - (b / (3 * a));
			cout << "x = " << x1 << endl;
			x2re = (((s + u)*-1) / 2) - (b / (3 * a));
			x2im = -(s - u)*pow(3, 0.5) / 2;
			cout << "x = (" << x2re << "," << x2im << ")" << endl;
			x3re = (((s + u)*-1) / 2) - (b / (3 * a));
			x3im = (s - u)*pow(3, 0.5) / 2;
			cout << "x = (" << x3re << "," << x3im << ")" << endl;
			}
			*/

			/**********************Cubic Equation**********************************/




			double y0, y1, y2, y3;
			y0 = -68.875;
			y3 = -51.689;
			rm1 = -68.875 + 33.927;
			rm2 = 228.595 + 51.689;
			y1 = (3 * y0 + rm1) / 3;
			y2 = (3 * y3 - rm2) / 3;
			cout << "y0:" << y0 << endl;
			cout << "y1:" << y1 << endl;
			cout << "y2:" << y2 << endl;
			cout << "y3:" << y3 << endl;


			/*	for (int l = 0; l < circle_contour.size(); l++){

			double  A1, B1, C1, x1, y1, z1, magN, magU;
			NodePtr centroid(new Node);
			NodePtr  n1(new Node);
			NodePtr  n2(new Node);
			NodePtr  n3(new Node);
			centroid = circle_contour.at(l)->centre;

			int pid = circle_contour.at(l)->planeid;
			Plane* plane_t = contour_plane[pid];
			std::vector<NodePtr> plane_temp;
			plane_temp = plane_t->get_3points();

			n1 = plane_temp.at(0);
			n2 = plane_temp.at(1);
			n3 = plane_temp.at(2);

			std::vector<double> plane_coeff;
			plane_coeff = plane_t->generate_abcd(n1, n2, n3);
			A1 = plane_coeff.at(0);
			B1 = plane_coeff.at(1);
			C1 = plane_coeff.at(2);

			x1 = (n1->getCoordX() + n2->getCoordX()) / 2;
			y1 = (n1->getCoordY() + n2->getCoordY()) / 2;
			z1 = (n1->getCoordZ() + n2->getCoordZ()) / 2;

			x1 = x1 - centroid->getCoordX();
			y1 = y1 - centroid->getCoordY();
			z1 = z1 - centroid->getCoordZ();

			magN = sqrt(A1*A1 + B1*B1 + C1*C1);
			A1 = A1 / magN;
			B1 = B1 / magN;
			C1 = C1 / magN;
			magU = sqrt(x1*x1 + y1*y1 + z1*z1);
			x1 = x1 / magU;
			y1 = y1 / magU;
			z1 = z1 / magU;

			double R1 = circle_contour.at(l)->radius1, R2 = circle_contour.at(l)->radius2, x, y, z;

			for (int i = 0; i < 360;)
			{
			x = B1*z1 - C1*y1;
			y = C1*x1 - A1*z1;
			z = A1*y1 - B1*x1;
			NodePtr n(new Node);
			double nx, ny, nz;

			nx = (R1*cos(i*PI / 180)*x1) + (R2*sin(i*PI / 180)*x) + centroid->getCoordX();
			ny = (R1*cos(i*PI / 180)*y1) + (R2*sin(i*PI / 180)*y) + centroid->getCoordY();
			nz = (R1*cos(i*PI / 180)*z1) + (R2*sin(i*PI / 180)*z) + centroid->getCoordZ();

			n->setCoord(nx, ny, nz);
			circle_contour.at(l)->contour_points.push_back(n);

			i = i + 3;
			}


			}
			int	m = 0;
			*/

		}


		double MainRepositioning::shortest_distance_of_point_from_spline(hbm::Metadata& meta_ent, std::vector<double> pointy, double tparam){


			double pxt, pyt, pzt;
			pxt = pointy.at(0) + tparam*(pointy.at(3) - pointy.at(0));
			pyt = pointy.at(1) + tparam*(pointy.at(4) - pointy.at(1));
			pzt = pointy.at(2) + tparam*(pointy.at(5) - pointy.at(2));
			std::vector<double> pointext;
			pointext.push_back(pxt);
			pointext.push_back(pyt);
			pointext.push_back(pzt);

			double dist1, dist2, au0, bu0, u1, u2, um, l0x, l0y, l0z, distm, l;
			au0 = 0;
			um = 0.5;

			Eigen::MatrixXd P(4, 3);

			P << 434.65955 - 457.04715 / 4, -109.00997 + 30.77372 / 4, -57.960609 + 56.682649 / 4
				, 451.62830 + 206.63 / 6, -136.33018 + 15.3426 / 6, -22.662910 + 235.45 / 6
				, 457.04715 / 1.5, -30.77372 / 1.5, -56.682649 / 1.5
				, +206.63 / 1.2, +15.3426 / 1.2, 235.45 / 1.2;
//			std::vector<double> pointext;
			std::ofstream shakku("shakku.txt");
			
			//Step1 um=0.5
//		STEP1:

			au0 = 0;
			bu0 = 1;
			um = 0.5;
			l0x = (451.62830 + 206.63 / 6) - (434.65955 - 457.04715 / 4);
			l0y = (-136.33018 + 15.3426 / 6) - (-109.00997 + 30.77372 / 4);
			l0z = (-22.662910 + 235.45 / 6) - (-57.960609 + 56.682649 / 4);
			distm = repo.shortest_distance(um, P, pointext);


			// Step2 compute dist1 and dist2
		STEP2:

			u1 = au0 + 0.33*(bu0-au0);
			u2 = au0 + .67*(bu0-au0);
			dist1 = repo.shortest_distance(u1, P, pointext);
			dist2 = repo.shortest_distance(u2, P, pointext);
			
			shakku << "step2: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um  << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;

			//Step3
//		STEP3:

			if (dist1 < distm){
				bu0 = um;
				um = u1;
				distm = repo.shortest_distance(um, P, pointext);
				shakku << "step3: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
				goto STEP5;
			}

			// Step3
//		STEP4:
			if (dist2 < distm){
				au0 = um;
				um = u2;
				distm = repo.shortest_distance(um, P, pointext);
				shakku << "step4: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
				goto STEP5;
			}else{
				au0 = u1;
				bu0 = u2;
				shakku << "step4: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
			}

		STEP5:
			l = bu0 - au0;
			if (fabs(l) < .000625){
				shakku << "step5: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
				goto OUT;
			}else{
				shakku << "step5: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
				goto STEP2;
			}
		OUT:
			double dist_final;
			dist_final = repo.shortest_distance(au0, P, pointext);
			std::cout << dist_final <<std::endl;

			return dist_final;
		}


		void MainRepositioning::shortest_distance_of_line_from_spline(hbm::Metadata& meta_ent){

			double px0, py0, pz0, t, px1, py1, pz1;
			px0 = 409.63199;
			py0 = -166.80400;
			pz0 = -58.527199;
			px1 = 420.93900;
			py1 = -86.770103;
			pz1 = -67.374702;
/*			lx = px1 - px0;
			ly = py1 - py0;
			lz = pz1 - pz0;
			pxt = px0 + t*lx;
			pyt = py0 + t*ly;
			pzt = py0 + t*lz;
*/
			std::vector<double> pointext;
			pointext.push_back(px0);
			pointext.push_back(py0);
			pointext.push_back(pz0);
			pointext.push_back(px1);
			pointext.push_back(py1);
			pointext.push_back(pz1);

			double dist1, dist2, distm, au0, bu0, e, tm, l0, t1, t2;
			e = .000625;
			//Step 1
			au0 = 0;
			bu0 = 1;
			tm = (au0 + bu0) / 2;
			l0 = bu0 - au0;
			distm = shortest_distance_of_point_from_spline(meta_ent, pointext , tm);


			//STEP 2
		STEP2:
			t1 = au0 + l0 / 4;
			dist1 = shortest_distance_of_point_from_spline(meta_ent, pointext, t1);
			t2 = bu0 - l0 / 4;
			dist2 = shortest_distance_of_point_from_spline(meta_ent, pointext, t2);

			//Step 3
//		STEP3:
			if (dist1 < distm){
				bu0 = tm;
				tm = t1;
				distm = shortest_distance_of_point_from_spline(meta_ent, pointext, tm);
				goto STEP5;
			}
			else{
				goto STEP4;
			}

			//Step4
		STEP4:
			if (dist2 < distm){
				au0 = tm;
				tm = t2;
				distm = shortest_distance_of_point_from_spline(meta_ent, pointext, tm);
				goto STEP5;
			}
			else{
				au0 = t1;
				bu0 = t2;
			}

			//Step5
		STEP5:
			l0 = bu0 - au0;
			if (fabs(l0) < e){
				goto OUT;
			}
			else{
				goto STEP2;
			}

		OUT:
			double dist_final;
			t = au0;
			dist_final = shortest_distance_of_point_from_spline(meta_ent, pointext, t);
			std::cout << dist_final <<endl;
			std::cout << t;
		}



		void MainRepositioning::shortest_distance_of_point_from_spline_independent(hbm::Metadata& meta_ent){



			double dist1, dist2, au0, bu0, u1, u2, um, l0, distm, l;
			au0 = 0;
			um = 0.5;

			Eigen::MatrixXd P(4, 3);

/*			P << 434.65955 - 457.04715 / 4, -109.00997 + 30.77372 / 4, -57.960609 + 56.682649 / 4
				, 451.62830 + 206.63 / 6, -136.33018 + 15.3426 / 6, -22.662910 + 235.45 / 6
				, 457.04715 / 1.5, -30.77372 / 1.5, -56.682649 / 1.5
				, +206.63 / 1.2, +15.3426 / 1.2, 235.45 / 1.2;
	*/

			P << 434.65955 - 457.04715 / 4, -109.00997 + 30.77372 / 4, -57.960609 + 56.682649 / 4
				, 451.62830 + 206.63 / 6, -136.33018 + 15.3426 / 6, -22.662910 + 235.45 / 6
				, 457.04715 / 1.5, -30.77372 / 1.5, -56.682649 / 1.5
				, +206.63 / 1.2, +15.3426 / 1.2, 235.45 / 1.2;


			std::vector<double> pointext;
			double px0, py0, pz0;
			// 420.93900, -86.770103, -67.374702
			// 409.63199, -166.80400, -58.527199
			px0 = 409.63199;
			py0 = -166.80400;
			pz0 = -58.527199;
			pointext.push_back(px0);
			pointext.push_back(py0);
			pointext.push_back(pz0);

			std::ofstream shakku("shakku.txt");

			//Step1 um=0.5
//		STEP1:

			au0 = 0;
			bu0 = 1;
			um = 0.5;
			l0 = bu0 - au0;
			distm = repo.shortest_distance(um, P, pointext);


			// Step2 compute dist1 and dist2
		STEP2:

			u1 = au0 + (bu0 - au0)/4;
			u2 = bu0 - (bu0 - au0)/4;
			dist1 = repo.shortest_distance(u1, P, pointext);
			dist2 = repo.shortest_distance(u2, P, pointext);

			shakku << "step2: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;

			//Step3
//		STEP3:

			if (dist1 < distm){
				bu0 = um;
				um = u1;
				distm = repo.shortest_distance(um, P, pointext);
				shakku << "step3: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
				goto STEP5;
			}

			// Step3
//		STEP4:
			if (dist2 < distm){
				au0 = um;
				um = u2;
				distm = repo.shortest_distance(um, P, pointext);
				shakku << "step4: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
				//goto STEP5; it will go to STEP5 anyway...
			}
			else{
				au0 = u1;
				bu0 = u2;
				shakku << "step4: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
			}

		STEP5:
			l = bu0 - au0;
			if (fabs(l) < .000625){
				shakku << "step5: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
				goto OUT;
			}
			else{
				shakku << "step5: " << "au0: " << au0 << ": bu0: " << bu0 << ": u1: " << u1 << ": u2 : " << u2 << " : um :" << um << ": dist1: " << dist1 << ": dist2 :" << dist2 << ": distm : " << distm << std::endl;
				goto STEP2;
			}
		OUT:
			double dist_final;
			dist_final = repo.shortest_distance(um, P, pointext);
			std::cout << dist_final << std::endl;

		}


		void MainRepositioning::preProcessHingJointContours(std::vector<Contour*> A, std::vector<Contour*> B, std::vector<Contour*> J1, std::vector<Contour*> J2, hbm::Metadata& meta_ent){

			meta_ent.m_hbm_contours.joint_contours_a = A; /// Contours at fixed side
			meta_ent.m_hbm_contours.joint_contours_b = B; /// Contours at moving side
			meta_ent.m_hbm_contours.joint_contours_j1 = J1; /// Contours of joint near fixed side
			meta_ent.m_hbm_contours.joint_contours_j2 = J2; /// Contours of joint near moving side

		}


		double MainRepositioning::HingJointAnglePreprocessing(double flexion_angle, double initial_angle){
			flexion_angle = initial_angle - flexion_angle;
			return flexion_angle;
		}

		void MainRepositioning::HingJointContourRepos( double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, std::string axis_name_a, std::string axis_name_b, Eigen::MatrixXd splineMat){
			
			std::ofstream hingJoint("Hingjoint.txt");
			size_t size; // size of the corresponding vector of Contour*

			SId nid_content;	/*!< set of those nodeids which are obtained from Landmark */

			Coord coord;	/*!< To store the coordinates of a Node */

			std::vector<double> abcd_contplane; // in Ax+By+Cz+D of contour plane abcd_contplane is a vector containing A,B,C,D

			std::vector<Node> contour_initial_nodes;
			std::vector<Node> contour_final_nodes;
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;

			double tvalue; /// u value on spline of a point
			/**
			* Get the flexion and twist axis corresponding to a landmark.
			*/
			nid_content = repo.getLandmarks(fem, meta_ent, axis_name_a);
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_a(coord[0], coord[1], coord[2]);
			
			hingJoint << "flexion_axis_a.a[0]" << flexion_axis_a.a[0] << "    flexion_axis_a.a[1]" << flexion_axis_a.a[1] << "       flexion_axis_a.a[2]" << flexion_axis_a.a[2] << std::endl;

			nid_content = repo.getLandmarks(fem, meta_ent, axis_name_b);
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_b(coord[0], coord[1], coord[2]);
			
			hingJoint << "flexion_axis_b.a[0]" << flexion_axis_b.a[0] << "    flexion_axis_b.a[1]" << flexion_axis_b.a[1] << "       flexion_axis_b.a[2]" << flexion_axis_b.a[2] << std::endl;

			/**
			* Get the bezier matrix of control points from tangent cubic spline
			*/
			Eigen::MatrixXd Bezier_pts_mat(4, 3);
			Eigen::MatrixXd pointx(3, 1);
			Eigen::MatrixXd pointy(3, 1);
			Eigen::MatrixXd pointz(3, 1);
			Bezier_pts_mat = repo.bezierMat(splineMat);

			hingJoint << splineMat << std::endl;
			hingJoint << Bezier_pts_mat << std::endl;
			/**
			* Step 1
			* Rotation of Contours at fixed side "A" 
			* All contours in initial state are saved in initial_contour_points member variable of contour class 
			* Transform A region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class 
			*/
			size = meta_ent.m_hbm_contours.joint_contours_a.size();		/*!< Size of "A" side Contours */
			hingJoint << "Joint A" << size << endl;
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.joint_contours_a.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					contour_initial_nodes.push_back(**it);
					meta_ent.m_hbm_contours.joint_contours_a.at(j)->initial_contour_points.push_back(**it);
				}

				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.joint_contours_a.at(j));

				tvalue = repo.uOfContour(Bezier_pts_mat, abcd_contplane);
				hingJoint << j << "  tval:" << tvalue << endl;
				if (tvalue >= 0 && tvalue < 1){
					vector<NodePtr> plane_temp;
					meta_ent.m_hbm_contours.joint_contours_a.at(j)->get_points_for_plane();
					plane_temp = meta_ent.m_hbm_contours.joint_contours_a.at(j)->plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
					cur_contour = meta_ent.m_hbm_contours.joint_contours_a.at(j)->contour_points;
					double centx = meta_ent.m_hbm_contours.joint_contours_a.at(j)->centroid.getCoordX();
					double centy = meta_ent.m_hbm_contours.joint_contours_a.at(j)->centroid.getCoordY();
					double centz = meta_ent.m_hbm_contours.joint_contours_a.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + flexion_axis_b - flexion_axis_a;
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
					hingJoint << j << "  angle: tvalue*flexion_angle  " << tvalue*flexion_angle << endl;
				}

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					contour_final_nodes.push_back(**it);
					meta_ent.m_hbm_contours.joint_contours_a.at(j)->final_contour_points.push_back(**it);
				}
			}


			/**
			* Step 2
			* Rotation of Contours near fixed side "J1"
			* All contours in initial state are saved in initial_contour_points member variable of contour class 
			* Transform (rotate) J1 region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class 
			*/

			hingJoint << "joint J1" << endl;

			size = meta_ent.m_hbm_contours.joint_contours_j1.size();		/*!< Size of Left Foot Contours */

			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.joint_contours_j1.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					contour_initial_nodes.push_back(**it);
					meta_ent.m_hbm_contours.joint_contours_j1.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.joint_contours_j1.at(j));
				tvalue = repo.uOfContour(Bezier_pts_mat, abcd_contplane);
				hingJoint << j << "  tval:" << tvalue << endl;
				if (tvalue >= 0 && tvalue < 1){
					double centx = meta_ent.m_hbm_contours.joint_contours_j1.at(j)->centroid.getCoordX();
					double centy = meta_ent.m_hbm_contours.joint_contours_j1.at(j)->centroid.getCoordY();
					double centz = meta_ent.m_hbm_contours.joint_contours_j1.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + flexion_axis_b - flexion_axis_a;

					cur_contour = meta_ent.m_hbm_contours.joint_contours_j1.at(j)->contour_points;
					rotated_contour = repo.rotate_this_contour(&cur_contour, tvalue*flexion_angle, contours_parallel_axis_a1, contours_parallel_axis_b1);
					hingJoint << j << "  angle: tvalue*flexion_angle  " << tvalue*flexion_angle << endl;
				} 
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					contour_final_nodes.push_back(**it);
					meta_ent.m_hbm_contours.joint_contours_j1.at(j)->final_contour_points.push_back(**it);
				}
			}


			/**
			* Step 3
			* Rotation of Contours near moving side "J2"
			* All contours in initial state are saved in initial_contour_points member variable of contour class
			* Transform (rotate) J2 region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class
			*/
			hingJoint << "joint J2" << endl;
			size = meta_ent.m_hbm_contours.joint_contours_j2.size();		/*!< Size of Left Foot Contours */
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.joint_contours_j2.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					contour_initial_nodes.push_back(**it);
					meta_ent.m_hbm_contours.joint_contours_j2.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.joint_contours_j2.at(j));
				tvalue = repo.uOfContour(Bezier_pts_mat, abcd_contplane);
				hingJoint << j << "  tval:" << tvalue << endl;
				if (tvalue >= 0 && tvalue < 1){
					double centx = meta_ent.m_hbm_contours.joint_contours_j2.at(j)->centroid.getCoordX();
					double centy = meta_ent.m_hbm_contours.joint_contours_j2.at(j)->centroid.getCoordY();
					double centz = meta_ent.m_hbm_contours.joint_contours_j2.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + flexion_axis_b - flexion_axis_a;

					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, flexion_axis_a, flexion_axis_b);
					double angle_corr = flexion_angle - tvalue*flexion_angle;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
					hingJoint << j << "  angle: flexion_angle  " << flexion_angle << "    angle_corr" << -angle_corr << endl;
				}
				else {
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, flexion_axis_a, flexion_axis_b);
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					contour_final_nodes.push_back(**it);
					meta_ent.m_hbm_contours.joint_contours_j2.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.joint_contours_j2.at(j)->modified_contour_points = rotated_contour;
			}


			/**
			* Step 4
			* Rotation of Contours at moving side "B"
			* All contours in initial state are saved in initial_contour_points member variable of contour class 
			* Transform (rotate) "B" region contour by Flexion angle
			* All contours in final state are saved in final_contour_points member variable of contour class 
			*/
			hingJoint << "joint B" << endl;
			size = meta_ent.m_hbm_contours.joint_contours_b.size();		/*!< Size of Joint Contours at moving region "B" */
			for (int j = 0; j<size; j++){
				vector<NodePtr> cur_contour, rotated_contour;
				cur_contour = meta_ent.m_hbm_contours.joint_contours_b.at(j)->contour_points;
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					contour_initial_nodes.push_back(**it);
					meta_ent.m_hbm_contours.joint_contours_b.at(j)->initial_contour_points.push_back(**it);
				}
				abcd_contplane = repo.getAbcdOfContourPlane(*meta_ent.m_hbm_contours.joint_contours_b.at(j));
				tvalue = repo.uOfContour(Bezier_pts_mat, abcd_contplane);
				hingJoint << j << "  tval:" << tvalue << endl;
				if (tvalue > 0 && tvalue < 1){
					double centx = meta_ent.m_hbm_contours.joint_contours_b.at(j)->centroid.getCoordX();
					double centy = meta_ent.m_hbm_contours.joint_contours_b.at(j)->centroid.getCoordY();
					double centz = meta_ent.m_hbm_contours.joint_contours_b.at(j)->centroid.getCoordZ();
					vectors contours_parallel_axis_a1(centx, centy, centz);
					vectors contours_parallel_axis_b1 = contours_parallel_axis_a1 + flexion_axis_b - flexion_axis_a;

					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, flexion_axis_a, flexion_axis_b);
					double angle_corr = flexion_angle - tvalue*flexion_angle;
					rotated_contour = repo.rotate_this_contour(&cur_contour, -angle_corr, contours_parallel_axis_a1, contours_parallel_axis_b1);
					hingJoint << j << "  angle: flexion_angle  " << flexion_angle << "    angle_corr" << -angle_corr << endl;
				}
				else{
					rotated_contour = repo.rotate_this_contour(&cur_contour, flexion_angle, flexion_axis_a, flexion_axis_b);
					hingJoint << j << "  angle: flexion_angle  " << flexion_angle << endl;
				}
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					contour_final_nodes.push_back(**it);
					meta_ent.m_hbm_contours.joint_contours_b.at(j)->final_contour_points.push_back(**it);
				}
				meta_ent.m_hbm_contours.joint_contours_b.at(j)->modified_contour_points = rotated_contour;
			}


			/**
			* Step 5
			* Write Delaunnay Input File in .node format for initial and final contour points
			* all_bones_initial and all_bones_final contains nodes of bone if present
			*/
			repo.write_delaunay_input_file_2("initial_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			repo.write_delaunay_input_file_2("final_contour.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);
			/// clearing of all vectors

		}

		void MainRepositioning::RightElbowTwist(double angle, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{

			//  std::set<hbm::Id> radio_ulnar_distal, std::set<hbm::Id> radius, std::set<hbm::Id> ulna, std::set<hbm::Id> hand, std::set<hbm::Id> skin, std::set<hbm::Id> flesh, std::set<hbm::Id> humerus, std::set<hbm::Id> tempselector,



			NodePtr ul_ax1(new Node);
			NodePtr ul_ax2(new Node);
			NodePtr rd_ax1(new Node);
			NodePtr rd_ax2(new Node);
			SId nid_content;

			std::string radius_axis_a = "radius_axis_a_right";
			std::string radius_axis_b = "radius_axis_b_right"; // proximal
			std::string ulna_axis_a = "ulna_axis_a_right";   //distla
			std::string ulna_axis_b = "ulna_axis_b_right";  // proximal

			nid_content = repo.getLandmarks(fem1, meta_ent, radius_axis_a);
			rd_ax1 = fem1.get<Node>(*nid_content.begin());


			nid_content = repo.getLandmarks(fem1, meta_ent, radius_axis_b);
			rd_ax2 = fem1.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem1, meta_ent, ulna_axis_a);
			ul_ax1 = fem1.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem1, meta_ent, ulna_axis_b);
			ul_ax2 = fem1.get<Node>(*nid_content.begin());

			VId radiusID, ulnaID, handID, humerusID;
			meta_ent.entity("Right_radius").getEntityNodesIds(fem, radiusID);
			meta_ent.entity("Right_ulna").getEntityNodesIds(fem, ulnaID);
			meta_ent.entity("Right_hand_skeleton").getEntityNodesIds(fem, handID);
			meta_ent.entity("Right_humerus").getEntityNodesIds(fem, humerusID);

			vector<NodePtr> new_ulna, new_radius;
			for (auto it = ulnaID.begin(); it != ulnaID.end(); it++)
			{
				new_ulna.push_back(repo.perform_rotation(fem1.get<Node>(*it), angle, ul_ax2, ul_ax1));
			}
			for (auto it = handID.begin(); it != handID.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ul_ax2, ul_ax1);
			}
			
			NodePtr rdcopy(new Node);
			Id id = rdcopy->getId(); //piper id attributed to the new node
			rdcopy->setCoord(rd_ax1->getCoordX(), rd_ax1->getCoordY(), rd_ax1->getCoordZ());
			NodePtr new_rd_ax1(new Node);
			new_rd_ax1	= repo.perform_rotation(rdcopy, angle, ul_ax2, ul_ax1);
			for (auto it = radiusID.begin(); it != radiusID.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle*((vectors(tin).operator-(rd_ax2)).dot((vectors(rd_ax1).operator-(rd_ax2)).unit()) / (vectors(rd_ax1).operator-(rd_ax2)).mod()), ul_ax2, ul_ax1);
			}
			for (auto it = radiusID.begin(); it != radiusID.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = (repo.perform_rotation(tin, angle, rd_ax2, new_rd_ax1));
			}

		}


		void MainRepositioning::LeftElbowTwist(double angle, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{

			//  std::set<hbm::Id> radio_ulnar_distal, std::set<hbm::Id> radius, std::set<hbm::Id> ulna, std::set<hbm::Id> hand, std::set<hbm::Id> skin, std::set<hbm::Id> flesh, std::set<hbm::Id> humerus, std::set<hbm::Id> tempselector,



			NodePtr ul_ax1(new Node);
			NodePtr ul_ax2(new Node);
			NodePtr rd_ax1(new Node);
			NodePtr rd_ax2(new Node);
			SId nid_content;

			std::string radius_axis_a = "radius_axis_a_left";
			std::string radius_axis_b = "radius_axis_b_left"; // proximal
			std::string ulna_axis_a = "ulna_axis_a_left";   //distla
			std::string ulna_axis_b = "ulna_axis_b_left";  // proximal

			nid_content = repo.getLandmarks(fem1, meta_ent, radius_axis_a);
			rd_ax1 = fem1.get<Node>(*nid_content.begin());


			nid_content = repo.getLandmarks(fem1, meta_ent, radius_axis_b);
			rd_ax2 = fem1.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem1, meta_ent, ulna_axis_a);
			ul_ax1 = fem1.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem1, meta_ent, ulna_axis_b);
			ul_ax2 = fem1.get<Node>(*nid_content.begin());

			VId radiusID, ulnaID, handID, humerusID;
			meta_ent.entity("Left_radius").getEntityNodesIds(fem, radiusID);
			meta_ent.entity("Left_ulna").getEntityNodesIds(fem, ulnaID);
			meta_ent.entity("Left_hand_skeleton").getEntityNodesIds(fem, handID);
			meta_ent.entity("Left_humerus").getEntityNodesIds(fem, humerusID);

			vector<NodePtr> new_ulna, new_radius;
			for (auto it = ulnaID.begin(); it != ulnaID.end(); it++)
			{
				new_ulna.push_back(repo.perform_rotation(fem1.get<Node>(*it), angle, ul_ax2, ul_ax1));
			}
			for (auto it = handID.begin(); it != handID.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle, ul_ax2, ul_ax1);
			}

			NodePtr rdcopy(new Node);
			Id id = rdcopy->getId(); //piper id attributed to the new node
			rdcopy->setCoord(rd_ax1->getCoordX(), rd_ax1->getCoordY(), rd_ax1->getCoordZ());
			NodePtr new_rd_ax1(new Node);
			new_rd_ax1 = repo.perform_rotation(rdcopy, angle, ul_ax2, ul_ax1);
			for (auto it = radiusID.begin(); it != radiusID.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle*((vectors(tin).operator-(rd_ax2)).dot((vectors(rd_ax1).operator-(rd_ax2)).unit()) / (vectors(rd_ax1).operator-(rd_ax2)).mod()), ul_ax2, ul_ax1);
			}
			for (auto it = radiusID.begin(); it != radiusID.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = (repo.perform_rotation(tin, angle, rd_ax2, new_rd_ax1));
			}

		}


		void MainRepositioning::Right_arm_twist(std::string radius_axis_a, std::string radius_axis_b, std::string ulna_axis_a, std::string ulna_axis_b, double angle, std::set<hbm::Id> radius, std::set<hbm::Id> ulna, std::set<hbm::Id> hand, std::set<hbm::Id> skin, std::set<hbm::Id> flesh, std::set<hbm::Id> humerus, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{

			//  std::set<hbm::Id> radio_ulnar_distal, std::set<hbm::Id> radius, std::set<hbm::Id> ulna, std::set<hbm::Id> hand, std::set<hbm::Id> skin, std::set<hbm::Id> flesh, std::set<hbm::Id> humerus, std::set<hbm::Id> tempselector,

		
			
			NodePtr ul_ax1(new Node);
			NodePtr ul_ax2(new Node);
			NodePtr rd_ax1(new Node);
			NodePtr rd_ax2(new Node);
			SId nid_content;

			nid_content = repo.getLandmarks(fem1, meta_ent, radius_axis_a);
			rd_ax1 = fem1.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem1, meta_ent, radius_axis_b);
			rd_ax2 = fem1.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem1, meta_ent, ulna_axis_a);
			ul_ax1 = fem1.get<Node>(*nid_content.begin());

			nid_content = repo.getLandmarks(fem1, meta_ent, ulna_axis_b);
			ul_ax2 = fem1.get<Node>(*nid_content.begin());


/*			for (auto it = flesh.begin(); it != flesh.end(); it++)
			{
				//if (fem1.get<Node>(*it)->getCoordY()<0)
				//	lselector.push_back(fem1.get<Node>(*it));
				int idx1, idx2;
				double dis1 = 1e6, dis2 = 1e6;
				int mcount = 0;
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				for (auto itj = ulna.begin(); itj != ulna.end(); itj++)
				{
					if (dis1>(vectors(fem1.get<Node>(*itj)).operator-(fem1.get<Node>(*it))).mod())
					{
						dis1 = (vectors(fem1.get<Node>(*itj)).operator-(vectors(fem1.get<Node>(*it)))).mod();
						idx1 = mcount;
					}
					mcount++;
				}
				mcount = 0;
				for (auto itj = humerus.begin(); itj != humerus.end(); itj++)
				{
					if (dis1>(vectors(fem1.get<Node>(*itj)).operator-(fem1.get<Node>(*it))).mod())
					{
						dis1 = (vectors(fem1.get<Node>(*itj)).operator-(vectors(fem1.get<Node>(*it)))).mod();
						idx1 = mcount;
					}
					mcount++;
				}
				if (dis1<dis2)
				{
					tin = repo.perform_rotation(tin, angle*std::min(1.0, abs((vectors(tin).operator-(ul_ax2)).dot((vectors(ul_ax1).operator-(ul_ax2)).unit()) / (vectors(ul_ax1).operator-(ul_ax2)).mod())), ul_ax2, ul_ax1);
					//hipcont_node[i] = repo.perform_rotation(hipcont_node[i], (angle)*final / 3, flexion_axis_hip_a, flexion_axis_hip_b);
				}
			}*/
			std::cout << "beginning\n";
			ofstream debugger("mydebugger.txt");
			debugger << "skin : " << skin.size() << endl;
			debugger << humerus.size() << endl;
			debugger << ulna.size() << endl;
			//system("pause");
			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				//if (fem1.get<Node>(*it)->getCoordY()<0)
				//	lselector.push_back(fem1.get<Node>(*it));
				debugger << "skin\n";
				int idx1;
				double dis1 = 1e6, dis2 = 1e6;
				int mcount = 0;
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				for (auto itj = ulna.begin(); itj != ulna.end(); itj++)
				{
					if (dis1>(vectors(fem1.get<Node>(*itj)).operator-(fem1.get<Node>(*it))).mod())
					{
						dis1 = (vectors(fem1.get<Node>(*itj)).operator-(vectors(fem1.get<Node>(*it)))).mod();
						idx1 = mcount;
					}
					mcount++;
				}
				mcount = 0;
				for (auto itj = humerus.begin(); itj != humerus.end(); itj++)
				{
					if (dis2>(vectors(fem1.get<Node>(*itj)).operator-(fem1.get<Node>(*it))).mod())
					{
						dis2 = (vectors(fem1.get<Node>(*itj)).operator-(vectors(fem1.get<Node>(*it)))).mod();
						idx1 = mcount;
					}
					mcount++;
				}
				if (dis1<dis2)
				{
					tin = repo.perform_rotation(tin, angle*std::min(1.0, fabs((vectors(tin).operator-(ul_ax2)).dot((vectors(ul_ax1).operator-(ul_ax2)).unit()) / (vectors(ul_ax1).operator-(ul_ax2)).mod())), ul_ax2, ul_ax1);
					//std::cout << "Skin rotation \n";
					//hipcont_node[i] = repo.perform_rotation(hipcont_node[i], (angle)*final / 3, flexion_axis_hip_a, flexion_axis_hip_b);
				}
			}
			std::cout << "skindone\n";

			
			//system("pause");
			vector<NodePtr> new_ulna, new_radius;
			for (auto it = ulna.begin(); it != ulna.end(); it++)
			{
				new_ulna.push_back(repo.perform_rotation(fem1.get<Node>(*it), angle, ul_ax2, ul_ax1));
			}
			for (auto it = hand.begin(); it != hand.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				int flag = 0;
				for (auto itj = skin.begin(); itj != skin.end(); itj++)
					if (fem1.get<Node>(*itj)->getId() == tin->getId())
					{
						flag = 1;
						break;
					}
				if (flag==0)
					tin = repo.perform_rotation(tin, angle, ul_ax2, ul_ax1);
			}
			NodePtr rdcopy(new Node);
			Id id = rdcopy->getId(); //piper id attributed to the new node
			rdcopy->setCoord(rd_ax1->getCoordX(), rd_ax1->getCoordY(), rd_ax1->getCoordZ());
			NodePtr new_rd_ax1(new Node);
			new_rd_ax1 = repo.perform_rotation(rdcopy, angle, ul_ax2, ul_ax1);
			for (auto it = radius.begin(); it != radius.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				tin = repo.perform_rotation(tin, angle*((vectors(tin).operator-(rd_ax2)).dot((vectors(rd_ax1).operator-(rd_ax2)).unit()) / (vectors(rd_ax1).operator-(rd_ax2)).mod()), ul_ax2, ul_ax1);
			}
			for (auto it = radius.begin(); it != radius.end(); it++)
			{
				NodePtr tin = fem1.get<Node>(*it);
				tin = (repo.perform_rotation(tin, angle, rd_ax2, new_rd_ax1));
			}

		}

		void MainRepositioning::Right_arm_flex(std::vector<hbm::NodePtr> vec_spline_new, std::string flexion_axis_1, std::string flexion_axis_2, double angle, std::set<hbm::Id> radius, std::set<hbm::Id> ulna, std::set<hbm::Id> hand, std::set<hbm::Id> skin, std::set<hbm::Id> flesh, std::set<hbm::Id> humerus, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{
			NodePtr ax1(new Node);
			NodePtr ax2(new Node);
			SId nid_content;

			//nid_content = repo.getLandmarks(fem1, meta_ent, flexion_axis_1);
			//ax1 = fem1.get<Node>(*nid_content.begin());
			//nid_content = repo.getLandmarks(fem1, meta_ent, flexion_axis_2);
			//ax2 = fem1.get<Node>(*nid_content.begin());
//			ax1;
//			ax2;
			Id id = ax1->getId(); //piper id attributed to the new node
			double axx, axy, axz;
			axx = 19.895;
			axy = -208.383;
			axz = -224.504;
			ax1->setCoord(axx,axy,axz);
			axy = -248.383;
			ax2->setCoord(axx,axy,axz);


			NodePtr temp1(new Node);
			axx = -30.693;
			axy = 0;
			axz = -208.732;
			temp1->setCoord(axx, axy, axz);
			vec_spline_new.push_back(temp1);

			NodePtr temp2(new Node);
			axx = 4.4854;
			axy = 0;
			axz = -180.923;
			temp2->setCoord(axx, axy, axz);
			vec_spline_new.push_back(temp2);

			NodePtr temp3(new Node);
			axx = 28.108;
			axy = 0;
			axz = -180.492;
			temp3->setCoord(axx, axy, axz);
			vec_spline_new.push_back(temp3);

			NodePtr temp4(new Node);
			axx = 73.919;
			axy = 0;
			axz = -202.80;
			temp4->setCoord(axx, axy, axz);
			vec_spline_new.push_back(temp4);
			double ratio = 0;
			NodePtr mid(new Node);
			NodePtr diff_mid(new Node);
			//mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
			//diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
			for (auto it = radius.begin(); it != radius.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				int flag = 0;
				for (auto itj = skin.begin(); itj != skin.end(); itj++)
					if (fem1.get<Node>(*itj)->getId() == tin->getId())
					{
						flag = 1;
						break;
					}
				if (flag == 0)
					tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}
			for (auto it = hand.begin(); it != hand.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				int flag = 0;
				for (auto itj = skin.begin(); itj != skin.end(); itj++)
					if (fem1.get<Node>(*itj)->getId() == tin->getId())
					{
						flag = 1;
						break;
					}
				if (flag == 0)
					tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}
			for (auto it = ulna.begin(); it != ulna.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				int flag = 0;
				for (auto itj = skin.begin(); itj != skin.end(); itj++)
					if (fem1.get<Node>(*itj)->getId() == tin->getId())
					{
						flag = 1;
						break;
					}
				if (flag == 0)
					tin = repo.perform_rotation(tin, angle, ax1, ax2);
			}
			int count = 0;
			std::cout << "Enteri9ng skin\n";
			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				if (count % 300 == 0)
					std::cout << count << endl;
				count++;
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				double zstore = tin->getCoordY();
				double pz = 0;
				tin->setCoord(tin->getCoordX(), pz, tin->getCoordZ());
				mid = repo.tpointOnCubicBezier(vec_spline_new,ratio,1);
				diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new,ratio,1);
				double final = 0;
				double theta = 1e6;
				ratio = 0.000625;
				while (ratio < 1)
				{
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, 1);
					if (vectors(tin).operator-(mid).mod() < theta)
					{
						theta = vectors(tin).operator-(mid).mod();
						final = ratio;
					}
					ratio += 0.000625;
				}
				tin->setCoord(tin->getCoordX(), zstore, tin->getCoordZ());
				tin = repo.perform_rotation(tin, angle*final, ax1, ax2);
			}
			cout << "LEaving Skin\n";
			for (auto it = humerus.begin(); it != humerus.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				double zstore = tin->getCoordY();
				double pz = 0;
				tin->setCoord(tin->getCoordX(), pz, tin->getCoordZ());
				mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, 1);
				diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, 1);
				double final = 0;
				double theta = 1e6;
				ratio = 0.000625;
				while (ratio < 1)
				{
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, 1);
					if (vectors(tin).operator-(mid).mod() < theta)
					{
						theta = vectors(tin).operator-(mid).mod();
						final = ratio;
					}
					ratio += 0.000625;
				}
				tin->setCoord(tin->getCoordX(), zstore, tin->getCoordZ());
				tin = repo.perform_rotation(tin, angle*final, ax1, ax2);
			}
			std::cout << "Leaving humerus\n";
		};



		vector<double> MainRepositioning::curve_fitCoeff(vector<NodePtr>p)
		{
			typedef Eigen::MatrixXd Matrix;
			vector <point> ret;
			//deletethis
			double max = -10000, min = 10000;
			for (int i = 0; i<p.size(); i++){
				if (p[i]->getCoordZ()>max) max = p[i]->getCoordZ();
				if (p[i]->getCoordZ()<min) min = p[i]->getCoordZ();
			}
			//upto here
			Matrix y(4, 1);
			//cout << "Matrix y------ \n";
			for (int i = 0; i<4; i++){
				y(i, 0) = 0;
				for (int j = 0; j<p.size(); j++){
					y(i, 0) += p[j]->getCoordX()*pow(p[i]->getCoordZ(), i);
				}
				//cout << y(i, 0) << endl;
			}

			Matrix x(4, 4);
			//cout << "Matrix x ------ \n";
			for (int i = 0; i<4; i++){
				for (int j = 0; j<4; j++){
					x(i, j) = 0;
					for (int k = 0; k<p.size(); k++){
						x(i, j) += pow(p[k]->getCoordZ(), i + j);
					}
					//cout << x(i, j) << '\t';
				}
				//cout << endl;
			}

			Matrix xinv(4, 4);

			xinv = x.inverse();
			//cout << "Inverse x ----- \n";
			for (int i = 0; i<4; i++){
				for (int j = 0; j<4; j++){
					//	cout << xinv(i, j) << '\t';
				}
				//cout << endl;
			}


			Matrix a(4, 1);
			for (int i = 0; i<4; i++)
				a(i, 0) = 0;

			for (int i = 0; i<4; i++){
				for (int j = 0; j<4; j++){
					a(i, 0) += xinv(i, j)*y(j, 0);
				}
			}


			vector<double > ret2;
			for (int i = 0; i<4; i++)
				ret2.push_back(a(i, 0));
			return ret2;

		}




		void MainRepositioning::neck_twist(double angle, std::set<hbm::Id> skin, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, std::set<hbm::Id> headID, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{

			std::cout << "hey";
			vector<NodePtr > cstore;
			vector<vector<NodePtr> > all_nodes;
			vector<NodePtr > cubicPart;
			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			vector<NodePtr> head;
			std::cout << "1";
			for (auto it = octID.begin(); it != octID.end(); it++)
			{
				oct.push_back(fem1.get<Node>(*it));
			}
			std::cout << "2";
			cstore.push_back(cent(oct));
			all_nodes.push_back(oct);
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c1));
			all_nodes.push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c2));
			all_nodes.push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c3));
			all_nodes.push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c4));
			all_nodes.push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c5));
			all_nodes.push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c6));
			all_nodes.push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c7));
			all_nodes.push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			std::cout << "3";

			cstore.push_back(cent(t1));
			all_nodes.push_back(t1);
			vector<double> fracAngle;
			fracAngle.push_back(1);
			fracAngle.push_back(3.2 / 4);
			fracAngle.push_back(0.5);
			fracAngle.push_back(0.9);
			fracAngle.push_back(0.8);
			fracAngle.push_back(1.1);
			fracAngle.push_back(1);

			std::cout << "4";

			for (int i = 0; i < cstore.size(); i++)
			{
				double y = 0;
				cstore[i]->setCoord(cstore[i]->getCoordX(), y, cstore[i]->getCoordZ());
			}
			double disfrac = 0;

			for (int i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			double rel_rotation = angle / disfrac;
			std::cout << "5";

			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j > 0; j--)
				{
					if (j == 0)
					{
						for (int k = 0; k<head.size(); k++)
							head[k] = repo.perform_rotation(head[k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0)));

					}
					for (int k = 0; k<all_nodes[j].size(); k++)
					{
						std::cout << i << "  " << j << "  " << k << std::endl;
						all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0)));
					}
				}
			}
			
			

			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
										if (j == 0)
										{
											for (size_t k = 0; k<head.size(); k++)
												head[k] = repo.perform_rotation(head[k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0)));
					
										}
					for (size_t k = 0; k<all_nodes[j].size(); k++)
					{
						all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0))); // comment here
						std::cout << j << "   " << i << std::endl;
					}
				}
			}

			
			std::cout << "6";

			vector<NodePtr> init_pts;
			init_pts.push_back(cstore[1]);
			init_pts.push_back(cstore[3]);
			init_pts.push_back(cstore[5]);
			init_pts.push_back(cstore[7]);
			vector<double> init_coeff = curve_fitCoeff(init_pts);
			init_pts.clear();
			init_pts.push_back(cent(all_nodes[1]));
			init_pts.push_back(cent(all_nodes[3]));
			init_pts.push_back(cent(all_nodes[5]));
			init_pts.push_back(cent(all_nodes[7]));
			vector<double> new_mcoeff = curve_fitCoeff(init_pts);

			std::cout << "7";

			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				NodePtr vtemp(new Node);
				double loc_x = tin->getCoordX() - (init_coeff[0] * pow(tin->getCoordZ(), 3) + init_coeff[1] * pow(tin->getCoordZ(), 2) + init_coeff[2] * pow(tin->getCoordZ(), 1) + init_coeff[3]);
				double loc_z = 0;
				vtemp->setCoord(loc_x, tin->getCoordY(), loc_z);

				double tan_angles = ((new_mcoeff[0] * 3 * (pow(tin->getCoordZ(), 2.0)) + new_mcoeff[1] * 2 * (pow(tin->getCoordZ(), 1.0)) + new_mcoeff[2]));
				double old_angles = (init_coeff[0] * 3 * (pow(tin->getCoordZ(), 2.0)) + init_coeff[1] * 2 * (pow(tin->getCoordZ(), 1.0)) + init_coeff[2]);
				vtemp = repo.perform_rotation(vtemp, 1 * atan((tan_angles - old_angles) / (1 + tan_angles*old_angles)), vectors(-01, 0, 0), vectors(01, 0, 0));

				loc_z = vtemp->getCoordZ() + tin->getCoordZ();
				loc_x = vtemp->getCoordX() + new_mcoeff[0] * pow(tin->getCoordZ(), 3) + new_mcoeff[1] * pow(tin->getCoordZ(), 2) + new_mcoeff[2] * pow(tin->getCoordZ(), 1) + new_mcoeff[3];;
				tin->setCoord(loc_x, tin->getCoordY(), loc_z);
				//point vtemp;
				//vtemp.x = 0;
				//vtemp.y = skin[i].y - (init_coeff[0] * pow(skin[i].x, 3) + init_coeff[1] * pow(skin[i].x, 2) + init_coeff[2] * pow(skin[i].x, 1) + init_coeff[3]);
				//vtemp.z = skin[i].z;
				//double tan_angles = ((new_mcoeff[0] * 3 * (pow(skin[i].x, 2.0)) + new_mcoeff[1] * 2 * (pow(skin[i].x, 1.0)) + new_mcoeff[2]));
				//double old_angles = (init_coeff[0] * 3 * (pow(skin[i].x, 2.0)) + init_coeff[1] * 2 * (pow(skin[i].x, 1.0)) + init_coeff[2]);
				//vtemp = processor.perform_rotation(vtemp, 1 * atan((tan_angles - old_angles) / (1 + tan_angles*old_angles)), vectors(0, 0, -1), vectors(0, 0, 1));
				//vtemp.x = vtemp.x + skin[i].x;
				//vtemp.y = vtemp.y + new_mcoeff[0] * pow(skin[i].x, 3) + new_mcoeff[1] * pow(skin[i].x, 2) + new_mcoeff[2] * pow(skin[i].x, 1) + new_mcoeff[3];
				//vtemp.z = vtemp.z;
				//vtemp.source_label = skin[i].source_label;
				//list2.push_back(store[i][j]);
				//new_nodes.push_back(vtemp);
			}
		};

		void MainRepositioning::neck_lateral(double angle, std::set<hbm::Id> skin, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, std::set<hbm::Id> headID, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{
			vector<NodePtr > cstore;
			vector<vector<NodePtr> > all_nodes;
			vector<NodePtr > cubicPart;
			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			vector<NodePtr> head;
			for (auto it = octID.begin(); it != octID.end(); it++)
			{
				oct.push_back(fem1.get<Node>(*it));
			}
			for (auto it = headID.begin(); it != headID.end(); it++)
			{
				head.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(oct));
			all_nodes.push_back(oct);
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c1));
			all_nodes.push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c2));
			all_nodes.push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c3));
			all_nodes.push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c4));
			all_nodes.push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c5));
			all_nodes.push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c6));
			all_nodes.push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c7));
			all_nodes.push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(t1));
			all_nodes.push_back(t1);
			vector<double> fracAngle;
			fracAngle.push_back(2 / 16);
			fracAngle.push_back(1);
			fracAngle.push_back(1 / 3.2);
			fracAngle.push_back(1 / 3.1);
			fracAngle.push_back(1 / 2.9);
			fracAngle.push_back(1 / 3.1);
			fracAngle.push_back(1 / 3);
			std::cout << "all read \n";
			for (int i = 0; i < cstore.size(); i++)
			{
				double x = 0;
				cstore[i]->setCoord(x, cstore[i]->getCoordY(), cstore[i]->getCoordZ());
			}
			double disfrac = 0;
			for (int i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			double rel_rotation = angle / disfrac;
			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
					if (j == 0)
					{
						for (int k = 0; k<head.size(); k++)
							head[k] = repo.perform_rotation(head[k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0)));

					}
					for (int k = 0; k<all_nodes[j].size(); k++)
					{
						all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], cstore[cstore.size() - 1], cstore[0]);
					}
				}
			}
			std::cout << "spine done \n";

			for (int k = 0; k<head.size(); k++)
			{
				head[k] = repo.perform_rotation(head[k], angle, cstore[cstore.size() - 1], cstore[0]);
			}
			std::cout << "head done \n";
			double low_dis = 0;
			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				double dis = 1e6;
				NodePtr mini(new Node);
				mini->setCoord(dis, dis, dis);
				for (int i = 0; i<head.size(); i++)
				{
					if (fabs(vectors(head[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()))<dis)
					{
						dis = fabs(vectors(head[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()));
						mini->setCoord(head[i]->getCoordX(), head[i]->getCoordY(), head[i]->getCoordZ());
					}

				}
				low_dis = max(low_dis, dis);
			}

			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				double dis = 1e6;
				NodePtr mini(new Node);
				mini->setCoord(dis, dis, dis);
				for (int i = 0; i<head.size(); i++)
				{
					if (fabs(vectors(head[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()))<dis)
					{
						dis = fabs(vectors(head[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()));
						mini = head[i];
					}

				}
				if (dis - 0.7*low_dis<1e-6)
					tin = repo.perform_rotation(tin, (1 - pow(dis / (0.7*low_dis), 2))*angle, cstore[cstore.size() - 1], cstore[0]);
			}
			std::cout << "skin done \n";

		}





		void MainRepositioning::neck_lateral2(double angle, std::set<hbm::Id> skin, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, std::set<hbm::Id> headID, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{
			vector<NodePtr > cstore;
			vector<vector<NodePtr> > all_nodes;
			vector<NodePtr > cubicPart;
			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			vector<NodePtr> head;
			for (auto it = octID.begin(); it != octID.end(); it++)
			{
				oct.push_back(fem1.get<Node>(*it));
			}
			for (auto it = headID.begin(); it != headID.end(); it++)
			{
				head.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(oct));
			all_nodes.push_back(oct);
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c1));
			all_nodes.push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c2));
			all_nodes.push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c3));
			all_nodes.push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c4));
			all_nodes.push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c5));
			all_nodes.push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c6));
			all_nodes.push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c7));
			all_nodes.push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(t1));
			all_nodes.push_back(t1);
			vector<double> fracAngle;
			fracAngle.push_back(2 / 16);
			fracAngle.push_back(1);
			fracAngle.push_back(1 / 3.2);
			fracAngle.push_back(1 / 3.1);
			fracAngle.push_back(1 / 2.9);
			fracAngle.push_back(1 / 3.1);
			fracAngle.push_back(1 / 3);

			for (int i = 0; i < cstore.size(); i++)
			{
				double x = 0;
				cstore[i]->setCoord(x, cstore[i]->getCoordY(), cstore[i]->getCoordZ());
			}
			double disfrac = 0;
			for (int i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			double rel_rotation = angle / disfrac;
			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
					if (j == 0)
					{
						for (int k = 0; k<head.size(); k++)
							head[k] = repo.perform_rotation(head[k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0)));

					}
					for (int k = 0; k<all_nodes[j].size(); k++)
					{
						all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], cstore[cstore.size() - 1], cstore[0]);
					}
				}
			}


			for (int k = 0; k<head.size(); k++)
			{
				head[k] = repo.perform_rotation(head[k], angle, cstore[cstore.size() - 1], cstore[0]);
			}
			double low_dis = 0;

			vector<NodePtr> smaller;
			for (int i = 0; i < head.size(); i++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*(skin.begin()));
				double dis = 1e6;
				NodePtr mini(new Node);
				mini->setCoord(dis, dis, dis);
				if (fabs(vectors(head[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()))<dis)
				{
					dis = fabs(vectors(head[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()));
					mini->setCoord(head[i]->getCoordX(), head[i]->getCoordY(), head[i]->getCoordZ());
				}


				low_dis = max(low_dis, dis);
			}
			for (int i = 0; i < head.size(); i++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*(skin.begin()));
				if (fabs(vectors(head[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()))<low_dis / 13)
				{
					smaller.push_back(head[i]);
				}

			}

			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				double dis = 1e6;
				NodePtr mini(new Node);
				mini->setCoord(dis, dis, dis);
				for (int i = 0; i<smaller.size(); i++)
				{
					if (fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()))<dis)
					{
						dis = fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()));
						mini = smaller[i];
					}

				}
				if (dis - 0.7*low_dis<1e-6)
					tin = repo.perform_rotation(tin, (1 - pow(dis / (0.7*low_dis), 2))*angle, cstore[cstore.size() - 1], cstore[0]);
			}

		}


		void MainRepositioning::neck_lateral3(double angle, std::set<hbm::Id> skin, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, std::set<hbm::Id> headID, std::set<hbm::Id> neck_fleshID, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{
			vector<NodePtr > cstore;
			// contains centroids of vertebrae
			vector<NodePtr > neck_flesh;
			vector<vector<NodePtr> > all_nodes;
			// all vertebrae nodes
			vector<NodePtr > cubicPart;
			//cubicPart not used here
			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			vector<NodePtr> head;
			for (auto it = neck_fleshID.begin(); it != neck_fleshID.end(); it++)
			{
				neck_flesh.push_back(fem1.get<Node>(*it));
			}

			// we load all the vertebrae
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c1));
			all_nodes.push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c2));
			all_nodes.push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c3));
			all_nodes.push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c4));
			all_nodes.push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c5));
			all_nodes.push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c6));
			all_nodes.push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c7));
			all_nodes.push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(t1));
			all_nodes.push_back(t1);

			for (auto it = headID.begin(); it != headID.end(); it++)
			{
				head.push_back(fem1.get<Node>(*it));
			}

			//fraction ratios are ued for rotation of  vertebrae
			vector<double> fracAngle;
			fracAngle.push_back(2 / 16);
			fracAngle.push_back(1);
			fracAngle.push_back(1 / 3.2);
			fracAngle.push_back(1 / 3.1);
			fracAngle.push_back(1 / 2.9);
			fracAngle.push_back(1 / 3.1);
			fracAngle.push_back(1 / 3);

			//setting the y coordinate as zero
			for (int i = 0; i < cstore.size(); i++)
			{
				double y = 0;
				cstore[i]->setCoord(cstore[i]->getCoordX(), y, cstore[i]->getCoordZ());
			}

			// disfrac was just used for testing purposes
			double disfrac = 0;

			for (int i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			// rel_rot is fraction of angle to be distributed to different rotation
			double rel_rotation = angle / disfrac;

			// rotation of bones
			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
					for (int k = 0; k<all_nodes[j].size(); k++)
					{
						all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
					}
				}
			}

			double low_dis = 0;

			double tminz = 1e6;
			double tmaxz = -1e6;
			vector<NodePtr> smaller;

			// this section is used for ensuring at the continuity at the neck-body interface
			// we use distance from the head for this purpose
			for (int i = 0; i < head.size(); i++)
			{
				if (head[i]->getCoordZ() < tminz) tminz = head[i]->getCoordZ();
				if (head[i]->getCoordZ() > tmaxz) tmaxz = head[i]->getCoordZ();
			}
			std::cout << "min-z : " << tminz << endl;
			std::cout << "max-z : " << tmaxz << endl;
			std::map<int, bool> exists;
			for (int i = 0; i < head.size(); i++)
			{
				//NodePtr tin = fem1.get<Node>(*(skin.begin()));
				exists.insert(std::pair<int, bool>(head[i]->getId(), true));
				if (fabs(tmaxz - tminz)*0.3 - fabs(tmaxz - head[i]->getCoordZ()) >= 1e-6)
				{
					smaller.push_back(head[i]);
				}
				//	else
				//	cout << "compared to: " << abs(tmaxz - tminz)*0.30 << " we got: " << abs(tmaxz - tin->getCoordZ());
			}

			std::cout << "Skin Start!!!" << skin.size() << "\n";
			std::cout << "Smaller Size!!!" << smaller.size() << "\n";
			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				double dis = 1e6;
				NodePtr mini(new Node);
				mini->setCoord(dis, dis, dis);
				for (int i = 0; i<smaller.size(); i++)
				{
					if (fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()))<dis)
					{
						dis = fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()));
						mini->setCoord(smaller[i]->getCoordX(), smaller[i]->getCoordY(), smaller[i]->getCoordZ());
					}

				}
				low_dis = max(low_dis, dis);
			}

			std::cout << "done Size!!!\n";
			double regflex = (180 / PI)*acos(((vectors(cent(all_nodes[0])).operator-(cent(all_nodes[all_nodes.size() - 1]))).unit()).dot((vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit())));
			int printer = 0;
			double smaxz = -1e6;
			double sminz = 1e6;

			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				smaxz = max(tin->getCoordZ(), smaxz);
				sminz = min(tin->getCoordZ(), sminz);
			}
			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				double dis = 1e6;
				NodePtr mini(new Node);
				mini->setCoord(dis, dis, dis);
				for (int i = 0; i<smaller.size(); i++)
				{
					if (fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()))<dis)
					{
						dis = fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()));
						mini = smaller[i];
					}

				}
				if ((dis - 0.7*low_dis<double(0)) && ((tin->getCoordZ() - sminz) / (smaxz - sminz)<0.7) && (exists.count(tin->getId()) == 0))
					tin = repo.perform_rotation(tin, (1 - pow(dis / (0.7*low_dis), 1))*regflex, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				//else if (printer % 100 == 0) std::cout << "There There!!\n";
				//printer++;

			}

			//std::cout << "YOLOOOOOOOOOOOOOOOO\n";
			std::cout << "Skin Done!!!\n";
			// rigid rotation of head
			for (int k = 0; k<head.size(); k++)
			{

				head[k] = repo.perform_rotation(head[k], angle, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
			}
			std::cout << "Head Done!!!\n";
		};



		void MainRepositioning::neck_lateral4(double angle, std::set<hbm::Id> skin, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, std::set<hbm::Id> headID, std::set<hbm::Id> neck_fleshID, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{
			vector<NodePtr > cstore;
			// contains centroids of vertebrae
			vector<NodePtr > neck_flesh;
			vector<vector<NodePtr> > all_nodes;
			// all vertebrae nodes
			vector<NodePtr > cubicPart;
			//cubicPart not used here
			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			vector<NodePtr> head;
			for (auto it = neck_fleshID.begin(); it != neck_fleshID.end(); it++)
			{
				neck_flesh.push_back(fem1.get<Node>(*it));
			}

			// we load all the vertebrae
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c1));
			all_nodes.push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c2));
			all_nodes.push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c3));
			all_nodes.push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c4));
			all_nodes.push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c5));
			all_nodes.push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c6));
			all_nodes.push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c7));
			all_nodes.push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(t1));
			all_nodes.push_back(t1);

			for (auto it = headID.begin(); it != headID.end(); it++)
			{
				head.push_back(fem1.get<Node>(*it));
			}

			//fraction ratios are ued for rotation of  vertebrae
			vector<double> fracAngle;
			fracAngle.push_back(2 / 16);
			fracAngle.push_back(1);
			fracAngle.push_back(1 / 3.2);
			fracAngle.push_back(1 / 3.1);
			fracAngle.push_back(1 / 2.9);
			fracAngle.push_back(1 / 3.1);
			fracAngle.push_back(1 / 3);

			//setting the y coordinate as zero
			for (int i = 0; i < cstore.size(); i++)
			{
				double y = 0;
				cstore[i]->setCoord(cstore[i]->getCoordX(), y, cstore[i]->getCoordZ());
			}

			// disfrac was just used for testing purposes
			double disfrac = 0;

			for (int i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			// rel_rot is fraction of angle to be distributed to different rotation
			double rel_rotation = angle / disfrac;

			// rotation of bones
			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
					for (size_t k = 0; k<all_nodes[j].size(); k++)
					{
						all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
					}
				}
			}

			double low_dis = 0;

			double tminz = 1e6;
			double tmaxz = -1e6;
			vector<NodePtr> smaller;

			// this section is used for ensuring at the continuity at the neck-body interface
			// we use distance from the head for this purpose
			for (size_t i = 0; i < head.size(); i++)
			{
				if (head[i]->getCoordZ() < tminz) tminz = head[i]->getCoordZ();
				if (head[i]->getCoordZ() > tmaxz) tmaxz = head[i]->getCoordZ();
			}
			std::cout << "min-z : " << tminz << endl;
			std::cout << "max-z : " << tmaxz << endl;
			std::map<int, bool> exists;
			for (size_t i = 0; i < head.size(); i++)
			{
				//NodePtr tin = fem1.get<Node>(*(skin.begin()));
				exists.insert(std::pair<int, bool>(head[i]->getId(), true));
				if (fabs(tmaxz - tminz)*0.3 - fabs(tmaxz - head[i]->getCoordZ()) >= 1e-6)
				{
					smaller.push_back(head[i]);
				}
				//	else
				//	cout << "compared to: " << abs(tmaxz - tminz)*0.30 << " we got: " << abs(tmaxz - tin->getCoordZ());
			}

			std::cout << "Skin Start!!!" << skin.size() << "\n";
			std::cout << "Smaller Size!!!" << smaller.size() << "\n";
			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				double dis = 1e6;
				NodePtr mini(new Node);
				mini->setCoord(dis, dis, dis);
				for (int i = 0; i<smaller.size(); i++)
				{
					if (fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()))<dis)
					{
						dis = fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()));
						mini->setCoord(smaller[i]->getCoordX(), smaller[i]->getCoordY(), smaller[i]->getCoordZ());
					}

				}
				low_dis = max(low_dis, dis);
			}

			std::cout << "done Size!!!\n";
			double regflex = (180 / PI)*acos(((vectors(cent(all_nodes[0])).operator-(cent(all_nodes[all_nodes.size() - 1]))).unit()).dot((vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit())));
			int printer = 0;
			double smaxz = -1e6;
			double sminz = 1e6;

			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				smaxz = max(tin->getCoordZ(), smaxz);
				sminz = min(tin->getCoordZ(), sminz);
			}
			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				double dis = 1e6;
				NodePtr mini(new Node);
				mini->setCoord(dis, dis, dis);
				for (int i = 0; i<smaller.size(); i++)
				{
					if (fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()))<dis)
					{
						dis = fabs(vectors(smaller[i]).operator-(tin).dot(vectors(cstore[0]).operator-(cstore[cstore.size() - 1]).unit()));
						mini = smaller[i];
					}

				}
				if ((dis - 0.7*low_dis<double(0)) && ((tin->getCoordZ() - sminz) / (smaxz - sminz)<0.7) && (exists.count(tin->getId()) == 0))
					tin = repo.perform_rotation(tin, (1 - pow(dis / (0.7*low_dis), 1))*regflex, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				//else if (printer % 100 == 0) std::cout << "There There!!\n";
				//printer++;

			}

			//std::cout << "YOLOOOOOOOOOOOOOOOO\n";
			std::cout << "Skin Done!!!\n";
			// rigid rotation of head
			for (int k = 0; k<head.size(); k++)
			{

				head[k] = repo.perform_rotation(head[k], angle, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
			}
			std::cout << "Head Done!!!\n";
		};


		/*```````````````````````````````````other COde `````````````````````````````````````````*/


		//std::vector<Contour*>	Neck;
		void MainRepositioning::neck_lateralContours(double angle, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{
			vector<NodePtr > cstore;
			// contains centroids of vertebrae
			vector<NodePtr > neck_flesh;
			vector<vector<NodePtr> > all_nodes;
			// all vertebrae nodes
			vector<NodePtr > cubicPart;
			//cubicPart not used here

			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			// we load all the vertebrae
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c1));
			all_nodes.push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c2));
			all_nodes.push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c3));
			all_nodes.push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c4));
			all_nodes.push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c5));
			all_nodes.push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c6));
			all_nodes.push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c7));
			all_nodes.push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(t1));
			all_nodes.push_back(t1);

			vector<double> fracAngle;
	/*		fracAngle.push_back(2 / 16);  //c1-c2
			fracAngle.push_back(1);  // c2-c3
			fracAngle.push_back(1 / 3.2);  // c3-c4
			fracAngle.push_back(1 / 3.1);  // c4-c5
			fracAngle.push_back(1 / 2.9);  // c5-c6
			fracAngle.push_back(1 / 3.1);  // c6-c7
			fracAngle.push_back(1 / 3);  // c7-t1
			

			fracAngle.push_back(1/61);
			fracAngle.push_back(10/61);
			fracAngle.push_back(11/61);
			fracAngle.push_back(11/61);
			fracAngle.push_back(8/61);
			fracAngle.push_back(7/61);
			fracAngle.push_back(5/61);//4
		*/


			fracAngle.push_back(0.016);
			fracAngle.push_back(0.164);
			fracAngle.push_back(0.18);
			fracAngle.push_back(0.18);
			fracAngle.push_back(0.13114);
			fracAngle.push_back(0.1147);
			fracAngle.push_back(0.065);

			//setting the y coordinate as zero
			for (int i = 0; i < cstore.size(); i++)
			{
				double y = 0;
				cstore[i]->setCoord(cstore[i]->getCoordX(), y, cstore[i]->getCoordZ());
			}

			// disfrac was just used for testing purposes
			double disfrac = 0;

			for (int i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			// rel_rot is fraction of angle to be distributed to different rotation
			double rel_rotation = angle / disfrac;

			std::ofstream spinemovement1("spinemovement1.k");
			spinemovement1 << "*Node";
			int knum = 0;
			for (int i = 0; i < all_nodes.size(); i++){
				for (int j = 0; j < all_nodes.at(i).size(); j++){
					spinemovement1 << endl << setw(8) << knum++ << setw(16) << all_nodes.at(i).at(j)->getCoordX() << setw(16) << all_nodes.at(i).at(j)->getCoordY() << setw(16) << all_nodes.at(i).at(j)->getCoordZ();
				}
			}
			spinemovement1 << endl << "*END";

			// rotation of bones
			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
					for (size_t k = 0; k<all_nodes[j].size(); k++)
					{
						all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0))); // comment here
						std::cout << j << "   " << i << std::endl;
					}
				}
			}

			std::ofstream spinemovement("spinemovement.k");
			spinemovement << "*Node";
			knum = 0;
			for (int i = 0; i < all_nodes.size(); i++){
				for (int j = 0; j < all_nodes.at(i).size(); j++){
					spinemovement << endl << setw(8) << knum++ << setw(16) << all_nodes.at(i).at(j)->getCoordX() << setw(16) << all_nodes.at(i).at(j)->getCoordY() << setw(16) << all_nodes.at(i).at(j)->getCoordZ();
				}
			}
			spinemovement << endl << "*END";
			// rigid rotation of head contours
			for (int i = 0; i<meta_ent.m_hbm_contours.Head.size(); i++)
			{
				vector<NodePtr> cur_contour = meta_ent.m_hbm_contours.Head.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Head.at(i)->initial_contour_points.push_back(**it);
				}

				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					meta_ent.m_hbm_contours.Head.at(i)->final_contour_points.push_back(**it);
				}
			}

			// rotation of neck contours
			
			// rigid rotation of head contours
/*			int j = 5;
			for (int i = 0; i<4; i++)
			{
				vector<NodePtr> cur_contour = meta_ent.m_hbm_contours.Head.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Head.at(i)->initial_contour_points.push_back(**it);
				}

				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle*j / 7, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					meta_ent.m_hbm_contours.Head.at(i)->final_contour_points.push_back(**it);
				}
				j++;
			}
			*/

			for (int i = 0; i<meta_ent.m_hbm_contours.Neck.size(); i++)
			{
				vector<NodePtr> cur_contour = meta_ent.m_hbm_contours.Neck.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					meta_ent.m_hbm_contours.Neck.at(i)->initial_contour_points.push_back(**it);
				}
//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, i*angle / meta_ent.m_hbm_contours.Neck.size(), vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, i*angle / 7, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					meta_ent.m_hbm_contours.Neck.at(i)->final_contour_points.push_back(**it);
				}
			}
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;


			contHbm.writeDelaunayInput("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			contHbm.writeDelaunayInput("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);

		}


		void MainRepositioning::neck_lateralContoursspinepredictor(double angle, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{

			vector<NodePtr> cstore; 			/// contains centroids of vertebrae
			vector<NodePtr > neck_flesh;
			vector<vector<NodePtr> > all_nodes;			/// all vertebrae nodes
			vector<NodePtr > cubicPart;           //cubicPart not used here

			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;

			// we load all the vertebrae
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c1));
			all_nodes.push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c2));
			all_nodes.push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c3));
			all_nodes.push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c4));
			all_nodes.push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c5));
			all_nodes.push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c6));
			all_nodes.push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c7));
			all_nodes.push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(t1));
			all_nodes.push_back(t1);

			vector<double> fracAngle;
			fracAngle.push_back(2 / 16);  //c1-c2
			fracAngle.push_back(1);  // c2-c3
			fracAngle.push_back(1 / 3.2);  // c3-c4
			fracAngle.push_back(1 / 3.1);  // c4-c5
			fracAngle.push_back(1 / 2.9);  // c5-c6
			fracAngle.push_back(1 / 3.1);  // c6-c7
			fracAngle.push_back(1 / 3);  // c7-t1


			/*			fracAngle.push_back(1/61);
			fracAngle.push_back(10/61);
			fracAngle.push_back(11/61);
			fracAngle.push_back(11/61);
			fracAngle.push_back(8/61);
			fracAngle.push_back(7/61);
			fracAngle.push_back(5/61);
			*/


			FramePtr p;
			SId flexa;
			NodePtr orgnode(new Node);
			double orgx = 0.0;
			double orgy = 0.0;
			double orgz = 0.0;
			orgnode->setCoord(orgx,orgy,orgz);
			fem1.set<Node>(orgnode);
			Id orgid = orgnode->getId();

			NodePtr frstdnode(new Node);
			orgx = 0.0;
			orgy = 1.0;
			orgz = 0.0;
			frstdnode->setCoord(orgx,orgy,orgz);
			fem1.set<Node>(frstdnode);
			orgid = frstdnode->getId();
			p->setFirstDirection(orgid);

			NodePtr dir3(new Node);
			orgx = 0.0;
			orgy = 0.0;
			orgz = 1.0;
			dir3->setCoord(orgx,orgy,orgz);
			fem1.set<Node>(dir3);
			Id dir3id = dir3->getId();
			p->setSecondDirection(dir3id);
			
			fem1.set<Frame>(p);



			std::vector<Node> ini_cstore;
			for (int i = 0; i < cstore.size(); i++){
				Node newnode;
                newnode.set(cstore.at(i)->get());
				ini_cstore.push_back(newnode);
			}

//			spinep.cervicalLateralFlexion(cstore,angle, fracAngle, );

			std::vector<vectors> translatedv;
			std::vector<double> amttranslate;
			for (int i = 0; i < cstore.size(); i++){
				double inix, iniy, iniz, fx,fy,fz;
				inix = ini_cstore.at(i).getCoordX();
				iniy = ini_cstore.at(i).getCoordY();
				iniz = ini_cstore.at(i).getCoordZ();
				Node newnode;
				fx = cstore.at(i)->getCoordX();
				fy = cstore.at(i)->getCoordY();
				fz = cstore.at(i)->getCoordZ();
				fx = fx - inix;
				fy = fy - iniy;
				fz = fz - iniz;
				newnode.setCoord(fx,fy,fz);
				double sqtval = sqrt(fx*fx + fy*fy + fz*fz);
				vectors newvec(newnode);
				amttranslate.push_back(sqtval);
				translatedv.push_back(newvec);
			}


			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
					for (size_t k = 0; k<all_nodes[j].size(); k++)
					{
                        Node newnode = trans.perform_translation(*all_nodes[j][k], amttranslate.at(j), translatedv.at(j)); // comment here
						Node* newnodept = new Node();
						NodePtr shared_ptr(newnodept);
						all_nodes[j][k] = shared_ptr;
						std::cout << j << "   " << i << std::endl;
					}
				}
			}
			



			// rigid rotation of head contours
			for (int i = 0; i<meta_ent.m_hbm_contours.Head.size(); i++)
			{
				vector<NodePtr> cur_contour = meta_ent.m_hbm_contours.Head.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					meta_ent.m_hbm_contours.Head.at(i)->initial_contour_points.push_back(**it);
				}

				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					meta_ent.m_hbm_contours.Head.at(i)->final_contour_points.push_back(**it);
				}
			}

			// rotation of neck contours

			// rigid rotation of head contours
			/*			int j = 5;
			for (int i = 0; i<4; i++)
			{
			vector<NodePtr> cur_contour = meta_ent.m_hbm_contours.Head.at(i)->contour_points;

			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			meta_ent.m_hbm_contours.Head.at(i)->initial_contour_points.push_back(**it);
			}

			vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, angle*j / 7, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
			for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
			//head_arr.push_back(**it);
			meta_ent.m_hbm_contours.Head.at(i)->final_contour_points.push_back(**it);
			}
			j++;
			}
			*/

			for (int i = 0; i<meta_ent.m_hbm_contours.Neck.size(); i++)
			{
				vector<NodePtr> cur_contour = meta_ent.m_hbm_contours.Neck.at(i)->contour_points;

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					meta_ent.m_hbm_contours.Neck.at(i)->initial_contour_points.push_back(**it);
				}
				//				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, i*angle / meta_ent.m_hbm_contours.Neck.size(), vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));
				vector<NodePtr> rotated_contour = repo.rotate_this_contour(&cur_contour, i*angle / 7, vectors(cstore[cstore.size() - 1]), vectors(cstore[cstore.size() - 1]).operator+(vectors(2, 0, 0)));

				for (std::vector<NodePtr>::iterator it = cur_contour.begin(); it != cur_contour.end(); ++it) {
					//head_arr.push_back(**it);
					meta_ent.m_hbm_contours.Neck.at(i)->final_contour_points.push_back(**it);
				}
			}
			std::vector<Node> all_bones_initial;
			std::vector<Node> all_bones_final;


			contHbm.writeDelaunayInput("Left_knee_contour.k", true, false, &meta_ent.m_hbm_contours, all_bones_initial);
			contHbm.writeDelaunayInput("Left_knee_contour_final_run.k", true, true, &meta_ent.m_hbm_contours, all_bones_final);

		}


		void MainRepositioning::neckTwistContours(double angle, std::set<hbm::Id> skin, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, std::set<hbm::Id> headID, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent)
		{

			std::cout << "hey";
			vector<NodePtr > cstore;
			vector<vector<NodePtr> > all_nodes;
			vector<NodePtr > cubicPart;
			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			vector<NodePtr> head;
			std::cout << "1";
			for (auto it = octID.begin(); it != octID.end(); it++)
			{
				oct.push_back(fem1.get<Node>(*it));
			}
			std::cout << "2";
			cstore.push_back(cent(oct));
			all_nodes.push_back(oct);
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c1));
			all_nodes.push_back(c1);
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c2));
			all_nodes.push_back(c2);
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c3));
			all_nodes.push_back(c3);
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c4));
			all_nodes.push_back(c4);
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c5));
			all_nodes.push_back(c5);
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c6));
			all_nodes.push_back(c6);
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c7));
			all_nodes.push_back(c7);
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			std::cout << "3";

			cstore.push_back(cent(t1));
			all_nodes.push_back(t1);
			vector<double> fracAngle;
			fracAngle.push_back(1);
			fracAngle.push_back(3.2 / 4);
			fracAngle.push_back(0.5);
			fracAngle.push_back(0.9);
			fracAngle.push_back(0.8);
			fracAngle.push_back(1.1);
			fracAngle.push_back(1);

			std::cout << "4";

			for (size_t i = 0; i < cstore.size(); i++)
			{
				double y = 0;
				cstore[i]->setCoord(cstore[i]->getCoordX(), y, cstore[i]->getCoordZ());
			}
			double disfrac = 0;

			for (size_t i = 0; i<fracAngle.size(); i++)
			{
				disfrac += fracAngle[i];
			}
			double rel_rotation = angle / disfrac;
			std::cout << "5";

			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
					if (j == 0)
					{
						for (int k = 0; k<head.size(); k++)
							head[k] = repo.perform_rotation(head[k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0)));

					}
					for (int k = 0; k<all_nodes[j].size(); k++)
					{
						std::cout << i << "  " << j << "  " << k << std::endl;
						all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0)));
					}
				}
			}
			 


			for (size_t i = cstore.size() - 1; i>0; i--)
			{
				for (size_t j = i - 1; j >= 0; j--)
				{
					if (j == 0)
					{
						for (size_t k = 0; k<head.size(); k++)
							head[k] = repo.perform_rotation(head[k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0)));

					}
					for (size_t k = 0; k<all_nodes[j].size(); k++)
					{
						all_nodes[j][k] = repo.perform_rotation(all_nodes[j][k], rel_rotation*fracAngle[i], vectors(cstore[i]), vectors(cstore[i]).operator+(vectors(2, 0, 0))); // comment here
						std::cout << j << "   " << i << std::endl;
					}
				}
			}


			std::cout << "6";

			vector<NodePtr> init_pts;
			init_pts.push_back(cstore[1]);
			init_pts.push_back(cstore[3]);
			init_pts.push_back(cstore[5]);
			init_pts.push_back(cstore[7]);
			vector<double> init_coeff = curve_fitCoeff(init_pts);
			init_pts.clear();
			init_pts.push_back(cent(all_nodes[1]));
			init_pts.push_back(cent(all_nodes[3]));
			init_pts.push_back(cent(all_nodes[5]));
			init_pts.push_back(cent(all_nodes[7]));
			vector<double> new_mcoeff = curve_fitCoeff(init_pts);

			std::cout << "7";

			for (auto it = skin.begin(); it != skin.end(); it++)
			{
				NodePtr tin(new Node);
				tin = fem1.get<Node>(*it);
				NodePtr vtemp(new Node);
				double loc_x = tin->getCoordX() - (init_coeff[0] * pow(tin->getCoordZ(), 3) + init_coeff[1] * pow(tin->getCoordZ(), 2) + init_coeff[2] * pow(tin->getCoordZ(), 1) + init_coeff[3]);
				double loc_z = 0;
				vtemp->setCoord(loc_x, tin->getCoordY(), loc_z);

				double tan_angles = ((new_mcoeff[0] * 3 * (pow(tin->getCoordZ(), 2.0)) + new_mcoeff[1] * 2 * (pow(tin->getCoordZ(), 1.0)) + new_mcoeff[2]));
				double old_angles = (init_coeff[0] * 3 * (pow(tin->getCoordZ(), 2.0)) + init_coeff[1] * 2 * (pow(tin->getCoordZ(), 1.0)) + init_coeff[2]);
				vtemp = repo.perform_rotation(vtemp, 1 * atan((tan_angles - old_angles) / (1 + tan_angles*old_angles)), vectors(-01, 0, 0), vectors(01, 0, 0));

				loc_z = vtemp->getCoordZ() + tin->getCoordZ();
				loc_x = vtemp->getCoordX() + new_mcoeff[0] * pow(tin->getCoordZ(), 3) + new_mcoeff[1] * pow(tin->getCoordZ(), 2) + new_mcoeff[2] * pow(tin->getCoordZ(), 1) + new_mcoeff[3];;
				tin->setCoord(loc_x, tin->getCoordY(), loc_z);
				//point vtemp;
				//vtemp.x = 0;
				//vtemp.y = skin[i].y - (init_coeff[0] * pow(skin[i].x, 3) + init_coeff[1] * pow(skin[i].x, 2) + init_coeff[2] * pow(skin[i].x, 1) + init_coeff[3]);
				//vtemp.z = skin[i].z;
				//double tan_angles = ((new_mcoeff[0] * 3 * (pow(skin[i].x, 2.0)) + new_mcoeff[1] * 2 * (pow(skin[i].x, 1.0)) + new_mcoeff[2]));
				//double old_angles = (init_coeff[0] * 3 * (pow(skin[i].x, 2.0)) + init_coeff[1] * 2 * (pow(skin[i].x, 1.0)) + init_coeff[2]);
				//vtemp = processor.perform_rotation(vtemp, 1 * atan((tan_angles - old_angles) / (1 + tan_angles*old_angles)), vectors(0, 0, -1), vectors(0, 0, 1));
				//vtemp.x = vtemp.x + skin[i].x;
				//vtemp.y = vtemp.y + new_mcoeff[0] * pow(skin[i].x, 3) + new_mcoeff[1] * pow(skin[i].x, 2) + new_mcoeff[2] * pow(skin[i].x, 1) + new_mcoeff[3];
				//vtemp.z = vtemp.z;
				//vtemp.source_label = skin[i].source_label;
				//list2.push_back(store[i][j]);
				//new_nodes.push_back(vtemp);
			}
		};


		void MainRepositioning::cervicalSpinePredict(double angle, std::set<hbm::Id> skin, std::set<hbm::Id> octID, std::set<hbm::Id> c1ID, std::set<hbm::Id> c2ID, std::set<hbm::Id> c3ID, std::set<hbm::Id> c4ID, std::set<hbm::Id> c5ID, std::set<hbm::Id> c6ID, std::set<hbm::Id> c7ID, std::set<hbm::Id> t1ID, std::set<hbm::Id> headID, hbm::FEModel const& fem, hbm::FEModel& fem1, hbm::Metadata& meta_ent){


			std::ofstream spineResult("sp.txt");
			vector<NodePtr > cstore;
			vector<vector<NodePtr> > all_nodes;
			vector<NodePtr > cubicPart;
			vector<NodePtr> oct;
			vector<NodePtr> c1;
			vector<NodePtr> c2;
			vector<NodePtr> c3;
			vector<NodePtr> c4;
			vector<NodePtr> c5;
			vector<NodePtr> c6;
			vector<NodePtr> c7;
			vector<NodePtr> t1;
			vector<NodePtr> head;

			spineResult << "pushing centroid of c1" << std::endl;
			for (auto it = c1ID.begin(); it != c1ID.end(); it++)
			{
				c1.push_back(fem1.get<Node>(*it));
			}

			cstore.push_back(cent(c1));
			all_nodes.push_back(c1);

			spineResult << "pushing centroid of c2" << std::endl;
			for (auto it = c2ID.begin(); it != c2ID.end(); it++)
			{
				c2.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c2));
			all_nodes.push_back(c2);

			spineResult << "pushing centroid of c3" << std::endl;
			for (auto it = c3ID.begin(); it != c3ID.end(); it++)
			{
				c3.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c3));
			all_nodes.push_back(c3);

			spineResult << "pushing centroid of c4" << std::endl;
			for (auto it = c4ID.begin(); it != c4ID.end(); it++)
			{
				c4.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c4));
			all_nodes.push_back(c4);

			spineResult << "pushing centroid of c5" << std::endl;
			for (auto it = c5ID.begin(); it != c5ID.end(); it++)
			{
				c5.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c5));
			all_nodes.push_back(c5);

			spineResult << "pushing centroid of c6" << std::endl;
			for (auto it = c6ID.begin(); it != c6ID.end(); it++)
			{
				c6.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(c6));
			all_nodes.push_back(c6);

			spineResult << "pushing centroid of c7" << std::endl;
			for (auto it = c7ID.begin(); it != c7ID.end(); it++)
			{
				c7.push_back(fem1.get<Node>(*it));

			}
			cstore.push_back(cent(c7));
			spineResult << "centroid " << cent(c7)->getCoordX() << "   " << cent(c7)->getCoordY() << "  " << cent(c7)->getCoordZ() << std::endl;
			all_nodes.push_back(c7);


			spineResult << "pushing centroid of t1" << std::endl;
			for (auto it = t1ID.begin(); it != t1ID.end(); it++)
			{
				t1.push_back(fem1.get<Node>(*it));
			}
			cstore.push_back(cent(t1));
			all_nodes.push_back(t1);

            
			spineResult << "cstore size: " << cstore.size() << std::endl;

			std::ofstream vertebraepos("vertebraepos.k");
			vertebraepos << "*Node";
			int knum = 0;
			for (int i = 0; i < all_nodes.size(); i++){
				for (int j = 0; j < all_nodes.at(i).size(); j++){
					vertebraepos << endl << setw(8) << knum++ << setw(16) << all_nodes.at(i).at(j)->getCoordX() << setw(16) << all_nodes.at(i).at(j)->getCoordY() << setw(16) << all_nodes.at(i).at(j)->getCoordZ();
				}
			}
			vertebraepos << endl << "*END";

			std::vector<Node> ini_cstore;
			for (int i = 0; i < cstore.size(); i++){
				Node xnode;
				xnode.setCoord(cstore.at(i)->getCoordX(), cstore.at(i)->getCoordY(), cstore.at(i)->getCoordZ());
				ini_cstore.push_back(xnode);
			}

			std::ofstream inicentroid("inicentroid.k");
			inicentroid << "*NODE";
			knum = 0;
			for (int i = 0; i < ini_cstore.size(); i++){
				inicentroid << endl << setw(8) << knum++ << setw(16) << ini_cstore.at(i).getCoordX() << setw(16) << ini_cstore.at(i).getCoordY() << setw(16) << ini_cstore.at(i).getCoordZ();
			}
			inicentroid << endl << "*END";


			std::ofstream inicentroid2("inicentroid2.k");
			inicentroid2 << "*NODE";
			knum = 0;
			for (int i = 0; i < cstore.size(); i++){
				inicentroid2 << endl << setw(8) << knum++ << setw(16) << cstore.at(i)->getCoordX() << setw(16) << cstore.at(i)->getCoordY() << setw(16) << cstore.at(i)->getCoordZ();
			}
			inicentroid2 << endl << "*END";


			std::vector<double> fracAngle[3];
			spineResult << "pushing twist motion frac info" << std::endl;
			fracAngle[2].push_back(1);
			fracAngle[2].push_back(3.2 / 4);
			fracAngle[2].push_back(0.5);
			fracAngle[2].push_back(0.9);
			fracAngle[2].push_back(0.8);
			fracAngle[2].push_back(1.1);
			fracAngle[2].push_back(1);

			spineResult << "pushing lateral motion frac info" << std::endl;


			fracAngle[0].push_back(0.082);
			fracAngle[0].push_back(0.114);
			fracAngle[0].push_back(0.13114);
			fracAngle[0].push_back(.2);
			fracAngle[0].push_back(.2);
			fracAngle[0].push_back(.164);
			fracAngle[0].push_back(0.0164);


			



			/*
			fracAngle[0].push_back(2 / 16);  //c1-c2
			fracAngle[0].push_back(1);  // c2-c3
			fracAngle[0].push_back(1 / 3.2);  // c3-c4
			fracAngle[0].push_back(1 / 3.1);  // c4-c5
			fracAngle[0].push_back(1 / 2.9);  // c5-c6
			fracAngle[0].push_back(1 / 3.1);  // c6-c7
			fracAngle[0].push_back(1 / 3);  // c7-t1
			*/
			spineResult << "pushing flexion/extension motion frac info" << std::endl;

			fracAngle[1].push_back(3 / 2);
			fracAngle[1].push_back(1);
			fracAngle[1].push_back(3.2 / 4);
			fracAngle[1].push_back(0.5);
			fracAngle[1].push_back(0.9);
			fracAngle[1].push_back(0.8);
			fracAngle[1].push_back(1.1);
			fracAngle[1].push_back(1);

			spineResult << "creating vectors a1(c7-t1) and a2(c6-c7)" << std::endl;
			vectors a1(cstore.at(6), cstore.at(7));
			vectors a2(cstore.at(5), cstore.at(6));
			a1 = a1.unit();
			a2 = a2.unit();
			spineResult << "taking cross of a1 and a2 to calculate a3" << std::endl;
			vectors a3 = a1.cross(a2);
			a3 = a3.unit();

			spineResult << "making t1 center as tha oeigin of frame" << std::endl;
			FramePtr p;
			NodePtr nodeorigin(new Node);
			double orgx = cstore.at(7)->getCoordX();
			double orgy = cstore.at(7)->getCoordY();
			double orgz = cstore.at(7)->getCoordZ();
			
			nodeorigin->setCoord(orgx, orgy, orgz);
			fem1.set<Node>(nodeorigin);

			
			Id orgid = nodeorigin->getId();
			p->setOrigin(orgid);
			spineResult << "piper id of origin :  " << orgid << std::endl;
			spineResult << "piper id of origin :  " << fem.get<Node>(orgid)->getCoordX() << std::endl;

			double orgx1, orgy1, orgz1;
			NodePtr frstdnode(new Node);
			orgx1 = (orgx + a3.a[0]);
			orgy1 = (orgy+a3.a[1]);
			orgz1 = (orgz+a3.a[2]);
			frstdnode->setCoord(orgx1, orgy1, orgz1);
			fem1.set<Node>(frstdnode);

			orgid = frstdnode->getId();
			p->setFirstDirection(orgid);
			spineResult << "piper id of first dir :  " << orgid << std::endl;
			spineResult << "setting first dir as a3 and origin as t1 cent " << std::endl;


			a1 = a1.unit();
			a2 = a2.unit();

			vectors a5 = a1 + a2;
			a5 = a5.unit();
			spineResult << "setting second dir as angle bisector of a1 and a2" << std::endl;


			NodePtr dir3(new Node);
 double orgx2, orgy2, orgz2;
			orgx2 = orgx+a5.a[0];
			orgy2 = orgy+a5.a[1];
			orgz2 = orgz+a5.a[2];
			dir3->setCoord(orgx2, orgy2, orgz2);
			fem1.set<Node>(dir3);

			Id dir3id = dir3->getId();
			p->setSecondDirection(dir3id);
			fem1.set<Frame>(p);
			spineResult << "piper id of 2nd dir :  " << dir3id << std::endl;

			spineResult << "frameid :  " << p->getId() << std::endl;
			Id frameidd = p->getId();
			std::vector<double> twistAngle;
			std::pair<std::vector<NodePtr>, std::vector<double>> spineop;
			spineop = make_pair(cstore, twistAngle);

			spineop = spinep.cervicalLateralFlexion(cstore, angle, frameidd, fracAngle, fem1);

			for (int i = 0; i < spineop.second.size(); i++){
				spineResult << "angle C" << i << "  " << spineop.second.at(i) << std::endl;
			}

			for (int i = 0; i < all_nodes.size(); i++)
			{
						double distx, disty, distz;
						distx = cstore.at(i)->getCoordX() - ini_cstore.at(i).getCoordX();
						disty = cstore.at(i)->getCoordY() - ini_cstore.at(i).getCoordY();
						distz = cstore.at(i)->getCoordZ() - ini_cstore.at(i).getCoordZ();
						spineResult << "ini : " << " " << ini_cstore.at(i).getCoordX() << " " << ini_cstore.at(i).getCoordY() << " " << ini_cstore.at(i).getCoordZ() << std::endl;
						spineResult << "final : " << " " << cstore.at(i)->getCoordX() << " " << cstore.at(i)->getCoordY() << " " << cstore.at(i)->getCoordZ() << std::endl;

						spineResult << i << " " << distx << " " << disty << " " << distz << std::endl;
						vectors distance(distx, disty, distz);
						double dist = sqrt((distx*distx) + (disty*disty) + (distz*distz));
						all_nodes.at(i) = repo.translate_points(all_nodes.at(i), distance, dist); // comment here
			}

			std::ofstream vertebraepos2("vertebraepos2.txt");
			vertebraepos2 << "*NODE";
			knum = 0;
			for (int i = 0; i < all_nodes.size(); i++){
				for (int j = 0; j < all_nodes.at(i).size(); j++){
					vertebraepos2 << endl << setw(8) << knum++ << setw(16) << all_nodes.at(i).at(j)->getCoordX() << setw(16) << all_nodes.at(i).at(j)->getCoordY() << setw(16) << all_nodes.at(i).at(j)->getCoordZ();
				}
			}

			vertebraepos2 << endl << "*END";


		}




		void MainRepositioning::HipAbduction(double angle, std::vector<hbm::NodePtr> vec_spline_new, set<hbm::Id> sidnodes, set<hbm::Id> tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent){
			
			vectors twentyfive(25, 0, 0);
			double temp_angle = angle;
			angle = 90;
			std::vector<Node> initial_hip;

			std::ofstream hip_result("hip_result.txt");
			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			typedef std::set<Id>::iterator it;
			it iter;
			// calculte max_y
			/**
			* Calculate max y for hip contours nodes
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}

			hip_result << "max_y" << max_y << std::endl;

			int f = 1, k = 1;  //hip





			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);














			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());


			hip_result << "base size" << base.size() << std::endl;
			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}
			hip_result << "lselector size" << lselector.size() << std::endl;
			hip_result << "rselector size" << rselector.size() << std::endl;


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}

			hip_result << "hipn size" << hipn.size() << std::endl;


			std::vector<Node> pleft, pright;



			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}


			hip_result << "pleft size" << pleft.size() << std::endl;
			hip_result << "pright size" << pright.size() << std::endl;

			//////////////////////////////////////////////   added ////////////////////////////////////////

			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

			};



			hip_result << "mapld size" << mapld.size() << std::endl;
			hip_result << "maprd size" << maprd.size() << std::endl;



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

			hip_result << "rmin" << rmin << std::endl;
			hip_result << "rmax" << rmax << std::endl;
			hip_result << "lmin" << lmin << std::endl;
			hip_result << "lmax" << lmax << std::endl;


			float final;
			double theta;
			set<Id> sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/
			hip_result << "plane_disr" << plane_disr << std::endl;

			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/
			hip_result << "plane_disl" << plane_disl << std::endl;

			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/


			hip_result << "tempnodes3 size" << tempnodes3.size() << std::endl;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/
			hip_result << "tempnodes4 size" << tempnodes4.size() << std::endl;
			hip_result << "hey size is " << lselector.size() << std::endl;

			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (!mapld[i])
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


					lselector[i] = repo.perform_rotation(lselector[i], angle*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle * 3 / 5)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b.operator+(twentyfive), flexion_axis_hip_b);
					lselector[i] = repo.perform_rotation(lselector[i], -angle*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], angle + 23, flexion_axis_hip_a, flexion_axis_hip_b);
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle * 3 / 5)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b.operator+(twentyfive), flexion_axis_hip_b);
					lselector[i] = repo.perform_rotation(lselector[i], -angle - 23, flexion_axis_hip_a, flexion_axis_hip_b);

				}
			}// replaced 185 by max_y
			hip_result << "rselector" << std::endl;
			for (int i = 0; i<rselector.size(); i++)
			{

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (angle)*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid

					rselector[i] = repo.perform_rotation(rselector[i], (temp_angle * 2 / 5)*final*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y)), flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));

					rselector[i] = repo.perform_rotation(rselector[i], -1 * (angle)*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//selector[i]=processor.perform_rotation(selector[i],(angle*2/5)*final*(1-selector[i].y/185)*(1-selector[i].y/185)*(1-selector[i].y/185), vectors(25.86021,-87.9648,-23.32712),vectors(205.86021,-87.9648,-23.32712));
					//rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], angle + 23, flexion_axis_hip_a, flexion_axis_hip_b);
					rselector[i] = repo.perform_rotation(rselector[i], (temp_angle * 2 / 5)*final*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y)), flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));
					rselector[i] = repo.perform_rotation(rselector[i], -angle - 23, flexion_axis_hip_a, flexion_axis_hip_b);
				}

			}// replaced 185 by max_y 
			// hip rotation
			std::cout << "hipnsize" << hipn.size() << std::endl;
			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}

				std::cout << "kl";

				/////// Done ///////////////



				NodePtr a(new Node);
				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, (angle)*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, (temp_angle * 2 / 5)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)), flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));
					a = repo.perform_rotation(a, -(angle)*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (angle)*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, (temp_angle)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)), flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					a = repo.perform_rotation(a, (temp_angle * 3 / 5)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)), flexion_axis_hip_b.operator+(twentyfive), flexion_axis_hip_b);
					a = repo.perform_rotation(a, -(angle)*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);//parallilization
				}


				f++;
				k++;


			}



			std::vector<Node> final_hip;


			int num = 0;

			std::ofstream contour_after_hip("contour_after_hip.k");
			contour_after_hip << "*NODE";
			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << hipn.at(j)->getCoordX() << setw(16) << hipn.at(j)->getCoordY() << setw(16) << hipn.at(j)->getCoordZ();
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << lselector.at(j)->getCoordX() << setw(16) << lselector.at(j)->getCoordY() << setw(16) << lselector.at(j)->getCoordZ();
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << rselector.at(j)->getCoordX() << setw(16) << rselector.at(j)->getCoordY() << setw(16) << rselector.at(j)->getCoordZ();
			}
			contour_after_hip << std::endl << "*END";

			repo.write_delaunay_input_file_hip("hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip("hip_final_contours.k", true, final_hip);


		}



		void MainRepositioning::HipTwisting(double angle, std::vector<hbm::NodePtr> vec_spline_new, set<hbm::Id> sidnodes, set<hbm::Id> tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent){

			vectors twentyfive(0, 0, 25);  //twist axis
			double temp_angle = angle;  // flexion target : (90+ for z axis parallel +23)
			angle = 90;
			std::vector<Node> initial_hip;

			std::ofstream hip_result("hip_result.txt");
			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			typedef std::set<Id>::iterator it;
			it iter;
			// calculte max_y
			/**
			* Calculate max y for hip contours nodes wrt mid plane
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}

			hip_result << "max_y" << max_y << std::endl;

			int f = 1, k = 1;  //hip





			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);














			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());


			hip_result << "base size" << base.size() << std::endl;
			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}
			hip_result << "lselector size" << lselector.size() << std::endl;
			hip_result << "rselector size" << rselector.size() << std::endl;


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			}
			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			}
			
			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}

			hip_result << "hipn size" << hipn.size() << std::endl;


			std::vector<Node> pleft, pright;



			std::vector<NodePtr>lselector_org, rselectro_org;

			//flesh division into right nd left
			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			

			//////////////////////////////////////////////   added ////////////////////////////////////////

			/// to divide the leg nd hip by a plane
			for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}


			hip_result << "pleft size" << pleft.size() << std::endl;  // left plane created by three nodes
			hip_result << "pright size" << pright.size() << std::endl;  // // right plane created by three nodes

			//////////////////////////////////////////////   added ////////////////////////////////////////







			std::vector<double> maprd, mapld;
			// projection of point : distance of left plane from any point
			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));

			};

			// projection of point : distance of right plane from any point
			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));

			};



			hip_result << "mapld size" << mapld.size() << std::endl;
			hip_result << "maprd size" << maprd.size() << std::endl;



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

			hip_result << "rmin" << rmin << std::endl;
			hip_result << "rmax" << rmax << std::endl;
			hip_result << "lmin" << lmin << std::endl;
			hip_result << "lmax" << lmax << std::endl;


			float final;
			double theta;
			set<Id> sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			
			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/
			hip_result << "plane_disr" << plane_disr << std::endl;

			
			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			
			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/
			hip_result << "plane_disl" << plane_disl << std::endl;

			std::vector<NodePtr> tempnodes3, tempnodes4;  // selecting just 2.6 percent of left nd right hip nodes
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/


			hip_result << "tempnodes3 size" << tempnodes3.size() << std::endl;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/
			hip_result << "tempnodes4 size" << tempnodes4.size() << std::endl;
			hip_result << "hey size is " << lselector.size() << std::endl;

			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (mapld[i] < plane_disl/6)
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


					lselector[i] = repo.perform_rotation(lselector[i], angle*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle * 3 / 5)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b.operator+(twentyfive), flexion_axis_hip_b);
					lselector[i] = repo.perform_rotation(lselector[i], -angle*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], angle + 23, flexion_axis_hip_a, flexion_axis_hip_b);
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle * 3 / 5)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b.operator+(twentyfive), flexion_axis_hip_b);
					lselector[i] = repo.perform_rotation(lselector[i], -angle - 23, flexion_axis_hip_a, flexion_axis_hip_b);

				}
			}// replaced 185 by max_y
			hip_result << "rselector" << std::endl;
			for (int i = 0; i<rselector.size(); i++)
			{

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (angle)*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid

					rselector[i] = repo.perform_rotation(rselector[i], (temp_angle * 2 / 5)*final*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y)), flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));

					rselector[i] = repo.perform_rotation(rselector[i], -1 * (angle)*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//selector[i]=processor.perform_rotation(selector[i],(angle*2/5)*final*(1-selector[i].y/185)*(1-selector[i].y/185)*(1-selector[i].y/185), vectors(25.86021,-87.9648,-23.32712),vectors(205.86021,-87.9648,-23.32712));
					//rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], angle + 23, flexion_axis_hip_a, flexion_axis_hip_b);
					rselector[i] = repo.perform_rotation(rselector[i], (temp_angle * 2 / 5)*final*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y)), flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));
					rselector[i] = repo.perform_rotation(rselector[i], -angle - 23, flexion_axis_hip_a, flexion_axis_hip_b);
				}

			}// replaced 185 by max_y 
			// hip rotation
			std::cout << "hipnsize" << hipn.size() << std::endl;
			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}

				std::cout << "kl";

				/////// Done ///////////////



				NodePtr a(new Node);
				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, (angle)*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, (temp_angle * 2 / 5)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)), flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));
					a = repo.perform_rotation(a, -(angle)*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (angle)*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, (temp_angle)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)), flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					a = repo.perform_rotation(a, (temp_angle * 3 / 5)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)), flexion_axis_hip_b.operator+(twentyfive), flexion_axis_hip_b);
					a = repo.perform_rotation(a, -(angle)*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);//parallilization
				}


				f++;
				k++;


			}



			std::vector<Node> final_hip;


			int num = 0;

			std::ofstream contour_after_hip("contour_after_hip.k");
			contour_after_hip << "*NODE";
			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << hipn.at(j)->getCoordX() << setw(16) << hipn.at(j)->getCoordY() << setw(16) << hipn.at(j)->getCoordZ();
			}
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << lselector.at(j)->getCoordX() << setw(16) << lselector.at(j)->getCoordY() << setw(16) << lselector.at(j)->getCoordZ();
			}
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << rselector.at(j)->getCoordX() << setw(16) << rselector.at(j)->getCoordY() << setw(16) << rselector.at(j)->getCoordZ();
			}
			contour_after_hip << std::endl << "*END";

			repo.write_delaunay_input_file_hip("hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip("hip_final_contours.k", true, final_hip);


		}


		void MainRepositioning::HipTwistingLeft(double angle, std::vector<hbm::NodePtr> vec_spline_new, set<hbm::Id> sidnodes, set<hbm::Id> tempselector, hbm::FEModel const& fem, hbm::FEModel& fem1, std::map<hbm::Id, hbm::ModCoord>* modcords, hbm::Metadata& meta_ent){

			vectors twentyfive(0, 0, 25);
			double temp_angle = angle;
			angle = 90;
			std::vector<Node> initial_hip;

			std::ofstream hip_result("hip_result.txt");
			float ratio = 0;
			NodePtr mid(new Node);              // point on spline 
			NodePtr diff_mid(new Node);         // tangent on that spline
			std::vector<NodePtr> lselector, rselector;


			double max_y = 0;
			// calculate the max_y
			typedef std::set<Id>::iterator it;
			it iter;
			// calculte max_y
			/**
			* Calculate max y for hip contours nodes
			*/
			std::vector<Contour*> hip_contours;
			for (int i = 0; i<meta_ent.m_hbm_contours.Hip.size(); i++){
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					double cordY = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordY();
					if (sqrt(cordY*cordY)>sqrt(max_y*max_y))
						max_y = sqrt(cordY*cordY);
				}
			}

			hip_result << "max_y" << max_y << std::endl;

			int f = 1, k = 1;  //hip





			//get landmark
			SId nid_content;
			double totallast = 0;







			//get landmark
			nid_content;
			if (meta_ent.hasLandmark("flexion_axis_hip_a"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_a").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
			}
			Coord coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_a(coord[0], coord[1], coord[2]);


			//get landmark
			if (meta_ent.hasLandmark("flexion_axis_hip_b"))
			{
				VId idgroupe = meta_ent.landmark("flexion_axis_hip_b").get_groupNode();
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_content.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());

			}
			coord = fem.get<Node>(*nid_content.begin())->get();
			vectors flexion_axis_hip_b(coord[0], coord[1], coord[2]);














			// tempselector collection of nodeids

			std::vector<Node> lbase, rbase;
			int o = 0;



			vector<Contour*> base;
			vector<NodePtr> rigid;
			vector<NodePtr> rigidnode;
			vector<Contour*> rigidc;



			rigidc.insert(rigidc.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			rigidc.insert(rigidc.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());//
			rigidc.insert(rigidc.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			rigidc.insert(rigidc.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			rigidc.insert(rigidc.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			rigidc.insert(rigidc.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());

			for (int i = 0; i < rigidc.size(); i++)
			{
				for (int j = 0; j < rigidc.at(i)->contour_points.size(); j++){
					{
						rigid.push_back(rigidc.at(i)->contour_points.at(j));
					}
				}
			}
			//			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Left_Ankle_to_Calf.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Thigh.begin() + 1, meta_ent.m_hbm_contours.Left_Thigh.end());
			//			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Foot.begin(), meta_ent.m_hbm_contours.Left_Foot.end());//
			//			base.insert(base.end(), meta_ent.m_hbm_contours.Left_Knee_lower.begin(), meta_ent.m_hbm_contours.Left_Knee_lower.end());
			//			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Knee_lower.begin(), meta_ent.m_hbm_contours.Right_Knee_lower.end());
			//			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.begin(), meta_ent.m_hbm_contours.Right_Ankle_to_Calf.end());
			//			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Foot.begin(), meta_ent.m_hbm_contours.Right_Foot.end());
			base.insert(base.end(), meta_ent.m_hbm_contours.Right_Thigh.begin() + 1, meta_ent.m_hbm_contours.Right_Thigh.end());


			hip_result << "base size" << base.size() << std::endl;
			// lselector and rselector devision
			for (int i = 0; i < base.size(); i++)
			{
				for (int j = 0; j < base.at(i)->contour_points.size(); j++){
					if (base.at(i)->contour_points.at(j)->getCoordY() < 0){
						lselector.push_back(base.at(i)->contour_points.at(j));
					}
					else{
						rselector.push_back(base.at(i)->contour_points.at(j));
					}
				}
			}
			hip_result << "lselector size" << lselector.size() << std::endl;
			hip_result << "rselector size" << rselector.size() << std::endl;


			std::vector<NodePtr> hipn;
			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
				for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++){
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordX();
					//					meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ() = -meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j)->getCoordZ();

					hipn.push_back(meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j));


				}
			}
			//			for (int j = 0; j < meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.size(); j++){
			//				hipn.push_back(meta_ent.m_hbm_contours.Left_Thigh.at(0)->contour_points.at(j));

			//			}
			//			for (int j = 0; j < meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.size(); j++){
			//				hipn.push_back(meta_ent.m_hbm_contours.Right_Thigh.at(0)->contour_points.at(j));

			//			}
			for (int j = 0; j<rigid.size(); j++)
			{
				initial_hip.push_back(*rigid.at(j));
				//						contour_after_hip << std::endl << setw(8) << num++ << setw(16) << hipn.at(j)->getCoordX() << setw(16) << hipn.at(j)->getCoordY() << setw(16) << hipn.at(j)->getCoordZ();
			}

			for (int i = 0; i < hipn.size(); i++){
				initial_hip.push_back(*hipn.at(i));
			}
			for (int i = 0; i < lselector.size(); i++){
				initial_hip.push_back(*lselector.at(i));
			}
			for (int i = 0; i < rselector.size(); i++){
				initial_hip.push_back(*rselector.at(i));
			}

			hip_result << "hipn size" << hipn.size() << std::endl;


			std::vector<Node> pleft, pright;



			std::vector<NodePtr>lselector_org, rselectro_org;

			for (auto it = tempselector.begin(); it != tempselector.end(); it++)
			{
				if (fem1.get<Node>(*it)->getCoordY()<0)
					lselector_org.push_back(fem1.get<Node>(*it));
				else
					rselectro_org.push_back(fem1.get<Node>(*it));
			}
			//////////////////////////////////////////////   added ////////////////////////////////////////
			for (iter = sidnodes.begin(); iter != sidnodes.end(); iter++)
			{
				NodePtr a(new Node);
				a = fem1.get<Node>(*iter);
				int leftcount = 0;
				int rightcount = 0;
				for (int m = 0; m<rselectro_org.size(); m++)
				{
					if (rightcount<3)
					{

						if (rselectro_org[m]->getId() == a->getId())
						{
							rightcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pright.push_back(*newnode);
							newnode = NULL;
						}
					}
				}
				for (int m = 0; m<lselector_org.size(); m++)
				{
					if (leftcount<3)
					{

						if (lselector_org[m]->getId() == a->getId())
						{
							leftcount++;
							NodePtr newnode(new Node);
							Id id = newnode->getId(); //piper id attributed to the new node
							newnode->setCoord(a->getCoordX(), a->getCoordY(), a->getCoordZ());
							pleft.push_back(*newnode);
							newnode = NULL;
						}
					}
				}

			}


			hip_result << "pleft size" << pleft.size() << std::endl;
			hip_result << "pright size" << pright.size() << std::endl;

			//////////////////////////////////////////////   added ////////////////////////////////////////







			std::vector<double> maprd, mapld;

			for (auto it = lselector.begin(); it != lselector.end(); it++)
			{
				mapld.push_back(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())));
}

			for (auto it = rselector.begin(); it != rselector.end(); it++)
			{
				maprd.push_back(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())));
            }



			hip_result << "mapld size" << mapld.size() << std::endl;
			hip_result << "maprd size" << maprd.size() << std::endl;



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

			hip_result << "rmin" << rmin << std::endl;
			hip_result << "rmax" << rmax << std::endl;
			hip_result << "lmin" << lmin << std::endl;
			hip_result << "lmax" << lmax << std::endl;


			float final;
			double theta;
			set<Id> sidnodes2 = sidnodes;


			double plane_disl = 0;
			double plane_disr = 0;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disr = max(fabs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disr = max(abs((vectors(*it).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())), plane_disr);
			}
			}
			*/
			hip_result << "plane_disr" << plane_disr << std::endl;

			for (int i = 0; i < hipn.size(); i++){
				NodePtr it(new Node);
				it = hipn.at(i);
				plane_disl = max(fabs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}

			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr it = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			plane_disl = max(abs((vectors(*it).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())), plane_disl);
			}
			}

			*/
			hip_result << "plane_disl" << plane_disl << std::endl;

			std::vector<NodePtr> tempnodes3, tempnodes4;
			//tempnode3 for left leg
			//tempnode4 for right leg

			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.026*plane_disl)
				{
					tempnodes3.push_back(m);
				}
			}


			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pleft[0]))).dot(((vectors(&pleft[1]).operator-(&pleft[0])).cross(vectors(&pleft[2]).operator-(&pleft[0]))).unit())) < 0.1*plane_disl)
			{
			tempnodes3.push_back(m);
			}
			}
			}
			*/


			hip_result << "tempnodes3 size" << tempnodes3.size() << std::endl;



			for (int i = 0; i < hipn.size(); i++){
				NodePtr m(new Node);
				m = hipn.at(i);
				if (fabs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.026*plane_disr)
				{
					tempnodes4.push_back(m);
				}
			}



			/*			for (int i = 0; i < meta_ent.m_hbm_contours.Hip.size(); i++)
			{
			for (int j = 0; j < meta_ent.m_hbm_contours.Hip.at(i)->contour_points.size(); j++)
			{
			NodePtr m = meta_ent.m_hbm_contours.Hip.at(i)->contour_points.at(j);
			if (abs((vectors(*m).operator-(vectors(&pright[0]))).dot(((vectors(&pright[1]).operator-(&pright[0])).cross(vectors(&pright[2]).operator-(&pright[0]))).unit())) < 0.1*plane_disr)
			{
			tempnodes4.push_back(m);
			}
			}
			}
			*/
			hip_result << "tempnodes4 size" << tempnodes4.size() << std::endl;
			hip_result << "hey size is " << lselector.size() << std::endl;

			for (int i = 0; i<lselector.size(); i++)
			{
				double xcord, ycord, zcord;
				double dis = 1000000000;
				for (int tmp3 = 0; tmp3 < tempnodes3.size(); tmp3++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes3.at(tmp3)->getCoordX();
					vy = tempnodes3.at(tmp3)->getCoordY();
					vz = tempnodes3.at(tmp3)->getCoordZ();
					vx1 = lselector.at(i)->getCoordX();
					vy1 = lselector.at(i)->getCoordY();
					vz1 = lselector.at(i)->getCoordZ();
					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis){
						dis = vectors(tempnodes3.at(tmp3)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes3.at(tmp3)->getCoordX();
						ycord = tempnodes3.at(tmp3)->getCoordY();
						zcord = tempnodes3.at(tmp3)->getCoordZ();
					}
				}


				ycord = 0;
				ratio = .00625;


				theta = 500;
				final = 0;
				if (!mapld[i])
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


					lselector[i] = repo.perform_rotation(lselector[i], angle*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle * 3 / 5)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b.operator+(twentyfive), flexion_axis_hip_b);
					lselector[i] = repo.perform_rotation(lselector[i], -angle*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//lselector[i] = repo.perform_rotation(lselector[i], (angle / 3)*(1 - (mapld[i] - lmin) / ((lmax / 6) - lmin))*final*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y)*(1 + lselector[i]->getCoordY() / max_y), vectors(25.86021, -87.9648, -23.32712), vectors(25.8602, 87.9648, -23.32712));//parallelization
				}
				else
				{
					lselector[i] = repo.perform_rotation(lselector[i], angle + 23, flexion_axis_hip_a, flexion_axis_hip_b);
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					lselector[i] = repo.perform_rotation(lselector[i], (temp_angle * 3 / 5)*final*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y))*(1 - fabs(lselector[i]->getCoordY() / max_y)), flexion_axis_hip_b.operator+(twentyfive), flexion_axis_hip_b);
					lselector[i] = repo.perform_rotation(lselector[i], -angle - 23, flexion_axis_hip_a, flexion_axis_hip_b);

				}
			}// replaced 185 by max_y
			hip_result << "rselector" << std::endl;


			for (int i = 0; i<rselector.size(); i++)
			{

				double dis = 1000000000000000;
				double xcord, ycord, zcord;
				for (int tmp4 = 0; tmp4 < tempnodes4.size(); tmp4++)
				{
					double vx, vy, vz, vx1, vy1, vz1;
					vx = tempnodes4.at(tmp4)->getCoordX();
					vy = tempnodes4.at(tmp4)->getCoordY();
					vz = tempnodes4.at(tmp4)->getCoordZ();
					vx1 = rselector[i]->getCoordX();
					vy1 = rselector[i]->getCoordY();
					vz1 = rselector[i]->getCoordZ();

					if (vectors(vx, vy, vz).operator-(vectors(vx1, vy1, vz1)).mod() < dis)
					{
						dis = vectors(tempnodes4.at(tmp4)).operator-(vectors(vx1, vy1, vz1)).mod();
						xcord = tempnodes4.at(tmp4)->getCoordX();
						ycord = tempnodes4.at(tmp4)->getCoordY();
						zcord = tempnodes4.at(tmp4)->getCoordZ();
					}

				}
				ycord = 0;
				ratio = 0;


				theta = 500;
				////////////  adding more //////////////
				final = 0;
				if (!maprd[i])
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



					rselector[i] = repo.perform_rotation(rselector[i], (angle)*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid

					rselector[i] = repo.perform_rotation(rselector[i], (temp_angle * 2 / 5)*final*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y)), flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));

					rselector[i] = repo.perform_rotation(rselector[i], -1 * (angle)*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//selector[i]=processor.perform_rotation(selector[i],(angle*2/5)*final*(1-selector[i].y/185)*(1-selector[i].y/185)*(1-selector[i].y/185), vectors(25.86021,-87.9648,-23.32712),vectors(205.86021,-87.9648,-23.32712));
					//rselector[i] = repo.perform_rotation(rselector[i], (angle / 3)*(1 - (maprd[i] - rmin) / ((rmax / 6) - rmin))*final*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / max_y)*(1 - rselector[i]->getCoordY() / 185), vectors(25.8602, 87.9648, -23.32712), vectors(25.86021, -87.9648, -23.32712));//parallelization
				}
				else
				{
					rselector[i] = repo.perform_rotation(rselector[i], angle + 23, flexion_axis_hip_a, flexion_axis_hip_b);
					rselector[i] = repo.perform_rotation(rselector[i], (temp_angle * 2 / 5)*final*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y))*(1 - fabs(rselector[i]->getCoordY() / max_y)), flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));
					rselector[i] = repo.perform_rotation(rselector[i], -angle - 23, flexion_axis_hip_a, flexion_axis_hip_b);
				}

			}// replaced 185 by max_y 
			// hip rotation
			double max_angle_l = -1e9;
			double max_angle_r = -1e9;


			for (int i = 0; i < hipn.size(); i++){

				//		ratio=0.000625;
				/////////////// Adding more ///////////////
				theta = 500;
				final = 0;
				ratio = 0.000625;
				while (ratio<1){
					mid = repo.tpointOnCubicBezier(vec_spline_new, ratio, f);
					diff_mid = repo.diff_PointOnCubicBezier(vec_spline_new, ratio, k);
					float temp = -atan((hipn.at(i)->getCoordZ() - mid->getCoordZ()) / (hipn.at(i)->getCoordX() - mid->getCoordX())) + atan(diff_mid->getCoordZ() / diff_mid->getCoordX());
					if ((temp - 1.5708)*(temp - 1.5708)<(theta - 1.5708)*(theta - 1.5708)){
						theta = temp;
						final = ratio;
					}

					ratio = ratio + 0.000625;
				}


				/////// Done ///////////////


				std::cout << i << std::endl;
				NodePtr a(new Node);

				a = hipn.at(i);

				if (hipn.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, (angle)*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, (temp_angle * 2 / 5)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)), flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));
					a = repo.perform_rotation(a, -(angle)*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid

					max_angle_l = max(max_angle_l, (temp_angle * 2 / 5)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)));
					//a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallelization

				}
				else{
					a = repo.perform_rotation(a, (angle)*final + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, (temp_angle)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)), flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					a = repo.perform_rotation(a, (temp_angle * 3 / 5)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)), flexion_axis_hip_b.operator+(twentyfive), flexion_axis_hip_b);
					a = repo.perform_rotation(a, -(angle)*final - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid

					max_angle_r = max(max_angle_r, (temp_angle)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)) - (temp_angle * 3 / 5)*final*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y))*(1 - fabs(a->getCoordY() / max_y)));
					//a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);//parallilization
				}


				f++;
				k++;


			}

			for (int i = 0; i < rigid.size(); i++)
			{
				NodePtr a(new Node);
				a = rigid.at(i);

				if (rigid.at(i)->getCoordY()>0){
					a = repo.perform_rotation(a, angle + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, max_angle_l, flexion_axis_hip_a, flexion_axis_hip_a.operator+(twentyfive));
					a = repo.perform_rotation(a, -angle - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//a = repo.perform_rotation(a, (angle / 3)*final*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y)*(1 - a->getCoordY() / max_y), flexion_axis_hip_a, flexion_axis_hip_b);//parallelization

				}
				else{
					a = repo.perform_rotation(a, angle + 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					a = repo.perform_rotation(a, max_angle_r, flexion_axis_hip_b, flexion_axis_hip_b.operator+(twentyfive));
					a = repo.perform_rotation(a, -angle - 23, flexion_axis_hip_a, flexion_axis_hip_b);//rigid
					//a = repo.perform_rotation(a, (angle / 3)*final*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y)*(1 + a->getCoordY() / max_y), flexion_axis_hip_b, flexion_axis_hip_a);//parallilization
				}

			}

			hip_result << hipn.size() << std::endl;


			std::vector<Node> final_hip;


			int num = 0;

			std::ofstream contour_after_hip("contour_after_hip.k");
			hip_result << rigid.size() << std::endl;
			contour_after_hip << "*NODE";
			for (int j = 0; j<rigid.size(); j++)
			{
				final_hip.push_back(*rigid.at(j));
				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << rigid.at(j)->getCoordX() << setw(16) << rigid.at(j)->getCoordY() << setw(16) << rigid.at(j)->getCoordZ();
			}
			hip_result << hipn.size() << std::endl;
			for (int j = 0; j<hipn.size(); j++)
			{
				final_hip.push_back(*hipn.at(j));
				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << hipn.at(j)->getCoordX() << setw(16) << hipn.at(j)->getCoordY() << setw(16) << hipn.at(j)->getCoordZ();
			}
			hip_result << lselector.size() << std::endl;
			for (int j = 0; j<lselector.size(); j++)
			{
				final_hip.push_back(*lselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << lselector.at(j)->getCoordX() << setw(16) << lselector.at(j)->getCoordY() << setw(16) << lselector.at(j)->getCoordZ();
			}
			hip_result << rselector.size() << std::endl;
			for (int j = 0; j<rselector.size(); j++)
			{
				final_hip.push_back(*rselector.at(j));

				contour_after_hip << std::endl << setw(8) << num++ << setw(16) << rselector.at(j)->getCoordX() << setw(16) << rselector.at(j)->getCoordY() << setw(16) << rselector.at(j)->getCoordZ();
			}
			contour_after_hip << std::endl << "*END";

			repo.write_delaunay_input_file_hip("hip_initial_contours.k", true, initial_hip);
			repo.write_delaunay_input_file_hip("hip_final_contours.k", true, final_hip);


		}

		bool MainRepositioning::is_file_exist(const char *fileName)
		{
			std::ifstream infile(fileName);
			return infile.good();
		}


    }
}
