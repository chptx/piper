#include "MetaEditor.h"
#include "module/vtkDisplay/VtkDisplay.h"
#include "lib/hbm/vtkSelectionTools.h"

#include <vtkPlane.h>
#include <vtkCutter.h>
#include <vtkCubeSource.h>

#include <vtkBox.h>
#include <vtkClipPolyData.h>

#include <vtkGeometryFilter.h>
#include <vtkRendererCollection.h>

using namespace piper::metaeditor;
namespace piper {
	namespace metaeditor {
		MetaEditor::MetaEditor() : display("metaEditorDisplay")
		{
		}

		MetaEditor::~MetaEditor() { }

		VtkDisplay* MetaEditor::getDisplay()
		{
			return &display;
		}

		vtkSmartPointer<MousePicking> style;

		void MetaEditor::displayModel(){
			display.loadContextData();
			modelDisplay(1); // Show Full Model by Default

			rw = display.GetRenderWindow();
			renderer = rw->GetRenderers()->GetFirstRenderer();

			style = vtkSmartPointer<MousePicking>::New();
			style->setPickingType(SELECTION_TARGET::ENTITIES);
			style->SetDefaultRenderer(renderer);

			rw->GetInteractor()->SetInteractorStyle(style);
			HumanBodyModel* m_hbm = &Context::instance().project().model();
			FEModel& fem = m_hbm->fem();
			fem.updateVTKRepresentation();
			FEModelVTK* vtkUnstructuredEntityMesh = fem.getFEModelVTK();
			vtkUnstructuredEntityMesh->setMeshAsEntities(m_hbm->metadata().entities(), fem, true);
			auto map = vtkUnstructuredEntityMesh->getVTKEntityMesh();
			// for each entity, create its actor
			for (auto it = map->begin(); it != map->end(); it++)
			{
				display.SetObjectColor(it->first, 0.0, 0.0, 0.0, 0.0);
			}
			display.GetRenderWindow()->Render();
		}

		void MetaEditor::setPickingType(int type){
			style = vtkSmartPointer<MousePicking>::New();

			switch (type){
			case 0:
				style->setPickingType(SELECTION_TARGET::NODES);
				break;
			case 1:
				style->setPickingType(SELECTION_TARGET::FACES);
				break;
			case 2:
				style->setPickingType(SELECTION_TARGET::ELEMENTS);
				break;
			case 3:
				style->setPickingType(SELECTION_TARGET::ENTITIES);
				break;
			default:
				style->setPickingType(SELECTION_TARGET::ENTITIES);
				break;
			}

			style->SetDefaultRenderer(renderer);
			rw->GetInteractor()->SetInteractorStyle(style);
		}

#pragma region Tables

		/// <summary>
		/// Fill Entites QML List
		/// </summary>
		/// <returns>QList of QStings containing Entity Names</returns>
		QList<QString> MetaEditor::getEntityList(){
			QList<QString> dataList;
			if (!Context::instance().project().model().empty()) {
				hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
				piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
				Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
				for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
					dataList.append(QString::fromStdString(it->second.name()));
				}
			}
			return dataList;
		}

		/// <summary>
		/// Fill Landmarks QML List
		/// </summary>
		/// <returns>QList of QStings containing Landmark Names</returns>
		QList<QString> MetaEditor::getLandmarkList(){
			QList<QString> dataList;
			if (!Context::instance().project().model().empty()) {
				hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
				piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
				Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
				for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) {
					dataList.append(QString::fromStdString(it->second.name()));
					/*
					//Display Landmarks
					const VId& grpNodes = it->second.get_groupNode();
					for (auto it = grpNodes.begin(); it != grpNodes.end(); ++it)
					{
						Node node = m_fem.getNode(*it);
						draw.point(rw, node.getCoordX(), node.getCoordY(), node.getCoordZ(), 1.0);
					}*/
				}
			}
			return dataList;
		}

		/// <summary>
		/// Fill Frames QML List
		/// </summary>
		/// <returns>QList of QStings containing Frame Names</returns>
		QList<int> MetaEditor::getFrameList(){
			QList<int> dataList;
			if (!Context::instance().project().model().empty()) {
				hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
				piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
				const Frames& coordframes = m_fem.getFrames();
				for (Frames::const_iterator it = coordframes.begin(); it != coordframes.end(); ++it)
				{
					const Id& id = coordframes.curId(it);
					dataList.append(id);
				}
			}
			return dataList;
		}

		/// <summary>
		/// Fill Contours QML List
		/// </summary>
		/// <returns>QList of QStings containing Contour Nubmers</returns>
		QList<int> MetaEditor::getContourList(int bodyRegionNo, int contourNo){
			QList<int> dataList;
			Metadata& m_meta = Context::instance().project().model().metadata();
			std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, bodyRegionNo);
			int i = 0;
			if (contourNo == NULL){
				for (std::vector<piper::hbm::Contour*>::iterator it = bodyRegion.begin(); it != bodyRegion.end(); it++){
					dataList.append(bodyRegion.at(i)->contid);
					i++;
				}
			}
			else{
				for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(contourNo)->contour_points.begin(); itt != bodyRegion.at(contourNo)->contour_points.end(); ++itt){
					int contNo = i;
					dataList.append(contNo);
					i++;
				}
			}
			return dataList;
		}

		/// <summary>
		/// Fill Newly Created Elemet Set QML List
		/// </summary>
		/// <returns>QList of QStings containing Element Set Names</returns>
		QList<QString> MetaEditor::getElementSetList(){
			QList<QString> dataList;
			if (!Context::instance().project().model().empty()) {
				int i = 0;
				for (auto it = activeElementSets.begin(); it != activeElementSets.end(); ++it)
				{
					elementSet eleSet = activeElementSets.at(i);
					dataList.append(QString::fromUtf8(eleSet.Name.c_str()));
					i++;
				}
			}
			return dataList;
		}		
#pragma endregion

#pragma region DisplayUICalls

		/// <summary>
		/// Switch between Entity/Full Model Display
		/// </summary>
		/// <param name="type">The type of model wich has to be shown. 0: FULL_MESH, 1: ENTITIES</param>
		void MetaEditor::modelDisplay(int type){
			switch (type){
				case 0:
					display.SetDisplayMode(DISPLAY_MODE::FULL_MESH);
					break;
				case 1:
					display.SetDisplayMode(DISPLAY_MODE::ENTITIES);
					break;
				case 2:
					display.SetDisplayMode(DISPLAY_MODE::LANDMARKS);
					break;
				case 3:
					display.SetDisplayMode(DISPLAY_MODE::ALL);
					break;
				default:
					display.SetDisplayMode(DISPLAY_MODE::FULL_MESH);
					break;
			}
			display.Refresh();
		}

		/// <summary>
		/// Show/hide Specific Entity
		/// </summary>
		/// <param name="visible">Integer value indicating the visibility of Entity, 0: Hide, 1: Show</param>
		/// <param name="name">QSting value indicating the name of Entity</param>
		void MetaEditor::entityDisplay(int visible, QString name){
			// Get the fem model and intilize the VTK Unstructured grid
			HumanBodyModel* m_hbm = &Context::instance().project().model();

			FEModel& fem = m_hbm->fem();
			fem.updateVTKRepresentation();
			FEModelVTK* vtkUnstructuredEntityMesh = fem.getFEModelVTK();
			vtkUnstructuredEntityMesh->setMeshAsEntities(m_hbm->metadata().entities(), fem, true);
			auto map = vtkUnstructuredEntityMesh->getVTKEntityMesh();
			// for each entity, create its actor
			for (auto it = map->begin(); it != map->end(); it++)
			{
				if (name.toStdString() == "all"){
					display.SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.3);
				}
				else if (name.toStdString() == "none"){
					display.SetObjectColor(it->first, 0.0, 0.0, 0.0, 0.0);
				}
				else if (it->first == name.toStdString()){
					if (visible == 0){
						display.SetObjectColor(it->first, 0.0, 0.0, 0.0, 0.0);
					}
					else{
						display.SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.3);
					}
				}
			}
			display.GetRenderWindow()->Render();
		}

		// TODO Fix Landmark Display and display from getVTKLandmarkMesh
		/// <summary>
		/// Show/hide Specific Landmark
		/// </summary>
		/// <param name="visible">Integer value indicating the visibility of Landmark, 0: Hide, 1: Show</param>
		/// <param name="name">QSting value indicating the name of Landmark</param>
		void MetaEditor::landmarkDisplay(int visible, QString name){
			if (!Context::instance().project().model().empty()) {
				hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
				piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
				piper::hbm::Metadata& m_meta = m_humanBodyModel.metadata();
				SId nid_content;
				Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
				//cout << "1\n";
				for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) {
					if (m_meta.hasLandmark(it->second.name()))
					{
						//cout << "true\n";
						VId idgroupe = m_meta.landmark(it->second.name()).get_groupNode();
						for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it){
							//cout << *it << "\n";
							nid_content.insert(m_fem.get<GroupNode>(*it)->get().begin(), m_fem.get<GroupNode>(*it)->get().end());
							for (auto itt = nid_content.begin(); itt != nid_content.end(); ++itt){
								//cout << *itt << "\n";
								Node* x = m_fem.get<Node>(*itt);
								draw.point(rw, x->getCoordX(), x->getCoordY(), x->getCoordZ());
							}
						}
					}
				}
			}
		}

		/// <summary>
		/// Show/hide Specific Frame
		/// </summary>
		/// <param name="visible">Integer value indicating the visibility of Frame, 0: Hide, 1: Show</param>
		/// <param name="name">QSting value indicating the name of Frame</param>
		void MetaEditor::frameDisplay(int visible, int frameNo){
			hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
			piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
			if (m_fem.getNbFrames() > 0) {
				const Frames& coordframes = m_fem.getFrames();
				for (Frames::const_iterator it = coordframes.begin(); it != coordframes.end(); ++it)
				{
					const Id& id = coordframes.curId(it);
					if (id == frameNo && frameNo < 34)
					{
						if (visible == 1)
						{
							// Show Frame if already drawn
							if (drawnFrames.find(frameNo) != drawnFrames.end()){
								drawnFrames[frameNo]->GetXAxisTipProperty()->SetOpacity(1);
								drawnFrames[frameNo]->GetYAxisTipProperty()->SetOpacity(1);
								drawnFrames[frameNo]->GetZAxisTipProperty()->SetOpacity(1);

								drawnFrames[frameNo]->GetXAxisShaftProperty()->SetOpacity(1);
								drawnFrames[frameNo]->GetYAxisShaftProperty()->SetOpacity(1);
								drawnFrames[frameNo]->GetZAxisShaftProperty()->SetOpacity(1);

								rw->Render();
							}
							else{
								cout << frameNo << "\n";
								// Draw Frame if not drawn
								const Frame* pFrame = coordframes.curDef(it);

								//Get Origin
								const Id& originId = pFrame->getOriginId();
								Node const& nodeorigin = m_fem.getNode(originId);

								//Get First dir
								const Id& firstdirid = pFrame->getFirstDirectionId();
								Node const& nodefirstdir = m_fem.getNode(firstdirid);

								//Get Second point in plane
								const Id& seconddirid = pFrame->getPlaneId();
								Node const& nodeseconddir = m_fem.getNode(seconddirid);

								drawnFrames[frameNo] = draw.frame(rw, nodeorigin, nodefirstdir, nodeseconddir);
							}
						}
						else if (visible == 0){
							drawnFrames[frameNo]->GetXAxisTipProperty()->SetOpacity(0);
							drawnFrames[frameNo]->GetYAxisTipProperty()->SetOpacity(0);
							drawnFrames[frameNo]->GetZAxisTipProperty()->SetOpacity(0);

							drawnFrames[frameNo]->GetXAxisShaftProperty()->SetOpacity(0);
							drawnFrames[frameNo]->GetYAxisShaftProperty()->SetOpacity(0);
							drawnFrames[frameNo]->GetZAxisShaftProperty()->SetOpacity(0);

							rw->Render();
						}
					}
				}
			}
		}

		/// <summary>
		/// Show/hide a specific Contour Body Region
		/// </summary>
		void MetaEditor::contourBodyRegionDisplay(int visible, int body_region){
			int i = 0;
			for (auto itt = contourBRSet.at(body_region).begin(); itt != contourBRSet.at(body_region).end(); ++itt)
			{
				if (visible == 1){
					vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->GetProperty()->SetOpacity(1);
				}
				else{
					vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->GetProperty()->SetOpacity(0);
				}
				i++;
			}
			rw->Render();
		}

		/// <summary>
		/// Show/hide a specific Contour 
		/// </summary>
		void MetaEditor::contourDisplay(int visible, int body_region, int contour_no){
			int i = 0;
			for (auto itt = contourBRSet.at(body_region).begin(); itt != contourBRSet.at(body_region).end(); ++itt)
			{
				if (i == contour_no){
					if (visible == 1){
						vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->GetProperty()->SetOpacity(1);
					}
					else{
						vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->GetProperty()->SetOpacity(0);
					}
				}
				i++;
			}
			rw->Render();
		}

		/// <summary>
		/// Show/hide a specific Contour Point 
		/// </summary>
		void MetaEditor::contourPointDisplay(int visible, int body_region, int contour_no, int point_no){
			if (visible == 0){
				renderer->RemoveActor(renderer->GetActors()->GetLastActor());
			}
			else{
				Metadata& m_meta = Context::instance().project().model().metadata();
				std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
				vtkSmartPointer<vtkActor> actor;
				cout << bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordX();
				actor = draw.point(rw, bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordX(), bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordY(), bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordZ());
				actor->GetProperty()->SetColor(1.0, 0.0, 0.0);
			}
			rw->Render();
		}
		
		/// <summary>
		/// Show/hide newly created element sets
		/// </summary>
		/// <param name="visible">Integer value indicating the visibility of Entity, 0: Hide, 1: Show</param>
		/// <param name="name">QSting value indicating the name of Entity</param>
		void MetaEditor::elementSetDisplay(int index){
			std::vector <element> Elements = activeElementSets.at(index).Elements;
			int i = 0;
			for (auto it = Elements.begin(); it != Elements.end(); ++it){
				std::vector <point> Points = Elements.at(i).Points;
				int j = 0;
				vtkSmartPointer<vtkPoints> pts = vtkSmartPointer<vtkPoints>::New();;
				for (auto itt = Points.begin(); itt != Points.end(); ++itt){
					pts->InsertNextPoint(Points.at(j).cords);
					j++;
				}
				vtkSmartPointer<vtkActor> actor;
				actor = draw.polygon(rw, pts);
				actor->GetProperty()->SetColor(0.0, 0.0, 1.0);
				i++;
			}
			rw->Render();
		}

#pragma endregion

		/// <summary>
		/// Open Contour from an external .txt/.xml file and create respective actors
		/// </summary>
		/// <param name="visible">Integer value indicating the visibility of Entity, 0: Hide, 1: Show</param>
		/// <param name="name">QSting value indicating the name of Entity</param>
		void MetaEditor::openContour(std::string const& contourFile){
			QUrl m_contourFile; ///< current contour file
			//Context::log() << START << "Open contour: " << m_contourFile.path() << lendl;
			m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));
			Metadata& m_meta = Context::instance().project().model().metadata();

			m_meta.m_hbm_contours = main_repo.readContour(contourFile);

			//Context::log() << QStringLiteral("Checking contour...read from contours lib") << endl;
			if (!Context::instance().project().model().empty()) {
				m_meta.cont_det.contour_map = contour_map;
				m_meta.m_hbm_contours.sort_all();
				//Context::log() << DONE << lendl;
				//Context::log() << INFO << QStringLiteral("Contour reading complete !") << endl;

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
						else{
							//Context::log() << INFO << "Empty Contour Body Region No : " << i << endl;
						}
						i++;
					}
					contourBRSet.push_back(contourSet);
					rw->Render();
				}
			}
		}

		/// <summary>
		/// Switch case to access a specific Contour Body Region vector from a given integer
		/// </summary>
		std::vector<piper::hbm::Contour*> MetaEditor::getBodyRegion(piper::hbm::Metadata& m_meta, int body_region){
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

		/// <summary>
		/// Add newly created Element Set to local vectors
		/// </summary>
		void MetaEditor::addElementSet(QString name){
			int j = 0;
			std::vector<vtkSmartPointer<vtkCellPicker>> selectedElements = style->getSelectedElements();
			elementSet eleSet;
			eleSet.Name = name.toStdString();
			for (auto it = selectedElements.begin(); it != selectedElements.end(); ++it){
				vtkSmartPointer<vtkPoints> pts = selectedElements.at(j)->GetDataSet()->GetCell(selectedElements.at(j)->GetCellId())->GetPoints();
				int nbPoints = pts->GetNumberOfPoints();

				element Element;
				Element.Type = selectedElements.at(j)->GetDataSet()->GetCell(selectedElements.at(j)->GetCellId())->GetCellType();

				for (int i = 0; i < nbPoints; i++){
					point Pt;

					double p[3];
					pts->GetPoint(i, p);
					Pt.cords[0] = p[0];
					Pt.cords[1] = p[1];
					Pt.cords[2] = p[2];

					Element.Points.push_back(Pt);
				}
				eleSet.Elements.push_back(Element);

				j++;
			}
			activeElementSets.push_back(eleSet);

		}		

		void MetaEditor::clip(){
			// Get the fem model and intilize the VTK Unstructured grid
			FEModel& fem = Context::instance().project().model().fem();
			FEModelVTK* vtkUnstructuredMesh = fem.getFEModelVTK();

			// Create a plane to cut
			vtkSmartPointer<vtkPlane> plane =
				vtkSmartPointer<vtkPlane>::New();
			plane->SetOrigin(vtkUnstructuredMesh->getVTKMesh()->GetCenter());
			plane->SetNormal(1, 0, 0);

			double minBound[3];
			minBound[0] = vtkUnstructuredMesh->getVTKMesh()->GetBounds()[0];
			minBound[1] = vtkUnstructuredMesh->getVTKMesh()->GetBounds()[2];
			minBound[2] = vtkUnstructuredMesh->getVTKMesh()->GetBounds()[4];

			double maxBound[3];
			maxBound[0] = vtkUnstructuredMesh->getVTKMesh()->GetBounds()[1];
			maxBound[1] = vtkUnstructuredMesh->getVTKMesh()->GetBounds()[3];
			maxBound[2] = vtkUnstructuredMesh->getVTKMesh()->GetBounds()[5];

			double center[3];
			center[0] = vtkUnstructuredMesh->getVTKMesh()->GetCenter()[0];
			center[1] = vtkUnstructuredMesh->getVTKMesh()->GetCenter()[1];
			center[2] = vtkUnstructuredMesh->getVTKMesh()->GetCenter()[2];

			double distanceMin = sqrt(vtkMath::Distance2BetweenPoints(minBound, center));
			double distanceMax = sqrt(vtkMath::Distance2BetweenPoints(maxBound, center));

			//CLIPPING ================================

			renderer->RemoveAllViewProps();

			//Convert UnstructuredMesh to Polydata
			vtkSmartPointer<vtkGeometryFilter> geometryFilter =
				vtkSmartPointer<vtkGeometryFilter>::New();
#if VTK_MAJOR_VERSION <= 5
			geometryFilter->SetInput(vtkUnstructuredMesh->getVTKMesh());
#else
			geometryFilter->SetInputData(vtkUnstructuredMesh->getVTKMesh());
#endif
			geometryFilter->Update();

			vtkPolyData* polyData = geometryFilter->GetOutput();

			vtkSmartPointer<vtkCubeSource> cubeSource =
				vtkSmartPointer<vtkCubeSource>::New();
			cubeSource->SetXLength(distanceMax - 30);
			cubeSource->SetYLength(distanceMax);
			cubeSource->SetZLength(distanceMax);
			cubeSource->SetCenter(vtkUnstructuredMesh->getVTKMesh()->GetCenter());
			cubeSource->Update();

			vtkSmartPointer<vtkBox> implicitCube =
				vtkSmartPointer<vtkBox>::New();
			implicitCube->SetBounds(cubeSource->GetOutput()->GetBounds());

			vtkSmartPointer<vtkClipPolyData> clipper =
				vtkSmartPointer<vtkClipPolyData>::New();
			clipper->SetClipFunction(implicitCube);
#if VTK_MAJOR_VERSION <= 5
			clipper->SetInput(polyData);
#else
			clipper->SetInputData(polyData);
#endif
			clipper->InsideOutOn();
			clipper->Update();

			// Create a mapper and actor for clipped PolyData
			vtkSmartPointer<vtkPolyDataMapper> clippedMapper =
				vtkSmartPointer<vtkPolyDataMapper>::New();
			clippedMapper->SetInputConnection(clipper->GetOutputPort());
			clippedMapper->ScalarVisibilityOff();

			vtkSmartPointer<vtkActor> clippedActor =
				vtkSmartPointer<vtkActor>::New();
			clippedActor->SetMapper(clippedMapper);

			// Create a mapper and actor for cube
			vtkSmartPointer<vtkPolyDataMapper> cubeMapper =
				vtkSmartPointer<vtkPolyDataMapper>::New();
			cubeMapper->SetInputConnection(cubeSource->GetOutputPort());

			vtkSmartPointer<vtkActor> cubeActor =
				vtkSmartPointer<vtkActor>::New();
			cubeActor->SetMapper(cubeMapper);
			cubeActor->GetProperty()->SetRepresentationToWireframe();
			cubeActor->GetProperty()->SetOpacity(0.5);

			renderer->AddActor(clippedActor);
			renderer->AddActor(cubeActor);
			rw->Render();
		}

		void MetaEditor::boundSelector(){
			// Get the fem model and intilize the VTK Unstructured grid
			FEModel& fem = Context::instance().project().model().fem();
			FEModelVTK* vtkUnstructuredMesh = fem.getFEModelVTK();

			draw.cube(rw, vtkUnstructuredMesh->getVTKMesh()->GetCenter());
		}

		void MetaEditor::makeContour(){
			// Get the fem model and intilize the VTK Unstructured grid
			FEModel& fem = Context::instance().project().model().fem();
			FEModelVTK* vtkUnstructuredMesh = fem.getFEModelVTK();

			// Create a plane to cut
			vtkSmartPointer<vtkPlane> plane =
				vtkSmartPointer<vtkPlane>::New();
			//plane->SetOrigin(style->selectedActor->GetCenter());
			plane->SetOrigin(1, 0, 0);
			plane->SetNormal(1, 0, 0);

			double minBound[3];
			//minBound[0] = style->selectedActor->GetBounds()[0];
			//minBound[1] = style->selectedActor->GetBounds()[2];
			//minBound[2] = style->selectedActor->GetBounds()[4];

			double maxBound[3];
			//maxBound[0] = style->selectedActor->GetBounds()[1];
			//maxBound[1] = style->selectedActor->GetBounds()[3];
			//maxBound[2] = style->selectedActor->GetBounds()[5];

			double center[3];
			//center[0] = style->selectedActor->GetCenter()[0];
			//center[1] = style->selectedActor->GetCenter()[1];
			//center[2] = style->selectedActor->GetCenter()[2];

			//double distanceMin = sqrt(vtkMath::Distance2BetweenPoints(minBound, center));
			//double distanceMax = sqrt(vtkMath::Distance2BetweenPoints(maxBound, center));

			double distanceMin = 100;
			double distanceMax = 100;

			// Create cutter
			vtkSmartPointer<vtkCutter> cutter =
				vtkSmartPointer<vtkCutter>::New();
			cutter->SetCutFunction(plane);
#if VTK_MAJOR_VERSION <= 5
			cutter->SetInput(vtkUnstructuredMesh->getVTKMesh());
#else
			cutter->SetInputData(vtkUnstructuredMesh->getVTKMesh());
#endif
			cutter->GenerateValues(1, -distanceMin, distanceMax);
			vtkSmartPointer<vtkPolyDataMapper> cutterMapper =
				vtkSmartPointer<vtkPolyDataMapper>::New();
			cutterMapper->SetInputConnection(cutter->GetOutputPort());
			cutterMapper->ScalarVisibilityOff();

			// Create plane actor
			vtkSmartPointer<vtkActor> planeActor =
				vtkSmartPointer<vtkActor>::New();
			planeActor->GetProperty()->SetOpacity(0.5);
			planeActor->GetProperty()->SetEdgeColor(1.0, 0, 0);
			planeActor->GetProperty()->SetLineWidth(3);
			planeActor->SetMapper(cutterMapper);

			renderer->AddActor(planeActor);
			rw->Render();
		}

		void MetaEditor::makeFrame(){
			std::vector<vtkSmartPointer<vtkActor>> selectedPoints = style->getSelectedActors();

			double origin[3] = { selectedPoints.at(0)->GetCenter()[0], selectedPoints.at(0)->GetCenter()[1], selectedPoints.at(0)->GetCenter()[2] };
			double d1[3] = { selectedPoints.at(1)->GetCenter()[0], selectedPoints.at(1)->GetCenter()[1], selectedPoints.at(1)->GetCenter()[2] };
			double d2[3] = { selectedPoints.at(2)->GetCenter()[0], selectedPoints.at(2)->GetCenter()[1], selectedPoints.at(2)->GetCenter()[2] };

			double v1[3] = { (selectedPoints.at(1)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]), (selectedPoints.at(1)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]), (selectedPoints.at(1)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]) };
			double v2[3] = { 1, 0, 0 };
			double dot = vtkMath::Dot(v1, v2);
			if (dot > 1.0)
			{
				dot = 1.0;
			}
			else if (dot < -1.0)
			{
				dot = -1.0;
			}
			double angleX = vtkMath::DegreesFromRadians(acos(dot));

			double vy1[3] = { (selectedPoints.at(2)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]), (selectedPoints.at(2)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]), (selectedPoints.at(2)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]) };
			double vy2[3] = { 0, 1, 0 };
			double doty = vtkMath::Dot(vy1, vy2);
			if (doty > 1.0)
			{
				doty = 1.0;
			}
			else if (doty < -1.0)
			{
				doty = -1.0;
			}
			double angleY = vtkMath::DegreesFromRadians(acos(doty));

			double thirddir[3];
			vtkMath::Cross(vy1, vy2, thirddir);

			double vz1[3] = { (thirddir[0] - 0), (thirddir[1] - 0), (thirddir[2] - 0) };
			double vz2[3] = { 0, 0, 1 };
			double dotz = vtkMath::Dot(vz1, vz2);
			if (dotz > 1.0)
			{
				dotz = 1.0;
			}
			else if (dotz < -1.0)
			{
				dotz = -1.0;
			}
			double angleZ = vtkMath::DegreesFromRadians(acos(dotz));

			vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
			transform->Translate(selectedPoints.at(0)->GetCenter()[0], selectedPoints.at(0)->GetCenter()[1], selectedPoints.at(0)->GetCenter()[2]);

			vtkSmartPointer<vtkAxesActor> axes = vtkSmartPointer<vtkAxesActor>::New();

			// The axes are positioned with a user transform
			axes->SetUserTransform(transform);

			// axis label		
			axes->SetXAxisLabelText("");
			axes->SetYAxisLabelText("");
			axes->SetZAxisLabelText("");

			double v[3] = { 200.0, 200.0, 200.0 };
			axes->SetTotalLength(v);

			rw->GetRenderers()->GetFirstRenderer()->AddActor(axes);
			rw->Render();
		}

		void MetaEditor::selectBoxWidget(QString state){
			if (state == "true"){
				if (style->selectedActor != NULL){
					//BOX WIDGET ================================
					vtkSmartPointer<vtkActor> actor = style->selectedActor;

					boxWidget->GetRepresentation()->SetPlaceFactor(1); // Default is 0.5
					boxWidget->GetRepresentation()->PlaceWidget(actor->GetBounds());
					// Set up a callback for the interactor to call so we can manipulate the actor
					vtkSmartPointer<vtkBoxCallback> boxCallback =
						vtkSmartPointer<vtkBoxCallback>::New();
					boxCallback->SetActor(actor);
					boxWidget->AddObserver(vtkCommand::InteractionEvent, boxCallback);
					boxWidget->On();
					rw->Render();
				}
				else{
					//Context::log() << INFO << "Please Select an Entity !" << lendl;
				}
			}
			else{
				boxWidget->RemoveAllObservers();
				boxWidget->EnabledOff();
				rw->Render();
			}
		}

		void MetaEditor::setOpacity(float value){
			// Get the fem model and intilize the VTK Unstructured grid
			display.GetSceneActor("full_model")->GetProperty()->SetOpacity(value);
			rw->Render();
		}

		void MetaEditor::testr(){
			cout << "Testr\n";
		}
	}
}

