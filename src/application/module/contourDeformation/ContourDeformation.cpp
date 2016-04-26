#include "ContourDeformation.h"
#include "lib/hbm/vtkSelectionTools.h"

using namespace piper::contourdeformation;
namespace piper {
	namespace contourdeformation {

#pragma region Display
		ContourDeformation::ContourDeformation() : display("contourDeformationDisplay"){

        }

		ContourDeformation::~ContourDeformation() { }

		VtkDisplay* ContourDeformation::getDisplay()
		{
			return &display;
		}

		void ContourDeformation::displayModel(){
			display.loadContextData();
            rw = display.GetRenderWindow();
			renderer = rw->GetRenderers()->GetFirstRenderer();
			display.Refresh();
        }
#pragma endregion

#pragma region UICalls

		void ContourDeformation::ui_deformContours(){
			cout << "ui_deformContours called\n";
			deformContours();
			refreshDisplay();
			DisplaySkeleton();

			if (!Context::instance().project().model().empty()) {
				m_meta.cont_det.contour_map = contour_map;
				m_meta.m_hbm_contours.sort_all();

				//Draw All Contours		
				m_meta.m_hbm_contours.sort_all();
				for (int body_region = 0; body_region < maxBodyRegions; body_region++){
					int i = 0;
					std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
					std::vector<vtkSmartPointer<vtkActor>> contourSet;
					for (std::vector<piper::hbm::Contour*>::iterator it = bodyRegion.begin(); it != bodyRegion.end(); ++it){
						int j = 0;
						int contouroriginstr = bodyRegion.at(i)->contid;
						if (bodyRegion.at(i)->contour_points.size()){

							// Create a vtkPoints object and store the points in it
							vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();

							for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(i)->contour_points.begin(); itt != bodyRegion.at(i)->contour_points.end(); ++itt){
								double pt[3] = { bodyRegion.at(i)->contour_points.at(j)->getCoordX(), bodyRegion.at(i)->contour_points.at(j)->getCoordY(), bodyRegion.at(i)->contour_points.at(j)->getCoordZ() };
								points->InsertNextPoint(pt);
								j++;
							}

							//Join Last Point to First to close the Contour
							double pt[3] = { bodyRegion.at(i)->contour_points.at(0)->getCoordX(), bodyRegion.at(i)->contour_points.at(0)->getCoordY(), bodyRegion.at(i)->contour_points.at(0)->getCoordZ() };
							points->InsertNextPoint(pt);

							vtkSmartPointer<vtkActor> actor = draw.polyLine(rw, points);
							contourSet.push_back(actor);
						}
						i++;
					}
					rw->Render();
				}
			}
		}

		void ContourDeformation::ui_perfomDelaunnay(){
			cout << "ui_perfomDelaunnay called\n";
			performDelaunnay();	
			refreshDisplay();
			DisplaySkeleton();

			if (!Context::instance().project().model().empty()) {
				m_meta.cont_det.contour_map = contour_map;
				m_meta.m_hbm_contours.sort_all();

				//Draw All Contours		
				m_meta.m_hbm_contours.sort_all();
				for (int body_region = 0; body_region < maxBodyRegions; body_region++){
					int i = 0;
					std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
					std::vector<vtkSmartPointer<vtkActor>> contourSet;
					for (std::vector<piper::hbm::Contour*>::iterator it = bodyRegion.begin(); it != bodyRegion.end(); ++it){
						int j = 0;
						int contouroriginstr = bodyRegion.at(i)->contid;
						if (bodyRegion.at(i)->contour_points.size()){

							// Create a vtkPoints object and store the points in it
							vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();

							for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(i)->contour_points.begin(); itt != bodyRegion.at(i)->contour_points.end(); ++itt){
								double pt[3] = { bodyRegion.at(i)->contour_points.at(j)->getCoordX(), bodyRegion.at(i)->contour_points.at(j)->getCoordY(), bodyRegion.at(i)->contour_points.at(j)->getCoordZ() };
								points->InsertNextPoint(pt);
								j++;
							}

							//Join Last Point to First to close the Contour
							double pt[3] = { bodyRegion.at(i)->contour_points.at(0)->getCoordX(), bodyRegion.at(i)->contour_points.at(0)->getCoordY(), bodyRegion.at(i)->contour_points.at(0)->getCoordZ() };
							points->InsertNextPoint(pt);

							vtkSmartPointer<vtkActor> actor = draw.polyLine(rw, points);
							contourSet.push_back(actor);
						}
						i++;
					}
					rw->Render();
				}
			}
		}

		void ContourDeformation::ui_applyState(){
			applyState();
		}

		void ContourDeformation::ui_setModifiedState(int n){
			if (n == 1){
				MODIFIED_STATE = true;
			}
			else{
				MODIFIED_STATE = false;
			}
			refreshDisplay();
		}

		void ContourDeformation::ui_setReposFunc(int n){
			reposFunc = n;
		}
		void ContourDeformation::ui_setReposType(int n){
			reposType = n;
		}
		void ContourDeformation::ui_setReposSide(int n){
			reposSide = n;
		}
		void ContourDeformation::ui_setReposAngle(double n){
			reposAngle = n;
		}
		void ContourDeformation::ui_setReposMap(bool mapping){
			MAPPING_REPOSITIONING = mapping;
		}
		void ContourDeformation::ui_setPersMap(bool mapping){
			MAPPING_PERSONALIZATION = mapping;
		}

		void ContourDeformation::ui_personalize(double a1, double a2, double a3, double a4, double a5, double a6,
			double a7, double a8, double a9, double a10, double a11, double a12,
			double a13, double a14, double a15, double a16, double a17, double a18,

			double b1, double b2, double b3, double b4, double b5, double b6,
			double b7, double b8, double b9, double b10, double b11, double b12,
			double b13, double b14, double b15, double b16, double b17)
		{
			pInfo() << START << QStringLiteral("Personalization started !");

			std::vector<double> vals;

			vals.push_back(a1); vals.push_back(a2); vals.push_back(a3); vals.push_back(a4); vals.push_back(a5); vals.push_back(a6);
			vals.push_back(a7); vals.push_back(a8); vals.push_back(a9); vals.push_back(a10); vals.push_back(a11); vals.push_back(a12);
			vals.push_back(a13); vals.push_back(a14); vals.push_back(a15); vals.push_back(a16); vals.push_back(a17); vals.push_back(a18);

			vals.push_back(b1); vals.push_back(b2); vals.push_back(b3); vals.push_back(b4); vals.push_back(b5); vals.push_back(b6);
			vals.push_back(b7); vals.push_back(b8); vals.push_back(b9); vals.push_back(b10); vals.push_back(b11); vals.push_back(b12);
			vals.push_back(b13); vals.push_back(b14); vals.push_back(b15); vals.push_back(b16); vals.push_back(b17);

			personalize(vals);

			refreshDisplay();

			pInfo() << INFO << QStringLiteral("Personalization complete !") << endl;
		}

		void ContourDeformation::ui_skeletonDisplay(int visible){
			if (visible == 1){
				pInfo() << INFO << QStringLiteral("Show Skeleton") << endl;
				DisplaySkeleton();
			}
			else{

				pInfo() << INFO << QStringLiteral("Hide Skeleton") << endl;
                HideSkeleton();
			}
		}

#pragma endregion

		void ContourDeformation::openContour(std::string const& contourFile){
			QUrl m_contourFile;
			m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));

			m_meta.m_hbm_contours = main_repo.readContour(contourFile);

			if (!Context::instance().project().model().empty()) {
				m_meta.cont_det.contour_map = contour_map;
				m_meta.m_hbm_contours.sort_all();

				//Draw All Contours		
				m_meta.m_hbm_contours.sort_all();
				for (int body_region = 0; body_region < maxBodyRegions; body_region++){
					int i = 0;
					std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
					std::vector<vtkSmartPointer<vtkActor>> contourSet;
					for (std::vector<piper::hbm::Contour*>::iterator it = bodyRegion.begin(); it != bodyRegion.end(); ++it){
						int j = 0;
						int contouroriginstr = bodyRegion.at(i)->contid;
						if (bodyRegion.at(i)->contour_points.size()){

							// Create a vtkPoints object and store the points in it
							vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();

							for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(i)->contour_points.begin(); itt != bodyRegion.at(i)->contour_points.end(); ++itt){
								double pt[3] = { bodyRegion.at(i)->contour_points.at(j)->getCoordX(), bodyRegion.at(i)->contour_points.at(j)->getCoordY(), bodyRegion.at(i)->contour_points.at(j)->getCoordZ() };
								points->InsertNextPoint(pt);
								j++;
							}

							//Join Last Point to First to close the Contour
							double pt[3] = { bodyRegion.at(i)->contour_points.at(0)->getCoordX(), bodyRegion.at(i)->contour_points.at(0)->getCoordY(), bodyRegion.at(i)->contour_points.at(0)->getCoordZ() };
							points->InsertNextPoint(pt);

							vtkSmartPointer<vtkActor> actor = draw.polyLine(rw, points);
							contourSet.push_back(actor);
						}
						i++;
					}
					rw->Render();
				}
			}
		}

		/// <summary>
		/// Switch case to access a specific Contour Body Region vector from a given integer
		/// </summary>
		std::vector<piper::hbm::Contour*> ContourDeformation::getBodyRegion(piper::hbm::Metadata& m_meta, int body_region){
			if (!Context::instance().project().model().empty()) {
				std::vector<piper::hbm::Contour*> bodyRegion;
				switch (body_region){
				case 0:		bodyRegion = m_meta.m_hbm_contours.Right_Foot;	break;
				case 1:		bodyRegion = m_meta.m_hbm_contours.Left_Foot;	break;
				case 2:		bodyRegion = m_meta.m_hbm_contours.Right_Ankle_to_Calf;	break;
				case 3:		bodyRegion = m_meta.m_hbm_contours.Left_Ankle_to_Calf;	break;
				case 4:		bodyRegion = m_meta.m_hbm_contours.Right_Knee_lower;	break;
				case 5:		bodyRegion = m_meta.m_hbm_contours.Left_Knee_lower;	break;
				case 6:		bodyRegion = m_meta.m_hbm_contours.Right_Knee_upper;	break;
				case 7:		bodyRegion = m_meta.m_hbm_contours.Left_Knee_upper;	break;
				case 8:		bodyRegion = m_meta.m_hbm_contours.Right_Thigh;	break;
				case 9:		bodyRegion = m_meta.m_hbm_contours.Left_Thigh;	break;
				case 10:	bodyRegion = m_meta.m_hbm_contours.Hip;	break;
				case 11:	bodyRegion = m_meta.m_hbm_contours.Abdomen;	break;
				case 12:	bodyRegion = m_meta.m_hbm_contours.Thorax;	break;
				case 13:	bodyRegion = m_meta.m_hbm_contours.Neck;	break;
				case 14:	bodyRegion = m_meta.m_hbm_contours.Head;	break;
				case 15:	bodyRegion = m_meta.m_hbm_contours.Right_Palm;	break;
				case 16:	bodyRegion = m_meta.m_hbm_contours.Left_Palm;	break;
				case 17:	bodyRegion = m_meta.m_hbm_contours.Right_Forearm;	break;
				case 18:	bodyRegion = m_meta.m_hbm_contours.Left_Forearm;	break;
				case 19:	bodyRegion = m_meta.m_hbm_contours.Right_Elbow_lower;	break;
				case 20:	bodyRegion = m_meta.m_hbm_contours.Left_Elbow_lower;	break;
				case 21:	bodyRegion = m_meta.m_hbm_contours.Right_Elbow_upper;	break;
				case 22:	bodyRegion = m_meta.m_hbm_contours.Left_Elbow_upper;	break;
				case 23:	bodyRegion = m_meta.m_hbm_contours.Right_Biceps;	break;
				case 24:	bodyRegion = m_meta.m_hbm_contours.Left_Biceps;	break;
				case 25:	bodyRegion = m_meta.m_hbm_contours.Right_biceps_to_shoulder;	break;
				case 26:	bodyRegion = m_meta.m_hbm_contours.Left_biceps_to_shoulder;	break;
				case 27:	bodyRegion = m_meta.m_hbm_contours.Hip_right;	break;
				case 28:	bodyRegion = m_meta.m_hbm_contours.Hip_left;	break;
				case 29:	bodyRegion = m_meta.m_hbm_contours.Keypoints;	break;
				case 30:	bodyRegion = m_meta.m_hbm_contours.Right_Abdomen;	break;
				case 31:	bodyRegion = m_meta.m_hbm_contours.Left_Abdomen;	break;
				case 32:	bodyRegion = m_meta.m_hbm_contours.Right_Thorax;	break;
				case 33:	bodyRegion = m_meta.m_hbm_contours.Left_Thorax;	break;
				}
				return bodyRegion;
			}
		}

		void ContourDeformation::saveContour(std::string const& contourFile){}

		void ContourDeformation::readContourFile(string const& contourFile){
			QUrl m_contourFile; ///< current contour file
			pInfo() << START << "Open contour: " << m_contourFile.path();
			m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));
			Metadata& m_meta = Context::instance().project().model().metadata();

			m_meta.m_hbm_contours = main_repo.readContour(contourFile);

			pInfo() << QStringLiteral("Checking contour...read from contours lib") << endl;
			if (!Context::instance().project().model().empty()) {
				m_meta.cont_det.contour_map = contour_map;
				m_meta.m_hbm_contours.sort_all();
				pInfo() << DONE;
				pInfo() << INFO << QStringLiteral("Contour reading complete !") << endl;
			}
		}

		void ContourDeformation::refreshDisplay(){
			display.loadContextData();
			display.Refresh();
		}

		void ContourDeformation::deformContours(){
			double flexion_angle = reposAngle;

			switch (reposFunc){
			case 1:{
				switch (reposSide){
				case 0:{
					cout << "Starting Left Knee Repositioning\n";

					//Knee Left
					m_meta.setids.clear();

					if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("full_left_leg_flesh") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a") && m_meta.hasLandmark("femur_anatomical_axis_b")){
						pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle;
#ifdef TIMING_ANALYSIS
						high_resolution_clock::time_point t1 = high_resolution_clock::now();
#endif

						main_repo.Left_Leg_Repositioning(flexion_angle, fem1, m_meta);
#ifdef TIMING_ANALYSIS
						high_resolution_clock::time_point t2 = high_resolution_clock::now();
						auto duration = duration_cast<microseconds>(t2 - t1).count();
						std::cout << "Left_Leg_Repositioning Duration:  " << duration << std::endl;
#endif



#ifdef TIMING_ANALYSIS
						t1 = high_resolution_clock::now();
#endif

						main_repo.Delaunay_Left_Leg_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);
#ifdef TIMING_ANALYSIS
						t2 = high_resolution_clock::now();
						duration = duration_cast<microseconds>(t2 - t1).count();
						std::cout << "Delaunay_Left_Leg_Repositioning Duration:  " << duration << std::endl;

#endif



						//					act.OnFlexionLeftLegKnee(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
						//					act.OnFlexionLeftLegKneeFoot(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


						//			m_meta.setids = sidnode;
//						m_meta.m_hbm_contours.clear();
						contour_poly.clear();
						contour_plane_new.clear();

						//			pInfo() << timeEndPeriod ;
						pInfo() << "Left Knee Repositioning ends for angle " << flexion_angle;

					}
					else{
						pCritical() << "Missing metadata name for Left Knee Repositioning";
					}
					break;
				}
				case 1:{
					cout << "Starting Right Knee Repositioning\n";
					//Knee Right
					m_meta.setids.clear();
					if (m_meta.hasLandmark("three_yo_knee")){
						std::cout << "hey";
						if (m_meta.hasLandmark("femur_flexion_axis_a_right") && m_meta.hasLandmark("femur_flexion_axis_b_right") && m_meta.hasLandmark("femur_twist_axis_a_right") && m_meta.hasLandmark("femur_twist_axis_b_right") && m_meta.hasLandmark("three_yo_knee") && m_meta.hasLandmark("calf_contours_twist_axis_a_right") && m_meta.hasLandmark("calf_contours_twist_axis_b_right") && m_meta.hasLandmark("femur_anatomical_axis_a_right") && m_meta.hasLandmark("femur_anatomical_axis_b_right")){
							pInfo() << "Right Knee Repositioning starts for angle " << flexion_angle;
							//			pInfo() << time ;


							SId nid_content_right_leg;
							if (m_meta.hasLandmark("three_yo_knee"))
							{
								VId idgroupe = m_meta.landmark("three_yo_knee").get_groupNode();
								//meta_ent.landmark("femur_flexion_axis_a").groupNode;
								for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
									nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
							}


							main_repo.Right_Leg_Repositioning_child(flexion_angle, fem, m_meta, &m_meta.m_hbm_contours);
							main_repo.Delaunay_Right_Leg_Repositioning_child(flexion_angle, &nid_content_right_leg, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);
							//					act.OnFlexionLeftLegKneeR(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
							//					act.OnFlexionLeftLegKneeFootR(flexion_angle, &nid_content_right_leg, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);
							m_meta.setids = nid_content_right_leg;

							//			m_meta.setids = sidnode;
							m_meta.m_hbm_contours.clear();
							contour_poly.clear();
							contour_plane_new.clear();

							//			pInfo() << timeEndPeriod ;
							pInfo() << "Right Knee Repositioning ends for angle " << flexion_angle;

						}
						else{
							pCritical() << "Missing metadata name for Child's Right Knee Repositioning";
						}
					}
					else{
						if (m_meta.hasLandmark("femur_flexion_axis_a_right") && m_meta.hasLandmark("femur_flexion_axis_b_right") && m_meta.hasLandmark("femur_twist_axis_a_right") && m_meta.hasLandmark("femur_twist_axis_b_right") && m_meta.hasGenericmetadata("right_flesh_leg") && m_meta.hasLandmark("calf_contours_twist_axis_a_right") && m_meta.hasLandmark("calf_contours_twist_axis_b_right") && m_meta.hasLandmark("femur_anatomical_axis_a_right") && m_meta.hasLandmark("femur_anatomical_axis_b_right")){
							pInfo() << "Right Knee Repositioning starts for angle " << flexion_angle << endl;
							//			pInfo() << time ;


							SId nid_content_right_leg;
							if (m_meta.hasGenericmetadata("right_flesh_leg"))
							{
								VId idgroupe = m_meta.genericmetadata("right_flesh_leg").get_groupNode();
								//meta_ent.landmark("femur_flexion_axis_a").groupNode;
								for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
									nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
							}


							/*						SId nid_content_right_leg;
							if (m_meta.hasLandmark("right_flesh_leg"))
							{
							VId idgroupe = m_meta.landmark("right_flesh_leg").get_groupNode();
							//meta_ent.landmark("femur_flexion_axis_a").groupNode;
							for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
							nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
							}
							*/
							main_repo.Right_Leg_Repositioning(flexion_angle, fem, m_meta, &m_meta.m_hbm_contours);
							main_repo.Delaunay_Right_Leg_Repositioning(&nid_content_right_leg, fem1, m_meta, MAPPING_REPOSITIONING);
							//					act.OnFlexionLeftLegKneeR(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
							//					act.OnFlexionLeftLegKneeFootR(flexion_angle, &nid_content_right_leg, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);

							m_meta.setids = nid_content_right_leg;

							//			m_meta.setids = sidnode;
//							m_meta.m_hbm_contours.clear();
							contour_poly.clear();
							contour_plane_new.clear();

							//			pInfo() << timeEndPeriod ;
							pInfo() << "Right Knee Repositioning ends for angle " << flexion_angle;

						}
						else{
							pCritical() << "Missing metadata name for Right Knee Repositioning";
						}
					}
					break;
				}
				}
				break;
			}
			case 2:{
				//Hip
				if (m_meta.hasEntity("hip_part_set") && m_meta.hasEntity("lower_full_leg_hip") && m_meta.hasLandmark("flexion_axis_hip_a") && m_meta.hasLandmark("flexion_axis_hip_b")){

					pInfo() << "Left Hip Repositioning starts for angle " << flexion_angle;
					//			pInfo() << timeBeginPeriod ;

					float angle = flexion_angle;
					// hip_part_set
					Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");
					std::set<Id> sidnodes; //stores node ids in a set
					sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
					Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");
					//  lower_full_leg_hip
					std::set<Id> tempselector;
					tempselector = repo.getnodesbypart(entity2, tempselector, fem);
					std::set<Id> hip_test;
					hip_test.insert(tempselector.begin(), tempselector.end());
					hip_test.insert(sidnodes.begin(), sidnodes.end());
					/* backup_concept*/
					std::vector<Node*> hip_node_set;
					for (auto it = hip_test.begin(); it != hip_test.end(); it++)
					{
						hip_node_set.push_back(fem1.get<Node>(*it));
						double cordiZ = fem.get<Node>(*it)->getCoordZ();
						double cordiX = fem.get<Node>(*it)->getCoordX();
						double cordiY = fem.get<Node>(*it)->getCoordY();
						ModCoord modcord(cordiX, cordiY, cordiZ, *it);
						m_meta.map_mod_coord[*it] = modcord;
					}
					/*backup_concept*/




					//			main_repo.DelaunayHipRepositioning(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_PERSONALIZATION);


					//@a			main_repo.Left_Hip_Repositioning(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);



					//@b			main_repo.HipContourRepos(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);


					//			main_repo.ReposContourHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);

					main_repo.ReposContourHip2(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);

					main_repo.DelaunayPersonalizationHip(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


					//			act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
					//			m_meta.setids = hip_test;
					//			pInfo() << timeEndPeriod ;
					m_meta.setids = hip_test;
					m_meta.m_hbm_contours.clear();
					contour_poly.clear();
					contour_plane_new.clear();

					pInfo() << "Left Hip Repositioning ends for angle " << flexion_angle;

				}
				else{
					pCritical() << "missing mertadata name";
				}
				break;

			}
			case 3:{
				//Upper

				//@		if (m_meta.hasGenericmetadata("Right_KneeFlesh")){

				//@			main_repo.curve_fitting_2(fem1, m_meta);

				//@			main_repo.convxhull_detection(fem1, m_meta);


				//@		}

				parser.parseHbmSkeleton(fem1, m_meta);

//@				parser.WriteContourXml("hel",m_meta);

/*@				if (m_meta.hasEntity("Pelvic_skeleton")){
					SId nidcontent;
					nidcontent = c_interface.getEntityNodeids(fem1, m_meta, "Pelvic_skeleton");
					std::cout << nidcontent.size();
				}
				else{
					pCritical() << "missing Right_KneeFlesh metadata name";
				}

				@*/
				///		parser.WriteContourXml();
				break;
			}
			case 4:{
				//Elbow
				//		main_repo.tetgenerationop();
				//@@		main_repo.CubicBezier(fem1,m_meta);
				pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle << endl;
				//@@	std::vector<hbm::Node*> input_spline_points;
				//@@	main_repo.generic_repos_hinge_joint(flexion_angle, fem1, m_meta, input_spline_points);

				//@		main_repo.shortest_distance_of_point_from_spline(m_meta);
				//@@@		main_repo.shortest_distance_of_line_from_spline(m_meta);
				//@@@		main_repo.shortest_distance_of_point_from_spline_independent(m_meta);

				/***************HingJointContourPreprocessing***************/

				std::ofstream modelWidget("Model_widget.txt");
				std::vector<hbm::Contour*> A;
				std::vector<hbm::Contour*> B;
				std::vector<hbm::Contour*> J1;
				std::vector<hbm::Contour*> J2;

				//For Knee
				for (int i = 0; i < m_meta.m_hbm_contours.Left_Thigh.size(); i++){
					A.push_back(m_meta.m_hbm_contours.Left_Thigh.at(i));
				}

				for (int i = 0; i < m_meta.m_hbm_contours.Left_Ankle_to_Calf.size(); i++){
					B.push_back(m_meta.m_hbm_contours.Left_Ankle_to_Calf.at(i));
				}

				for (int i = 0; i < m_meta.m_hbm_contours.Left_Foot.size(); i++){
					B.push_back(m_meta.m_hbm_contours.Left_Foot.at(i));
				}
				for (int i = 0; i < 2; i++){
					J1.push_back(m_meta.m_hbm_contours.Left_Knee_lower.at(i));
				}
				for (int i = 2; i < 5; i++){
					J2.push_back(m_meta.m_hbm_contours.Left_Knee_lower.at(i));
				}

				/* for foot */
				/*	int size_right_ankle = m_meta.m_hbm_contours.Right_Ankle_to_Calf.size();		/// Size of Left Foot Contours
				for (int j = size_right_ankle - 4; j < size_right_ankle; j++){
				A.push_back(m_meta.m_hbm_contours.Right_Ankle_to_Calf.at(j));
				}
				A.push_back(m_meta.m_hbm_contours.Right_Foot.at(14));
				for (int j = 0; j < 8; j++){
				B.push_back(m_meta.m_hbm_contours.Right_Foot.at(j));
				}
				for (int j = 12; j < 14; j++){
				J1.push_back(m_meta.m_hbm_contours.Right_Foot.at(j));
				}
				for (int j = 8; j < 12; j++){
				J2.push_back(m_meta.m_hbm_contours.Right_Foot.at(j));
				}
				*/
				modelWidget << "A size" << A.size() << std::endl;
				modelWidget << "B size" << B.size() << std::endl;
				modelWidget << "J1 size" << J1.size() << std::endl;
				modelWidget << "J2 size" << J2.size() << std::endl;

				main_repo.preProcessHingJointContours(A, B, J1, J2, m_meta);
				/* for knee */

				double initial_angle = 58.68;

				/* for foot */
				///	double initial_angle = 0;

				flexion_angle = main_repo.HingJointAnglePreprocessing(flexion_angle, initial_angle);
				modelWidget << "flexion angle" << flexion_angle << std::endl;

				Eigen::MatrixXd splineMat(4, 3);

				/* for knee */

				splineMat << 434.65955 - 457.04715 / 4, -109.00997 + 30.77372 / 4, -57.960609 + 56.682649 / 4
					, 451.62830 + 206.63 / 6, -136.33018 + 15.3426 / 6, -22.662910 + 235.45 / 6
					, 457.04715 / 1.5, -30.77372 / 1.5, -56.682649 / 1.5
					, +206.63 / 1.2, +15.3426 / 1.2, 235.45 / 1.2;

				/* for foot */
				/*
				splineMat << 662.826, 114.76, 206.35
				, 793.4, 130.5, 211.5
				, 69.152, 7.022, 71.89
				, 102.89, 35.8967, -87.8919;
				*/
				/* for knee */

				std::string axis_name_a = "femur_flexion_axis_a";
				std::string axis_name_b = "femur_flexion_axis_b";

				/* for knee */
				/* for foot*/

				//		std::string axis_name_a = "foot_flexion_axis_a_right";
				//		std::string axis_name_b = "foot_flexion_axis_b_right";

				///		std::string axis_name_a = "foot_abduction_axis_a_right";
				///		std::string axis_name_b = "foot_abduction_axis_b_right";


				std::cout << axis_name_a << "   " << axis_name_b << std::endl;
				//double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, std::string axis_name_a, std::string axis_name_b, Eigen::MatrixXd splineMat
				main_repo.HingJointContourRepos(flexion_angle, fem1, m_meta, axis_name_a, axis_name_b, splineMat);

				/***************HingJointContourPreprocessing***************/

				/***** testing for generic metadata **********************************/
				/*		SId nid_content_right_leg;
				if (m_meta.hasGenericmetadata("right_flesh_leg"))
				{
				std::cout << "yes";

				VId idgroupe = m_meta.genericmetadata("right_flesh_leg").get_groupNode();
				std::cout << idgroupe.size() << std::endl;
				idgroupe = m_meta.genericmetadata("right_flesh_leg").get_groupNode();
				std::cout << idgroupe.size() << std::endl;


				std::cout << idgroupe.size() << std::endl;
				//meta_ent.landmark("femur_flexion_axis_a").groupNode;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
				nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
				}

				std::cout << nid_content_right_leg.size();
				*/		/***** testing for generic metadata **********************************/



				//@@			main_repo.Left_Foot_Repos(flexion_angle, fem1, m_meta);


				//@@@		main_repo.rightFootRepos(flexion_angle, fem1, m_meta);
				/*

				cout << "Starting Left Knee Repositioning\n";

				//Knee Left
				m_meta.setids.clear();

				if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("full_left_leg_flesh") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a_left") && m_meta.hasLandmark("femur_anatomical_axis_b_left") && m_meta.hasLandmark("tibia_anatomical_axis_a_left") && m_meta.hasLandmark("tibia_anatomical_axis_b_left")){
				Context::log() << "Left Knee Repositioning starts for angle " << flexion_angle << lendl;

				main_repo.Left_Knee_Spline_Repositioning(flexion_angle, fem1, m_meta);


				//					act.OnFlexionLeftLegKnee(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
				//					act.OnFlexionLeftLegKneeFoot(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


				//			m_meta.setids = sidnode;
				m_meta.m_hbm_contours.clear();
				contour_poly.clear();
				contour_plane_new.clear();

				//			Context::log() << timeEndPeriod << lendl;
				Context::log() << "Left Knee Repositioning ends for angle " << flexion_angle << lendl;

				}
				else{
				Context::log() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << lendl;
				}
				*/

				break;

				/*
				if (m_meta.hasEntity("hip_part_set") && m_meta.hasEntity("lower_full_leg_hip") && m_meta.hasLandmark("lhip_thigh_inter_a") && m_meta.hasLandmark("lhip_thigh_inter_b") && m_meta.hasLandmark("lhip_thigh_inter_c") && m_meta.hasLandmark("rhip_thigh_inter_a") && m_meta.hasLandmark("rhip_thigh_inter_b") && m_meta.hasLandmark("rhip_thigh_inter_c")){

				pInfo() << "Knee Repositioning starts for angle " << flexion_angle ;
				//			pInfo() << timeBeginPeriod ;

				float angle = flexion_angle;
				// hip_part_set
				Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");
				std::set<Id> sidnodes; //stores node ids in a set
				sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
				Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");
				//  lower_full_leg_hip
				std::set<Id> tempselector;
				tempselector = repo.getnodesbypart(entity2, tempselector, fem);
				std::set<Id> hip_test;
				hip_test.insert(tempselector.begin(), tempselector.end());
				hip_test.insert(sidnodes.begin(), sidnodes.end());
				std::vector<Node*> hip_node_set;
				for (auto it = hip_test.begin(); it != hip_test.end(); it++)
				{
				hip_node_set.push_back(fem1.get<Node>(*it));
				double cordiZ = fem.get<Node>(*it)->getCoordZ();
				double cordiX = fem.get<Node>(*it)->getCoordX();
				double cordiY = fem.get<Node>(*it)->getCoordY();
				ModCoord modcord(cordiX, cordiY, cordiZ, *it);
				m_meta.map_mod_coord[*it] = modcord;
				}
				act.OnFlexionLeftHipR(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
				m_meta.setids.clear();
				//			m_meta.setids = hip_test;
				//			pInfo() << timeEndPeriod ;
				m_meta.m_hbm_contours.clear();
				contour_poly.clear();
				contour_plane_new.clear();

				pInfo() << "Knee Repositioning starts for angle " << flexion_angle ;

				}
				else{
				pCritical() << "missing mertadata name" ;
				}
				*/

			}
			case 5:{

				//Left Knee
				//		main_repo.tetgenerationop();
				cout << "Starting Left Knee Repositioning\n";

				//Knee Left
				m_meta.setids.clear();

				if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("full_left_leg_flesh") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a_left") && m_meta.hasLandmark("femur_anatomical_axis_b_left") && m_meta.hasLandmark("tibia_anatomical_axis_a_left") && m_meta.hasLandmark("tibia_anatomical_axis_b_left")){
					pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle << endl;
					main_repo.Left_Knee_Spline_Repositioning(flexion_angle, fem1, m_meta);
				}
				else{
					pInfo() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << endl;
				}


				break;


			}
			case 6:{
				//Right_Foot
				//right_flesh_leg
				if (m_meta.hasLandmark("foot_flexion_axis_a_right") && m_meta.hasLandmark("foot_flexion_axis_b_right") && m_meta.hasGenericmetadata("Right_Foot")){
					pInfo() << "Right Foot Repositioning starts for angle " << flexion_angle << endl;
					main_repo.rightFootRepos(flexion_angle, fem1, m_meta);
				}
				else{
					pInfo() << ERRORMSG << "missing metadata name" << endl;
				}
				break;
			}
			}
			MODIFIED_STATE = true;
		}

		void ContourDeformation::performDelaunnay(){
			double flexion_angle = reposAngle;
			switch (reposFunc){
				case 5:{
					//Left Knee
					if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("full_left_leg_flesh") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a_left") && m_meta.hasLandmark("femur_anatomical_axis_b_left") && m_meta.hasLandmark("tibia_anatomical_axis_a_left") && m_meta.hasLandmark("tibia_anatomical_axis_b_left")){
						main_repo.Delaunay_Left_Leg_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);
//						m_meta.m_hbm_contours.clear();
						pInfo() << "Left Knee Repositioning ends for angle " << flexion_angle << endl;
					}
					else{
						pInfo() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << endl;
					}
					break;
				}
				case 6:{
					//Right_Foot
					//right_flesh_leg
					if (m_meta.hasLandmark("foot_flexion_axis_a_right") && m_meta.hasLandmark("foot_flexion_axis_b_right") && m_meta.hasGenericmetadata("Right_Foot")){

						pInfo() << "Right Foot Repositioning starts for angle " << flexion_angle << endl;

						//			Context::log() << time << lendl;

						//@		main_repo.CubicBezier(fem1,m_meta);

						//@		main_repo.Left_Foot_Repos(flexion_angle, fem1, m_meta);


						SId nid_content_right_foot;
						if (m_meta.hasGenericmetadata("Right_Foot"))
						{
							VId idgroupe = m_meta.genericmetadata("Right_Foot").get_groupNode();
							//meta_ent.landmark("femur_flexion_axis_a").groupNode;
							for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
								nid_content_right_foot.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
						}
						main_repo.Delaunay_Right_Foot_Repositioning(&nid_content_right_foot, fem1, m_meta, MAPPING_REPOSITIONING);
					}
					else{
						pInfo() << ERRORMSG << "missing metadata name" << endl;
					}
					break;
				}
			}		
		}

		void ContourDeformation::applyState(){

			//mod_elt_bar.clear();
			//mod_vtriangles.clear();
			//mod_vquadtriangles.clear();

			FEModel const& fem = Context::instance().project().model().fem(); //shortcut
			FEModel& fem1 = Context::instance().project().model().fem(); //shortcut

			Metadata& m_meta = Context::instance().project().model().metadata(); //shortcut

			double cordiX, cordiY, cordiZ;
			sidnode = m_meta.setids;
			for (auto iter = sidnode.begin(); iter != sidnode.end(); iter++){
				cordiX = fem1.get<Node>(*iter)->getCoordX();
				cordiY = fem1.get<Node>(*iter)->getCoordY();
				cordiZ = fem1.get<Node>(*iter)->getCoordZ();

				double u1 = m_meta.map_mod_coord[*iter].modx;
				double u2 = m_meta.map_mod_coord[*iter].mody;
				double u3 = m_meta.map_mod_coord[*iter].modz;
				double a1, a2, a3;

				if (!MODIFIED_STATE){

					Node* newnodem = new Node();
					Id idm = newnodem->getId(); //piper id attributed to the new node
					newnodem->setCoord(u1, u2, u3);

					m_meta.map_mod_coord[*iter].modx = fem1.get<Node>(*iter)->getCoordX();
					m_meta.map_mod_coord[*iter].mody = fem1.get<Node>(*iter)->getCoordY();
					m_meta.map_mod_coord[*iter].modz = fem1.get<Node>(*iter)->getCoordZ();

					a1 = newnodem->getCoordX();
					a2 = newnodem->getCoordY();
					a3 = newnodem->getCoordZ();

					fem1.get<Node>(*iter)->setCoord(a1, a2, a3);
				}
			}
			m_meta.setids.clear();
			m_meta.map_mod_coord.clear();
		}

		void ContourDeformation::personalize(std::vector<double> vals){

			FEModel const& fem = Context::instance().project().model().fem(); //shortcut
			FEModel& fem1 = Context::instance().project().model().fem(); //shortcut

			Metadata& m_meta = Context::instance().project().model().metadata(); //shortcut

			pInfo() << "Parallelization starts";
			main_repo.Personalization(fem, &m_meta.m_hbm_contours, m_meta.cont_det, vals);
			//	act.Personalization2(&sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, m_meta.cont_det, vals);

			std::set<Id> totnodes;
			Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
				Entity const& entity = Context::instance().project().model().metadata().entity(it->second.name());
				std::set<Id> sidnodes; //stores node ids in a set
				sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
				totnodes.insert(sidnodes.begin(), sidnodes.end());
			}
			cout << totnodes.size() << std::endl;

			sidnode = totnodes;

			main_repo.DelaunayPersonalization(&sidnode, fem1, &m_meta.map_mod_coord, MAPPING_PERSONALIZATION);
			//	act.delaunaypersona(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_PERSONALIZATION);
			m_meta.setids.clear();
			//	m_meta.setids = totnodes;
			contour_poly.clear();
			m_meta.m_hbm_contours.clear();
			contour_plane_new.clear();
			pInfo() << "Parallelization ends";

			MODIFIED_STATE = true;
		}


///Parse and Display vtk based skeleton
        void ContourDeformation::DisplaySkeleton()
        {
            pskeleton = new VtkSkeleton(renderer);
           // VtkSkeleton skeleton(renderer);
            pskeleton->ComputeSkeleton();

        }

///Hide vtk based skeleton
        void ContourDeformation::HideSkeleton()
        {
            //TODO Hide of skeleton
           // pskeleton->RemoveSkeletonActors();
           // delete pskeleton;

        }


	}
}

