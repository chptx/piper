#include "MetaEditor.h"

#include "lib/hbm/VtkSelectionTools.h"

#include <vtkPlane.h>
#include <vtkCutter.h>
#include <vtkCubeSource.h>
#include <vtkPolyDataMapper.h>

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
#include "lib/hbm/Group.h"
#include "lib/hbm/Helper.h"

#include <vtkProperty.h>
#include <vtkMath.h>
#include <vtkBitArray.h>
#include <vtkCenterOfMass.h>
#include <vtkSphereSource.h>
#include <vtkPlaneSource.h>

#include "vtkCellData.h"
#include "vtkPointData.h"
#include <boost/container/list.hpp>

#include <utility>

#include <tinyxml/tinyxml2.h>

#include "common/message.h"
#include "common/logging.h"

#include "anatomyDB/query.h"

#include <fstream>

// for visualization
#include <vtkLookupTable.h>
#include <vtkCellData.h>
#include <vtkPointData.h>
#include <vtkPolyData.h>
#include "lib/hbm/VtkSelectionTools.h"
#include <vtkFloatArray.h>
#include <vtkCellArray.h>
#include <vtkColorTransferFunction.h>
#include <vtkBitArray.h>
#include <vtkDoubleArray.h>
#include <iostream>

#include <QDebug>
#include <QString>
#include <QTextStream>
#include <QFileInfo>
#include <QProcess>
#include <QCoreApplication>
#include <QtQuick>
#include <QFuture>
#include <QtConcurrent/QtConcurrent>

#include <boost/container/map.hpp>

using namespace piper::hbm;
using namespace piper::metaeditor;
namespace piper {
	namespace metaeditor {
		MetaEditor::MetaEditor()
        {
            Context::instance().display().SetDisplayMode(DISPLAY_MODE::ENTITIES); // show entities by default
		}

		MetaEditor::~MetaEditor() { }

        void MetaEditor::FramesActive(bool activateFrames)
        {
            if (activateFrames)
                Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::AXES);
            else Context::instance().display().DeactivateDisplayMode(DISPLAY_MODE::AXES);
			Context::instance().display().Refresh(false);
        }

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
			Context::instance().display().Refresh(false);
		}
#pragma endregion

		void MetaEditor::addEntityBusyIndicator(QString name){
			Context::instance().performAsynchronousOperation(std::bind(&MetaEditor::addEntity, this, name), false, false, false, false, false);
		}

#pragma region AddingNewObjects
		/// <summary>
		/// Add newly created Entity to FEM
		/// </summary>
		void MetaEditor::addEntity(QString name){
			if (!Context::instance().project().model().empty()) {				
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata& m_meta = Context::instance().project().model().metadata();
				FEModelVTK* m_fvtk = m_fem.getFEModelVTK();

				GroupElements1DPtr new_ge1D = m_fem.get_GroupElements1DPtr();
				GroupElements2DPtr new_ge2D = m_fem.get_GroupElements2DPtr();
				GroupElements3DPtr new_ge3D = m_fem.get_GroupElements3DPtr();
				VId vid1D, vid2D, vid3D;				
				SId sId1D, sId2D, sId3D;

				// ------------------------------------------------------------------------------
				// Check for selected entities
				// ------------------------------------------------------------------------------
				std::vector <std::string> selectedActorNames = Context::instance().display().GetSelectedActorNames();
				if (selectedActorNames.size() > 0){
					for (auto it = selectedActorNames.begin(); it != selectedActorNames.end(); ++it){
						VId ge1D = m_meta.entity(*it).get_groupElement1D();
						VId ge2D = m_meta.entity(*it).get_groupElement2D();
						VId ge3D = m_meta.entity(*it).get_groupElement3D();

						for (auto it = ge1D.begin(); it != ge1D.end(); ++it)
							sId1D.insert(m_fem.getGroupElements1D(*it).get().begin(), m_fem.getGroupElements1D(*it).get().end());
						for (auto it = ge2D.begin(); it != ge2D.end(); ++it)
							sId2D.insert(m_fem.getGroupElements2D(*it).get().begin(), m_fem.getGroupElements2D(*it).get().end());
						for (auto it = ge3D.begin(); it != ge3D.end(); ++it)
							sId3D.insert(m_fem.getGroupElements3D(*it).get().begin(), m_fem.getGroupElements3D(*it).get().end());
					}

					for (auto it = sId1D.begin(); it != sId1D.end(); ++it)
						vid1D.push_back(*it);
					for (auto it = sId2D.begin(); it != sId2D.end(); ++it)
						vid2D.push_back(*it);
					for (auto it = sId3D.begin(); it != sId3D.end(); ++it)
						vid3D.push_back(*it);					
				}				

				// ------------------------------------------------------------------------------
				// Check for selected elements
				// ------------------------------------------------------------------------------
				auto actors = Context::instance().display().GetDisplayActors();
				vtkUnstructuredGrid *contextModel = Context::instance().project().model().fem().getFEModelVTK()->getVTKMesh();
				vtkSmartPointer<vtkIntArray> eid = vtkIntArray::SafeDownCast(contextModel->GetCellData()->GetArray("eid"));
				bool e1D_flag = false, e2D_flag = false, e3D_flag = false;
				for (auto it = actors->begin(); it != actors->end(); ++it)// for each actor
				{
					if (it->second->HasSelectedCells())
					{
						auto sel_primitives = hbm::vtkSelectionTools::ObtainSelectionArrayCells(it->second->GetOriginalDataSet(), false); // get the selection array for cells of the original dataset of the actor
						for (int i = 0; i < sel_primitives->GetNumberOfTuples(); i++) // for each cell
						{
							if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED) // if that cell is selected, add it to the element
							{									
								int indexInMainMesh = vtkIntArray::SafeDownCast(m_fvtk->getEntity(it->first)->GetCellData()->GetArray(ORIGINAL_CELL_IDS))->GetValue(i);
								int piperID = vtkIntArray::SafeDownCast(eid)->GetValue(indexInMainMesh);
								vtkCell *cell = it->second->GetOriginalDataSet()->GetCell(i);
								int type = cell->GetCellType();

								if (type == VTK_LINE) {//1D
									e1D_flag = true;
									vid1D.push_back(piperID);
								}
								else if ((type == VTK_TRIANGLE) || (type == VTK_QUAD)) {//2D
									e2D_flag = true;
									vid2D.push_back(piperID);
								}
								else { //3D
									e3D_flag = true;
									vid3D.push_back(piperID);
								}
							}
						}
					}
				}

				if (selectedActorNames.size() > 0 || e1D_flag == true || e2D_flag == true || e3D_flag == true){
					//Create new Entity
					Entity newEntity(name.toStdString());

					if (selectedActorNames.size() > 0 || e1D_flag == true){
						new_ge1D->set(vid1D);
						m_fem.set(new_ge1D);
						newEntity.get_groupElement1D().push_back(new_ge1D->getId());
					}
					if (selectedActorNames.size() > 0 || e2D_flag == true){
						new_ge2D->set(vid2D);
						m_fem.set(new_ge2D);
						newEntity.get_groupElement2D().push_back(new_ge2D->getId());
					}
					if (selectedActorNames.size() > 0 || e3D_flag == true){
						new_ge3D->set(vid3D);
						m_fem.set(new_ge3D);
						newEntity.get_groupElement3D().push_back(new_ge3D->getId());
					}

					m_meta.addEntity(newEntity);

					vtkSmartPointer<vtkUnstructuredGrid> entityMesh = m_fvtk->addEntityMesh(newEntity, m_fem, false);
					Context::instance().display().AddVtkPointSet(entityMesh, name.toStdString(), true, DISPLAY_MODE::ENTITIES, true, true);
					Context::instance().display().SetObjectColor(name.toStdString(), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);
					if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::ENTITIES))
					{
						Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::ENTITIES);
					}
					Context::instance().display().Refresh(false);
					Context::instance().display().RemoveNonpersistentActors();
				}
				else{
					pInfo() << INFO << QStringLiteral("No entity/element selected");
				}
			}
		}

		/// <summary>
		/// Add newly created Landmark to FEM
		/// </summary>
		void MetaEditor::addLandmark(QString name, QString type){
			if (!Context::instance().project().model().empty()) {
				Metadata& m_meta = Context::instance().project().model().metadata();
				vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();

				std::string typeStr = type.toStdString();
				Landmark::Type m_type;
				vtkSmartPointer<VtkDisplayActor> actor;

				std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::tolower);
				if (!typeStr.compare("point")){
					m_type = Landmark::Type::POINT;
				}
				else if (!typeStr.compare("sphere")){
					m_type = Landmark::Type::SPHERE;
				}
				else if (!typeStr.compare("barycenter")){
					m_type = Landmark::Type::BARYCENTER;
				}
				else if (!typeStr.compare("centroid_points")){
					m_type = Landmark::Type::POINT;
				}
				else if (!typeStr.compare("centroid_section")){
					m_type = Landmark::Type::POINT;
				}

				Landmark landmark(name.toStdString(), m_type);

				auto actors = Context::instance().display().GetDisplayActors();
				for (auto it = actors->begin(); it != actors->end(); ++it)// for each actor
				{
					if (it->second->HasSelectedPoints())
					{
						auto sel_primitives = st->ObtainSelectionArrayPoints(it->second->GetOriginalDataSet(), false);
						for (int i = 0; i < sel_primitives->GetNumberOfTuples(); i++)
						{
							if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED)
							{
								landmark.get_groupNode().push_back(i);
							}
						}
					}
				}
				m_meta.addLandmark(landmark);
				new_landmarks.push_back(name.toStdString());
				Context::instance().display().RemoveNonpersistentActors();

				getCentroid(name);
			}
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
					vtkIdType indx[3];
					for (vtkIdType i = 0, count = 0; count < 3; i++)
					{
						if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED)
							indx[count++] = i;
					}

					// the three selected points - origin, d1 and d2
					double origin[3];
					double d1[3];
					double d2[3];
					actor->GetOriginalDataSet()->GetPoint(indx[0], origin);
					actor->GetOriginalDataSet()->GetPoint(indx[1], d1);
					actor->GetOriginalDataSet()->GetPoint(indx[2], d2);

					double dot = d1[0] - origin[0];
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
					double vy1[3] = { d2[0] - origin[0], d2[0] - origin[0], d2[0] - origin[0] };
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
					transform->RotateX(angleX);
					transform->RotateY(angleY);
					transform->RotateZ(angleZ);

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

			Context::instance().display().Refresh(false);
		}

		/// <summary>
		/// Add newly created Joint to FEM
		/// </summary>
		void MetaEditor::addJoint(QString name, QString contrainedType, QString entity1, int entity1Frame, QString entity2, int entity2Frame){
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();

			EntityJoint joint = EntityJoint(name.toStdString());
			if (contrainedType.toStdString() == "HARD"){
				joint.setConstrainedDofType(piper::hbm::BaseJointMetadata::ConstrainedDofType::HARD);
			}
			else{
				joint.setConstrainedDofType(piper::hbm::BaseJointMetadata::ConstrainedDofType::SOFT);
			}			
			joint.setEntity1(entity1.toStdString());
			joint.setEntity2(entity2.toStdString());
			joint.setEntity1FrameId(entity1Frame);
			joint.setEntity2FrameId(entity2Frame);

			m_meta.addJoint(joint);
			new_joints.push_back(name.toStdString());

			if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::AXES))
			{
				Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::AXES);
			}
			Context::instance().display().Refresh(false);
		}

		/// <summary>
		/// Add newly created GenericMetadata to FEM
		/// </summary>
		void MetaEditor::addGenericMetadata(QString name){
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();

			FEModelVTK* m_fvtk = m_fem.getFEModelVTK();
			vtkSmartPointer<vtkUnstructuredGrid> m_mesh = m_fvtk->getVTKMesh();
			GenericMetadata newGenericMetadata(name.toStdString());

			vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();
			vtkSmartPointer<vtkUnstructuredGrid> entityMesh = vtkSmartPointer<vtkUnstructuredGrid>::New();
			entityMesh->Allocate();
			vtkSmartPointer<vtkIntArray> origCellIds = vtkSmartPointer<vtkIntArray>::New();
			origCellIds->SetName(ORIGINAL_CELL_IDS);
			origCellIds->Initialize();
			vtkIdType list[8];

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
								newGenericMetadata.get_groupElement1D().push_back(i);

								Element1D const& elem = m_fem.getElement1D(i);
								ElemDef const& elemDef = elem.get();
								for (auto n = 0; n < elemDef.size(); ++n)
									list[n] = elemDef[n];

								entityMesh->InsertNextCell(VTK_LINE, 2, list);
								origCellIds->InsertNextValue(i);
							}
							else if ((type == VTK_TRIANGLE) || (type == VTK_QUAD)) {//2D
								newGenericMetadata.get_groupElement2D().push_back(i);

								Element2D const& elem = m_fem.getElement2D(i);
								ElemDef const& elemDef = elem.get();
								for (auto n = 0; n < elemDef.size(); ++n)
									list[n] = elemDef[n];

								if ((elem.getType() == ELT_TRI) || (elem.getType() == ELT_TRI_THICK))
									entityMesh->InsertNextCell(VTK_TRIANGLE, elemDef.size(), list);
								else
									entityMesh->InsertNextCell(VTK_QUAD, elemDef.size(), list);
								origCellIds->InsertNextValue(i);
							}
							else { //3D
								newGenericMetadata.get_groupElement3D().push_back(i);

								Element3D const& elem = *(m_fem.get<Element3D>(i));
								ElemDef const& elemDef = elem.get();
								for (auto n = 0; n < elemDef.size(); ++n)
									list[n] = elemDef[n];

								if (elem.getType() == ELT_HEXA)
									entityMesh->InsertNextCell(VTK_HEXAHEDRON, elemDef.size(), list);
								else if (elem.getType() == ELT_PENTA)
									entityMesh->InsertNextCell(VTK_WEDGE, elemDef.size(), list);
								else if (elem.getType() == ELT_TETRA)
									entityMesh->InsertNextCell(VTK_TETRA, elemDef.size(), list);
								else if (elem.getType() == ELT_PYRA)
									entityMesh->InsertNextCell(VTK_PYRAMID, elemDef.size(), list);
								else continue;
								origCellIds->InsertNextValue(i);
							}
						}
					}					
				}
				if (it->second->HasSelectedPoints()){
					auto sel_primitives = st->ObtainSelectionArrayPoints(it->second->GetOriginalDataSet(), false);
					for (int i = 0; i < sel_primitives->GetNumberOfTuples(); i++)
					{
						if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED)
						{
							newGenericMetadata.get_groupNode().push_back(i);
						}
					}
				}
			}
			m_meta.addGenericmetadata(newGenericMetadata);
			new_genericmetadatas.push_back(name.toStdString());

			entityMesh->GetCellData()->AddArray(origCellIds);
			entityMesh->SetPoints(m_mesh->GetPoints());
			for (int i = 0; i < m_mesh->GetPointData()->GetNumberOfArrays(); i++)
				entityMesh->GetPointData()->AddArray(m_mesh->GetPointData()->GetArray(i));

			Context::instance().display().AddVtkPointSet(entityMesh, name.toStdString(), true, DISPLAY_MODE::GENERICMETADATA, true, true);
			Context::instance().display().SetObjectColor(name.toStdString(), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);

			if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::GENERICMETADATA))
			{
				Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::GENERICMETADATA);
			}
			Context::instance().display().Refresh(false);
			Context::instance().display().RemoveNonpersistentActors();
			getCentroid(name, DISPLAY_MODE::GENERICMETADATA);
		}
#pragma endregion

		void MetaEditor::getCentroid(QString name, DISPLAY_MODE mode){
			bool pointsPicked = false;

			vtkSmartPointer<vtkPoints> pts = vtkSmartPointer<vtkPoints>::New();

			vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();

			auto actors = Context::instance().display().GetDisplayActors();
			for (auto it = actors->begin(); it != actors->end(); ++it)// for each actor
			{
				if (it->second->HasSelectedPoints())
				{
					auto sel_primitives = st->ObtainSelectionArrayPoints(it->second->GetOriginalDataSet(), false); // get the selection array for cells of the original dataset of the actor
					for (int i = 0; i < sel_primitives->GetNumberOfTuples(); i++) // for each cell
					{
						if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED) // if that cell is selected, add it to the element
						{
							pts->InsertNextPoint(it->second->GetOriginalDataSet()->GetPoint(i));
						}
					}
					pointsPicked = true;
				}
			}
			if (pointsPicked){
				vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
				polydata->SetPoints(pts);

				// Compute the center of mass
				vtkSmartPointer<vtkCenterOfMass> centerOfMassFilter = vtkSmartPointer<vtkCenterOfMass>::New();
#if VTK_MAJOR_VERSION <= 5
				centerOfMassFilter->SetInput(polydata);
#else
				centerOfMassFilter->SetInputData(polydata);
#endif
				centerOfMassFilter->SetUseScalarsAsWeights(false);
				centerOfMassFilter->Update();

				double center[3];
				centerOfMassFilter->GetCenter(center);

				vtkSmartPointer<VtkDisplayActor> actor = draw.point(center[0], center[1], center[2], POINTHIGHLIGHT_DEF_RADIUS, 0.0, 0.0, 1.0);

				Context::instance().display().AddActor(actor, name.toStdString(), false, mode, true, false);

				if (!Context::instance().display().IsDisplayModeActive(mode))
				{
					Context::instance().display().ActivateDisplayMode(mode);
				}
				Context::instance().display().Refresh(false);
			}			
		}	

		void MetaEditor::saveMetadata(std::string const& filePath){
			if (!Context::instance().project().model().empty()) {
				pInfo() << START << QStringLiteral("Saving Metadata...");
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata& m_meta = Context::instance().project().model().metadata();

				// build tinyxml document
				tinyxml2::XMLDocument model;
				tinyxml2::XMLElement* element;

				model.InsertEndChild(model.NewDeclaration());
				tinyxml2::XMLElement* xmlPiper = model.NewElement("piper");
				std::ostringstream version;
                version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR << "." << PIPER_VERSION_PATCH;
				xmlPiper->SetAttribute("version", version.str().c_str());
				model.InsertEndChild(xmlPiper);

				//ENTITIES
				//--------------------------
				Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
				for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
					if (std::find(new_entities.begin(), new_entities.end(), it->second.name()) != new_entities.end()){
						element = model.NewElement("entity");
						element->SetAttribute("name", it->second.name().c_str());

						VId group = it->second.get_groupElement1D();
						tinyxml2::XMLElement* gElement = model.NewElement("g1D");
                        for (auto itGroup = group.begin(); itGroup != group.end(); ++itGroup) {
							tinyxml2::XMLElement* ele = model.NewElement("e");
                            Element1D const& elem = m_fem.getElement1D(*itGroup);

							hbm::IdKey idfe;
							std::string key;
                            m_fem.getInfoId<hbm::Element1D>(*itGroup, key, idfe);

							ele->SetAttribute("id", idfe.infoId().c_str());
							ele->SetAttribute("key", key.c_str());
							gElement->InsertEndChild(ele);
						}
						element->InsertEndChild(gElement);

						group = it->second.get_groupElement2D();
						gElement = model.NewElement("g2D");
                        for (auto itGroup = group.begin(); itGroup != group.end(); ++itGroup) {
							tinyxml2::XMLElement* ele = model.NewElement("e");
                            Element2D const& elem = m_fem.getElement2D(*itGroup);
							hbm::IdKey idfe;
							std::string key;
                            m_fem.getInfoId<hbm::Element2D>(*itGroup, key, idfe);
							ele->SetAttribute("id", idfe.infoId().c_str());
							ele->SetAttribute("key", key.c_str());
							gElement->InsertEndChild(ele);
						}
						element->InsertEndChild(gElement);

						group = it->second.get_groupElement3D();
						gElement = model.NewElement("g3D");
                        for (auto itGroup = group.begin(); itGroup != group.end(); ++itGroup) {
							tinyxml2::XMLElement* ele = model.NewElement("e");
                            Element3D const& elem = m_fem.getElement3D(*itGroup);
							hbm::IdKey idfe;
							std::string key;
                            m_fem.getInfoId<hbm::Element3D>(*itGroup, key, idfe);

							ele->SetAttribute("id", idfe.infoId().c_str());
							ele->SetAttribute("key", key.c_str());
							gElement->InsertEndChild(ele);
						}
						element->InsertEndChild(gElement);

						xmlPiper->InsertEndChild(element);
					}
				}

				//LANDMARKS
				//--------------------------
				Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
				for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) {
					if (std::find(new_landmarks.begin(), new_landmarks.end(), it->second.name()) != new_landmarks.end()){
						element = model.NewElement("landmark");
						element->SetAttribute("name", it->second.name().c_str());

						switch (it->second.type()){
						case Landmark::Type::POINT:
							element->SetAttribute("type", "POINT");
							break;
						case Landmark::Type::SPHERE:
							element->SetAttribute("type", "SPHERE");
							break;
						case Landmark::Type::BARYCENTER:
							element->SetAttribute("type", "BARYCENTER");
							break;
						case Landmark::Type::IITD_WORKAROUND_GOUPNODE:
							element->SetAttribute("type", "IITD_WORKAROUND_GOUPNODE");
							break;
						}



						VId group = it->second.get_groupNode();
						for (auto it = group.begin(); it != group.end(); ++it) {
							tinyxml2::XMLElement* nd = model.NewElement("n");
							Node const& elem = m_fem.getNode(*it);

							hbm::IdKey idfe;
							std::string key;
							m_fem.getInfoId<hbm::Node>(*it, key, idfe);

							nd->SetAttribute("id", idfe.infoId().c_str());
							nd->SetAttribute("key", key.c_str());
							element->InsertEndChild(nd);
						}

						xmlPiper->InsertEndChild(element);
					}
				}

				//GENERICMETADATA
				//--------------------------
				Metadata::GenericMetadataCont const& genericmetadatas = Context::instance().project().model().metadata().genericmetadatas();
				for (Metadata::GenericMetadataCont::const_iterator it = genericmetadatas.begin(); it != genericmetadatas.end(); ++it) {
					if (std::find(new_genericmetadatas.begin(), new_genericmetadatas.end(), it->second.name()) != new_genericmetadatas.end()){
						element = model.NewElement("genericmetadata");
						element->SetAttribute("name", it->second.name().c_str());

						VId group = it->second.get_groupNode();
						tinyxml2::XMLElement* gElement = model.NewElement("gNodes");
                        for (auto itGroup = group.begin(); itGroup != group.end(); ++itGroup) {
							tinyxml2::XMLElement* ele = model.NewElement("n");
                            Node const& elem = m_fem.getNode(*itGroup);

							hbm::IdKey idfe;
							std::string key;
                            m_fem.getInfoId<hbm::Node>(*itGroup, key, idfe);

							ele->SetAttribute("id", idfe.infoId().c_str());
							ele->SetAttribute("key", key.c_str());
							gElement->InsertEndChild(ele);
						}
						element->InsertEndChild(gElement);

						group = it->second.get_groupElement1D();
						gElement = model.NewElement("g1D");
                        for (auto itGroup = group.begin(); itGroup != group.end(); ++itGroup) {
							tinyxml2::XMLElement* ele = model.NewElement("e");
                            Element1D const& elem = m_fem.getElement1D(*itGroup);

							hbm::IdKey idfe;
							std::string key;
                            m_fem.getInfoId<hbm::Element1D>(*itGroup, key, idfe);

							ele->SetAttribute("id", idfe.infoId().c_str());
							ele->SetAttribute("key", key.c_str());
							gElement->InsertEndChild(ele);
						}
						element->InsertEndChild(gElement);

						group = it->second.get_groupElement2D();
						gElement = model.NewElement("g2D");
                        for (auto itGroup = group.begin(); itGroup != group.end(); ++itGroup) {
							tinyxml2::XMLElement* ele = model.NewElement("e");
                            Element2D const& elem = m_fem.getElement2D(*itGroup);
							hbm::IdKey idfe;
							std::string key;
                            m_fem.getInfoId<hbm::Element2D>(*itGroup, key, idfe);
							ele->SetAttribute("id", idfe.infoId().c_str());
							ele->SetAttribute("key", key.c_str());
							gElement->InsertEndChild(ele);
						}
						element->InsertEndChild(gElement);

						group = it->second.get_groupElement3D();
						gElement = model.NewElement("g3D");
                        for (auto itGroup = group.begin(); itGroup != group.end(); ++itGroup) {
							tinyxml2::XMLElement* ele = model.NewElement("e");
                            Element3D const& elem = m_fem.getElement3D(*itGroup);
							hbm::IdKey idfe;
							std::string key;
                            m_fem.getInfoId<hbm::Element3D>(*itGroup, key, idfe);

							ele->SetAttribute("id", idfe.infoId().c_str());
							ele->SetAttribute("key", key.c_str());
							gElement->InsertEndChild(ele);
						}
						element->InsertEndChild(gElement);

						xmlPiper->InsertEndChild(element);
					}
				}

				//JOINTS
				//--------------------------
				Metadata::JointCont const& joints = Context::instance().project().model().metadata().joints();
				for (Metadata::JointCont::const_iterator it = joints.begin(); it != joints.end(); ++it) {
					if (std::find(new_joints.begin(), new_joints.end(), it->second.name()) != new_joints.end()){
						element = model.NewElement("joint");
						if (it->second.getConstrainedDofType() == piper::hbm::BaseJointMetadata::ConstrainedDofType::HARD){
							element->SetAttribute("type", "HARD");
						}
						else{
							element->SetAttribute("type", "SOFT");
						}
						
						element->SetAttribute("name", it->second.name().c_str());

						element->SetAttribute("entity1", it->second.getEntity1().c_str());
						element->SetAttribute("entity2", it->second.getEntity1().c_str());
						element->SetAttribute("entity1frameid", it->second.getEntity1FrameId());
						element->SetAttribute("entity2frameid", it->second.getEntity2FrameId());

						xmlPiper->InsertEndChild(element);
					}
				}
				
				// write tinyxml document
				model.SaveFile(filePath.c_str());
				if (model.Error()) {
					std::cerr << "[FAILED] Save model file: " << filePath << std::endl;
					if (model.ErrorName())    std::cerr << model.ErrorName() << std::endl;
					if (model.GetErrorStr1()) std::cerr << model.GetErrorStr1() << std::endl;
					if (model.GetErrorStr2()) std::cerr << model.GetErrorStr2() << std::endl;
				}
				pInfo() << DONE;
			}
		}

		void MetaEditor::openMetadata(std::string const& filePath){
			if (!Context::instance().project().model().empty()) {
				pInfo() << START << QStringLiteral("Loading Metadata...");
				FEModel& m_fem = Context::instance().project().model().fem();
				tinyxml2::XMLDocument model;
				model.LoadFile(filePath.c_str());
				if (model.Error()) {
					std::stringstream str;
					str << "Failed to load model file: " << filePath << std::endl;
					if (model.ErrorName())	    str << model.ErrorName() << std::endl;
					if (model.GetErrorStr1())	str << model.GetErrorStr1() << std::endl;
					if (model.GetErrorStr2())	str << model.GetErrorStr2() << std::endl;
					throw std::runtime_error(str.str().c_str());
				}

				//ENTITIES
				//--------------------------
				tinyxml2::XMLElement* entity;
				tinyxml2::XMLElement* xmlPiper = model.FirstChildElement("piper");
				entity = model.FirstChildElement("piper")->FirstChildElement("entity");
				while (entity != nullptr) {
					if (entity != nullptr && (new_entities.size() == 0 || std::find(new_entities.begin(), new_entities.end(), entity->Attribute("name")) == new_entities.end())){
						tinyxml2::XMLElement* element;
						std::string name = entity->Attribute("name");
						VId g1D;
						element = entity->FirstChildElement("g1D");
						element = element->FirstChildElement("e");
						while (element != nullptr) {
							IdKey id = IdKey(std::atof(element->Attribute("id")));
							const std::string& key = element->Attribute("key");
							auto ele = m_fem.get<hbm::Element1D>(key, id);
							g1D.push_back(ele->getId());
							element = element->NextSiblingElement("e");
						}

						VId g2D;
						element = entity->FirstChildElement("g2D");
						element = element->FirstChildElement("e");
						while (element != nullptr) {
							IdKey id = IdKey(std::atof(element->Attribute("id")));
							const std::string& key = element->Attribute("key");
							auto ele = m_fem.get<hbm::Element2D>(key, id);
							g2D.push_back(ele->getId());
							element = element->NextSiblingElement("e");
						}

						VId g3D;
						element = entity->FirstChildElement("g3D");
						element = element->FirstChildElement("e");
						while (element != nullptr) {
							IdKey id = IdKey(std::atof(element->Attribute("id")));
							const std::string& key = element->Attribute("key");
							auto ele = m_fem.get<hbm::Element3D>(key, id);
							g3D.push_back(ele->getId());
							element = element->NextSiblingElement("e");
						}

						loadEntity(name, g1D, g2D, g3D);
					}
					entity = entity->NextSiblingElement("entity");
				}

				//LANDMARKS
				//--------------------------
				tinyxml2::XMLElement* landmark;
				landmark = model.FirstChildElement("piper")->FirstChildElement("landmark");
				while (landmark != nullptr) {
					if (new_landmarks.size() == 0 || std::find(new_landmarks.begin(), new_landmarks.end(), landmark->Attribute("name")) == new_landmarks.end()){
						tinyxml2::XMLElement* element;
						std::string name = landmark->Attribute("name");
						std::string type = landmark->Attribute("type");
						VId gNode;
						element = landmark->FirstChildElement("n");
						while (element != nullptr) {
							IdKey id = IdKey(std::atof(element->Attribute("id")));
							const std::string& key = element->Attribute("key");
							auto ele = m_fem.get<hbm::Node>(key, id);
							gNode.push_back(ele->getId());
							element = element->NextSiblingElement("n");
						}
						loadLandmark(name, type, gNode);
					}
					landmark = landmark->NextSiblingElement("landmark");
				}

				//GENERICMETADATAS
				//--------------------------
				tinyxml2::XMLElement* genericmetadata;
				genericmetadata = model.FirstChildElement("piper")->FirstChildElement("genericmetadata");
				while (genericmetadata != nullptr) {
					if (genericmetadata != nullptr && (new_genericmetadatas.size() == 0 || std::find(new_genericmetadatas.begin(), new_genericmetadatas.end(), genericmetadata->Attribute("name")) == new_genericmetadatas.end())){
						tinyxml2::XMLElement* element;
						std::string name = genericmetadata->Attribute("name");

						VId gNode;
						element = genericmetadata->FirstChildElement("gNode");
						element = element->FirstChildElement("n");
						while (element != nullptr) {
							IdKey id = IdKey(std::atof(element->Attribute("id")));
							const std::string& key = element->Attribute("key");
							auto ele = m_fem.get<hbm::Node>(key, id);
							gNode.push_back(ele->getId());
							element = element->NextSiblingElement("n");
						}

						VId g1D;
						element = genericmetadata->FirstChildElement("g1D");
						element = element->FirstChildElement("e");
						while (element != nullptr) {
							IdKey id = IdKey(std::atof(element->Attribute("id")));
							const std::string& key = element->Attribute("key");
							auto ele = m_fem.get<hbm::Element1D>(key, id);
							g1D.push_back(ele->getId());
							element = element->NextSiblingElement("e");
						}

						VId g2D;
						element = genericmetadata->FirstChildElement("g2D");
						element = element->FirstChildElement("e");
						while (element != nullptr) {
							IdKey id = IdKey(std::atof(element->Attribute("id")));
							const std::string& key = element->Attribute("key");
							auto ele = m_fem.get<hbm::Element2D>(key, id);
							g2D.push_back(ele->getId());
							element = element->NextSiblingElement("e");
						}

						VId g3D;
						element = genericmetadata->FirstChildElement("g3D");
						element = element->FirstChildElement("e");
						while (element != nullptr) {
							IdKey id = IdKey(std::atof(element->Attribute("id")));
							const std::string& key = element->Attribute("key");
							auto ele = m_fem.get<hbm::Element3D>(key, id);
							g3D.push_back(ele->getId());
							element = element->NextSiblingElement("e");
						}

						loadGenericMetadata(name, gNode, g1D, g2D, g3D);
					}
					genericmetadata = genericmetadata->NextSiblingElement("genericmetadata");
				}

				//JOINTS
				//--------------------------
				tinyxml2::XMLElement* joint;
				joint = model.FirstChildElement("piper")->FirstChildElement("joint");
				while (joint != nullptr) {
					addJoint(joint->Attribute("name"), joint->Attribute("type"), joint->Attribute("entity1"), std::stoi(joint->Attribute("entity1frameid")), joint->Attribute("entity2"), std::stoi(joint->Attribute("entity2frameid")));
					joint = joint->NextSiblingElement("joint");
				}

				pInfo() << DONE;
			}
		}


		/// <summary>
		/// Add newly created Entity to FEM
		/// </summary>
		void MetaEditor::loadEntity(std::string name, VId g1D, VId g2D, VId g3D){
			if (!Context::instance().project().model().empty()) {
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata& m_meta = Context::instance().project().model().metadata();

				FEModelVTK* m_fvtk = m_fem.getFEModelVTK();
				vtkSmartPointer<vtkUnstructuredGrid> m_mesh = m_fvtk->getVTKMesh();
				Entity newEntity(name);

				vtkSmartPointer<vtkUnstructuredGrid> entityMesh = vtkSmartPointer<vtkUnstructuredGrid>::New();
				entityMesh->Allocate();
				vtkSmartPointer<vtkIntArray> origCellIds = vtkSmartPointer<vtkIntArray>::New();
				origCellIds->SetName(ORIGINAL_CELL_IDS);
				origCellIds->Initialize();
				vtkIdType list[8];

				//add 1D elements
				for (auto const& i : g1D) {
					newEntity.get_groupElement1D().push_back(i);

					Element1D const& elem = m_fem.getElement1D(i);
					ElemDef const& elemDef = elem.get();
					for (auto n = 0; n < elemDef.size(); ++n)
						list[n] = elemDef[n];

					entityMesh->InsertNextCell(VTK_LINE, 2, list);
					origCellIds->InsertNextValue(i);
				}

				//add 2D elements
				for (auto const& i : g2D) {
					newEntity.get_groupElement1D().push_back(i);

					Element2D const& elem = m_fem.getElement2D(i);
					ElemDef const& elemDef = elem.get();
					for (auto n = 0; n < elemDef.size(); ++n)
						list[n] = elemDef[n];

					if ((elem.getType() == ELT_TRI) || (elem.getType() == ELT_TRI_THICK))
						entityMesh->InsertNextCell(VTK_TRIANGLE, elemDef.size(), list);
					else
						entityMesh->InsertNextCell(VTK_QUAD, elemDef.size(), list);
					origCellIds->InsertNextValue(i);
				}

				//add 3D elements
				for (auto const& i : g2D) {
					newEntity.get_groupElement3D().push_back(i);

					Element3D const& elem = *(m_fem.get<Element3D>(i));
					ElemDef const& elemDef = elem.get();
					for (auto n = 0; n < elemDef.size(); ++n)
						list[n] = elemDef[n];

					if (elem.getType() == ELT_HEXA)
						entityMesh->InsertNextCell(VTK_HEXAHEDRON, elemDef.size(), list);
					else if (elem.getType() == ELT_PENTA)
						entityMesh->InsertNextCell(VTK_WEDGE, elemDef.size(), list);
					else if (elem.getType() == ELT_TETRA)
						entityMesh->InsertNextCell(VTK_TETRA, elemDef.size(), list);
					else if (elem.getType() == ELT_PYRA)
						entityMesh->InsertNextCell(VTK_PYRAMID, elemDef.size(), list);
					else continue;
					origCellIds->InsertNextValue(i);
				}

				m_meta.addEntity(newEntity);
				new_entities.push_back(name);

				entityMesh->GetCellData()->AddArray(origCellIds);
				entityMesh->SetPoints(m_mesh->GetPoints());
				for (int i = 0; i < m_mesh->GetPointData()->GetNumberOfArrays(); i++)
					entityMesh->GetPointData()->AddArray(m_mesh->GetPointData()->GetArray(i));

				Context::instance().display().AddVtkPointSet(entityMesh, name, true, DISPLAY_MODE::ENTITIES, true, true);
				Context::instance().display().SetObjectColor(name, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);

				if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::ENTITIES))
				{
					Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::ENTITIES);
				}
				Context::instance().display().Refresh(false);
			}
		}

		/// <summary>
		/// Add newly created Landmark to FEM
		/// </summary>
		void MetaEditor::loadLandmark(std::string name, std::string type, VId gNode){
			if (!Context::instance().project().model().empty()) {
				Metadata& m_meta = Context::instance().project().model().metadata();
				vtkSmartPointer<vtkSelectionTools> st = vtkSmartPointer<vtkSelectionTools>::New();

				Landmark::Type m_type;				

				if (!type.compare("POINT")){
					m_type = Landmark::Type::POINT;
				}
				else if (!type.compare("SPHERE")){
					m_type = Landmark::Type::SPHERE;
				}
				else if (!type.compare("BARYCENTER")){
					m_type = Landmark::Type::BARYCENTER;
				}
				else if (!type.compare("IITD_WORKAROUND_GOUPNODE")){
					m_type = Landmark::Type::IITD_WORKAROUND_GOUPNODE;
				}
				Landmark landmark(name, m_type);

				for (auto const& i : gNode)
				{
					landmark.get_groupNode().push_back(i);
				}
				m_meta.addLandmark(landmark);
				new_landmarks.push_back(name);
				Context::instance().display().RemoveNonpersistentActors();

				loadCentroid(name, gNode);
			}
		}

		/// <summary>
		/// Add newly created GenericMetadata to FEM
		/// </summary>
		void MetaEditor::loadGenericMetadata(std::string name, VId gNode, VId g1D, VId g2D, VId g3D){
			if (!Context::instance().project().model().empty()) {
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata& m_meta = Context::instance().project().model().metadata();

				FEModelVTK* m_fvtk = m_fem.getFEModelVTK();
				vtkSmartPointer<vtkUnstructuredGrid> m_mesh = m_fvtk->getVTKMesh();
				GenericMetadata newGenericMetadata(name);

				vtkSmartPointer<vtkUnstructuredGrid> entityMesh = vtkSmartPointer<vtkUnstructuredGrid>::New();
				entityMesh->Allocate();
				vtkSmartPointer<vtkIntArray> origCellIds = vtkSmartPointer<vtkIntArray>::New();
				origCellIds->SetName(ORIGINAL_CELL_IDS);
				origCellIds->Initialize();
				vtkIdType list[8];

				//add Nodes
				for (auto const& i : gNode) {
					newGenericMetadata.get_groupElement1D().push_back(i);

					Element1D const& elem = m_fem.getElement1D(i);
					ElemDef const& elemDef = elem.get();
					for (auto n = 0; n < elemDef.size(); ++n)
						list[n] = elemDef[n];

					entityMesh->InsertNextCell(VTK_LINE, 2, list);
					origCellIds->InsertNextValue(i);
				}

				//add 1D elements
				for (auto const& i : g1D) {
					newGenericMetadata.get_groupElement1D().push_back(i);

					Element1D const& elem = m_fem.getElement1D(i);
					ElemDef const& elemDef = elem.get();
					for (auto n = 0; n < elemDef.size(); ++n)
						list[n] = elemDef[n];

					entityMesh->InsertNextCell(VTK_LINE, 2, list);
					origCellIds->InsertNextValue(i);
				}

				//add 2D elements
				for (auto const& i : g2D) {
					newGenericMetadata.get_groupElement1D().push_back(i);

					Element2D const& elem = m_fem.getElement2D(i);
					ElemDef const& elemDef = elem.get();
					for (auto n = 0; n < elemDef.size(); ++n)
						list[n] = elemDef[n];

					if ((elem.getType() == ELT_TRI) || (elem.getType() == ELT_TRI_THICK))
						entityMesh->InsertNextCell(VTK_TRIANGLE, elemDef.size(), list);
					else
						entityMesh->InsertNextCell(VTK_QUAD, elemDef.size(), list);
					origCellIds->InsertNextValue(i);
				}

				//add 3D elements
				for (auto const& i : g2D) {
					newGenericMetadata.get_groupElement3D().push_back(i);

					Element3D const& elem = *(m_fem.get<Element3D>(i));
					ElemDef const& elemDef = elem.get();
					for (auto n = 0; n < elemDef.size(); ++n)
						list[n] = elemDef[n];

					if (elem.getType() == ELT_HEXA)
						entityMesh->InsertNextCell(VTK_HEXAHEDRON, elemDef.size(), list);
					else if (elem.getType() == ELT_PENTA)
						entityMesh->InsertNextCell(VTK_WEDGE, elemDef.size(), list);
					else if (elem.getType() == ELT_TETRA)
						entityMesh->InsertNextCell(VTK_TETRA, elemDef.size(), list);
					else if (elem.getType() == ELT_PYRA)
						entityMesh->InsertNextCell(VTK_PYRAMID, elemDef.size(), list);
					else continue;
					origCellIds->InsertNextValue(i);
				}

				m_meta.addGenericmetadata(newGenericMetadata);
				new_genericmetadatas.push_back(name);

				entityMesh->GetCellData()->AddArray(origCellIds);
				entityMesh->SetPoints(m_mesh->GetPoints());
				for (int i = 0; i < m_mesh->GetPointData()->GetNumberOfArrays(); i++)
					entityMesh->GetPointData()->AddArray(m_mesh->GetPointData()->GetArray(i));

				Context::instance().display().AddVtkPointSet(entityMesh, name, true, DISPLAY_MODE::GENERICMETADATA, true, true);
				Context::instance().display().SetObjectColor(name, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);

				if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::GENERICMETADATA))
				{
					Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::GENERICMETADATA);
				}
				Context::instance().display().Refresh(false);
				if (gNode.size() > 0){
					loadCentroid(name, gNode, DISPLAY_MODE::GENERICMETADATA);
				}				
			}
		}

		void MetaEditor::loadCentroid(std::string name, VId gNode, DISPLAY_MODE mode){
			vtkSmartPointer<VtkDisplayActor> actor;
			FEModel& m_fem = Context::instance().project().model().fem();
			vtkSmartPointer<vtkPoints> pts = vtkSmartPointer<vtkPoints>::New();
			for (auto const& i : gNode)
			{
				Node nd = m_fem.getNode(i);
				double point[3] = { nd.getCoordX(), nd.getCoordY(), nd.getCoordZ() };
				pts->InsertNextPoint(point);
			}

			vtkSmartPointer<vtkPolyData> polydata = vtkSmartPointer<vtkPolyData>::New();
			polydata->SetPoints(pts);

			// Compute the center of mass
			vtkSmartPointer<vtkCenterOfMass> centerOfMassFilter = vtkSmartPointer<vtkCenterOfMass>::New();
#if VTK_MAJOR_VERSION <= 5
			centerOfMassFilter->SetInput(polydata);
#else
			centerOfMassFilter->SetInputData(polydata);
#endif
			centerOfMassFilter->SetUseScalarsAsWeights(false);
			centerOfMassFilter->Update();

			double center[3];
			centerOfMassFilter->GetCenter(center);

			actor = draw.point(center[0], center[1], center[2], POINTHIGHLIGHT_DEF_RADIUS, 0.0, 0.0, 1.0);

			Context::instance().display().AddActor(actor, name, false, mode, true, false);

			if (!Context::instance().display().IsDisplayModeActive(mode))
			{
				Context::instance().display().ActivateDisplayMode(mode);
			}
			Context::instance().display().Refresh(false);
		}
	}	
}

