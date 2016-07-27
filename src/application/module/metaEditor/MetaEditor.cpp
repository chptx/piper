#include "MetaEditor.h"

#include "lib/hbm/VtkSelectionTools.h"

#include <vtkPlane.h>
#include <vtkCutter.h>
#include <vtkCubeSource.h>

#include <vtkBox.h>
#include <vtkClipPolyData.h>

#include <vtkGeometryFilter.h>
#include <vtkRendererCollection.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <utility>
#include <set>
#include <tinyxml/tinyxml2.h>
#include "version.h"
#include "lib/hbm/Helper.h"

using namespace std;
using namespace piper::hbm;
using namespace piper::metaeditor;
namespace piper {
	namespace metaeditor {
		MetaEditor::MetaEditor()
        {
            Context::instance().display().SetDisplayMode(DISPLAY_MODE::ENTITIES); // show entities by default
		}

		MetaEditor::~MetaEditor() { }


		void MetaEditor::SetPickingType(int type)
        {
            style = vtkMousePickStylePIPER::SafeDownCast(
                Context::instance().display().GetRenderWindow()->GetInteractor()->GetInteractorStyle());
            switch (type){
			case 0:
                Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
                style->SetPickingType(SELECTION_TARGET::NODES, false);
				break;
			case 1:
                Context::instance().display().DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn off highlights
                style->SetPickingType(SELECTION_TARGET::FACES, false);
				break;
			case 2:
                Context::instance().display().DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn off highlights
                style->SetPickingType(SELECTION_TARGET::ELEMENTS, false);
				break;
			case 3:
                Context::instance().display().DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
                style->SetPickingType(SELECTION_TARGET::ENTITIES, false);
				break;
            case 4:
                Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
                style->SetPickingType(SELECTION_TARGET::FREE_POINTS, false);
                break;
            case 5:
                Context::instance().display().DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn off highlights
                style->SetPickingType(SELECTION_TARGET::ELEMENTS, true); // RUBBERBAND PICKING OF ELEMENTS
                break;
            case 6:
                Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS);
                style->SetPickingType(SELECTION_TARGET::CREATE_POINTS, false);
                break;
            case -1:
			default:
                Context::instance().display().DeactivateDisplayMode(DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn off highlights
                style->SetPickingType(SELECTION_TARGET::NONE, false);
				break;
			}

		}

        void MetaEditor::FramesActive(bool activateFrames)
        {
            if (activateFrames)
                Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::AXES);
            else Context::instance().display().DeactivateDisplayMode(DISPLAY_MODE::AXES);
            Context::instance().display().Refresh();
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
			case 5:
				Context::instance().display().SetDisplayMode(DISPLAY_MODE::GENERICMETADATA);
				break;
			default:
                Context::instance().display().SetDisplayMode(DISPLAY_MODE::NONE);
				break;
			}
            Context::instance().display().Refresh();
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
                Context::instance().display().AddActor(actor, name.str(), false, DISPLAY_MODE::ENTITIES);
				i++;
			}
			Context::instance().display().GetRenderWindow()->Render();
		}

#pragma endregion	

		/// <summary>
		/// Add newly created Element Set to local vectors
		/// </summary>
		void MetaEditor::addElementSet(QString name){            
			elementSet eleSet;
			eleSet.Name = name.toStdString();
            vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();

            auto actors = Context::instance().display().GetDisplayActors();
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
			activeElementSets.push_back(eleSet);
		}

		/// <summary>
		/// Add newly created Entity to FEM
		/// </summary>
		void MetaEditor::addEntity(QString name){
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();

			FEModelVTK* m_fvtk = m_fem.getFEModelVTK();
			vtkSmartPointer<vtkUnstructuredGrid> m_mesh = m_fvtk->getVTKMesh();
			Entity entity;
			entity.setName(name.toStdString());

			vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();

			auto actors = Context::instance().display().GetDisplayActors();
			for (auto it = actors->begin(); it != actors->end(); ++it)// for each actor
			{
				if (it->second->HasSelectedCells())
				{
					auto sel_primitives = st->ObtainSelectionArrayCells(it->second->GetOriginalDataSet(), false); // get the selection array for cells of the original dataset of the actor
					for (int i = 0; i < sel_primitives->GetNumberOfTuples(); i++) // for each cell
					{
						if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED) // if that cell is selected, add it to the element
						{
							vtkCell *cell = it->second->GetOriginalDataSet()->GetCell(i);
							int type = cell->GetCellType();

							if (type == VTK_LINE) {//1D
								m_meta.group_elements_1d.addInGroup(i);
							}
							else if ((type == VTK_TRIANGLE) || (type == VTK_QUAD)) {//2D
								m_meta.group_elements_2d.addInGroup(i);
							}
							else { //3D
								m_meta.group_elements_3d.addInGroup(i);
							}
						}
					}
				}
			}
			m_fem.set(&m_meta.group_elements_1d);
			m_fem.set(&m_meta.group_elements_2d);
			m_fem.set(&m_meta.group_elements_3d);
			cout << m_meta.group_elements_1d.getId() << std::endl;
			cout << m_meta.group_elements_2d.getId() << std::endl;
			cout << m_meta.group_elements_3d.getId() << std::endl;
			entity.get_groupElement1D().push_back(m_meta.group_elements_1d.getId());
			entity.get_groupElement2D().push_back(m_meta.group_elements_2d.getId());
			entity.get_groupElement3D().push_back(m_meta.group_elements_3d.getId());
			m_meta.addEntity(entity);

			FEModelVTK* vtkUnstructuredMesh = m_fem.getFEModelVTK();
			vtkUnstructuredMesh->addEntityMesh(entity, m_fem, true);

			Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
				cout << it->second.name() << std::endl;
			}
			new_entities.push_back(name.toStdString());
		}

        void MetaEditor::addElementSet_LegacyForLandmarkEditor(QString name){
            int j = 0;
            std::vector<vtkSmartPointer<vtkCellPicker>> selectedElements;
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

            Context::instance().display().RemoveAllActors();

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

			vtkSmartPointer<VtkDisplayActor> clippedActor =
                vtkSmartPointer<VtkDisplayActor>::New();
			clippedActor->SetMapper(clippedMapper);

			// Create a mapper and actor for cube
			vtkSmartPointer<vtkPolyDataMapper> cubeMapper =
				vtkSmartPointer<vtkPolyDataMapper>::New();
			cubeMapper->SetInputConnection(cubeSource->GetOutputPort());

            vtkSmartPointer<VtkDisplayActor> cubeActor =
                vtkSmartPointer<VtkDisplayActor>::New();
			cubeActor->SetMapper(cubeMapper);
			cubeActor->GetProperty()->SetRepresentationToWireframe();
			cubeActor->GetProperty()->SetOpacity(0.5);

            Context::instance().display().AddActor(clippedActor, "metaEditorClippedActor", false, DISPLAY_MODE::ENTITIES, true, false);
            Context::instance().display().AddActor(cubeActor, "metaEditorCubeActor", false, DISPLAY_MODE::ENTITIES, true, false);
            Context::instance().display().GetRenderWindow()->Render();
		}

		void MetaEditor::boundSelector(){
			// Get the fem model and intilize the VTK Unstructured grid
			FEModel& fem = Context::instance().project().model().fem();
			FEModelVTK* vtkUnstructuredMesh = fem.getFEModelVTK();

            draw.cube(Context::instance().display().GetRenderWindow(), vtkUnstructuredMesh->getVTKMesh()->GetCenter());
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
			vtkSmartPointer<VtkDisplayActor> planeActor =
                vtkSmartPointer<VtkDisplayActor>::New();
			planeActor->GetProperty()->SetOpacity(0.5);
			planeActor->GetProperty()->SetEdgeColor(1.0, 0, 0);
			planeActor->GetProperty()->SetLineWidth(3);
			planeActor->SetMapper(cutterMapper);

            Context::instance().display().AddActor(planeActor, "metaEditorplaneActor", false, DISPLAY_MODE::ENTITIES, true, false);
            Context::instance().display().GetRenderWindow()->Render();
		}

		void MetaEditor::makeFrame(){
            auto actors = Context::instance().display().GetDisplayActors();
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
                    Context::instance().display().AddAxesActor(axes, name.str(), false);
                    Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::AXES);
                }
            }

            Context::instance().display().Refresh();
		}

		void MetaEditor::selectBoxWidget(QString state){
		/*	if (state == "true"){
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
			}*/
		}

		void MetaEditor::saveMetadata(QString filePath){
			std::string file = filePath.toStdString();
			cout << "Save" << std::endl;
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();

			// build tinyxml document
			tinyxml2::XMLDocument model;
			tinyxml2::XMLElement* element;

			model.InsertEndChild(model.NewDeclaration());
			model.InsertEndChild(model.NewUnknown("DOCTYPE piper SYSTEM \"hbm.dtd\""));

			tinyxml2::XMLElement* xmlPiper = model.NewElement("piper");
			std::ostringstream version;
			version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR;
			xmlPiper->SetAttribute("version", version.str().c_str());
			model.InsertEndChild(xmlPiper);

			// entities
			Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {				
				if (std::find(new_entities.begin(), new_entities.end(), it->second.name()) != new_entities.end()){
					element = model.NewElement("entity");
					element->SetAttribute("name", it->second.name().c_str());

					VId group = it->second.get_groupElement1D();
					tinyxml2::XMLElement* gElement = model.NewElement("g1D");
					for (auto it = group.begin(); it != group.end(); ++it) {
						VId sid = m_fem.getGroupElements1D(*it).get();
						for (auto it = sid.begin(); it != sid.end(); ++it) {
							tinyxml2::XMLElement* ele = model.NewElement("e");
							Element1D const& elem = m_fem.getElement1D(*it);
							ele->SetAttribute("id", elem.getId());
							gElement->InsertEndChild(ele);
						}
					}
					element->InsertEndChild(gElement);
					
					group = it->second.get_groupElement2D();
					gElement = model.NewElement("g2D");
					for (auto it = group.begin(); it != group.end(); ++it) {				

						VId sid = m_fem.getGroupElements2D(*it).get();
						for (auto it = sid.begin(); it != sid.end(); ++it) {
							tinyxml2::XMLElement* ele = model.NewElement("e");
							Element2D const& elem = m_fem.getElement2D(*it);
							ele->SetAttribute("id", elem.getId());
							gElement->InsertEndChild(ele);
						}						
					}
					element->InsertEndChild(gElement);

					group = it->second.get_groupElement3D();
					gElement = model.NewElement("g3D");
					for (auto it = group.begin(); it != group.end(); ++it) {
						VId sid = m_fem.getGroupElements3D(*it).get();
						for (auto it = sid.begin(); it != sid.end(); ++it) {
							tinyxml2::XMLElement* ele = model.NewElement("e");
							Element3D const& elem = m_fem.getElement3D(*it);
							ele->SetAttribute("id", elem.getId());
							gElement->InsertEndChild(ele);
						}
					}
					element->InsertEndChild(gElement);

					xmlPiper->InsertEndChild(element);
				}
			}

			// write tinyxml document
			model.SaveFile(file.c_str());
			if (model.Error()) {
				std::cerr << "[FAILED] Save model file: " << file << std::endl;
				if (model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
				if (model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
				if (model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
			}
		}

		void MetaEditor::openMetadata(QString filePath){
			std::string file = filePath.toStdString();
			cout << "Open" << std::endl;
			tinyxml2::XMLDocument model;
			model.LoadFile(file.c_str());
			if (model.Error()) {
				std::stringstream str;
				str << "Failed to load model file: " << file << std::endl;
				if (model.ErrorName())	    str << model.ErrorName() << std::endl;
				if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
				if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
				throw std::runtime_error(str.str().c_str());
			}

			tinyxml2::XMLElement* element;
			tinyxml2::XMLElement* xmlPiper = model.FirstChildElement("piper");

			element = model.FirstChildElement("piper")->FirstChildElement("entity");
			if (std::find(new_entities.begin(), new_entities.end(), element->Attribute("name")) != new_entities.end()){
				cout << element->Attribute("name") << std::endl;
			}
		}
	}
}

