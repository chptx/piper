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

#include "../application/module/contourDeformation/ContourGen.h"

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

		void MetaEditor::getSelectedElementIDsBusyIndicator(QString name, int create){
			Context::instance().performAsynchronousOperation(std::bind(&MetaEditor::getSelectedElementIDs, this, name, create), false, false, false, false, false);
		}

		void MetaEditor::getSelectedNodeIDsBusyIndicator(QString name, QString type, int create){
			Context::instance().performAsynchronousOperation(std::bind(&MetaEditor::getSelectedNodeIDs, this, name, type, create), false, false, false, false, false);
		}

#pragma region AddingNewObjects
		/// <summary>
		/// Get the Piper IDs of selected elements/entities
		/// </summary>
		void MetaEditor::getSelectedElementIDs(QString name, int create){
			if (!Context::instance().project().model().empty()) {				
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata& m_meta = Context::instance().project().model().metadata();
				FEModelVTK* m_fvtk = m_fem.getFEModelVTK();
				
				VId vid1D, vid2D, vid3D;		

				// ------------------------------------------------------------------------------
				// Check for selected entities
				// ------------------------------------------------------------------------------
				std::vector <std::string> selectedActorNames = Context::instance().display().GetSelectedActorNames();
				SId sId1D, sId2D, sId3D;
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
				for (auto it = actors->begin(); it != actors->end(); ++it)// for each actor
				{
					if (m_fvtk->getEntity(it->first) && it->second->HasSelectedCells())
					{
						auto sel_primitives = hbm::vtkSelectionTools::ObtainSelectionArrayCells(it->second->GetOriginalDataSet(), false); // get the selection array for cells of the original dataset of the actor
						vtkSmartPointer<vtkIntArray> origCells = vtkIntArray::SafeDownCast(m_fvtk->getEntity(it->first)->GetCellData()->GetArray(ORIGINAL_CELL_IDS));
						for (int i = 0; i < sel_primitives->GetNumberOfTuples(); i++) // for each cell
						{
							if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED) // if that cell is selected, add it to the element
							{									
								int indexInMainMesh = origCells->GetValue(i);
								int piperID = eid->GetValue(indexInMainMesh);
								vtkCell *cell = it->second->GetOriginalDataSet()->GetCell(i);
								int type = cell->GetCellType();

								if (type == VTK_LINE) {//1D
									vid1D.push_back(piperID);
								}
								else if ((type == VTK_TRIANGLE) || (type == VTK_QUAD)) {//2D
									vid2D.push_back(piperID);
								}
								else { //3D
									vid3D.push_back(piperID);
								}
							}
						}
					}
				}

				if (create == 0){
					addEntity(name.toStdString(), vid1D, vid2D, vid3D);
				}
				else{
					addGenericMetadata(name.toStdString(), vid1D, vid2D, vid3D);
				}
				
			}
		}

		/// <summary>
		/// Add newly created Entity to FEM
		/// </summary>
		void MetaEditor::addEntity(std::string name, VId vid1D, VId vid2D, VId vid3D){
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();
			FEModelVTK* m_fvtk = m_fem.getFEModelVTK();

			GroupElements1DPtr new_ge1D = m_fem.get_GroupElements1DPtr();
			GroupElements2DPtr new_ge2D = m_fem.get_GroupElements2DPtr();
			GroupElements3DPtr new_ge3D = m_fem.get_GroupElements3DPtr();

			if (vid1D.size() > 0 || vid2D.size() > 0 || vid3D.size() > 0){
				//Create new Entity
				Entity newEntity(name);

				if (vid1D.size() > 0){
					new_ge1D->set(vid1D);
					m_fem.set(new_ge1D);
					newEntity.get_groupElement1D().push_back(new_ge1D->getId());
				}
				if (vid2D.size() > 0){
					new_ge2D->set(vid2D);
					m_fem.set(new_ge2D);
					newEntity.get_groupElement2D().push_back(new_ge2D->getId());
				}
				if (vid3D.size() > 0){
					new_ge3D->set(vid3D);
					m_fem.set(new_ge3D);
					newEntity.get_groupElement3D().push_back(new_ge3D->getId());
				}

				m_meta.addEntity(newEntity);

				vtkSmartPointer<vtkUnstructuredGrid> entityMesh = m_fvtk->addEntityMesh(newEntity, m_fem, false);
				Context::instance().display().AddVtkPointSet(entityMesh, name, true, DISPLAY_MODE::ENTITIES, true, true);
				Context::instance().display().SetObjectColor(name, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);
				if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::ENTITIES))
				{
					Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::ENTITIES);
				}
				Context::instance().display().Refresh(false);
				Context::instance().display().RemoveNonpersistentActors();

				emit Context::instance().metadataChanged();

				new_entities.push_back(name);
			}
			else{
				pInfo() << INFO << QStringLiteral("Empty Entity");
			}
		}

		/// <summary>
		/// Get the Piper IDs of selected nodes
		/// </summary>
		void MetaEditor::getSelectedNodeIDs(QString name, QString type, int create){
			if (!Context::instance().project().model().empty()) {				
				VId vId;
				auto actors = Context::instance().display().GetDisplayActors();
				vtkUnstructuredGrid *contextModel = Context::instance().project().model().fem().getFEModelVTK()->getVTKMesh();
				vtkSmartPointer<vtkIntArray> nid = vtkIntArray::SafeDownCast(contextModel->GetPointData()->GetArray("nid"));
				for (auto it = actors->begin(); it != actors->end(); ++it)// for each actor
				{
					if (it->second->HasSelectedPoints())
					{
						auto sel_primitives = hbm::vtkSelectionTools::ObtainSelectionArrayPoints(it->second->GetOriginalDataSet(), false);
						for (int i = 0; i < sel_primitives->GetNumberOfTuples(); i++)
						{
							if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED)
							{
								vId.push_back(nid->GetValue(i));
							}
						}
					}
				}
				if (create == 0){
					addLandmark(name.toStdString(), type.toStdString(), vId);
				}
			}
		}

		/// <summary>
		/// Add newly created Landmark to FEM
		/// </summary>
		void MetaEditor::addLandmark(std::string name, std::string type, VId vId){
			if (vId.size() > 0){
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata& m_meta = Context::instance().project().model().metadata();
				FEModelVTK* m_fvtk = m_fem.getFEModelVTK();

				std::string typeStr = type;
				Landmark::Type m_type;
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
				else{
					m_type = Landmark::Type::SPHERE;
				}
				//Create new Landmark
				Landmark newLandmark(name, m_type);
				GroupNodePtr new_grp = m_fem.get_GroupNodePtr();
				new_grp->set(vId);
				m_fem.set(new_grp);
				newLandmark.get_groupNode().push_back(new_grp->getId());
				m_meta.addLandmark(newLandmark);
				
				Context::instance().reloadDisplay();

				new_landmarks.push_back(name);
			}
			else{
				pInfo() << INFO << QStringLiteral("Empty Landmark");
			}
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
			emit Context::instance().metadataChanged();
		}

		/// <summary>
		/// Add newly created GenericMetadata to FEM
		/// </summary>
		void MetaEditor::addGenericMetadata(std::string name, VId vid1D, VId vid2D, VId vid3D){
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();
			FEModelVTK* m_fvtk = m_fem.getFEModelVTK();

			GroupElements1DPtr new_ge1D = m_fem.get_GroupElements1DPtr();
			GroupElements2DPtr new_ge2D = m_fem.get_GroupElements2DPtr();
			GroupElements3DPtr new_ge3D = m_fem.get_GroupElements3DPtr();

			if (vid1D.size() > 0 || vid2D.size() > 0 || vid3D.size() > 0){
				//Create new GenericMetadata
				GenericMetadata newGenericMetadata(name);

				if (vid1D.size() > 0){
					new_ge1D->set(vid1D);
					m_fem.set(new_ge1D);
					newGenericMetadata.get_groupElement1D().push_back(new_ge1D->getId());
				}
				if (vid2D.size() > 0){
					new_ge2D->set(vid2D);
					m_fem.set(new_ge2D);
					newGenericMetadata.get_groupElement2D().push_back(new_ge2D->getId());
				}
				if (vid3D.size() > 0){
					new_ge3D->set(vid3D);
					m_fem.set(new_ge3D);
					newGenericMetadata.get_groupElement3D().push_back(new_ge3D->getId());
				}

				m_meta.addGenericmetadata(newGenericMetadata);

				vtkSmartPointer<vtkUnstructuredGrid> genericMetadataMesh = m_fvtk->addGenericMetadataMesh(newGenericMetadata, m_fem, false);
				Context::instance().display().AddVtkPointSet(genericMetadataMesh, name, true, DISPLAY_MODE::GENERICMETADATA, true, true);
				Context::instance().display().SetObjectColor(name, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);
				if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::GENERICMETADATA))
				{
					Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::GENERICMETADATA);
				}
				Context::instance().display().Refresh(false);
				Context::instance().display().RemoveNonpersistentActors();

				emit Context::instance().metadataChanged();

				new_genericmetadatas.push_back(name);
			}
			else{
				pInfo() << INFO << QStringLiteral("Empty GenericMetadata");
			}
		}
#pragma endregion

		void MetaEditor::saveMetadataBusyIndicator(const QUrl& modelFile){
			Context::instance().performAsynchronousOperation(std::bind(&MetaEditor::saveMetadata, this, modelFile.toLocalFile().toStdString()), false, false, false, false, false);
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

				// ------------------------------------------------------------------------------
				//ENTITIES
				// ------------------------------------------------------------------------------
				if (new_entities.size() > 0 || exportAllMetadata){
					if (!exportAllMetadata){
						for (auto it = new_entities.begin(); it != new_entities.end(); ++it){
							element = model.NewElement("entity");
							Entity entity = m_meta.entity(*it);

							element->SetAttribute("name", entity.name().c_str());

							VId ge1D = entity.get_groupElement1D();
							VId ge2D = entity.get_groupElement2D();
							VId ge3D = entity.get_groupElement3D();
							SId sId1D, sId2D, sId3D;
							for (auto it = ge1D.begin(); it != ge1D.end(); ++it)
								sId1D.insert(m_fem.getGroupElements1D(*it).get().begin(), m_fem.getGroupElements1D(*it).get().end());
							for (auto it = ge2D.begin(); it != ge2D.end(); ++it)
								sId2D.insert(m_fem.getGroupElements2D(*it).get().begin(), m_fem.getGroupElements2D(*it).get().end());
							for (auto it = ge3D.begin(); it != ge3D.end(); ++it)
								sId3D.insert(m_fem.getGroupElements3D(*it).get().begin(), m_fem.getGroupElements3D(*it).get().end());

							tinyxml2::XMLElement* gElement = model.NewElement("g1D");
							for (auto it = sId1D.begin(); it != sId1D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element1D const& elem = m_fem.getElement1D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element1D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);

							gElement = model.NewElement("g2D");
							for (auto it = sId2D.begin(); it != sId2D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element2D const& elem = m_fem.getElement2D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element2D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);

							gElement = model.NewElement("g3D");
							for (auto it = sId3D.begin(); it != sId3D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element3D const& elem = m_fem.getElement3D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element3D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);
							xmlPiper->InsertEndChild(element);
						}
					}
					else{
						FEModel& m_fem = Context::instance().project().model().fem();
						Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
						for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
							element = model.NewElement("entity");
							element->SetAttribute("name", it->second.name().c_str());

							VId ge1D = it->second.get_groupElement1D();
							VId ge2D = it->second.get_groupElement2D();
							VId ge3D = it->second.get_groupElement3D();
							SId sId1D, sId2D, sId3D;
							for (auto it = ge1D.begin(); it != ge1D.end(); ++it)
								sId1D.insert(m_fem.getGroupElements1D(*it).get().begin(), m_fem.getGroupElements1D(*it).get().end());
							for (auto it = ge2D.begin(); it != ge2D.end(); ++it)
								sId2D.insert(m_fem.getGroupElements2D(*it).get().begin(), m_fem.getGroupElements2D(*it).get().end());
							for (auto it = ge3D.begin(); it != ge3D.end(); ++it)
								sId3D.insert(m_fem.getGroupElements3D(*it).get().begin(), m_fem.getGroupElements3D(*it).get().end());

							tinyxml2::XMLElement* gElement = model.NewElement("g1D");
							for (auto it = sId1D.begin(); it != sId1D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element1D const& elem = m_fem.getElement1D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element1D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);

							gElement = model.NewElement("g2D");
							for (auto it = sId2D.begin(); it != sId2D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element2D const& elem = m_fem.getElement2D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element2D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);

							gElement = model.NewElement("g3D");
							for (auto it = sId3D.begin(); it != sId3D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element3D const& elem = m_fem.getElement3D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element3D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);
							xmlPiper->InsertEndChild(element);
						}
					}
				}

				// ------------------------------------------------------------------------------
				//LANDMARKS
				// ------------------------------------------------------------------------------				
				if (new_landmarks.size() > 0 || exportAllMetadata){		
					if (!exportAllMetadata){
						for (auto it = new_landmarks.begin(); it != new_landmarks.end(); ++it){
														element = model.NewElement("landmark");
							Landmark landmark = m_meta.landmark(*it);

							element->SetAttribute("name", landmark.name().c_str());
							switch (landmark.type()){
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

							VId group = landmark.get_groupNode();
							SId sId;
							for (auto it = group.begin(); it != group.end(); ++it)
								sId.insert(m_fem.getGroupNode(*it).get().begin(), m_fem.getGroupNode(*it).get().end());

							tinyxml2::XMLElement* gElement = model.NewElement("group");
							for (auto it = sId.begin(); it != sId.end(); ++it){
								tinyxml2::XMLElement* node = model.NewElement("n");
								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Node>(*it, key, idfe);

								node->SetAttribute("id", idfe.infoId().c_str());
								node->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(node);
							}
							element->InsertEndChild(gElement);
							xmlPiper->InsertEndChild(element);
						}
					}
					else{
						FEModel& m_fem = Context::instance().project().model().fem();
						Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
						for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) {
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
							SId sId;
							for (auto it = group.begin(); it != group.end(); ++it)
								sId.insert(m_fem.getGroupNode(*it).get().begin(), m_fem.getGroupNode(*it).get().end());

							tinyxml2::XMLElement* gElement = model.NewElement("group");
							for (auto it = sId.begin(); it != sId.end(); ++it){
								tinyxml2::XMLElement* node = model.NewElement("n");
								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Node>(*it, key, idfe);

								node->SetAttribute("id", idfe.infoId().c_str());
								node->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(node);
							}
							element->InsertEndChild(gElement);
							xmlPiper->InsertEndChild(element);
						}
					}					
				}				

				// ------------------------------------------------------------------------------
				//GENERICMETADATAS
				// ------------------------------------------------------------------------------				
				if (new_genericmetadatas.size() > 0 || exportAllMetadata){	
					if (!exportAllMetadata){
						for (auto it = new_genericmetadatas.begin(); it != new_genericmetadatas.end(); ++it){
							element = model.NewElement("genericMetadata");
							GenericMetadata genericMetadata = m_meta.genericmetadata(*it);

							element->SetAttribute("name", genericMetadata.name().c_str());

							VId ge1D = genericMetadata.get_groupElement1D();
							VId ge2D = genericMetadata.get_groupElement2D();
							VId ge3D = genericMetadata.get_groupElement3D();
							SId sId1D, sId2D, sId3D;
							for (auto it = ge1D.begin(); it != ge1D.end(); ++it)
								sId1D.insert(m_fem.getGroupElements1D(*it).get().begin(), m_fem.getGroupElements1D(*it).get().end());
							for (auto it = ge2D.begin(); it != ge2D.end(); ++it)
								sId2D.insert(m_fem.getGroupElements2D(*it).get().begin(), m_fem.getGroupElements2D(*it).get().end());
							for (auto it = ge3D.begin(); it != ge3D.end(); ++it)
								sId3D.insert(m_fem.getGroupElements3D(*it).get().begin(), m_fem.getGroupElements3D(*it).get().end());

							tinyxml2::XMLElement* gElement = model.NewElement("g1D");
							for (auto it = sId1D.begin(); it != sId1D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element1D const& elem = m_fem.getElement1D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element1D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);

							gElement = model.NewElement("g2D");
							for (auto it = sId2D.begin(); it != sId2D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element2D const& elem = m_fem.getElement2D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element2D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);

							gElement = model.NewElement("g3D");
							for (auto it = sId3D.begin(); it != sId3D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element3D const& elem = m_fem.getElement3D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element3D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);
							xmlPiper->InsertEndChild(element);
						}
					}
					else{
						FEModel& m_fem = Context::instance().project().model().fem();
						Metadata::GenericMetadataCont const& genericMetadatas = Context::instance().project().model().metadata().genericmetadatas();
						for (Metadata::GenericMetadataCont::const_iterator it = genericMetadatas.begin(); it != genericMetadatas.end(); ++it) {
							element = model.NewElement("genericMetadata");
							element->SetAttribute("name", it->second.name().c_str());

							VId ge1D = it->second.get_groupElement1D();
							VId ge2D = it->second.get_groupElement2D();
							VId ge3D = it->second.get_groupElement3D();
							SId sId1D, sId2D, sId3D;
							for (auto it = ge1D.begin(); it != ge1D.end(); ++it)
								sId1D.insert(m_fem.getGroupElements1D(*it).get().begin(), m_fem.getGroupElements1D(*it).get().end());
							for (auto it = ge2D.begin(); it != ge2D.end(); ++it)
								sId2D.insert(m_fem.getGroupElements2D(*it).get().begin(), m_fem.getGroupElements2D(*it).get().end());
							for (auto it = ge3D.begin(); it != ge3D.end(); ++it)
								sId3D.insert(m_fem.getGroupElements3D(*it).get().begin(), m_fem.getGroupElements3D(*it).get().end());


							tinyxml2::XMLElement* gElement = model.NewElement("g1D");
							for (auto it = sId1D.begin(); it != sId1D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element1D const& elem = m_fem.getElement1D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element1D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);

							gElement = model.NewElement("g2D");
							for (auto it = sId2D.begin(); it != sId2D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element2D const& elem = m_fem.getElement2D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element2D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);

							gElement = model.NewElement("g3D");
							for (auto it = sId3D.begin(); it != sId3D.end(); ++it){
								tinyxml2::XMLElement* ele = model.NewElement("e");
								Element3D const& elem = m_fem.getElement3D(*it);

								hbm::IdKey idfe;
								std::string key;
								m_fem.getInfoId<hbm::Element3D>(*it, key, idfe);

								ele->SetAttribute("id", idfe.infoId().c_str());
								ele->SetAttribute("key", key.c_str());
								gElement->InsertEndChild(ele);
							}
							element->InsertEndChild(gElement);
							xmlPiper->InsertEndChild(element);
						}
					}
				}				

				// ------------------------------------------------------------------------------
				//JOINTS
				// ------------------------------------------------------------------------------	
				if (new_joints.size() > 0 || exportAllMetadata){
					Metadata::JointCont const& joints = Context::instance().project().model().metadata().joints();
					for (Metadata::JointCont::const_iterator it = joints.begin(); it != joints.end(); ++it) {

						if ((std::find(new_joints.begin(), new_joints.end(), it->second.name()) != new_joints.end()) || exportAllMetadata){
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

				tinyxml2::XMLElement* xmlPiper = model.FirstChildElement("piper");

				for (tinyxml2::XMLElement* child = xmlPiper->FirstChildElement(); child != NULL; child = child->NextSiblingElement())
				{
					std::string childValue = child->Value();									
					if (childValue == "entity"){// ENTITIES
						if (child != nullptr && (new_entities.size() == 0 || std::find(new_entities.begin(), new_entities.end(), child->Attribute("name")) == new_entities.end())){
							tinyxml2::XMLElement* element;
							std::string name = child->Attribute("name");
							VId vid1D, vid2D, vid3D;

							element = child->FirstChildElement("g1D");
							element = element->FirstChildElement("e");
							while (element != nullptr) {
								IdKey id = IdKey(std::atof(element->Attribute("id")));
								const std::string& key = element->Attribute("key");
								auto ele = m_fem.get<hbm::Element1D>(key, id);
								vid1D.push_back(ele->getId());
								element = element->NextSiblingElement("e");
							}

							element = child->FirstChildElement("g2D");
							element = element->FirstChildElement("e");
							while (element != nullptr) {
								IdKey id = IdKey(std::atof(element->Attribute("id")));
								const std::string& key = element->Attribute("key");
								auto ele = m_fem.get<hbm::Element2D>(key, id);
								vid2D.push_back(ele->getId());
								element = element->NextSiblingElement("e");
							}

							element = child->FirstChildElement("g3D");
							element = element->FirstChildElement("e");
							while (element != nullptr) {
								IdKey id = IdKey(std::atof(element->Attribute("id")));
								const std::string& key = element->Attribute("key");
								auto ele = m_fem.get<hbm::Element3D>(key, id);
								vid3D.push_back(ele->getId());
								element = element->NextSiblingElement("e");
							}
							addEntity(name, vid1D, vid2D, vid3D);
						}
					}
					else if (childValue == "landmark"){// LANDMARKS	
						if (child != nullptr && (new_landmarks.size() == 0 || std::find(new_landmarks.begin(), new_landmarks.end(), child->Attribute("name")) == new_landmarks.end())){
							tinyxml2::XMLElement* element;
							std::string name = child->Attribute("name");
							std::string type = child->Attribute("type");
							VId vID;
							element = child->FirstChildElement("group");
							element = element->FirstChildElement("n");
							while (element != nullptr) {
								IdKey id = IdKey(std::atof(element->Attribute("id")));
								const std::string& key = element->Attribute("key");
								auto node = m_fem.get<hbm::Node>(key, id);
								vID.push_back(node->getId());
								element = element->NextSiblingElement("n");
							}
							addLandmark(name, type, vID);
						}
					}
					else if (childValue == "genericMetadata"){// GENERICMETADATA
						if (child != nullptr && (new_genericmetadatas.size() == 0 || std::find(new_genericmetadatas.begin(), new_genericmetadatas.end(), child->Attribute("name")) == new_genericmetadatas.end())){
							tinyxml2::XMLElement* element;
							std::string name = child->Attribute("name");
							VId vid1D, vid2D, vid3D;

							element = child->FirstChildElement("g1D");
							element = element->FirstChildElement("e");
							while (element != nullptr) {
								IdKey id = IdKey(std::atof(element->Attribute("id")));
								const std::string& key = element->Attribute("key");
								auto ele = m_fem.get<hbm::Element1D>(key, id);
								vid1D.push_back(ele->getId());
								element = element->NextSiblingElement("e");
							}

							element = child->FirstChildElement("g2D");
							element = element->FirstChildElement("e");
							while (element != nullptr) {
								IdKey id = IdKey(std::atof(element->Attribute("id")));
								const std::string& key = element->Attribute("key");
								auto ele = m_fem.get<hbm::Element2D>(key, id);
								vid2D.push_back(ele->getId());
								element = element->NextSiblingElement("e");
							}

							element = child->FirstChildElement("g3D");
							element = element->FirstChildElement("e");
							while (element != nullptr) {
								IdKey id = IdKey(std::atof(element->Attribute("id")));
								const std::string& key = element->Attribute("key");
								auto ele = m_fem.get<hbm::Element3D>(key, id);
								vid3D.push_back(ele->getId());
								element = element->NextSiblingElement("e");
							}

							addGenericMetadata(name, vid1D, vid2D, vid3D);
						}
					}
					else if (childValue == "joint"){// JOINTS
						addJoint(child->Attribute("name"), child->Attribute("type"), child->Attribute("entity1"), std::stoi(child->Attribute("entity1frameid")), child->Attribute("entity2"), std::stoi(child->Attribute("entity2frameid")));
					}
				}

				pInfo() << DONE;
			}
		}

		void MetaEditor::setExportAllMetadata(bool state){
			exportAllMetadata = state;
		}

		bool MetaEditor::ui_validateContourCLXml(const QUrl& modelFile){
			std::string filename = modelFile.toLocalFile().toStdString();
			ifstream infile(filename);

			if (infile.good())
			{
				string sLine;
				getline(infile, sLine);
				infile.close();
				if (sLine == "<hbmSkeleton>"){
					pInfo() << "The file selected is a contourCl xml file." << endl;
					return true;
				}
				else{
					pInfo() << "The file selected is not a contourCL xml file." << endl;
					return false;
				}
			}
			else
				return false;


		}

		void  MetaEditor::ui_loadContourCLXml(const QUrl& modelFile){
			std::string file = modelFile.toLocalFile().toStdString();
			piper::ContourGen* pskeleton = ContourGen::getInstance();
			pskeleton->Init();
			std::ifstream infile(file.c_str());
			if (infile.good()){
				if (pskeleton->ReadContourCL(file) == true)
				{
					pskeleton->ComputeSkeleton();
				}
				else
					pCritical() << "file parsing error";

			}
			else{
				pCritical() << "file does not exist";
			}

		}

		void MetaEditor::ui_showContoursForCLElement(QString name,QString type){
			piper::ContourGen* pskeleton = ContourGen::getInstance();
			if (type.toStdString() == "joint")
				pskeleton->GetContourforJoint(name.toStdString());
			else 
				pskeleton->GetContourforBR(name.toStdString());
		}

		void MetaEditor::generateContBusyIndicator(int visible)
		{
			Context::instance().performAsynchronousOperation(std::bind(&MetaEditor::ui_contourDisplay, this, visible), false, false, false, false, false);
		}

		void MetaEditor::ui_contourDisplay(int visible){
			FEModel& fem1 = Context::instance().project().model().fem();
			piper::ContourGen* pskeleton = ContourGen::getInstance();
			pskeleton->ForceContourGen();
			/*if (visible == 1){
				pInfo() << "before contour display: " << fem1.getNbNode() << endl;
				pInfo() << INFO << QStringLiteral("Show Contours") << endl;
				piper::ContourGen* pskeleton = ContourGen::getInstance();
				pskeleton->ComputeContours();
				pInfo() << "after contour display: " << fem1.getNbNode() << endl;
			}
			else{
				pInfo() << INFO << QStringLiteral("Hide Contours") << endl;
				piper::ContourGen* pskeleton = ContourGen::getInstance();
				pskeleton->HideContoursListForBR();
			}*/
			 
		}

	}	
}

