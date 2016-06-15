#include "MetaEditor.h"
#include "lib/hbm/VtkSelectionTools.h"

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
		MetaEditor::MetaEditor() : display("metaEditor"), metaDisplay("metaDisplay")
        {
            style = vtkSmartPointer<vtkMousePickStylePIPER>::New();
            style->SetPickingType(SELECTION_TARGET::NONE, false);
            style->SetParentDisplay(&display);
		}

		MetaEditor::~MetaEditor() { }

		void MetaEditor::displayModel(){
			display.loadContextData();
			modelDisplay(1); // show entities by default

			rw = display.GetRenderWindow();
			renderer = rw->GetDefaultRenderer();

			actors = display.GetDisplayActors();
			(*actors)["full_model"]->GetProperty()->SetOpacity(0.0);

			style->SetDefaultRenderer(renderer);

			rw->GetInteractor()->SetInteractorStyle(style);
			
			metaDisplay.initialize(&display);
		}

		void MetaEditor::SetPickingType(int type){

            switch (type){
			case 0:
                display.ActivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
                style->SetPickingType(SELECTION_TARGET::NODES, false);
				break;
			case 1:
                display.DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn off highlights
                style->SetPickingType(SELECTION_TARGET::FACES, false);
				break;
			case 2:
                display.DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn off highlights
                style->SetPickingType(SELECTION_TARGET::ELEMENTS, false);
				break;
			case 3:
                display.DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
                style->SetPickingType(SELECTION_TARGET::ENTITIES, false);
				break;
            case 4:
                display.ActivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
                style->SetPickingType(SELECTION_TARGET::FREE_POINTS, false);
                break;
            case 5:
                display.DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn off highlights
                style->SetPickingType(SELECTION_TARGET::ELEMENTS, true); // RUBBERBAND PICKING OF ELEMENTS
                break;
            case 6:
                display.ActivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
                style->SetPickingType(SELECTION_TARGET::CREATE_POINTS, false);
                break;
            case 7:
                display.ActivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
                style->SetPickingType(SELECTION_TARGET::LANDMARKS, false);
                break;
            case -1:
			default:
                display.DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn off highlights
                style->SetPickingType(SELECTION_TARGET::NONE, false);
				break;
			}

			style->SetDefaultRenderer(renderer);
			rw->GetInteractor()->SetInteractorStyle(style);
		}

        void MetaEditor::FramesActive(bool activateFrames)
        {
            if (activateFrames)
                display.ActivateDisplayMode(DISPLAY_MODE::AXES);
            else display.DeactivateDisplayMode(DISPLAY_MODE::AXES);
            display.Refresh();
        }

#pragma region Tables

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
			case 4:
				display.SetDisplayMode(DISPLAY_MODE::GENERICMETADATA);
				break;
			default:
				display.SetDisplayMode(DISPLAY_MODE::NONE);
				break;
			}
			display.Refresh();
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
				vtkSmartPointer<vtkPoints> pts = vtkSmartPointer<vtkPoints>::New();
				for (auto itt = Points.begin(); itt != Points.end(); ++itt){
					pts->InsertNextPoint(Points.at(j).cords);
					j++;
				}
                // create a new polygon for each and add it to the display - this is pretty bad, it should just be one new vtkUnstructuredGrid containing all the elements
				auto actor = draw.polygon(pts);
				actor->GetProperty()->SetColor(0.0, 0.0, 1.0);
                std::stringstream name;
                name << "element_set_" << index << "_element_" << i;
                display.AddActor(actor, name.str(), DISPLAY_MODE::ENTITIES); 
				i++;
			}
			rw->Render();
		}

/*<<<<<<< HEAD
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

			m_meta.m_hbm_contours = main_repo.readContour(contourFile, &m_meta.cont_det.contour_map);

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
=======
*/
#pragma endregion	
//>>>>>>> 2ddba07f414808d97760efc5bc82b863eaf3735f

		/// <summary>
		/// Add newly created Element Set to local vectors
		/// </summary>
		void MetaEditor::addElementSet(QString name){            
			elementSet eleSet;
			eleSet.Name = name.toStdString();
            vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();

            auto actors = display.GetDisplayActors();
            for (auto it = actors->begin(); it != actors->end(); ++it)// for each actor
            {
                if (it->second->HasSelectedCells())
                {
                    auto sel_primitives = st->ObtainSelectionArrayCells(it->second->GetOriginalDataSet(), false); // get the selection array for cells of the original dataset of the actor
                    for (int i = 0; i < sel_primitives->GetNumberOfTuples(); i++) // for each cell
                    {
                        if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED) // if that cell is selected, add it to the element
                        {
                            vtkCell *cell = it->second->GetOriginalDataSet()->GetCell(i); // the element to be added
                            vtkSmartPointer<vtkPoints> pts = cell->GetPoints();
                            int nbPoints = pts->GetNumberOfPoints();

                            element Element;
                            Element.Type = cell->GetCellType();

                            for (int i = 0; i < nbPoints; i++){
                                point Pt;
                                pts->GetPoint(i, Pt.cords);
                                Element.Points.push_back(Pt);
                            }
                            eleSet.Elements.push_back(Element);
                        }
                    }
                }
			}
            std::cout << eleSet.Elements.size() << std::endl;
			activeElementSets.push_back(eleSet);
		}		

        void MetaEditor::addElementSet_LegacyForLandmarkEditor(QString name){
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
            auto actors = display.GetDisplayActors();
            vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();
            for (auto it = actors->begin(); it != actors->end(); it++)
            {
                vtkSmartPointer<VtkDisplayActor> actor = it->second;
                if (actor->GetNoSelectedPoints() > 2) // we need three selected points
                {
                    auto sel_primitives = st->ObtainSelectionArrayPoints(actor->GetOriginalDataSet(), false);

                    // get the first three selected points
                    // this is a bit ineffective, but I don't think it will be a bottle neck. in case it feels like it is, we can add a special list to the VtkDisplayActor
                    // that contains the IDs of the picked points
                    vtkIdType indx[3];
                    for (vtkIdType i = 0, count = 0; count < 3; i++) // we need the actor has at least three selected points, so the count < 3 should stop the loop always...assumes that nothing messes up the selected points count
                    {
                        if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED)
                            indx[count++] = i;
                    }

                    // the three selected points - origin, d1 and d2
                    double origin[3];// = { selectedPoints.at(0)->GetCenter()[0], selectedPoints.at(0)->GetCenter()[1], selectedPoints.at(0)->GetCenter()[2] };
                    double d1[3];// = { selectedPoints.at(1)->GetCenter()[0], selectedPoints.at(1)->GetCenter()[1], selectedPoints.at(1)->GetCenter()[2] };
                    double d2[3];//= { selectedPoints.at(2)->GetCenter()[0], selectedPoints.at(2)->GetCenter()[1], selectedPoints.at(2)->GetCenter()[2] };
                    actor->GetOriginalDataSet()->GetPoint(indx[0], origin);
                    actor->GetOriginalDataSet()->GetPoint(indx[1], d1);
                    actor->GetOriginalDataSet()->GetPoint(indx[2], d2);

                    // dont understand this part - v2 is 1,0,0, so result of v1 dot v2 will always be v1[0]...so I skipped all the computations since v1 and v2 is not used elsewhere
              //      double v1[3] = { (selectedPoints.at(1)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]), (selectedPoints.at(1)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]), (selectedPoints.at(1)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]) };
                //    double v2[3] = { 1, 0, 0 };
                    double dot = d1[0] - origin[0]; // vtkMath::Dot(v1, v2);
                    if (dot > 1.0)
                    {
                        dot = 1.0;
                    }
                    else if (dot < -1.0)
                    {
                        dot = -1.0;
                    }
                    double angleX = vtkMath::DegreesFromRadians(acos(dot));

                    // is it supposed to be the same three terms in each axis?
                    double vy1[3] = { d2[0] - origin[0], d2[0] - origin[0], d2[0] - origin[0] }; //{ (selectedPoints.at(2)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]), (selectedPoints.at(2)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]), (selectedPoints.at(2)->GetCenter()[0] - selectedPoints.at(0)->GetCenter()[0]) };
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
                    transform->Translate(origin[0], origin[1], origin[2]);

                    vtkSmartPointer<vtkAxesActor> axes = vtkSmartPointer<vtkAxesActor>::New();

                    // The axes are positioned with a user transform
                    axes->SetUserTransform(transform);

                    // axis label		
                    axes->SetXAxisLabelText("");
                    axes->SetYAxisLabelText("");
                    axes->SetZAxisLabelText("");

                    double v[3] = { 100.0, 100.0, 100.0 };
                    axes->SetTotalLength(v);
                    std::stringstream name;
                    name << "axes_at_" << origin[0] << "_" << origin[1] << "_" << origin[2];
                    display.AddAxesActor(axes, name.str());
                    display.ActivateDisplayMode(DISPLAY_MODE::AXES);
                }
            }

            display.Refresh();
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

		void MetaEditor::testr(){
			cout << "Testr\n";
		}
	}
}

