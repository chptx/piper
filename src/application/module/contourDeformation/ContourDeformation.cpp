#include "ContourDeformation.h"
#include "lib/hbm/VtkSelectionTools.h"
#define LEFT_KNEE_FLEXION_MIN 
#define LEFT_KNEE_FLEXION_MAX
#define RIGHT_KNEE_FLEXION_MIN
#define RIGHT_KNEE_FLEXION_MAX
#define LEFT_FOOT_FLEXION_MIN
#define LEFT_FOOT_FLEXION_MAX
#define RIGHT_FOOT_FLEXION_MIN
#define RIGHT_FOOT_FLEXION_MAX
#define LEFT_HIP_FLEXION_MIN
#define LEFT_HIP_FLEXION_MAX
#define RIGHT_HIP_FLEXION_MIN
#define RIGHT_HIP_FLEXION_MAX
#define LEFT_ELBOW_FLEXION_MIN
#define LEFT_ELBOW_FLEXION_MAX
#define RIGHT_ELBOW_FLEXION_MIN
#define RIGHT_ELBOW_FLEXION_MAX
using namespace std;
using namespace piper::contourdeformation;
namespace piper {
	namespace contourdeformation {

#pragma region Display
		ContourDeformation::ContourDeformation(){


        }

		ContourDeformation::~ContourDeformation() { }

		void ContourDeformation::displayModel(){
			modelDisplay(3);

			rw = Context::instance().display().GetRenderWindow();
			renderer = rw->GetDefaultRenderer();

            actors = Context::instance().display().GetDisplayActors();
			(*actors)["full_model"]->GetProperty()->SetOpacity(0.0);
        }
#pragma endregion

#pragma region UICalls

		/// <summary>
		/// Switch between Entity/Full Model Display
		/// </summary>
		/// <param name="type">The type of model wich has to be shown. 0: FULL_MESH, 1: ENTITIES</param>
		void ContourDeformation::modelDisplay(int type){
			switch (type){
			case 0:
                Context::instance().display().SetDisplayMode(DISPLAY_MODE::FULL_MESH);
				break;
			case 1:
                Context::instance().display().SetDisplayMode(DISPLAY_MODE::ENTITIES);
				break;
			case 2:
                Context::instance().display().SetDisplayMode(DISPLAY_MODE::LANDMARKS);
				break;
			case 3:
                Context::instance().display().SetDisplayMode(DISPLAY_MODE::ALL);
				break;
			default:
                Context::instance().display().SetDisplayMode(DISPLAY_MODE::FULL_MESH);
				break;
			}
			refreshDisplay();
		}

		void ContourDeformation::displayModel(int value){
			if (value == 0){
                Context::instance().display().SetDisplayMode(DISPLAY_MODE::ALL);
			}
			else{
                Context::instance().display().SetDisplayMode(DISPLAY_MODE::ENTITIES);
			}
            refreshDisplay();
		}

        void ContourDeformation::setOpacity(float value){
            Context::instance().display().SetDisplayModeOpacity(DISPLAY_MODE::ENTITIES,value);
            Context::instance().display().Refresh();
        }

        void ContourDeformation::setCLOpacity(float value){
            Context::instance().display().SetDisplayModeOpacity(DISPLAY_MODE::GEBOD,value);
            Context::instance().display().Refresh();
        }

		void ContourDeformation::ui_deformContours(){
			pInfo() << START << "Contour Deformation starts";
			deformContours();
			pskeleton->UpdateContoursListForBR();
			refreshDisplay();

		}

		void ContourDeformation::ui_perfomDelaunnay(){
			pInfo() << START << "Perform Delaunnay";
			performDelaunnay();	
 
			refreshDisplay();
			DisplaySkeleton();

			if (!Context::instance().project().model().empty()) {
				m_meta.cont_det.contour_map = contour_map;
				m_meta.m_hbm_contours.sort_all();
				//Draw All Contours		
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

        bool ContourDeformation::ui_skeletonDisplay(int visible){
			if (visible == 1){
				pInfo() << INFO << QStringLiteral("Show Skeleton") << endl;
                		return(DisplaySkeleton());
			}
			else{
				pInfo() << INFO << QStringLiteral("Hide Skeleton") << endl;
                HideSkeleton();
			}
		}

		QString ContourDeformation::getSeletedContourCLElement(){
			std::vector < std::string > string = Context::instance().display().GetSelectedActorNames();
			std::cout << "\nSelected actors : ";
			for (unsigned int i = 0; i < string.size(); i++)
				std::cout << "\t" << string.at(i);
			return QString::fromStdString(string.at(0));

		}



        void ContourDeformation::ui_contourDisplay(int visible){
			
            if (visible == 1){
				pInfo() << "before contour display: " << fem1.getNbNode() << endl;
                pInfo() << INFO << QStringLiteral("Show Contours") << endl;
                    pskeleton = ContourGen::getInstance();
                    pskeleton->ComputeContours();
					pInfo() << "after contour display: " << fem1.getNbNode() << endl;
			}
            else{
                    pInfo() << INFO << QStringLiteral("Hide Contours") << endl;
                    pskeleton = ContourGen::getInstance();
                    pskeleton->HideContoursListForBR();
            }
			pInfo() << "\n Repos Parameters :\t reposFunc =  " << reposFunc << ", reposSide = " << reposSide << " , reposType = " << reposType << " , reposAngle = " << reposAngle;
        }

#pragma endregion

		void ContourDeformation::openContour(std::string const& contourFile){
			QUrl m_contourFile;
			m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));

			m_meta.m_hbm_contours = main_repo.readContour(contourFile, &m_meta.cont_det.contour_map, &vec_spline_new);
			std::ofstream asdfg("asdfg.txt");
			asdfg << m_meta.cont_det.contour_map.size() << std::endl;
			if (!Context::instance().project().model().empty()) {
				m_meta.m_hbm_contours.sort_all();

				//Draw All Contours		
//				m_meta.m_hbm_contours.sort_all();
//			asdfg << m_meta.cont_det.contour_map.size() << std::endl;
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

							for (std::vector<piper::hbm::NodePtr>::iterator itt = bodyRegion.at(i)->contour_points.begin(); itt != bodyRegion.at(i)->contour_points.end(); ++itt){
								double pt[3] = { bodyRegion.at(i)->contour_points.at(j)->getCoordX(), bodyRegion.at(i)->contour_points.at(j)->getCoordY(), bodyRegion.at(i)->contour_points.at(j)->getCoordZ() };
								points->InsertNextPoint(pt);
								j++;
							}

							//Join Last Point to First to close the Contour
							double pt[3] = { bodyRegion.at(i)->contour_points.at(0)->getCoordX(), bodyRegion.at(i)->contour_points.at(0)->getCoordY(), bodyRegion.at(i)->contour_points.at(0)->getCoordZ() };
							points->InsertNextPoint(pt);

                            std::stringstream name;
                            name << "contour_BR_" << body_region << "_contourNo_" << i; // I don't know if this name is actually unique, please check /TJ
                            auto actor = draw.polyLine(points);
                            Context::instance().display().AddActor(actor, name.str(), false, DISPLAY_MODE::ENTITIES); // maybe some other display mode?
							contourSet.push_back(actor);
						}
						i++;
					}
//					refreshDisplay();
				}
				refreshDisplay();
			}
		}

		/// <summary>
		/// Switch case to access a specific Contour Body Region vector from a given integer
		/// </summary>
		std::vector<piper::hbm::Contour*> ContourDeformation::getBodyRegion(piper::hbm::Metadata& m_meta, int body_region){
            std::vector<piper::hbm::Contour*> bodyRegion;
			if (!Context::instance().project().model().empty()) {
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
            }
            return bodyRegion;
		}

		void ContourDeformation::saveContour(std::string const& contourFile){}

		void ContourDeformation::readContourFile(string const& contourFile){
			QUrl m_contourFile; ///< current contour file
			pInfo() << START << "Open contour: " << m_contourFile.path();
			m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));
			Metadata& m_meta = Context::instance().project().model().metadata();

			m_meta.m_hbm_contours = main_repo.readContour(contourFile, &m_meta.cont_det.contour_map, &vec_spline_new);
			std::ofstream ght("ght.txt");
			ght << "cont map size" <<  m_meta.cont_det.contour_map.size() << std::endl;
			pInfo() << QStringLiteral("Checking contour...read from contours lib") << endl;
			if (!Context::instance().project().model().empty()) {
				m_meta.cont_det.contour_map = contour_map;
				m_meta.m_hbm_contours.sort_all();
				pInfo() << DONE;
				pInfo() << INFO << QStringLiteral("Contour reading complete !") << endl;
			}
		}

		QVariantMap ContourDeformation::ui_getContourCLTree(){
			Metadata& m_meta = Context::instance().project().model().metadata();
			//m_meta.ctrl_line.printSkele();
			QVariantMap map;
			QList<QString> list, childBr;
			ContourCLbr* br;
			if (m_meta.ctrl_line.root)
				 br = m_meta.ctrl_line.root;
			else
				return map;
			stack<ContourCLbr*> bodyRegions;
			map.insert("Root", QString::fromStdString(br->name));
			bodyRegions.push(br);
			br = bodyRegions.top();
			bodyRegions.pop();
		 	list.clear();
			for (unsigned int i = 0; i < br->childrenjts.size(); i++){
				list.append(QString::fromStdString(br->childrenjts.at(i)->name));
				childBr.clear();
				childBr.append(QString::fromStdString(br->childrenjts.at(i)->childbodyregion->name));
				bodyRegions.push(br->childrenjts.at(i)->childbodyregion);
				map.insert(QString::fromStdString(br->childrenjts.at(i)->name), QVariant(childBr));
			}
			map.insert(QString::fromStdString(br->name), QVariant(list));
			
			//std::cout << endl << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@";
			while (!bodyRegions.empty()){
				br = bodyRegions.top();
				bodyRegions.pop();
				//std::cout << "\nBody reigion : \""+br->name+"\" ";
				list.clear();
				for (unsigned int i = 0; i < br->childrenjts.size(); i++){
					list.append(QString::fromStdString(br->childrenjts.at(i)->name));
					//std::cout << "\t\"" + br->childrenjts.at(i)->name + "\"";
					childBr.clear();
					if (br->childrenjts.at(i)->childbodyregion){
						childBr.append(QString::fromStdString(br->childrenjts.at(i)->childbodyregion->name));
						bodyRegions.push(br->childrenjts.at(i)->childbodyregion);
						map.insert(QString::fromStdString(br->childrenjts.at(i)->name), QVariant(childBr));
					}
				}
				map.insert(QString::fromStdString(br->name), QVariant(list));
			}
			 
			//std::cout << endl << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@";
		 	return map;

 
		}

		ContourCLbr* ContourDeformation::getBodyRegion(string name){
			//std::cout << "\n getBodyRegion called for " + name;
			Metadata& m_meta = Context::instance().project().model().metadata();
			ContourCLbr* br = m_meta.ctrl_line.root;
			stack<ContourCLbr*> bodyRegions;
			bodyRegions.push(br);
			while (!bodyRegions.empty()){
				br = bodyRegions.top();
				bodyRegions.pop();
				if (br->name == name)
					return br;
				for (unsigned int i = 0; i < br->childrenjts.size(); i++)
					if (br->childrenjts.at(i)->childbodyregion)
						 bodyRegions.push(br->childrenjts.at(i)->childbodyregion);
		
			}
			//std::cout << "\t ****Returning NULL";
			return NULL;
		}

		ContourCLj* ContourDeformation::getJoint(string name){
			//std::cout << "\n getJoint called for " + name;
			Metadata& m_meta = Context::instance().project().model().metadata();
			ContourCLbr* br = m_meta.ctrl_line.root;
			stack<ContourCLbr*> bodyRegions;
			bodyRegions.push(br);
			while (!bodyRegions.empty()){
				br = bodyRegions.top();
				bodyRegions.pop();
				for (unsigned int i = 0; i < br->childrenjts.size(); i++){
					if (br->childrenjts.at(i)->name == name)
						return br->childrenjts.at(i);
					if (br->childrenjts.at(i)->childbodyregion)
						bodyRegions.push(br->childrenjts.at(i)->childbodyregion);
				}
			}
			//std::cout << "\t ****Returning NULL";
			return NULL;
		}

		QList<QString> ContourDeformation::ui_getCtrlPtLandmarks(QString name ){
			//std::cout << "\n ui_getCtrlPtLandmarks called for "+name.toStdString();
			QList<QString> list;
			ContourCLbr* br = getBodyRegion( name.toStdString() );
			//std:cout << "\n" << br->name <<" body region selected";
			for (unsigned int i = 0; i < br->cplandmarks.size(); i++)
				list.append(QString::fromStdString(br->cplandmarks.at(i)));
			return list;
		}

		void ContourDeformation::ui_addCtrlPtLandmark(QString bodyRegion, QString name, QString desc){
			//std::cout << "\n ui_addCtrlPtLandmark called for " + bodyRegion.toStdString();
			ContourCLbr* br = getBodyRegion(bodyRegion.toStdString());
			//std:cout << "\n" << br->name << " body region selected";
			br->cplandmarks.push_back(name.toStdString());
			br->cplandmarks_info.push_back(desc.toStdString());
		}

		void ContourDeformation::ui_editCtrlPtLandmark(QString bodyRegion, QString name, QString newName){
			//std::cout << "\n ui_editCtrlPtLandmark called for " + bodyRegion.toStdString();
			ContourCLbr* br = getBodyRegion(bodyRegion.toStdString());
			//std:cout << "\n" << br->name << " body region selected";
			std::replace(br->cplandmarks.begin(), br->cplandmarks.end(), name.toStdString(), newName.toStdString());
		}

		void ContourDeformation::ui_removeCtrlPtLandmark(QString bodyRegion, QString name ){
			//std::cout << "\n ui_removeCtrlPtLandmark called for " + bodyRegion.toStdString();
			ContourCLbr* br = getBodyRegion(bodyRegion.toStdString());
			string landmark = name.toStdString();
			string desc;
			//std:cout << "\n" << br->name << " body region selected";
			for (unsigned int i = 0; i < br->cplandmarks.size(); i++)
				if (br->cplandmarks.at(i) == landmark)
					desc = br->cplandmarks_info.at(i);
			br->cplandmarks.erase(std::remove(br->cplandmarks.begin(), br->cplandmarks.end(), name.toStdString()), br->cplandmarks.end());
			br->cplandmarks_info.erase(std::remove(br->cplandmarks_info.begin(), br->cplandmarks_info.end(), desc), br->cplandmarks_info.end());
		}

		void ContourDeformation::ui_moveUpCtrlLandmark(QString bodyRegion, QString name){
			//std::cout << "\n ui_moveUpCtrlLandmark called for " + bodyRegion.toStdString();
			string landmark = name.toStdString();
			ContourCLbr* br = getBodyRegion(bodyRegion.toStdString());
			std::vector<std::string> cplandmarks = br->cplandmarks;
			for (unsigned int i = 1; i < br->cplandmarks.size() ; i++ ){
				if (br->cplandmarks.at(i) == landmark){
					br->cplandmarks.at(i) = br->cplandmarks.at(i - 1);
					br->cplandmarks.at(i - 1) = landmark;
					std::string info_temp = br->cplandmarks_info.at(i - 1);
					br->cplandmarks_info.at(i - 1) = br->cplandmarks_info.at(i);
					br->cplandmarks_info.at(i) = info_temp;
					return;
				}
			}
		}
		
		void ContourDeformation::ui_moveDownCtrlLandmark(QString bodyRegion, QString name){
			//std::cout << "\n ui_moveDownCtrlLandmark called for " + bodyRegion.toStdString();
			string landmark = name.toStdString();
			ContourCLbr* br = getBodyRegion(bodyRegion.toStdString());
			std::vector<std::string> cplandmarks = br->cplandmarks;
			for (unsigned int i = 0; i < br->cplandmarks.size()-1 ; i++ ){
				if (br->cplandmarks.at(i) == landmark){
					br->cplandmarks.at(i) = br->cplandmarks.at(i + 1);
					br->cplandmarks.at(i + 1) = landmark;
					std::string info_temp = br->cplandmarks_info.at(i + 1);
					br->cplandmarks_info.at(i + 1) = br->cplandmarks_info.at(i);
					br->cplandmarks_info.at(i) = info_temp;
					return;
				}
			}
		}

		QList<QString> ContourDeformation::ui_getBRCircumference(QString name){
			//std::cout << "\n ui_getBRCircumference called for " + name.toStdString();
			ContourCLbr* br = getBodyRegion(name.toStdString());
			QList<QString> list;
			//std:cout << "\n" << br->name << " body region selected";
			for (unsigned int i = 0; i < br->circumfvec.size(); i++)
				list.append(QString::fromStdString(br->circumfvec.at(i)));
			return list;

		}
		void ContourDeformation::ui_addBRCircumference(QString br, QString newValue){
			//std::cout << "\n ui_setBRCircumference called for " + br.toStdString();
			ContourCLbr* b = getBodyRegion(br.toStdString());
			//std:cout << "\n" << b->name << " body region selected\n";
			b->circumfvec.push_back(newValue.toStdString());
		}
		void ContourDeformation::ui_removeBRCircumference(QString bodyRegion, QString name){
			//std::cout << "\n ui_removeCtrlPtLandmark called for " + bodyRegion.toStdString();
			ContourCLbr* br = getBodyRegion(bodyRegion.toStdString());
			for (unsigned int i = 0; i < br->circumfvec_info.size(); i++){
				if (br->circumfvec.at(i) == name.toStdString())
					br->circumfvec_info.at(i) =  "";
			}
			br->circumfvec.erase(std::remove(br->circumfvec.begin(), br->circumfvec.end(), name.toStdString()), br->circumfvec.end());
		}

		QList<QString> ContourDeformation::ui_getJointCircumference(QString name){
			//std::cout << "\n\n ui_getSplLandmarks called for " + name.toStdString();
			QList<QString> list;
			ContourCLj* joint = getJoint(name.toStdString());
			for (unsigned int i = 0; i < joint->joint_circum_vec.size(); i++)
				list.append(QString::fromStdString(joint->joint_circum_vec.at(i)));
			return list;
		}

		void ContourDeformation::ui_addJointCircumference(QString name, QString newValue){
			ContourCLj* joint = getJoint(name.toStdString());
			joint->joint_circum_vec.push_back(newValue.toStdString());
			joint->joint_circum_vec_info.push_back("");
		}

		void ContourDeformation::ui_removeJointCircumference(QString j, QString name){
			ContourCLj* joint = getJoint(j.toStdString());
			for (unsigned int i = 0; i < joint->joint_circum_vec.size(); i++){
				if (joint->joint_circum_vec.at(i) == name.toStdString())
					joint->joint_circum_vec_info.at(i) = "";
			}
			joint->joint_circum_vec.erase(std::remove(joint->joint_circum_vec.begin(), joint->joint_circum_vec.end(), name.toStdString()), joint->joint_circum_vec.end());
		}

		QList<QString> ContourDeformation::ui_getFlexionAxesLandmarks(QString name){
			std::cout << "\n\n ui_getFlexionAxesLandmarks called for " + name.toStdString()<<"\n Flex  axes landmarks : ";
			QList<QString> list;
			ContourCLj* joint = getJoint(name.toStdString());
			for (unsigned int i = 0; i < joint->flexionaxeslandmarks.size(); i++){
				list.append(QString::fromStdString(joint->flexionaxeslandmarks.at(i)));
				std::cout << "\t" << joint->flexionaxeslandmarks.at(i);
			}
			return list;
		}

		void ContourDeformation::ui_addFlexionAxesLandmark(QString name, QString newValue){
			std::cout << "\n\n ui_addFlexionAxesLandmark called for " + name.toStdString();
			ContourCLj* joint = getJoint(name.toStdString());
			joint->flexionaxeslandmarks.push_back(newValue.toStdString());
			joint->flexionaxeslandmarks_info.push_back("");
		}

		void ContourDeformation::ui_removeFlexionAxesLandmarks(QString j, QString name){
			std::cout << "\n\n ui_removeFlexionAxesLandmarks called for " + name.toStdString();
			ContourCLj* joint = getJoint(j.toStdString());
			for (unsigned int i = 0; i < joint->flexionaxeslandmarks.size(); i++){
				if (joint->flexionaxeslandmarks.at(i) == name.toStdString())
					//std::string removeString = joint->flexionaxeslandmarks_info.at(i);
					joint->flexionaxeslandmarks_info.erase(joint->flexionaxeslandmarks_info.begin() + i);
			}
			joint->flexionaxeslandmarks.erase(std::remove(joint->flexionaxeslandmarks.begin(), joint->flexionaxeslandmarks.end(), name.toStdString()), joint->flexionaxeslandmarks.end());
		}
 
 

		QList<QString> ContourDeformation::ui_getSplLandmarks(QString name){
			//std::cout << "\n\n ui_getSplLandmarks called for " + name.toStdString();
			QList<QString> list;
			ContourCLj* joint = getJoint(name.toStdString());
			if (joint->special_landmark1.size() != 0)
				list.append(QString::fromStdString(joint->special_landmark1));
			if (joint->special_landmark2.size() != 0)
				list.append(QString::fromStdString(joint->special_landmark2));
			return list;
		}

		void ContourDeformation::ui_addSplLandmark(QString jt, QString name, QString desc){
			//std::cout << "\n\n ui_addSplLandmark called for " + jt.toStdString();
			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			if (joint->special_landmark1.size() == 0){
				joint->special_landmark1 = name.toStdString();
				if (joint->special_landmarks_vec_info.size() > 0)
					joint->special_landmarks_vec_info.at(0) = desc.toStdString();
				else
					joint->special_landmarks_vec_info.push_back(desc.toStdString());
				return;
			}
			if (joint->special_landmark2.size() == 0){
				joint->special_landmark2 = name.toStdString();
				if (joint->special_landmarks_vec_info.size() > 1)
					joint->special_landmarks_vec_info.at(1) = desc.toStdString();
				else
					joint->special_landmarks_vec_info.push_back(desc.toStdString());
			}
		}

		void ContourDeformation::ui_editSplLandmark(QString jt, QString name, QString newName){
			//std::cout << "\n\n ui_editSplLandmark called for " + jt.toStdString();
			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			if (joint->special_landmark1 == name.toStdString())
				joint->special_landmark1 = newName.toStdString();
			if (joint->special_landmark2 == name.toStdString())
				joint->special_landmark2 = newName.toStdString();
				  
		}

		void ContourDeformation::ui_removeSplLandmark(QString jt, QString name){
			//std::cout << "\n\n ui_removeSplLandmark called for " + jt.toStdString();
			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			if (joint->special_landmark1 == name.toStdString()){
				joint->special_landmark1 = string();
				joint->special_landmarks_vec_info.at(0) = string();
			}
			if (joint->special_landmark2 == name.toStdString()){
				joint->special_landmark2 = string();
				joint->special_landmarks_vec_info.at(0) = string();
			}
		}
		
		QList<QString> ContourDeformation::ui_getSplineInfo(QString name){
			//std::cout << "\n\n ui_getSplineInfo called for " + name.toStdString();
			QList<QString> list;
			ContourCLj* joint = getJoint(name.toStdString());
			if (joint->joint_splinep0.size() != 0)
				list.append(QString::fromStdString(joint->joint_splinep0));
			if (joint->joint_splinep1.size() != 0)
				list.append(QString::fromStdString(joint->joint_splinep1));
			if (joint->joint_splinet1.size() != 0)
				list.append(QString::fromStdString(joint->joint_splinet1));
			if (joint->joint_splinet2.size() != 0)
				list.append(QString::fromStdString(joint->joint_splinet2));
			return list;
		}

		void ContourDeformation::ui_addSplineInfo(QString jt, QString name){
			//std::cout << "\n\n ui_addSplineInfo called for " + jt.toStdString();
			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			if (joint->joint_splinep0 == ""){
				joint->joint_splinep0 = name.toStdString();
				return;
			}
			if (joint->joint_splinep1 == ""){
				joint->joint_splinep1 = name.toStdString();
				return;
			}
			if (joint->joint_splinet1 == ""){
				joint->joint_splinet1 = name.toStdString();
				return;
			}
			if (joint->joint_splinet2 == "")
				joint->joint_splinet2 = name.toStdString();
		}

		void ContourDeformation::ui_editSplineInfo(QString jt, QString name, QString newName){
			//std::cout << "\n\n ui_editSplineInfo called for " + jt.toStdString();
			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			if (joint->joint_splinep0 == name.toStdString())
				joint->joint_splinep0 = newName.toStdString();
			if (joint->joint_splinep1 == name.toStdString())
				joint->joint_splinep1 = newName.toStdString();
			if (joint->joint_splinet1 == name.toStdString())
				joint->joint_splinet1 = newName.toStdString();
			if (joint->joint_splinet2 == name.toStdString())
				joint->joint_splinet2 = newName.toStdString();

		}

		void ContourDeformation::ui_removeSplineInfo(QString jt, QString name){
			//std::cout << "\n\n ui_removeSplLandmark called for " + jt.toStdString();
			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			if (joint->joint_splinep0 == name.toStdString()){
				joint->joint_splinep0 = string();
				joint->spline_vec_info.at(0) = "";
			}
			if (joint->joint_splinep1 == name.toStdString()){
				joint->joint_splinep1 = string();
				joint->spline_vec_info.at(1) = "";
			}
			if (joint->joint_splinet1 == name.toStdString()){
				joint->joint_splinet1 = string();
				joint->spline_vec_info.at(2) = "";
			}
			if (joint->joint_splinet2 == name.toStdString()){
				joint->joint_splinet2 = string();
				joint->spline_vec_info.at(3) = "";
			}
		}

		void ContourDeformation::ui_moveUpSplineLandmark(QString jt, QString name){
			string landmark = name.toStdString();
			string temp;
			ContourCLj* joint = getJoint(jt.toStdString());
			if (landmark == joint->joint_splinep1){
				temp = joint->joint_splinep1;
				joint->joint_splinep1 = joint->joint_splinep0;
				joint->joint_splinep0 = temp;
				temp = joint->spline_vec_info.at(0);
				joint->spline_vec_info.at(0) = joint->spline_vec_info.at(1);
				joint->spline_vec_info.at(1) = temp;
				return;
			}
			if (landmark == joint->joint_splinet1){
				temp = joint->joint_splinet1;
				joint->joint_splinet1 = joint->joint_splinep1;
				joint->joint_splinep1 = temp;
				temp = joint->spline_vec_info.at(2);
				joint->spline_vec_info.at(2) = joint->spline_vec_info.at(1);
				joint->spline_vec_info.at(1) = temp;
				return;
			}
			if (landmark == joint->joint_splinet2){
				temp = joint->joint_splinet1;
				joint->joint_splinet1 = joint->joint_splinet2;
				joint->joint_splinet2 = temp;
				temp = joint->spline_vec_info.at(2);
				joint->spline_vec_info.at(2) = joint->spline_vec_info.at(3);
				joint->spline_vec_info.at(3) = temp;
				return;
			}
		}

		void ContourDeformation::ui_moveDownSplineLandmark(QString jt, QString name){
			string landmark = name.toStdString();
			string temp;
			ContourCLj* joint = getJoint(jt.toStdString());
			if (landmark == joint->joint_splinep0){
				temp = joint->joint_splinep1;
				joint->joint_splinep1 = joint->joint_splinep0;
				joint->joint_splinep0 = temp;
				temp = joint->spline_vec_info.at(0);
				joint->spline_vec_info.at(0) = joint->spline_vec_info.at(1);
				joint->spline_vec_info.at(1) = temp;
				return;
			}
			if (landmark == joint->joint_splinep1){
				temp = joint->joint_splinet1;
				joint->joint_splinet1 = joint->joint_splinep1;
				joint->joint_splinep1 = temp;
				temp = joint->spline_vec_info.at(2);
				joint->spline_vec_info.at(2) = joint->spline_vec_info.at(1);
				joint->spline_vec_info.at(1) = temp;
				return;
			}
			if (landmark == joint->joint_splinet1){
				temp = joint->joint_splinet1;
				joint->joint_splinet1 = joint->joint_splinet2;
				joint->joint_splinet2 = temp;
				temp = joint->spline_vec_info.at(2);
				joint->spline_vec_info.at(2) = joint->spline_vec_info.at(3);
				joint->spline_vec_info.at(3) = temp;
				return;
			}
		}

		QString ContourDeformation::ui_getLandmarkDescriptionFromAnatomyDB(QString name){
			return QString::fromStdString(anatomydb::getEntityDescription(name.toStdString()));
		}

		QList<QString> ContourDeformation::ui_getAnatomyDBLandmarks(){
			QList<QString> list;
			std::vector<std::string> landmarkList;
			anatomydb::getLandmarkList(landmarkList);
			for (unsigned int i = 0; i < landmarkList.size(); i++)
				list.append(QString::fromStdString(landmarkList.at(i)));
			return list;
		}

		void ContourDeformation::ui_addbrToTargetLandmark(QString landmarkName, QString brSelected){
			string landmark = landmarkName.toStdString();
			string bodyregion = brSelected.toStdString();
			if (!Context::instance().project().target().empty()) {
				cout << INFO << "Targets :" << endl;
				TargetList const& targetList = Context::instance().project().target();
				for (hbm::LandmarkTarget const& target : targetList.landmark)
					if (landmark == target.name()){
						std::cout << landmark <<"\t"<< bodyregion;
						pInfo() << "ui_addbrToTargetLandmark called with " << landmark << "\t" << bodyregion << endl;

						ContourCLj* foundjoint;
						foundjoint = m_meta.ctrl_line.findparentJoint(bodyregion);
						if (foundjoint == nullptr){
							std::cout << "no joint corresponds to this information" << std::endl;
						}
						else{
							std::cout << foundjoint->name;
						}
					}
			}
			else
				cout << INFO << "No target" << endl;

		} 

		void ContourDeformation::ui_mapBRToTargetLandmark(QString landmarkName, QString brSelected){
			string landmark = landmarkName.toStdString();
			string bodyregion = brSelected.toStdString();
			if (!Context::instance().project().target().empty()) {
				//cout << INFO << "\nTargets :" << endl;
				TargetList const& targetList = Context::instance().project().target();
				for (hbm::LandmarkTarget const& target : targetList.landmark)
					if (landmark == target.name()){
						std::cout << "\n" << landmark << "\t" << bodyregion;
						std::map<unsigned int, double> coordMap = target.value();
						pInfo() << "Landmark Target : " << landmark << "\n Coordinates : " << coordMap[0] << "," << coordMap[1] << "," << coordMap[2] << endl;

						// Mapping the target landmark with body region
						comptargets.targetlandmark_map[landmark] = bodyregion;
						//comptargets.targetlandmarkconatiner_map[target] = bodyregion;  HAVING BUILD ERRORS Because of this line

						//  Finding the parent joint 
						ContourCLj* foundjoint;
						string joint;
						std::cout << "\n Calling findparentJoint for " << bodyregion;
						if (!m_meta.ctrl_line.root)
							return;
						foundjoint = m_meta.ctrl_line.findparentJoint(bodyregion);
						if (foundjoint == nullptr){
							std::cout << "\n No joint corresponds to this information" << std::endl;
							pInfo() << "no joint corresponds to this information";
						}
						else{
							joint = foundjoint->name;
							std::cout << "\nParent Joint : " << foundjoint->name;
							pInfo() << foundjoint->name;
						}
						//Finding the angle


						std::vector<std::string> landmarkvec;
						landmarkvec.push_back(foundjoint->flexionaxeslandmarks.at(0));
						landmarkvec.push_back(foundjoint->flexionaxeslandmarks.at(1));

						double absolutefinalangle = comptargets.computeTargetAngle(m_meta, fem1, landmarkvec, target, foundjoint->joint_splinet1);
//						double angle = absolutefinalangle - foundjoint->jointangle;
						double absoluteangle = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, foundjoint->joint_splinet2, foundjoint->joint_splinet1);
						foundjoint->jointangle = absoluteangle;
						double angle = absolutefinalangle - foundjoint->jointangle;		
						pInfo() << "diff" << angle;
						pInfo() << "absolute final angle" << absolutefinalangle;
						pInfo() << "absolute angle angle" << foundjoint->jointangle;

						std::cout << "\n Calling computeTargetAngle for : " << landmark;
//						double angle = comptargets.computeTargetAngle(m_meta, fem1, landmarkvec, target, landmark);
						double deform_angle = angle;
						std::cout << "\n Angle : " << angle;
						pInfo() << "Angle : " << angle;
						// Setting values before using deformContours()
						std::vector<double> valueVec;
						if (joint == "kneel" || joint == "kneer"){
							valueVec.push_back(1);// ui_setReposFunc(1);

  
						}
						if (joint == "anklel" || joint == "ankler"){
							valueVec.push_back(2);//ui_setReposFunc(2);
							 
							 
						}
						if (joint == "hipl" || joint == "hipr")
							valueVec.push_back(3);//ui_setReposFunc(3);
						if (joint == "cervical_joint"){
							valueVec.push_back(4);//ui_setReposFunc(4);
							valueVec.push_back(0);//ui_setReposSide(0);
						}
						if (joint == "elbowl" || joint == "elbowr"){
							valueVec.push_back(5);//ui_setReposFunc(5);
							 
							
						}
						if (joint == "wristl" || joint == "wristr")
							valueVec.push_back(6);//ui_setReposFunc(6);

						valueVec.push_back(0);// flexion   ui_setReposType(0);

						if (joint.back() == 'l')
							valueVec.push_back(0);//ui_setReposSide(0);
						if (joint.back() == 'r')
							valueVec.push_back(1);//ui_setReposSide(1);

						valueVec.push_back(angle);//ui_setReposAngle(angle);
						valueVec.push_back(deform_angle);//ui_setReposAngle(angle);

						// Saving the values in the map 
						comptargets.targetlandmark_reposmap[landmark] = valueVec;
						valueVec = comptargets.targetlandmark_reposmap[landmark];
						// Displaying the map 
						std::cout << endl <<  landmark << ": ";
						for (int j = 0; j < valueVec.size(); j++){
							std::cout << "[" << valueVec.at(j) << "]\t";
						}
					}
			}
			else
				cout << INFO << "No target" << endl;

		}

		QList<double> ContourDeformation::ui_getTargetLandmarkValues(QString landmarkTarget){
			QList<double> list;
			string landmark = landmarkTarget.toStdString();
			std::vector<double> valueVec;
			valueVec = comptargets.targetlandmark_reposmap[landmark];
			for (int j = 0; j < valueVec.size(); j++){
				list.append(valueVec.at(j));
			}
			return list;
		}

		void ContourDeformation::ui_deformContoursForLandmarkTarget(QString landmarkTarget){
			string landmark = landmarkTarget.toStdString();
			std::vector<double> valueVec;
			valueVec = comptargets.targetlandmark_reposmap[landmark];
			ui_setReposFunc(valueVec.at(0));
			ui_setReposType(valueVec.at(1));
			ui_setReposSide(valueVec.at(2));
			ui_setReposAngle(valueVec.at(4));
			deformContours();
			refreshDisplay();
		}

			
		QString ContourDeformation::ui_getBRDescription(QString name){
			ContourCLbr* br = getBodyRegion(name.toStdString());
			return QString::fromStdString(br->description);
		}
		
		QString ContourDeformation::ui_getJointDescription(QString jt){
			ContourCLj* joint = getJoint(jt.toStdString());
			return QString::fromStdString(joint->joint_description);
		}

		QList<QString> ContourDeformation::ui_getBRCircumDesc(QString name){
			QList<QString> list;
			ContourCLbr* br = getBodyRegion(name.toStdString());
			for (unsigned int i = 0; i < br->circumfvec_info.size(); i++)
				list.append(QString::fromStdString(br->circumfvec_info.at(i)));
			return list;
		}

		QList<QString> ContourDeformation::ui_getJointCircumDesc(QString jt){
			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			//for (unsigned int i = 0; i<joint->cir)
			return list;
		}

		QList<QString> ContourDeformation::ui_getCplLandmarksDesc(QString name){
			std::cout << "\nDescriptions for Cpl Landmark of " << name.toStdString();
			QList<QString> list;
			ContourCLbr* br = getBodyRegion(name.toStdString());
			for (unsigned int i = 0; i < br->cplandmarks_info.size(); i++){
				if (br->cplandmarks_info.at(i).size() != 0)
					list.append(QString::fromStdString(br->cplandmarks_info.at(i)));
				else
					list.append(QString::fromStdString(""));
			}
			return list;
		}

		QList<QString> ContourDeformation::ui_getSplLandmarksDesc(QString jt){
			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			for (unsigned int i = 0; i < joint->special_landmarks_vec_info.size(); i++)
				if (joint->special_landmarks_vec_info.at(i).size() != 0)
					list.append(QString::fromStdString(joint->special_landmarks_vec_info.at(i)));
				else
					list.append(QString::fromStdString(""));
			return list;
		}

		QList<QString> ContourDeformation::ui_getFlexionAxesLandmarksDesc(QString jt){
			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			for (unsigned int i = 0; i < joint->flexionaxeslandmarks_info.size(); i++)
				if (joint->flexionaxeslandmarks_info.at(i).size() != 0)
					list.append(QString::fromStdString(joint->flexionaxeslandmarks_info.at(i)));
				else
					list.append(QString::fromStdString(""));
			return list;
		}

		QList<QString> ContourDeformation::ui_getSplineDesc(QString jt){

			QList<QString> list;
			ContourCLj* joint = getJoint(jt.toStdString());
			//std::cout << "\n ui_getSplineDesc called for " << jt.toStdString() << "\t size : " << joint->spline_vec_info.size() << "\t";
			for (unsigned int i = 0; i < joint->spline_vec_info.size(); i++)
				if (joint->spline_vec_info.at(i).size() != 0)
					list.append(QString::fromStdString(joint->spline_vec_info.at(i)));
				else
					list.append(QString::fromStdString(""));
			return list;
		}



		void ContourDeformation::refreshDisplay(){
			
			pInfo() << "after refresh display: " << fem1.getNbNode() << endl;
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			fem1.updateVTKRepresentation();
            std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			
			if (MAPPING_REPOSITIONING == true)
				pskeleton->ForceContourGen();
			Context::instance().display().Refresh();
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			pInfo() << "after refresh display end: " << fem1.getNbNode() << endl;
		}



#ifdef USEDEFORM
		void ContourDeformation::deformContours(){
			double flexion_angle = reposAngle;

			switch (reposFunc){
			case 1:{
				switch (reposSide){
				case 0:{

					m_meta.ctrl_line.printSkele();
					cout << "Starting Left Knee Repositioning\n";
					std::cout << "hello" << std::endl;
					std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;



					std::ofstream logger("twist_elbow.txt");
					double angle = flexion_angle;

					std::set<hbm::Id> skin;
					skin = c_interface.getGenericMetadataNodeids(fem1, m_meta, "skin_neck_2d");
					logger << "radius " << skin.size() << std::endl;

					std::set<hbm::Id> oct;
					oct = c_interface.getGenericMetadataNodeids(fem1, m_meta, "oct_3d");
					logger << "radius " << oct.size() << std::endl;

					std::set<hbm::Id> c1;
					c1 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c1_3d");
					logger << "radius " << c1.size() << std::endl;

					std::set<hbm::Id> c2;
					c2 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c2_3d");
					logger << "radius " << c2.size() << std::endl;

					std::set<hbm::Id> c3;
					c3 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c3_3d");
					logger << "radius " << c3.size() << std::endl;

					std::set<hbm::Id> c4;
					c4 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c4_3d");
					logger << "radius " << c4.size() << std::endl;

					std::set<hbm::Id> c5;
					c5 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c5_3d");
					logger << "radius " << c5.size() << std::endl;

					std::set<hbm::Id> c6;
					c6 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c6_3d");
					logger << "radius " << c6.size() << std::endl;

					std::set<hbm::Id> c7;
					c7 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c7_3d");
					logger << "radius " << c7.size() << std::endl;

					std::set<hbm::Id> t1;
					t1 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "t1_3d");
					logger << "radius " << t1.size() << std::endl;

					std::set<hbm::Id> head;
					head = c_interface.getGenericMetadataNodeids(fem1, m_meta, "full_head_3d_2d");
					logger << "head " << head.size() << std::endl;

					std::set<hbm::Id> neck_fleshID;
					neck_fleshID = c_interface.getGenericMetadataNodeids(fem1, m_meta, "neck_flesh");
					logger << "neck " << neck_fleshID.size() << std::endl;

					head.insert(neck_fleshID.begin(), neck_fleshID.end());
					logger << "head new" << head.size() << std::endl;

					vector<NodePtr > cstore;
					// contains centroids of vertebrae
				
					vector<vector<NodePtr> > all_nodes;

				//	main_repo.neck_lateralContours(angle, oct, c1, c2, c3, c4, c5, c6, c7, t1, fem, fem1, m_meta);
					main_repo.NeckLateralContourCL(angle, oct, c1, c2, c3, c4, c5, c6, c7, t1, fem1, m_meta, cstore, all_nodes);
					MAPPING_REPOSITIONING = true;
					main_repo.Delaunay_neck_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);





					//Knee Left
					if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("Left_full_leg") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a") && m_meta.hasLandmark("femur_anatomical_axis_b")){
//						pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle;
//						main_repo.Left_Leg_Repositioning(flexion_angle, fem1, m_meta);
					}
					else{
						pCritical() << "Missing metadata name for Left Knee Repositioning";
					}
					std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
					break;
				}
				case 1:{
					cout << "Starting Right Knee Repositioning\n";
					//Knee Right
					m_meta.setids.clear();
					if (m_meta.hasLandmark("three_yo_knee")){
					
						if (m_meta.hasLandmark("femur_flexion_axis_a_right") && m_meta.hasLandmark("femur_flexion_axis_b_right") && m_meta.hasLandmark("femur_twist_axis_a_right") && m_meta.hasLandmark("femur_twist_axis_b_right") && m_meta.hasLandmark("three_yo_knee") && m_meta.hasLandmark("calf_contours_twist_axis_a_right") && m_meta.hasLandmark("calf_contours_twist_axis_b_right") && m_meta.hasLandmark("femur_anatomical_axis_a_right") && m_meta.hasLandmark("femur_anatomical_axis_b_right")){
							pInfo() << "Right Knee Repositioning starts for angle " << flexion_angle;
							main_repo.Right_Leg_Repositioning_child(flexion_angle, fem, m_meta, &m_meta.m_hbm_contours);
						}
						else{
							pCritical() << "Missing metadata name for Child's Right Knee Repositioning";
						}
					}
					else{
						if (m_meta.hasLandmark("femur_flexion_axis_a_right") && m_meta.hasLandmark("femur_flexion_axis_b_right") && m_meta.hasLandmark("femur_twist_axis_a_right") && m_meta.hasLandmark("femur_twist_axis_b_right") && m_meta.hasGenericmetadata("right_flesh_leg") && m_meta.hasLandmark("calf_contours_twist_axis_a_right") && m_meta.hasLandmark("calf_contours_twist_axis_b_right") && m_meta.hasLandmark("femur_anatomical_axis_a_right") && m_meta.hasLandmark("femur_anatomical_axis_b_right")){
							pInfo() << "Right Knee Repositioning starts for angle " << flexion_angle << endl;
							main_repo.Right_Leg_Repositioning(flexion_angle, fem, m_meta, &m_meta.m_hbm_contours);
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
					std::vector<NodePtr> hip_node_set;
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
					std::cout << "hip_test.size()" << hip_test.size() << std::endl;
					std::cout << "sidnodes.size()" << sidnodes.size() << std::endl;
					std::cout << "tempselector.size()" << tempselector.size() << std::endl;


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

//@				parser.parseHbmSkeleton(fem1, m_meta);



				if (!m_meta.hasGenericmetadata("right_flesh_hand")){
					pInfo() << ERRORMSG << "Missing metadata name right_flesh_hand" << endl;
				}

				if (!m_meta.hasGenericmetadata("right_hand_skeleton")){
					pInfo() << ERRORMSG << "Missing metadata name right_hand_skeleton" << endl;
				}

				if (!m_meta.hasGenericmetadata("radius_right")){
					pInfo() << ERRORMSG << "Missing metadata name radius_right" << endl;
				}

				if (!m_meta.hasGenericmetadata("humerus_right")){
					pInfo() << ERRORMSG << "Missing metadata name humerus_right" << endl;
				}

				if (!m_meta.hasGenericmetadata("ulna_right")){
					pInfo() << ERRORMSG << "Missing metadata name ulna_right" << endl;
				}

				if (!m_meta.hasLandmark("ulna_axis_a_left")){
					pInfo() << ERRORMSG << "Missing metadata name ulna_axis_a_left" << endl;
				}

				if (!m_meta.hasLandmark("ulna_axis_b_left")){
					pInfo() << ERRORMSG << "Missing metadata name ulna_axis_b_left" << endl;
				}

				if (!m_meta.hasLandmark("radius_axis_a_left")){
					pInfo() << ERRORMSG << "Missing metadata name radius_axis_a_left" << endl;
				}
				if (!m_meta.hasLandmark("radius_axis_b_left")){
					pInfo() << ERRORMSG << "Missing metadata name radius_axis_b_left" << endl;
				}

			





				//Elbow
				/*------------------------------------------Twisting ------------------------------------*/
				if (m_meta.hasGenericmetadata("right_flesh_hand") && m_meta.hasGenericmetadata("right_hand_skeleton") && m_meta.hasGenericmetadata("radius_right") && m_meta.hasGenericmetadata("humerus_right") && m_meta.hasGenericmetadata("ulna_right") && m_meta.hasLandmark("ulna_axis_a_left") && m_meta.hasLandmark("ulna_axis_b_left") && m_meta.hasLandmark("radius_axis_a_left") && m_meta.hasLandmark("radius_axis_b_left")){

				std::ofstream logger("twist_elbow.txt");
				double angle = flexion_angle;

				std::set<hbm::Id> radius;
				radius = c_interface.getGenericMetadataNodeids(fem1, m_meta, "radius_right");
				logger << "radius " << radius.size() << std::endl;

				std::set<hbm::Id> ulna;
				ulna = c_interface.getGenericMetadataNodeids(fem1, m_meta, "ulna_right");
				logger << "ulna " << ulna.size() << std::endl;

				std::set<hbm::Id> hand;
				hand = c_interface.getGenericMetadataNodeids(fem1, m_meta, "right_hand_skeleton");
				logger << "hand " << hand.size() << std::endl;

				std::set<hbm::Id> skin;
				skin = c_interface.getGenericMetadataNodeids(fem1, m_meta, "right_flesh_hand");
				logger << "skin " << skin.size() << std::endl;



				std::set<hbm::Id> flesh;

				std::set<hbm::Id> humerus;
				humerus = c_interface.getGenericMetadataNodeids(fem1, m_meta, "humerus_right");
				logger << "humerus " << humerus.size() << std::endl;

				std::set<hbm::Id> tempselector;

				std::string radius_axis_a = "radius_axis_a_left";
				std::string radius_axis_b = "radius_axis_b_left";
				std::string ulna_axis_a = "ulna_axis_a_left";
				std::string ulna_axis_b = "ulna_axis_b_left";

				main_repo.Right_arm_twist( radius_axis_a,  radius_axis_b, ulna_axis_a, ulna_axis_b, angle, radius, ulna, hand, skin, flesh, humerus, fem, fem1, m_meta);



				}
				else{
				pInfo() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << endl;
				}

				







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
				if (m_meta.hasGenericmetadata("right_flesh_hand") && m_meta.hasGenericmetadata("right_hand_skeleton") && m_meta.hasGenericmetadata("radius_right") && m_meta.hasGenericmetadata("humerus_right") && m_meta.hasGenericmetadata("ulna_right")){
					std::ofstream logger("twist_elbow.txt");
					double angle = flexion_angle;

					std::set<hbm::Id> radius;
					radius = c_interface.getGenericMetadataNodeids(fem1, m_meta, "radius_right");
					logger << "radius " << radius.size() << std::endl;

					std::set<hbm::Id> ulna;
					ulna = c_interface.getGenericMetadataNodeids(fem1, m_meta, "ulna_right");
					logger << "ulna " << ulna.size() << std::endl;

					std::set<hbm::Id> hand;
					hand = c_interface.getGenericMetadataNodeids(fem1, m_meta, "right_hand_skeleton");
					logger << "hand " << hand.size() << std::endl;

					std::set<hbm::Id> skin;
					skin = c_interface.getGenericMetadataNodeids(fem1, m_meta, "right_flesh_hand");
					logger << "skin " << skin.size() << std::endl;



					std::set<hbm::Id> flesh;

					std::set<hbm::Id> humerus;
					humerus = c_interface.getGenericMetadataNodeids(fem1, m_meta, "humerus_right");

					std::string flexion_axis_1;
					std::string flexion_axis_2;
					std::vector<hbm::NodePtr> vec_spline_new;
					main_repo.Right_arm_flex(vec_spline_new, flexion_axis_1, flexion_axis_2, angle, radius, ulna, hand, skin, flesh, humerus, fem, fem1, m_meta);
				}
				else{
					pInfo() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << endl;
				}
				//Elbow
				/*------------------------------------------Twisting ------------------------------------*/
			/*	if (m_meta.hasGenericmetadata("right_flesh_hand") && m_meta.hasGenericmetadata("right_hand_skeleton") && m_meta.hasGenericmetadata("radius_right") && m_meta.hasGenericmetadata("humerus_right") && m_meta.hasGenericmetadata("ulna_right") && m_meta.hasLandmark("ulna_axis_a_left") && m_meta.hasLandmark("ulna_axis_b_left") && m_meta.hasLandmark("radius_axis_a_left") && m_meta.hasLandmark("radius_axis_b_left")){
					
					std::ofstream logger("twist_elbow.txt");
					double angle = flexion_angle;	
					
					std::set<hbm::Id> radius;
					radius = c_interface.getGenericMetadataNodeids(fem1, m_meta, "radius_right");
					logger << "radius " << radius.size() << std::endl;

					std::set<hbm::Id> ulna;
					ulna = c_interface.getGenericMetadataNodeids(fem1, m_meta, "ulna_right");
					logger << "ulna " << ulna.size() << std::endl;

					std::set<hbm::Id> hand;
					hand = c_interface.getGenericMetadataNodeids(fem1, m_meta, "right_hand_skeleton");
					logger << "hand " << hand.size() << std::endl;

					std::set<hbm::Id> skin;
					skin = c_interface.getGenericMetadataNodeids(fem1, m_meta, "right_flesh_hand");
					logger << "skin " << skin.size() << std::endl;



					std::set<hbm::Id> flesh;

					std::set<hbm::Id> humerus;
					humerus = c_interface.getGenericMetadataNodeids(fem1, m_meta, "humerus_right");
					logger << "humerus " << humerus.size() << std::endl;
					
					std::set<hbm::Id> tempselector;

					std::string radius_axis_a = "radius_axis_a_left";
					std::string radius_axis_b = "radius_axis_b_left";
					std::string ulna_axis_a = "ulna_axis_a_left";
					std::string ulna_axis_b = "ulna_axis_b_left";

					main_repo.Right_arm_twist( radius_axis_a,  radius_axis_b, ulna_axis_a, ulna_axis_b, angle, radius, ulna, hand, skin, flesh, humerus, fem, fem1, m_meta);



				}
				else{
					pInfo() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << endl;
				}

				*/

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

				if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("Left_full_leg") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a_left") && m_meta.hasLandmark("femur_anatomical_axis_b_left") && m_meta.hasLandmark("tibia_anatomical_axis_a_left") && m_meta.hasLandmark("tibia_anatomical_axis_b_left")){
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
				std::vector<NodePtr> hip_node_set;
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

				std::string name;
				std::cout << "hello" <<std::endl;
//				main_repo.Delaunay_neck_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);
//				std::cout << "head: " << m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
//				std::cout << "neck: " << m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;


				//Knee Left
				m_meta.setids.clear();

				if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("Left_full_leg") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a_left") && m_meta.hasLandmark("femur_anatomical_axis_b_left") && m_meta.hasLandmark("tibia_anatomical_axis_a_left") && m_meta.hasLandmark("tibia_anatomical_axis_b_left")){
					pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle << endl;
//					main_repo.Left_Knee_Spline_Repositioning(flexion_angle, fem1, m_meta);
/////abhi					main_repo.Left_Knee_Spline_RepositioningcontourCL(flexion_angle, fem1, m_meta);
				}
				else{
					pInfo() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << endl;
				}


				break;


			}
			case 6:{

			


				/*

				//Right_Foot
				//right_flesh_leg
				std::ofstream logger("twist_elbow.txt");
				double angle = flexion_angle;

				std::set<hbm::Id> skin;
				skin = c_interface.getGenericMetadataNodeids(fem1, m_meta, "skin_neck_2d");
				logger << "radius " << skin.size() << std::endl;

				std::set<hbm::Id> oct;
				oct = c_interface.getGenericMetadataNodeids(fem1, m_meta, "oct_3d");
				logger << "radius " << oct.size() << std::endl;

				std::set<hbm::Id> c1;
				c1 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c1_3d");
				logger << "radius " << c1.size() << std::endl;

				std::set<hbm::Id> c2;
				c2 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c2_3d");
				logger << "radius " << c2.size() << std::endl;

				std::set<hbm::Id> c3;
				c3 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c3_3d");
				logger << "radius " << c3.size() << std::endl;

				std::set<hbm::Id> c4;
				c4 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c4_3d");
				logger << "radius " << c4.size() << std::endl;

				std::set<hbm::Id> c5;
				c5 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c5_3d");
				logger << "radius " << c5.size() << std::endl;

				std::set<hbm::Id> c6;
				c6 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c6_3d");
				logger << "radius " << c6.size() << std::endl;

				std::set<hbm::Id> c7;
				c7 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c7_3d");
				logger << "radius " << c7.size() << std::endl;

				std::set<hbm::Id> t1;
				t1 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "t1_3d");
				logger << "radius " << t1.size() << std::endl;

				std::set<hbm::Id> head;
				head = c_interface.getGenericMetadataNodeids(fem1, m_meta, "full_head_3d_2d");
				logger << "head " << head.size() << std::endl;

				std::set<hbm::Id> neck_fleshID;
				neck_fleshID = c_interface.getGenericMetadataNodeids(fem1, m_meta, "neck_flesh");
				logger << "neck " << neck_fleshID.size() << std::endl;

				head.insert(neck_fleshID.begin(), neck_fleshID.end());
				logger << "head new" << head.size() << std::endl;

				*/

/////				main_repo.cervicalSpinePredict(angle, skin, oct, c1, c2, c3, c4, c5, c6, c7, t1, head, fem, fem1, m_meta);
			





/*				std::set<hbm::Id> neck_skinID;
				Entity const& entity = Context::instance().project().model().metadata().entity("Skin_Thorax");
				
				neck_skinID = repo.getnodesbypart(entity, neck_skinID, fem);
				logger << "head " << neck_skinID.size() << std::endl;
				*/
//				main_repo.neck_lateral4(angle,  skin, oct, c1, c2, c3, c4, c5, c6, c7, t1, head, neck_fleshID, fem, fem1, m_meta);

				/*after testing add these*/
//				main_repo.neck_lateralContours(angle, oct, c1, c2, c3, c4, c5, c6, c7, t1, fem, fem1, m_meta);


				


/////				main_repo.Delaunay_neck_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);
				/*after testing add these*/

//				main_repo.neck_lateral4(angle, skin, oct, c1, c2, c3, c4, c5, c6, c7, t1, head, neck_fleshID, fem, fem1, m_meta);

				/*
				if (m_meta.hasLandmark("foot_flexion_axis_a_right") && m_meta.hasLandmark("foot_flexion_axis_b_right") && m_meta.hasGenericmetadata("Right_Foot")){
					pInfo() << "Right Foot Repositioning starts for angle " << flexion_angle << endl;
					main_repo.rightFootRepos(flexion_angle, fem1, m_meta);
				}
				else{
					pInfo() << ERRORMSG << "missing metadata name" << endl;
				}*/



				break;
			}
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			}
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
			MODIFIED_STATE = true;
			std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
		}
#endif




		





		void ContourDeformation::deformContours(){
			
			double flexion_angle = reposAngle;
//			MAPPING_REPOSITIONING = true;

			pInfo() << INFO << "Angle : " << reposAngle << endl;
			switch (reposFunc){

				// Knee 
			case 1:{
				pInfo() << INFO << " Knee main jo bhi ho";
				// Flexion
				pInfo() << "Flexion";
				switch (reposSide){
					// Left
				case 0:{
					pInfo() << "Left knee " << endl;
				
						if (!m_meta.hasLandmark("femur_flexion_axis_a"))
						{
							pCritical() << "Missing femur_flexion_axis_a landmark";
						}
						else if (!m_meta.hasLandmark("femur_flexion_axis_b"))
						{
							pCritical() << "Missing femur_flexion_axis_b landmark";
						}
						else if (!m_meta.hasLandmark("femur_twist_axis_a"))
						{
							pCritical() << "Missing femur_twist_axis_a landmark";
						}
						else if (!m_meta.hasLandmark("femur_twist_axis_b"))
						{
							pCritical() << "Missing femur_twist_axis_b landmark";
						}
						else if (!m_meta.hasLandmark("thighl_distal"))
						{
							pCritical() << "Missing thighl_distal landmark";
						}
						else if (!m_meta.hasLandmark("thighl_proximal"))
						{
							pCritical() << "Missing thighl_proximal landmark";
						}
						else if (!m_meta.hasLandmark("lowerleg_distal"))
						{
							pCritical() << "Missing lowerleg_distal landmark";
						}
						else if (!m_meta.hasLandmark("lowerleg_proximal"))
						{
							pCritical() << "Missing lowerleg_proximal landmark";
						}
						else if (!m_meta.hasEntity("Left_full_leg"))
						{
							pCritical() << "Missing Left_full_leg entity";
						}
						else
						{
							pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle;

#ifdef CONTOUR_INPUT
							main_repo.Left_Leg_Repositioning(flexion_angle, fem1, m_meta);
#endif
#ifdef CONTOUR_INPUT_SPLINE
							main_repo.Left_Knee_Spline_Repositioning(flexion_angle, fem1, m_meta);
#endif

							std::vector<std::string> landmarkvec;
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(0));
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(1));

							double angle = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->joint_splinet1, m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->joint_splinet2);
							m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointangle = angle;
							pInfo() << angle;
//							flexion_angle = 58.328 - flexion_angle;
							double angle_limit = angle + flexion_angle;

							if (angle_limit > 180){
								flexion_angle = 180 - angle;
							}
							else if (angle_limit < 120){
								flexion_angle = 120 - angle;
							}
							pInfo() << "flexion angle " << flexion_angle;
							main_repo.Left_Knee_Spline_RepositioningcontourCL(flexion_angle, fem1, m_meta);
						}
						


					std::cout << __FUNCTION__ << "  " << __LINE__ << std::endl;
					break;
					
				}
					   // Right
				case 1:{
					pInfo() << "Right " << endl;

					if (!m_meta.hasLandmark("femur_flexion_axis_a_right"))
					{
						pCritical() << "Missing femur_flexion_axis_a_right landmark";
					}
					else if (!m_meta.hasLandmark("femur_flexion_axis_b_right"))
					{
						pCritical() << "Missing femur_flexion_axis_b_right landmark";
					}
					else if (!m_meta.hasLandmark("femur_twist_axis_a_right"))
					{
						pCritical() << "Missing femur_twist_axis_a_right landmark";
				    }
					else if (!m_meta.hasLandmark("femur_twist_axis_b_right"))
					{
						pCritical() << "Missing femur_twist_axis_b_right landmark";
					}
					else if (!m_meta.hasLandmark("calf_contours_twist_axis_a_right")){
						pCritical() << "Missing calf_contours_twist_axis_a_right landmark";
					}
					else if (!m_meta.hasLandmark("calf_contours_twist_axis_b_right")){
						pCritical() << "Missing calf_contours_twist_axis_b_right landmark";
					}
					else if (!m_meta.hasLandmark("femur_anatomical_axis_a_right")){
						pCritical() << "Missing femur_anatomical_axis_a_right landmark";
					}
					else if (!m_meta.hasLandmark("femur_anatomical_axis_b_right")){
						pCritical() << "Missing femur_anatomical_axis_b_right landmark";
					}
					else if (!m_meta.hasLandmark("thighr_distal"))
					{
						pCritical() << "Missing thighr_distal landmark";
					}
					else if (!m_meta.hasLandmark("thighr_proximal"))
					{
						pCritical() << "Missing thighr_proximal landmark";
					}
					else if (!m_meta.hasLandmark("ankletocalfr_distal"))
					{
						pCritical() << "Missing ankletocalfr_distal landmark";
					}
					else if (!m_meta.hasLandmark("ankletocalfr_proximal"))
					{
						pCritical() << "Missing ankletocalfr_proximal landmark";
					}
					else if (!m_meta.hasEntity("Right_full_leg"))
					{
						pCritical() << "Missing Right_full_leg entity";
					}
					else{
#ifdef CONTOUR_INPUT
						main_repo.Right_Leg_Repositioning(flexion_angle, fem, m_meta, &m_meta.m_hbm_contours);
						SId nid_content_right_leg;
						if (m_meta.hasGenericmetadata("right_flesh_leg"))
						{
							VId idgroupe = m_meta.genericmetadata("right_flesh_leg").get_groupNode();
							for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
								nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
						}
						main_repo.Delaunay_Right_Leg_Repositioning(&nid_content_right_leg, fem1, m_meta, MAPPING_REPOSITIONING);
#endif


						std::vector<std::string> landmarkvec;
						landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(0));
						landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(1));

						double angle = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->joint_splinet1, m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->joint_splinet2);
						m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointangle = angle;
						pInfo() << angle;
						pInfo() << "parse angle" << m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointangle;
						//							flexion_angle = 58.328 - flexion_angle;
						double angle_limit = angle + flexion_angle;

						if (angle_limit > 180){
							flexion_angle = 180 - angle;
						}
						else if (angle_limit < 100){
							flexion_angle = 100 - angle;
						}
						pInfo() << "flexion angle " << flexion_angle;
						flexion_angle = -flexion_angle;
						main_repo.Right_Knee_Spline_RepositioningcontourCL(flexion_angle, fem1, m_meta);
//						main_repo.Delaunay_Right_Leg_Repositioning(&nid_content_right_leg, fem1, m_meta, MAPPING_REPOSITIONING);

						pInfo() << "Right Knee Repositioning ends for angle " << flexion_angle;

					}


					break;

				}
				}
				break;
			}

				   // Ankle 
			case 2:{
				pInfo() << INFO << " Ankle ";
				switch (reposType){
					//Flexion 
				case 0:{
					pInfo() << "Flexion";
					switch (reposSide){
						//Left
					case 0:{
						pInfo() << "Left " << endl;

						if (!m_meta.hasLandmark("foot_flexion_axis_a_left"))
						{
							pCritical() << "Missing foot_flexion_axis_a_left landmark";
						}
						else if (!m_meta.hasLandmark("foot_flexion_axis_b_left"))
						{
							pCritical() << "Missing foot_flexion_axis_b_left landmark";
						}
						else if (!m_meta.hasLandmark("lowerleg_distal"))
						{
							pCritical() << "Missing lowerleg_distal landmark";
						}
						else if (!m_meta.hasLandmark("lowerleg_proximal"))
						{
							pCritical() << "Missing lowerleg_proximal landmark";
						}
						else if (!m_meta.hasLandmark("footl_proximal")){
							pCritical() << "Missing footl_proximal landmark";
						}
						else if (!m_meta.hasLandmark("footl_distal")){
							pCritical() << "Missing footl_distal landmark";
						}
						else if (!m_meta.hasGenericmetadata("Left_FootFlesh"))
						{
							pCritical() << "Missing Left_FootFlesh entity";
						}
						else{
							pInfo() << "Left Foot Repositioning starts for angle " << flexion_angle << endl;
							std::vector<std::string> landmarkvec;
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(0));
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(1));

							double angle = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->joint_splinet1, m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->joint_splinet2);
							m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointangle = angle;
							pInfo() << "Absolute angle" << angle;
							//							flexion_angle = 58.328 - flexion_angle;
							double angle_limit = angle + flexion_angle;

							if (angle_limit > 126){
								flexion_angle = 180 - angle;
							}
							else if (angle_limit < 81){
								flexion_angle = 81 - angle;
							}
							
							pInfo() << "flexion angle " << flexion_angle;
							main_repo.leftFootReposContourCl(flexion_angle, fem1, m_meta);

						}


						break;
					}
						   //Right
					case 1:{
						pInfo() << "Right " << endl;


						if (!m_meta.hasLandmark("foot_flexion_axis_a_right"))
						{
							pCritical() << "Missing foot_flexion_axis_a_right landmark";
						}
						else if (!m_meta.hasLandmark("foot_flexion_axis_b_right"))
						{
							pCritical() << "Missing foot_flexion_axis_b_right landmark";
						}
						else if (!m_meta.hasLandmark("ankletocalfr_distal"))
						{
							pCritical() << "Missing ankletocalfr_distal landmark";
						}
						else if (!m_meta.hasLandmark("ankletocalfr_proximal"))
						{
							pCritical() << "Missing ankletocalfr_proximal landmark";
						}
						else if (!m_meta.hasLandmark("footr_proximal")){
							pCritical() << "Missing footr_proximal landmark";
						}
						else if (!m_meta.hasLandmark("footr_distal")){
							pCritical() << "Missing footr_distal landmark";
						}
						else if (!m_meta.hasGenericmetadata("Right_Foot"))
						{
							pCritical() << "Missing Right_Foot genericmetadata";
						}
						else{
							std::vector<std::string> landmarkvec;
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(0));
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(1));

							double angle = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->joint_splinet1, m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->joint_splinet2);
							m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->jointangle;
							pInfo() << "Absolute angle" << angle;
							//							flexion_angle = 58.328 - flexion_angle;
							double angle_limit = angle + flexion_angle;

							if (angle_limit > 126){
								flexion_angle = 180 - angle;
							}
							else if (angle_limit < 81){
								flexion_angle = 81 - angle;
							}
							flexion_angle = -flexion_angle;
							pInfo() << "Right Foot Repositioning starts for angle " << flexion_angle << endl;
							main_repo.rightFootReposContourCl(flexion_angle, fem1, m_meta);
						}


		

						break;
					}
					}
					break;
				}

					   // twisting
				case 2:{
					pInfo() << " twisting ";
					switch (reposSide){
						//Left
					case 0:{
						pInfo() << "Left " << endl;
						
						if (!m_meta.hasLandmark("foot_flexion_axis_a_left"))
						{
							pCritical() << "Missing foot_flexion_axis_a_left landmark";
						}
						else if (!m_meta.hasLandmark("foot_flexion_axis_b_left"))
						{
							pCritical() << "Missing foot_flexion_axis_b_left landmark";
						}
						else if (!m_meta.hasLandmark("foot_twist_axis_b_left"))
						{
							pCritical() << "Missing foot_twist_axis_b_left landmark";
						}
						else if (!m_meta.hasLandmark("lowerleg_distal"))
						{
							pCritical() << "Missing lowerleg_distal landmark";
						}
						else if (!m_meta.hasLandmark("lowerleg_proximal"))
						{
							pCritical() << "Missing lowerleg_proximal landmark";
						}
						else if (!m_meta.hasLandmark("footl_proximal")){
							pCritical() << "Missing footl_proximal landmark";
						}
						else if (!m_meta.hasLandmark("footl_distal")){
							pCritical() << "Missing footl_distal landmark";
						}
						else if (!m_meta.hasGenericmetadata("Left_FootFlesh"))
						{
							pCritical() << "Missing Left_FootFlesh entity";
						}
						else{

							pInfo() << "Left Foot Repositioning starts for angle " << flexion_angle << endl;
							main_repo.leftFootTwistContourCl(flexion_angle, fem1, m_meta);

						}
			
						break;
					}
						   //right
					case 1:{
						pInfo() << "Right " << endl;
						if (!m_meta.hasLandmark("foot_flexion_axis_a_right"))
						{
							pCritical() << "Missing foot_flexion_axis_a_right landmark";
						}
						else if (!m_meta.hasLandmark("foot_flexion_axis_b_right"))
						{
							pCritical() << "Missing foot_flexion_axis_b_right landmark";
						}
						else if (!m_meta.hasLandmark("foot_twist_axis_b_right"))
						{
							pCritical() << "Missing foot_twist_axis_b_right landmark";
						}
						else if (!m_meta.hasLandmark("ankletocalfr_distal"))
						{
							pCritical() << "Missing ankletocalfr_distal landmark";
						}
						else if (!m_meta.hasLandmark("ankletocalfr_proximal"))
						{
							pCritical() << "Missing ankletocalfr_proximal landmark";
						}
						else if (!m_meta.hasLandmark("footr_proximal")){
							pCritical() << "Missing footr_proximal landmark";
						}
						else if (!m_meta.hasLandmark("footr_distal")){
							pCritical() << "Missing footr_distal landmark";
						}
						else if (!m_meta.hasGenericmetadata("Right_Foot"))
						{
							pCritical() << "Missing Right_Foot genericmetadata";
						}
						else{

							pInfo() << "Right Foot twisting starts for angle " << flexion_angle << endl;
							main_repo.rightFootTwistContourCl(flexion_angle, fem1, m_meta);

						}
						break;
					}
					}
					break;
				}
				}
				break;
			}

				   // Hip
			case 3:{
				pInfo() << INFO << " Hip ";
				switch (reposType){
					//Flexion 
				case 0:{
					pInfo() << "Flexion";
					switch (reposSide){
						//Left
					case 0:{
						pInfo() << "Left " << endl;

						if (!m_meta.hasLandmark("flexion_axis_hip_a"))
						{
							pCritical() << "Missing flexion_axis_hip_a landmark";
						}
						else if (!m_meta.hasLandmark("flexion_axis_hip_b"))
						{
							pCritical() << "Missing flexion_axis_hip_b landmark";
						}
						else if (!m_meta.hasEntity("hip_part_set"))
						{
							pCritical() << "Missing hip_part_set entity";
						}
						else if (!m_meta.hasEntity("lower_full_leg_hip"))
						{
							pCritical() << "Missing lower_full_leg_hip entity";
						}
						else{

							std::vector<std::string> landmarkvec;
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->flexionaxeslandmarks.at(0));
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->flexionaxeslandmarks.at(1));
							pInfo() << m_meta.ctrl_line.root->childrenjts.at(1)->name;

//							double angle = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, "torso_proximal", "thighl_distal");
							double angle = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, m_meta.ctrl_line.root->childrenjts.at(1)->joint_splinet1, m_meta.ctrl_line.root->childrenjts.at(1)->joint_splinet2);
							m_meta.ctrl_line.root->childrenjts.at(1)->jointangle = angle;;
							pInfo() << "Absolute angle" << angle;
							//							flexion_angle = 58.328 - flexion_angle;
							double angle_limit = angle + flexion_angle;

							
							if (angle_limit > 180){
								flexion_angle = 180 - angle;
							}
							else if (angle_limit < 100){
								flexion_angle = 100 - angle;
							}
							
							flexion_angle = -flexion_angle;

							pInfo() << "Left Hip Repositioning starts for angle " << flexion_angle;


							pInfo() << "Left Hip Repositioning ends for angle " << flexion_angle;


						}


						//Hip


						break;
					}
						   //Right
					case 1:{
						pInfo() << "Right " << endl;
						if (!m_meta.hasLandmark("flexion_axis_hip_a"))
						{
							pCritical() << "Missing flexion_axis_hip_a landmark";
						}
						else if (!m_meta.hasLandmark("flexion_axis_hip_b"))
						{
							pCritical() << "Missing flexion_axis_hip_b landmark";
						}
						else if (!m_meta.hasEntity("hip_part_set"))
						{
							pCritical() << "Missing hip_part_set entity";
						}
						else if (!m_meta.hasEntity("lower_full_leg_hip"))
						{
							pCritical() << "Missing lower_full_leg_hip entity";
						}
						else{
							pInfo() << "Right Hip Repositioning starts for angle " << flexion_angle;

							std::vector<std::string> landmarkvec;
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->flexionaxeslandmarks.at(0));
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(1)->flexionaxeslandmarks.at(1));
							pInfo() << m_meta.ctrl_line.root->childrenjts.at(1)->name;

//							double angle = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, "torso_proximal", "thighr_distal");
							double angle = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, m_meta.ctrl_line.root->childrenjts.at(1)->joint_splinet1, m_meta.ctrl_line.root->childrenjts.at(1)->joint_splinet2);
							m_meta.ctrl_line.root->childrenjts.at(1)->jointangle = angle;;
							pInfo() << "Absolute angle" << angle;
							//							flexion_angle = 58.328 - flexion_angle;
							double angle_limit = angle + flexion_angle;


							if (angle_limit > 180){
								flexion_angle = 180 - angle;
							}
							else if (angle_limit < 100){
								flexion_angle = 100 - angle;
							}


	

							pInfo() << "Right Hip Repositioning ends for angle " << flexion_angle;
						}
						break;
					}
					}
					break;
				}

					   //Abduction
				case 1:{
					pInfo() << " Abduction ";
					switch (reposSide){
						//Left
					case 0:{
						pInfo() << "Left " << endl;

						if (!m_meta.hasLandmark("flexion_axis_hip_a"))
						{
							pCritical() << "Missing flexion_axis_hip_a landmark";
						}
						else if (!m_meta.hasLandmark("flexion_axis_hip_b"))
						{
							pCritical() << "Missing flexion_axis_hip_b landmark";
						}
						else if (!m_meta.hasEntity("hip_part_set"))
						{
							pCritical() << "Missing hip_part_set entity";
						}
						else if (!m_meta.hasEntity("lower_full_leg_hip"))
						{
							pCritical() << "Missing lower_full_leg_hip entity";
						}
						else{



							pInfo() << "Left Hip Repositioning starts for angle " << flexion_angle;


							pInfo() << "Left Hip Repositioning ends for angle " << flexion_angle;


						}

						break;
					}
						   //Right
					case 1:{
						pInfo() << "Right " << endl;
						if (!m_meta.hasLandmark("flexion_axis_hip_a"))
						{
							pCritical() << "Missing flexion_axis_hip_a landmark";
						}
						else if (!m_meta.hasLandmark("flexion_axis_hip_b"))
						{
							pCritical() << "Missing flexion_axis_hip_b landmark";
						}
						else if (!m_meta.hasEntity("hip_part_set"))
						{
							pCritical() << "Missing hip_part_set entity";
						}
						else if (!m_meta.hasEntity("lower_full_leg_hip"))
						{
							pCritical() << "Missing lower_full_leg_hip entity";
						}
						else{



							pInfo() << "Right Hip Abduction starts for angle " << flexion_angle;


							pInfo() << "Right Hip Abduction ends for angle " << flexion_angle;


						}

						break;
					}
					}
					break;
				}

					   // twisting
				case 2:{
					pInfo() << " Twisting ";
					switch (reposSide){
						//Left
					case 0:{
						pInfo() << "Left " << endl;

						if (!m_meta.hasLandmark("flexion_axis_hip_a"))
						{
							pCritical() << "Missing flexion_axis_hip_a landmark";
						}
						else if (!m_meta.hasLandmark("flexion_axis_hip_b"))
						{
							pCritical() << "Missing flexion_axis_hip_b landmark";
						}
						else if (!m_meta.hasEntity("hip_part_set"))
						{
							pCritical() << "Missing hip_part_set entity";
						}
						else if (!m_meta.hasEntity("lower_full_leg_hip"))
						{
							pCritical() << "Missing lower_full_leg_hip entity";
						}
						else{
							pInfo() << "Left Hip Repositioning starts for angle " << flexion_angle;


							pInfo() << "Left Hip Repositioning ends for angle " << flexion_angle;


						}

						break;
					}
						   //right
					case 1:{
						pInfo() << "Right " << endl;
						if (!m_meta.hasLandmark("flexion_axis_hip_a"))
						{
							pCritical() << "Missing flexion_axis_hip_a landmark";
						}
						else if (!m_meta.hasLandmark("flexion_axis_hip_b"))
						{
							pCritical() << "Missing flexion_axis_hip_b landmark";
						}
						else if (!m_meta.hasEntity("hip_part_set"))
						{
							pCritical() << "Missing hip_part_set entity";
						}
						else if (!m_meta.hasEntity("lower_full_leg_hip"))
						{
							pCritical() << "Missing lower_full_leg_hip entity";
						}
						else{
							pInfo() << "Right Hip Twisting starts for angle " << flexion_angle;


							pInfo() << "Right Hip Twisting ends for angle " << flexion_angle;


						}

						break;
					}
					}
					break;
				}
				}
				break;
			}

				   // Neck 
			case 4:{
				pInfo() << INFO << " Neck " << endl;



				switch (reposType){
					//Flexion 
				case 0:{
					pInfo() << "Flexion / Extension of Cervical Region";
					
					if (!m_meta.hasEntity("Atlas"))
					{
						pCritical() << "Missing Atlas entity";
					}
					else if (!m_meta.hasEntity("Axis"))
					{
						pCritical() << "Missing Axis entity";
					}
					else if (!m_meta.hasEntity("Third_cervical_vertebra"))
					{
						pCritical() << "Missing Third_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Fourth_cervical_vertebra"))
					{
						pCritical() << "Missing Fourth_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Fifth_cervical_vertebra"))
					{
						pCritical() << "Missing Fifth_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Sixth_cervical_vertebra"))
					{
						pCritical() << "Missing Sixth_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Seventh_cervical_vertebra"))
					{
						pCritical() << "Missing Seventh_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("First_thoracic_vertebra"))
					{
						pCritical() << "Missing First_thoracic_vertebra entity";
					}
					else{
						//					main_repo.CervicalVertebraeTwist(flexion_angle, &cstore, &all_nodes, fem1, m_meta);

						vector<vector<NodePtr> > all_nodes; ///all vertebrae nodes
						vector<NodePtr > cstore;  /// contains centroids of vertebrae
						main_repo.CervicalVertebraeEntityFlexion(flexion_angle, &cstore, &all_nodes, fem1, fem, m_meta);
						pInfo() << "Vertebrae and skull moved by " << flexion_angle << "about an axis passing through the centroid of T1 in segital plane";
						pInfo() << "Contours moved by " << flexion_angle << "about an axis passing through the centroid of T1 in segital plane";
						//						main_repo.NeckFlexionExtensionContourCl(flexion_angle, &cstore, &all_nodes, fem1, m_meta);   /// contour deformation


					}

					break;
				}

					   //Lateral Rotation(twisting)
				case 2:{
					pInfo() << " Lateral Rotation ";
					if (!m_meta.hasEntity("Atlas"))
					{
						pCritical() << "Missing Atlas entity";
					}
					else if (!m_meta.hasEntity("Axis"))
					{
						pCritical() << "Missing Axis entity";
					}
					else if (!m_meta.hasEntity("Third_cervical_vertebra"))
					{
						pCritical() << "Missing Third_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Fourth_cervical_vertebra"))
					{
						pCritical() << "Missing Fourth_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Fifth_cervical_vertebra"))
					{
						pCritical() << "Missing Fifth_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Sixth_cervical_vertebra"))
					{
						pCritical() << "Missing Sixth_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Seventh_cervical_vertebra"))
					{
						pCritical() << "Missing Seventh_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("First_thoracic_vertebra"))
					{
						pCritical() << "Missing First_thoracic_vertebra entity";
					}
					else{
						vector<vector<NodePtr> > all_nodes; ///all vertebrae nodes
						vector<NodePtr > cstore;  /// contains centroids of vertebrae
						main_repo.CervicalVertebraeTwist(flexion_angle, &cstore, &all_nodes, fem1, m_meta);
						main_repo.NeckLateralRotation(flexion_angle, &cstore, &all_nodes, fem1, m_meta);   /// contour deformation
					}
					break;
				}

					   // Lateral Flexion  
				case 3:{
					pInfo() << " Lateral Rotation ";
					if (!m_meta.hasEntity("Atlas"))
					{
						pCritical() << "Missing Atlas entity";
					}
					else if (!m_meta.hasEntity("Axis"))
					{
						pCritical() << "Missing Axis entity";
					}
					else if (!m_meta.hasEntity("Third_cervical_vertebra"))
					{
						pCritical() << "Missing Third_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Fourth_cervical_vertebra"))
					{
						pCritical() << "Missing Fourth_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Fifth_cervical_vertebra"))
					{
						pCritical() << "Missing Fifth_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Sixth_cervical_vertebra"))
					{
						pCritical() << "Missing Sixth_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("Seventh_cervical_vertebra"))
					{
						pCritical() << "Missing Seventh_cervical_vertebra entity";
					}
					else if (!m_meta.hasEntity("First_thoracic_vertebra"))
					{
						pCritical() << "Missing First_thoracic_vertebra entity";
					}
					else{
						pInfo() << "Neck Lateral Flexion of Contours start";
						vector<vector<NodePtr> > all_nodes; ///all vertebrae nodes
						vector<NodePtr > cstore;  /// contains centroids of vertebrae
						main_repo.CervicalVertebraeEntityLateral(flexion_angle, &cstore, &all_nodes, fem1, fem, m_meta);
//						main_repo.NeckLateralFlexion(flexion_angle, &cstore, &all_nodes, fem1, m_meta);   /// contour deformation
					}

					break;
				}
				}
				break;
			}

				   // Elbow
			case 5:{
				pInfo() << INFO << " Elbow ";
				switch (reposType){
					//Flexion 
				case 0:{
					pInfo() << "Flexion";
					switch (reposSide){
						//Left
					case 0:{
						pInfo() << "Left " << endl;

						if (!m_meta.hasEntity("Left_radius"))
						{
							pCritical() << "Missing Left_radius entity";
						}
						else if (!m_meta.hasEntity("Left_ulna"))
						{
							pCritical() << "Missing Left_ulna entity";
						}
						else if (!m_meta.hasEntity("Left_hand_skeleton"))
						{
							pCritical() << "Missing Left_hand_skeleton entity";
						}
						else if (!m_meta.hasEntity("Left_humerus"))
						{
							pCritical() << "Missing Left_humerus entity";
						}
						else if (!m_meta.hasGenericmetadata("Left_arm_Flesh"))
						{
							pCritical() << "Missing Left_arm_Flesh genericmetadata";
						}
						else{
							pInfo() << "Left Elbow Flexion of Contours starts";
							flexion_angle = -flexion_angle;
							std::vector<std::string> landmarkvec;
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(0));
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(1));

							double angle1 = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, "upperarml_proximal", "forearml_distal");
							pInfo() << "Absolute angle" << angle1;
							//							flexion_angle = 58.328 - flexion_angle;
							double angle_limit = angle1 + flexion_angle;

							if (angle_limit > 160){
								flexion_angle = 160 - angle1;
							}
							else if (angle_limit < 85){
								flexion_angle = 85 - angle1;
							}
							double angle = flexion_angle;
							pInfo() << "Flexion angle" << angle;
							main_repo.LeftElbowBoneRepos(angle, fem1, fem, m_meta);   /// Bone Repositioning
							main_repo.LeftElbowContourCL(angle, fem1, m_meta);

						}




						break;
					}
						   //Right
					case 1:{
						pInfo() << "Right " << endl;
						if (!m_meta.hasEntity("Right_radius"))
						{
							pCritical() << "Missing Right_radius entity";
						}
						else if (!m_meta.hasEntity("Right_ulna"))
						{
							pCritical() << "Missing Right_ulna entity";
						}
						else if (!m_meta.hasEntity("Right_hand_skeleton"))
						{
							pCritical() << "Missing Right_hand_skeleton entity";
						}
						else if (!m_meta.hasEntity("Right_humerus"))
						{
							pCritical() << "Missing Right_humerus entity";
						}
						else if (!m_meta.hasGenericmetadata("Right_arm_Flesh"))
						{
							pCritical() << "Missing Right_arm_Flesh genericmetadata";
						}
						else{
							flexion_angle = -flexion_angle;
							std::vector<std::string> landmarkvec;
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(0));
							landmarkvec.push_back(m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(2)->childbodyregion->childrenjts.at(0)->flexionaxeslandmarks.at(1));

							double angle1 = comptargets.computeJointAngle(m_meta, fem1, landmarkvec, "upperarmr_proximal", "forearmr_distal");
							pInfo() << "Absolute angle" << angle1;
							//							flexion_angle = 58.328 - flexion_angle;
							double angle_limit = angle1 + flexion_angle;

							if (angle_limit > 150){
								flexion_angle = 150 - angle1;
							}
							else if (angle_limit < 85){
								flexion_angle = 85 - angle1;
							}
							double angle = flexion_angle;
							pInfo() << "Flexion angle" << angle;
							main_repo.RightElbowBoneRepos(angle, fem1, fem, m_meta);   /// Bone Repositioning
							main_repo.RightElbowContourCL(angle, fem1, m_meta);

						}





						break;
					}
					}
					break;
				}

					   // twisting
				case 2:{
					pInfo() << " Twisting ";
					switch (reposSide){
						//Left
					case 0:{
						pInfo() << "Left " << endl;
						if (!m_meta.hasEntity("Left_radius"))
						{
							pCritical() << "Missing Left_radius entity";
						}
						else if (!m_meta.hasEntity("Left_ulna"))
						{
							pCritical() << "Missing Left_ulna entity";
						}
						else if (!m_meta.hasEntity("Left_hand_skeleton"))
						{
							pCritical() << "Missing Left_hand_skeleton entity";
						}
						else if (!m_meta.hasEntity("Left_humerus"))
						{
							pCritical() << "Missing Left_humerus entity";
						}
						else if (!m_meta.hasGenericmetadata("Left_arm_Flesh"))
						{
							pCritical() << "Missing Left_arm_Flesh genericmetadata";
						}
						else{
							double angle = flexion_angle;

							main_repo.LeftElbowTwist(angle, fem, fem1, m_meta);

							main_repo.LeftElbowTwistContourCL(angle, fem1, m_meta);
						}
						break;
					}
						   //right
					case 1:{
						pInfo() << "Right " << endl;

#ifdef NOCONTOUR

						//Elbow
						/*------------------------------------------Twisting ------------------------------------*/
						if (m_meta.hasGenericmetadata("Right_arm_Flesh") && m_meta.hasGenericmetadata("right_hand_skeleton") && m_meta.hasGenericmetadata("radius_right") && m_meta.hasGenericmetadata("humerus_right") && m_meta.hasGenericmetadata("ulna_right") && m_meta.hasLandmark("ulna_axis_a_left") && m_meta.hasLandmark("ulna_axis_b_left") && m_meta.hasLandmark("radius_axis_a_left") && m_meta.hasLandmark("radius_axis_b_left")){

							std::ofstream logger("twist_elbow.txt");
							double angle = flexion_angle;

							VId radius, ulna, hand, humerus;
							m_meta.entity("Right_radius").getEntityNodesIds(fem, radius);
							m_meta.entity("Right_ulna").getEntityNodesIds(fem, ulna);
							m_meta.entity("Right_hand_skeleton").getEntityNodesIds(fem, hand);
							m_meta.entity("Right_humerus").getEntityNodesIds(fem, humerus);

							std::set<hbm::Id> radiusID(radius.begin(),radius.end());
							std::set<hbm::Id> ulnaID(ulna.begin(),ulna.end());
							std::set<hbm::Id> handID(hand.begin(),hand.end());
							std::set<hbm::Id> humerusID(humerus.begin(),humerus.end());



							std::set<hbm::Id> skin;
							skin = c_interface.getGenericMetadataNodeids(fem1, m_meta, "Right_arm_Flesh");
							logger << "skin " << skin.size() << std::endl;



							std::set<hbm::Id> flesh;

		

							std::set<hbm::Id> tempselector;

							std::string radius_axis_a = "radius_axis_a_right";
							std::string radius_axis_b = "radius_axis_b_right";
							std::string ulna_axis_a = "ulna_axis_a_right";
							std::string ulna_axis_b = "ulna_axis_b_right";

							main_repo.Right_arm_twist(radius_axis_a, radius_axis_b, ulna_axis_a, ulna_axis_b, angle, radiusID, ulnaID, handID, skin, flesh, humerusID, fem, fem1, m_meta);



						}
						else{
							pInfo() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << endl;
						}
#endif
						pInfo() << "Left " << endl;
						if (!m_meta.hasEntity("Right_radius"))
						{
							pCritical() << "Missing Right_radius entity";
						}
						else if (!m_meta.hasEntity("Right_ulna"))
						{
							pCritical() << "Missing Right_ulna entity";
						}
						else if (!m_meta.hasEntity("Right_hand_skeleton"))
						{
							pCritical() << "Missing Right_hand_skeleton entity";
						}
						else if (!m_meta.hasEntity("Right_humerus"))
						{
							pCritical() << "Missing Right_humerus entity";
						}
						else if (!m_meta.hasGenericmetadata("Right_arm_Flesh"))
						{
							pCritical() << "Missing Right_arm_Flesh genericmetadata";
						}
						else{

							std::ofstream logger("twist_elbow.txt");
							double angle = flexion_angle;

							//							main_repo.Right_arm_twist(radius_axis_a, radius_axis_b, ulna_axis_a, ulna_axis_b, angle, radius, ulna, hand, skin, flesh, humerus, fem, fem1, m_meta);
							main_repo.RightElbowTwist(angle, fem, fem1, m_meta);

							main_repo.RightElbowTwistContourCL(angle, fem1, m_meta);

						}

						break;
					}
					}
					break;
				}
				}
				break;
			}

			case 6:	{
				pInfo() << INFO << " Wrist ";
				switch (reposSide){
				case 0:{
					pInfo() << "Left " << endl;

					if (!m_meta.hasEntity("Left_hand_skeleton")){
						pInfo() << ERRORMSG << "Missing Left_hand_skeleton entity" << endl;
					}
					else if(!m_meta.hasLandmark("wrist_flexion_axis_a_left")){
						pInfo() << ERRORMSG << "Missing wrist_flexion_axis_a_left landmark" << endl;
					}
					else if (!m_meta.hasLandmark("wrist_flexion_axis_b_left")){
						pInfo() << ERRORMSG << "Missing wrist_flexion_axis_b_left landmark" << endl;
					}
					else if (!m_meta.hasGenericmetadata("Left_hand_flesh")){
						pInfo() << ERRORMSG << "Missing Left_hand_flesh genericmetadata" << endl;
					}

					else{
						double angle = flexion_angle;
						main_repo.LeftWristFlexion(angle, fem1, fem, m_meta);   /// Bone Repositioning
						main_repo.LeftWristFlexionContourCL(angle, fem1, m_meta);  ///main repo
//						main_repo.DelaunayLeftWrist(fem1, m_meta, MAPPING_REPOSITIONING);
					}

					
					

					
					break;
				}
				case 1:{
					pInfo() << "Right " << endl;
					if (!m_meta.hasEntity("Right_hand_skeleton")){
						pInfo() << ERRORMSG << "Missing Right_hand_skeleton entity" << endl;
					}
					else if (!m_meta.hasLandmark("wrist_flexion_axis_a_right")){
						pInfo() << ERRORMSG << "Missing wrist_flexion_axis_a_right landmark" << endl;
					}
					else if (!m_meta.hasLandmark("wrist_flexion_axis_b_right")){
						pInfo() << ERRORMSG << "Missing wrist_flexion_axis_b_right landmark" << endl;
					}
					else if (!m_meta.hasGenericmetadata("Right_hand_flesh")){
						pInfo() << ERRORMSG << "Missing Right_hand_flesh genericmetadata" << endl;
					}
					else{
						double angle = -flexion_angle;
						main_repo.RightWristFlexion(angle, fem1, fem, m_meta);   /// Bone Repositioning
						main_repo.RightWristFlexionContourCL(angle, fem1, m_meta);  ///main repo
//						main_repo.DelaunayRightWrist(fem1, m_meta, MAPPING_REPOSITIONING);
					}
				}
				}
				break;
			}
			}


			//Display the repositioned skeleton
/*			pskeleton = ContourGen::getInstance();
			pskeleton->RemoveSkeletonActors();
			pskeleton->ComputeSkeleton();
			*/
		}



		void ContourDeformation::performDelaunnay(){
			double flexion_angle = reposAngle;
			switch (reposFunc){

				case 1:{
					// Knee
					switch (reposType){

						case 0:{
							// Flexion
							switch (reposSide){

                                case 0:{
									if (m_meta.hasEntity("Left_full_leg")){
										pInfo() << "Perform Delaunnay : Flexion of left Knee";
										pInfo() << "BOOL " << MAPPING_REPOSITIONING;
                                        string tmpPath = tempDirectoryPath("contourdeform", true);
                                        pDebug() << "Contour temp dir path " << tmpPath;
                                        main_repo.Delaunay_Left_Leg_Repositioning(fem1, m_meta,
                                                                                  MAPPING_REPOSITIONING,tmpPath );
									}
									else{
										pCritical() << "Left_full_leg entity is not prsent ";
									}
									
									break;
								}

                                case 1:{
									pInfo() << "Flexion of right Knee";
									if (m_meta.hasEntity("Right_full_leg")){
										pInfo() << "Perform Delaunnay : Flexion of right Knee";
										pInfo() << "BOOL " << MAPPING_REPOSITIONING;
										main_repo.DelaunayRightLegFlexion(fem1, m_meta, MAPPING_REPOSITIONING);
									}
									else{
										pCritical() << "Left_full_leg entity is not prsent ";
									}

									break;
								}

							}
							break;
						}

					}
					break;
				}

				case 2:{
					// Ankle
					switch (reposType){
	
						case 0:{
							//Flexion 
							switch (reposSide){

								case 0:{

									pInfo() << "Flexion of left Ankle";
									if (m_meta.hasGenericmetadata("Left_FootFlesh")){
										SId nid_content_right_foot;
										if (m_meta.hasGenericmetadata("Left_FootFlesh"))
										{
											VId idgroupe = m_meta.genericmetadata("Left_FootFlesh").get_groupNode();
											for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
												nid_content_right_foot.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
										}
										SId nid_content_right_foot2;
										if (m_meta.hasGenericmetadata("Left_FootBone"))
										{
											VId idgroupe = m_meta.genericmetadata("Left_FootBone").get_groupNode();
											for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
												nid_content_right_foot.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
										}
										std::set<unsigned int>::iterator it1;
										std::set<unsigned int>::iterator it2;
										for (it1 = nid_content_right_foot.begin(); it1 != nid_content_right_foot.end(); it1++) {
											for (it2 = nid_content_right_foot2.begin(); it2 != nid_content_right_foot2.end(); it2++){
												if (*it1 == *it2){
													nid_content_right_foot2.erase(it2);
												}
											}
										}
										nid_content_right_foot.insert(nid_content_right_foot2.begin(), nid_content_right_foot2.end());

										main_repo.Delaunay_Left_Foot_Repositioning(&nid_content_right_foot, fem1, m_meta, MAPPING_REPOSITIONING);
									}
									break;
								}

								case 1:{
									

									if (m_meta.hasGenericmetadata("Right_Foot")){
										pInfo() << "Flexion of right Ankle ";
										SId nid_content_right_foot;
										if (m_meta.hasGenericmetadata("Right_Foot"))
										{
											VId idgroupe = m_meta.genericmetadata("Right_Foot").get_groupNode();
											for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
												nid_content_right_foot.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
										}
										main_repo.Delaunay_Right_Foot_Repositioning(&nid_content_right_foot, fem1, m_meta, MAPPING_REPOSITIONING);
									}
									else{
										pCritical() << "Missing Right_Foot genericmetadata for delaunnay ";
									}

									break;
								}

							}
							break;
						}

						case 2:{
							//Twisting
							switch (reposSide){

								case 0:{
									if (m_meta.hasGenericmetadata("Left_FootFlesh")){
										pInfo() << "Twisting of left Ankle";
										SId nid_content_right_foot;
										if (m_meta.hasGenericmetadata("Left_FootFlesh"))
										{
											VId idgroupe = m_meta.genericmetadata("Left_FootFlesh").get_groupNode();
											for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
												nid_content_right_foot.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
										}
										SId nid_content_right_foot2;
										if (m_meta.hasGenericmetadata("Left_FootBone"))
										{
											VId idgroupe = m_meta.genericmetadata("Left_FootBone").get_groupNode();
											for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
												nid_content_right_foot.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
										}
										std::set<unsigned int>::iterator it1;
										std::set<unsigned int>::iterator it2;
										for (it1 = nid_content_right_foot.begin(); it1 != nid_content_right_foot.end(); it1++) {
											for (it2 = nid_content_right_foot2.begin(); it2 != nid_content_right_foot2.end(); it2++){
												if (*it1 == *it2){
													nid_content_right_foot2.erase(it2);
												}
											}
										}
										nid_content_right_foot.insert(nid_content_right_foot2.begin(), nid_content_right_foot2.end());

										main_repo.Delaunay_Left_Foot_Repositioning(&nid_content_right_foot, fem1, m_meta, MAPPING_REPOSITIONING);
									}
									else{
										pCritical() << "Missing Left_FootFlesh generic Meatadata";
									}
									break;
								}

								case 1:{
								

									if (m_meta.hasGenericmetadata("Right_Foot")){
										pInfo() << "Twisting of right Ankle";
										SId nid_content_right_foot;
										if (m_meta.hasGenericmetadata("Right_Foot"))
										{
											VId idgroupe = m_meta.genericmetadata("Right_Foot").get_groupNode();
											for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
												nid_content_right_foot.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
										}
										main_repo.Delaunay_Right_Foot_Repositioning(&nid_content_right_foot, fem1, m_meta, MAPPING_REPOSITIONING);
									}
									else{
										pCritical() << "Missing Right_Foot genericmetadata for delaunnay ";
									}

									break;
								}

							}
							break;
						}


					}
					break;
				}

				case 3:{
					// Hip 
					switch (reposType){

						case 0:{
							//Flexion
							switch (reposSide){

								case 0:{


									if (!m_meta.hasEntity("hip_part_set"))
									{
										pCritical() << "Missing hip_part_set entity";
									}
									else if (!m_meta.hasEntity("lower_full_leg_hip"))
									{
										pCritical() << "Missing lower_full_leg_hip entity";
									}
									else{
										pInfo() << "Left Hip Repositioning starts for angle " << flexion_angle;


										//			pInfo() << timeBeginPeriod ;

										float angle = flexion_angle;
										// hip_part_set
										Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");  // hip entity
										std::set<Id> sidnodes; //stores node ids in a set
										sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
										Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");  // lower legs entity
										//  lower_full_leg_hip
										std::set<Id> tempselector;
										tempselector = repo.getnodesbypart(entity2, tempselector, fem);
										std::set<Id> hip_test;
										hip_test.insert(tempselector.begin(), tempselector.end());
										hip_test.insert(sidnodes.begin(), sidnodes.end());
										/* backup_concept*/
										std::vector<NodePtr> hip_node_set;   // contains all pointer to the nodes of hip and leg region
										for (auto it = hip_test.begin(); it != hip_test.end(); it++)
										{
											hip_node_set.push_back(fem1.get<Node>(*it));
										}
										/*backup_concept*/




										//			main_repo.DelaunayHipRepositioning(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_PERSONALIZATION);


										//@a			main_repo.Left_Hip_Repositioning(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);



										//@b			main_repo.HipContourRepos(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);


										//			main_repo.ReposContourHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										std::cout << "hip_test.size()" << hip_test.size() << std::endl;
										std::cout << "sidnodes.size()" << sidnodes.size() << std::endl;
										std::cout << "tempselector.size()" << tempselector.size() << std::endl;


										main_repo.ReposContourHip2(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//twisting							main_repo.ReposContourHip21(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//abduction main_repo.ReposContourHip22(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);

										main_repo.DelaunayPersonalizationHip(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


										//			act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//			m_meta.setids = hip_test;
										//			pInfo() << timeEndPeriod ;

										pInfo() << "Left Hip Repositioning ends for angle " << flexion_angle;
									}
									break;
								}

								case 1:{
									if (!m_meta.hasEntity("hip_part_set"))
									{
										pCritical() << "Missing hip_part_set entity";
									}
									else if (!m_meta.hasEntity("lower_full_leg_hip"))
									{
										pCritical() << "Missing lower_full_leg_hip entity";
									}
									else{
										pInfo() << "Right Hip Repositioning starts for angle " << flexion_angle;


										//			pInfo() << timeBeginPeriod ;

										float angle = flexion_angle;
										// hip_part_set
										Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");  // hip entity
										std::set<Id> sidnodes; //stores node ids in a set
										sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
										Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");  // lower legs entity
										//  lower_full_leg_hip
										std::set<Id> tempselector;
										tempselector = repo.getnodesbypart(entity2, tempselector, fem);
										std::set<Id> hip_test;
										hip_test.insert(tempselector.begin(), tempselector.end());
										hip_test.insert(sidnodes.begin(), sidnodes.end());
										/* backup_concept*/
										std::vector<NodePtr> hip_node_set;   // contains all pointer to the nodes of hip and leg region
										for (auto it = hip_test.begin(); it != hip_test.end(); it++)
										{
											hip_node_set.push_back(fem1.get<Node>(*it));
										}
										/*backup_concept*/




										//			main_repo.DelaunayHipRepositioning(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_PERSONALIZATION);


										//@a			main_repo.Left_Hip_Repositioning(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);



										//@b			main_repo.HipContourRepos(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);


										//			main_repo.ReposContourHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										std::cout << "hip_test.size()" << hip_test.size() << std::endl;
										std::cout << "sidnodes.size()" << sidnodes.size() << std::endl;
										std::cout << "tempselector.size()" << tempselector.size() << std::endl;


										main_repo.ReposContourHipRightFlexion(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//twisting							main_repo.ReposContourHip21(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//abduction main_repo.ReposContourHip22(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);

										main_repo.DelaunayPersonalizationHip(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


										//			act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//			m_meta.setids = hip_test;
										//			pInfo() << timeEndPeriod ;

										pInfo() << "Left Hip Repositioning ends for angle " << flexion_angle;
									}
									break;
								}

							}
							break;
						}

						case 1:{
							//Abduction
							switch (reposSide){

								case 0:{
									if (!m_meta.hasEntity("hip_part_set"))
									{
										pCritical() << "Missing hip_part_set entity";
									}
									else if (!m_meta.hasEntity("lower_full_leg_hip"))
									{
										pCritical() << "Missing lower_full_leg_hip entity";
									}
									else{
										pInfo() << "Abduction of left Hip";
										pInfo() << "Left Hip Repositioning starts for angle " << flexion_angle;


										//			pInfo() << timeBeginPeriod ;

										float angle = flexion_angle;
										// hip_part_set
										Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");  // hip entity
										std::set<Id> sidnodes; //stores node ids in a set
										sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
										Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");  // lower legs entity
										//  lower_full_leg_hip
										std::set<Id> tempselector;
										tempselector = repo.getnodesbypart(entity2, tempselector, fem);
										std::set<Id> hip_test;
										hip_test.insert(tempselector.begin(), tempselector.end());
										hip_test.insert(sidnodes.begin(), sidnodes.end());
										/* backup_concept*/
										std::vector<NodePtr> hip_node_set;   // contains all pointer to the nodes of hip and leg region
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
										std::cout << "hip_test.size()" << hip_test.size() << std::endl;
										std::cout << "sidnodes.size()" << sidnodes.size() << std::endl;
										std::cout << "tempselector.size()" << tempselector.size() << std::endl;


										// flexion main_repo.ReposContourHip2(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//twisting							main_repo.ReposContourHip21(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										main_repo.ReposContourHipAbductionRight(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);

										main_repo.DelaunayPersonalizationHip(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


										//			act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//			m_meta.setids = hip_test;
										//			pInfo() << timeEndPeriod ;

										pInfo() << "Left Hip Repositioning ends for angle " << flexion_angle;
									}
									break;
								}

								case 1:{
									if (!m_meta.hasEntity("hip_part_set"))
									{
										pCritical() << "Missing hip_part_set entity";
									}
									else if (!m_meta.hasEntity("lower_full_leg_hip"))
									{
										pCritical() << "Missing lower_full_leg_hip entity";
									}
									else{
										pInfo() << "Abduction of right Hip";
										pInfo() << "Left Hip Repositioning starts for angle " << flexion_angle;


										//			pInfo() << timeBeginPeriod ;

										float angle = flexion_angle;
										// hip_part_set
										Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");  // hip entity
										std::set<Id> sidnodes; //stores node ids in a set
										sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
										Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");  // lower legs entity
										//  lower_full_leg_hip
										std::set<Id> tempselector;
										tempselector = repo.getnodesbypart(entity2, tempselector, fem);
										std::set<Id> hip_test;
										hip_test.insert(tempselector.begin(), tempselector.end());
										hip_test.insert(sidnodes.begin(), sidnodes.end());
										/* backup_concept*/
										std::vector<NodePtr> hip_node_set;   // contains all pointer to the nodes of hip and leg region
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
										std::cout << "hip_test.size()" << hip_test.size() << std::endl;
										std::cout << "sidnodes.size()" << sidnodes.size() << std::endl;
										std::cout << "tempselector.size()" << tempselector.size() << std::endl;


										// flexion main_repo.ReposContourHip2(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//twisting							main_repo.ReposContourHip21(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										main_repo.ReposContourHip22(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);

										main_repo.DelaunayPersonalizationHip(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


										//			act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//			m_meta.setids = hip_test;
										//			pInfo() << timeEndPeriod ;

										pInfo() << "Left Hip Repositioning ends for angle " << flexion_angle;
									}

									break;
								}

							}
							break;
						}

						case 2:{
							//Twisting
							switch (reposSide){

								case 0:{
									pInfo() << "Twisting of left Hip";
									if (!m_meta.hasEntity("hip_part_set"))
									{
										pCritical() << "Missing hip_part_set entity";
									}
									else if (!m_meta.hasEntity("lower_full_leg_hip"))
									{
										pCritical() << "Missing lower_full_leg_hip entity";
									}
									else{
										pInfo() << "Left Hip Twisting starts for angle " << flexion_angle;


										//			pInfo() << timeBeginPeriod ;

										float angle = flexion_angle;
										// hip_part_set
										Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");  // hip entity
										std::set<Id> sidnodes; //stores node ids in a set
										sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
										Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");  // lower legs entity
										//  lower_full_leg_hip
										std::set<Id> tempselector;
										tempselector = repo.getnodesbypart(entity2, tempselector, fem);
										std::set<Id> hip_test;
										hip_test.insert(tempselector.begin(), tempselector.end());
										hip_test.insert(sidnodes.begin(), sidnodes.end());
										/* backup_concept*/
										std::vector<NodePtr> hip_node_set;   // contains all pointer to the nodes of hip and leg region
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
										std::cout << "hip_test.size()" << hip_test.size() << std::endl;
										std::cout << "sidnodes.size()" << sidnodes.size() << std::endl;
										std::cout << "tempselector.size()" << tempselector.size() << std::endl;


										// flexionmain_repo.ReposContourHip2(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										main_repo.ReposContourHip21(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//abduction main_repo.ReposContourHip22(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);

										main_repo.DelaunayPersonalizationHip(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


										//			act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//			m_meta.setids = hip_test;
										//			pInfo() << timeEndPeriod ;

										pInfo() << "Left Hip Twisting ends for angle " << flexion_angle;
									}
									break;
								}

								case 1:{
									pInfo() << "Twisting of right Hip";
									if (!m_meta.hasEntity("hip_part_set"))
									{
										pCritical() << "Missing hip_part_set entity";
									}
									else if (!m_meta.hasEntity("lower_full_leg_hip"))
									{
										pCritical() << "Missing lower_full_leg_hip entity";
									}
									else{
										pInfo() << "Left Hip Twisting starts for angle " << flexion_angle;


										//			pInfo() << timeBeginPeriod ;

										float angle = flexion_angle;
										// hip_part_set
										Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");  // hip entity
										std::set<Id> sidnodes; //stores node ids in a set
										sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
										Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");  // lower legs entity
										//  lower_full_leg_hip
										std::set<Id> tempselector;
										tempselector = repo.getnodesbypart(entity2, tempselector, fem);
										std::set<Id> hip_test;
										hip_test.insert(tempselector.begin(), tempselector.end());
										hip_test.insert(sidnodes.begin(), sidnodes.end());
										/* backup_concept*/
										std::vector<NodePtr> hip_node_set;   // contains all pointer to the nodes of hip and leg region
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
										std::cout << "hip_test.size()" << hip_test.size() << std::endl;
										std::cout << "sidnodes.size()" << sidnodes.size() << std::endl;
										std::cout << "tempselector.size()" << tempselector.size() << std::endl;


										// flexionmain_repo.ReposContourHip2(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										main_repo.ReposContourHipRightTwisting(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//abduction main_repo.ReposContourHip22(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);

										main_repo.DelaunayPersonalizationHip(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


										//			act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
										//			m_meta.setids = hip_test;
										//			pInfo() << timeEndPeriod ;

										pInfo() << "Left Hip Twisting ends for angle " << flexion_angle;
									}
									break;
								}

							}
							break;
						}

					}
					break;
				}
				
				case 4:{
					// Neck
					switch (reposType){

						case 0:{
							//Flexion
							pInfo() << "Flexion of neck";
							if (!m_meta.hasGenericmetadata("full_head_3d_2d"))
							{
								pCritical() << "Missing full_head_3d_2d entity";
							}
							else if (!m_meta.hasGenericmetadata("neck_flesh"))
							{
								pCritical() << "Missing neck_flesh entity";
							}
							else if (!m_meta.hasGenericmetadata("skin_neck_2d"))
							{
								pCritical() << "Missing skin_neck_2d entity";
							}
							else{
								VId fleshheadneck;
								m_meta.entity("Flesh_Head_Neck").getEntityNodesIds(fem, fleshheadneck);
								std::ofstream flesh("realflesh.txt");
								for (size_t i = 0; i < fleshheadneck.size(); i++){
									flesh << fleshheadneck.at(i) << std::endl;
								}
//								main_repo.Delaunay_neck_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);   /// neck repositioning through delaunnay
//								main_repo.DelaunayNeckFlexionExtension(fem1, m_meta, MAPPING_REPOSITIONING);
								//					main_repo.Delaunay_neck_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);   /// neck repositioning through delaunnay
								pInfo() << " Flexion Finished ";
							}
							break;
						}

						case 2:{
							//Twisting
							if (!m_meta.hasGenericmetadata("full_head_3d_2d"))
							{
								pCritical() << "Missing full_head_3d_2d entity";
							}
							else if (!m_meta.hasGenericmetadata("neck_flesh"))
							{
								pCritical() << "Missing neck_flesh entity";
							}
							else if (!m_meta.hasGenericmetadata("skin_neck_2d"))
							{
								pCritical() << "Missing skin_neck_2d entity";
							}
							else{
								pInfo() << "Twisting of neck";
								main_repo.Delaunay_neck_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);   /// neck repositioning through delaunnay
							}
							break;
						}

						case 3:{
							//Lateral Flexion
							if (!m_meta.hasGenericmetadata("full_head_3d_2d"))
							{
								pCritical() << "Missing full_head_3d_2d entity";
							}
							else if (!m_meta.hasGenericmetadata("neck_flesh"))
							{
								pCritical() << "Missing neck_flesh entity";
							}
							else if (!m_meta.hasGenericmetadata("skin_neck_2d"))
							{
								pCritical() << "Missing skin_neck_2d entity";
							}
							else{
								pInfo() << "Lateral Flexion of neck";
								main_repo.Delaunay_neck_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);   /// neck repositioning through delaunnay
							}
							break;
						}

					}
					break;
				}

				case 5:{
					// Elbow
					switch (reposType){

						case 0:{
							//Flexion
							switch (reposSide){

							case 0:{
								if (!m_meta.hasGenericmetadata("Left_arm_Flesh"))
								{
									pCritical() << "Missing Left_arm_Flesh genericmetadata";
								}
								else{
									pInfo() << "Flexion of left Elbow";
									main_repo.DelaunayLeftElbow(fem1, m_meta, MAPPING_REPOSITIONING);
								}

								break;
							}

							case 1:{
								if (!m_meta.hasGenericmetadata("Right_arm_Flesh"))
								{
									pCritical() << "Missing Right_arm_Flesh genericmetadata";
								}
								else{
									pInfo() << "Flexion of Right Elbow";
									main_repo.DelaunayRightElbow(fem1, m_meta, MAPPING_REPOSITIONING);
								}

								break;
							}

							}
							break;
						}

						case 2:{
							// Twisting
							switch (reposSide){

								case 0:{
									if (!m_meta.hasGenericmetadata("Left_arm_Flesh"))
									{
										pCritical() << "Missing Left_arm_Flesh genericmetadata";
									}
									else{
										pInfo() << "Twisting of left Elbow";
										main_repo.DelaunayLeftElbowTwist(fem1, m_meta, MAPPING_REPOSITIONING);
									}
									break;
								}

								case 1:{
									if (!m_meta.hasGenericmetadata("Right_arm_Flesh"))
									{
										pCritical() << "Missing Right_arm_Flesh genericmetadata";
									}
									else{
										pInfo() << "Twisting of right Elbow";
										main_repo.DelaunayRightElbowTwist(fem1, m_meta, MAPPING_REPOSITIONING);
									}
									break;
								}

							}
							break;
						}
							   
					}
					break;
				}

				case 6:{
					// Wrist
					switch (reposType){

						case 0:{
							// Flexion
							switch (reposSide){

								case 0:{
									if (!m_meta.hasGenericmetadata("Left_hand_flesh")){
										pInfo() << ERRORMSG << "Missing Left_hand_flesh genericmetadata" << endl;
									}
									else{
										pInfo() << "Flexion of left Wrist";
										main_repo.DelaunayLeftWrist(fem1, m_meta, MAPPING_REPOSITIONING);
									}


									break;
								}

								case 1:{
									
									if (!m_meta.hasGenericmetadata("Right_hand_flesh")){
										pInfo() << ERRORMSG << "Missing Right_hand_flesh genericmetadata" << endl;
									}
									else{
										pInfo() << "Flexion of right Wrist ";
										main_repo.DelaunayRightWrist(fem1, m_meta, MAPPING_REPOSITIONING);
									}

									break;
								}

							}
							break;
						}

						case 3:{
							// Lateral Flexion
							switch (reposSide){

								case 0:{
									pInfo() << "Lateral Flexion of left Wrist";

									break;
								}

								case 1:{
									pInfo() << "Lateral Flexion of right Wrist ";

									break;
								}

							}
							break;
						}

					}
					break;
				}

			}
		}



		//void ContourDeformation::performDelaunnay(){
		//	double flexion_angle = reposAngle;
		//	switch (reposFunc){
		//	case 1:{
		//		switch (reposSide){
		//		case 0:{
		//			cout << "Starting Left Knee Repositioning\n";
		//			//Knee Left
		//			m_meta.setids.clear();
		//			if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("Left_full_leg") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a") && m_meta.hasLandmark("femur_anatomical_axis_b")){
		//				pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle;
		//				main_repo.Delaunay_Left_Leg_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);
		//				pInfo() << "Left Knee Repositioning ends for angle " << flexion_angle;
		//			}
		//			else{
		//				pCritical() << "Missing metadata name for Left Knee Repositioning";
		//			}
		//			break;
		//		}
		//		case 1:{
		//			cout << "Starting Right Knee Repositioning\n";
		//			//Knee Right
		//			m_meta.setids.clear();
		//			if (m_meta.hasLandmark("three_yo_knee")){
		//				std::cout << "hey";
		//				if (m_meta.hasLandmark("femur_flexion_axis_a_right") && m_meta.hasLandmark("femur_flexion_axis_b_right") && m_meta.hasLandmark("femur_twist_axis_a_right") && m_meta.hasLandmark("femur_twist_axis_b_right") && m_meta.hasLandmark("three_yo_knee") && m_meta.hasLandmark("calf_contours_twist_axis_a_right") && m_meta.hasLandmark("calf_contours_twist_axis_b_right") && m_meta.hasLandmark("femur_anatomical_axis_a_right") && m_meta.hasLandmark("femur_anatomical_axis_b_right")){
		//					pInfo() << "Right Knee Repositioning starts for angle " << flexion_angle;
		//					SId nid_content_right_leg;
		//					if (m_meta.hasLandmark("three_yo_knee"))
		//					{
		//						VId idgroupe = m_meta.landmark("three_yo_knee").get_groupNode();
		//						for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
		//							nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
		//					}
		//					main_repo.Delaunay_Right_Leg_Repositioning_child(flexion_angle, &nid_content_right_leg, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);
		//					pInfo() << "Right Knee Repositioning ends for angle " << flexion_angle;

		//				}
		//				else{
		//					pCritical() << "Missing metadata name for Child's Right Knee Repositioning";
		//				}
		//			}
		//			else{
		//				if (m_meta.hasLandmark("femur_flexion_axis_a_right") && m_meta.hasLandmark("femur_flexion_axis_b_right") && m_meta.hasLandmark("femur_twist_axis_a_right") && m_meta.hasLandmark("femur_twist_axis_b_right") && m_meta.hasGenericmetadata("right_flesh_leg") && m_meta.hasLandmark("calf_contours_twist_axis_a_right") && m_meta.hasLandmark("calf_contours_twist_axis_b_right") && m_meta.hasLandmark("femur_anatomical_axis_a_right") && m_meta.hasLandmark("femur_anatomical_axis_b_right")){
		//					pInfo() << "Right Knee Repositioning starts for angle " << flexion_angle << endl;
		//					SId nid_content_right_leg;
		//					if (m_meta.hasGenericmetadata("right_flesh_leg"))
		//					{
		//						VId idgroupe = m_meta.genericmetadata("right_flesh_leg").get_groupNode();
		//						for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
		//							nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
		//					}
		//					main_repo.Delaunay_Right_Leg_Repositioning(&nid_content_right_leg, fem1, m_meta, MAPPING_REPOSITIONING);
		//					pInfo() << "Right Knee Repositioning ends for angle " << flexion_angle;
		//				}
		//				else{
		//					pCritical() << "Missing metadata name for Right Knee Repositioning";
		//				}
		//			}
		//			break;
		//		}
		//		}
		//		break;
		//	}
		//		case 5:{
		//			//Left Knee
		//			if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("Left_full_leg") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a_left") && m_meta.hasLandmark("femur_anatomical_axis_b_left") && m_meta.hasLandmark("tibia_anatomical_axis_a_left") && m_meta.hasLandmark("tibia_anatomical_axis_b_left")){
		//				main_repo.Delaunay_Left_Leg_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);
		//				pInfo() << "Left Knee Repositioning ends for angle " << flexion_angle << endl;
		//			}
		//			else{
		//				pInfo() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << endl;
		//			}
		//			break;
		//		}
		//		case 6:{
		//			//Right_Foot
		//			//right_flesh_leg
		//			if (m_meta.hasLandmark("foot_flexion_axis_a_right") && m_meta.hasLandmark("foot_flexion_axis_b_right") && m_meta.hasGenericmetadata("Right_Foot")){
		//				pInfo() << "Right Foot Repositioning starts for angle " << flexion_angle << endl;
		//				SId nid_content_right_foot;
		//				if (m_meta.hasGenericmetadata("Right_Foot"))
		//				{
		//					VId idgroupe = m_meta.genericmetadata("Right_Foot").get_groupNode();
		//					for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
		//						nid_content_right_foot.insert(fem.getGroupNode(*it).get().begin(), fem.getGroupNode(*it).get().end());
		//				}
		//				main_repo.Delaunay_Right_Foot_Repositioning(&nid_content_right_foot, fem1, m_meta, MAPPING_REPOSITIONING);
		//			}
		//			else{
		//				pInfo() << ERRORMSG << "missing metadata name" << endl;
		//			}
		//			break;
		//		}
		//	}		
		//}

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

					NodePtr newnodem;;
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
			pInfo() << "size " << m_meta.cont_det.contour_map.size();
			main_repo.Personalization(fem, &m_meta.m_hbm_contours, m_meta.cont_det, vals, m_meta);
			//	act.Personalization2(&sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, m_meta.cont_det, vals);
			std::cout << "after personalize" << std::endl;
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
        bool ContourDeformation::DisplaySkeleton()
        {
            bool ret_status = false;
            pskeleton = ContourGen::getInstance();
            pskeleton->Init();
            ret_status = pskeleton->ComputeSkeleton();
            return ret_status;
        }

///Hide vtk based skeleton
        void ContourDeformation::HideSkeleton()
        {
           pskeleton = ContourGen::getInstance();
           pskeleton->RemoveSkeletonActors();
        }

        void ContourDeformation::setScale(float value,QString CircumElement)
        {
            pskeleton = ContourGen::getInstance();
            pskeleton->SetScalingValue(value,CircumElement.toStdString());
        }

	}
}

