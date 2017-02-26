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

#include <vtkAlgorithmOutput.h>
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

		void MetaEditor::getSelectedElementIDsBusyIndicator(QString name, int create, int update){
			Context::instance().performAsynchronousOperation(std::bind(&MetaEditor::getSelectedElementIDs, this, name, create, update), false, false, false, false, false);
		}

		void MetaEditor::getSelectedNodeIDsBusyIndicator(QString name, QString type, int create, int update){
			Context::instance().performAsynchronousOperation(std::bind(&MetaEditor::getSelectedNodeIDs, this, name, type, create, update), false, false, 
                create == 0, // if create == 0, a new landmark will be added -> metadaUpdated should be emitted
                false, false);
		}

#pragma region AddingNewObjects
		/// <summary>
		/// Get the Piper IDs of selected elements/entities
		/// </summary>
		void MetaEditor::getSelectedElementIDs(QString name, int create, int update){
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
					addEntity(name.toStdString(), vid1D, vid2D, vid3D, update);
				}
				else{
					addGenericMetadata(name.toStdString(), vid1D, vid2D, vid3D, update);
				}
			}
		}

		/// <summary>
		/// Add newly created Entity to FEM
		/// </summary>
		void MetaEditor::addEntity(std::string name, VId vid1D, VId vid2D, VId vid3D, int update){
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();
			FEModelVTK* m_fvtk = m_fem.getFEModelVTK();

			if (vid1D.size() > 0 || vid2D.size() > 0 || vid3D.size() > 0){

				if (update == 0){
					Entity newObject(name);
					if (!m_meta.hasEntity(name)){
						m_meta.addEntity(newObject);
					}
					else{
						pInfo() << WARNING << QStringLiteral("Entity with this name already exists, enter an new name");
						return;
					}
				}
				Entity& object = m_meta.entity(name);

				if (vid1D.size() > 0){
					GroupElements1DPtr new_ge1D = m_fem.get_GroupElements1DPtr();
					new_ge1D->set(vid1D);
					m_fem.set(new_ge1D);
					VId vid;
					vid.push_back(new_ge1D->getId());					
					object.get_groupElement1D() = vid;
				}
				if (vid2D.size() > 0){
					GroupElements2DPtr new_ge2D = m_fem.get_GroupElements2DPtr();
					new_ge2D->set(vid2D);
					m_fem.set(new_ge2D);
					VId vid;
					vid.push_back(new_ge2D->getId());					
					object.get_groupElement2D() = vid;
				}
				if (vid3D.size() > 0){
					GroupElements3DPtr new_ge3D = m_fem.get_GroupElements3DPtr();
					new_ge3D->set(vid3D);
					m_fem.set(new_ge3D);
					VId vid;
					vid.push_back(new_ge3D->getId());					
					object.get_groupElement3D() = vid;
				}

				if (update == 0){
					new_entities.push_back(name);
				}
				else{
					Context::instance().display().RemoveActor(name, true); // Removing previous entity actor					
				}

				// Creating new entity actor
				vtkSmartPointer<vtkUnstructuredGrid> mesh = m_fvtk->addEntityMesh(object, m_fem, false);
				Context::instance().display().AddVtkPointSet(mesh, name, true, DISPLAY_MODE::ENTITIES, true, true);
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
		void MetaEditor::getSelectedNodeIDs(QString name, QString type, int create, int update){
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
					addLandmark(name.toStdString(), type.toStdString(), vId, update);
				}
			}
		}

		/// <summary>
		/// Add newly created Landmark to FEM
		/// </summary>
		void MetaEditor::addLandmark(std::string name, std::string type, VId vId, int update){
			if (vId.size() > 0){
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata& m_meta = Context::instance().project().model().metadata();
				FEModelVTK* m_fvtk = m_fem.getFEModelVTK();

				std::string typeStr = type;
				Landmark::Type m_type;
				std::transform(typeStr.begin(), typeStr.end(), typeStr.begin(), ::toupper);
				if ( typeStr == "POINT"){
					if (vId.size() == 1){
						m_type = Landmark::Type::POINT;
					}
					else{
						pInfo() << WARNING << QStringLiteral("Point Landmark can consist of only one node.");
						return;
					}					
				}
				else if (typeStr== "SPHERE"){
					if (vId.size() >= 5){
						m_type = Landmark::Type::SPHERE;
					}
					else{
						pInfo() << WARNING << QStringLiteral("Point Landmark can consist of atleast five nodes.");
						return;
					}				
				}
				else if (typeStr == "BARYCENTER"){
					if (vId.size() >= 1){
						m_type = Landmark::Type::BARYCENTER;
					}
					else{
						pInfo() << WARNING << QStringLiteral("Point Landmark can consist of atleast one node.");
						return;
					}					
				}
				else{
					if (vId.size() == 1){
						m_type = Landmark::Type::POINT;
					}
					else{
						pInfo() << WARNING << QStringLiteral("Point Landmark can consist of only one node.");
						return;
					}
				}
				if (update == 0){
					Landmark newObject(name, m_type);
					if (!m_meta.hasLandmark(name)){
						m_meta.addLandmark(newObject);
					}
					else{
						pInfo() << WARNING << QStringLiteral("Landmark with this name already exists, enter an new name");
						return;
					}
				}
				Landmark& object = m_meta.landmark(name);
				object.setType(m_type);
                object.setNodes(vId);
				if (update != 0){
					//removeLandmarkActors(name);
				}
				
				if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::LANDMARKS))
				{
					Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::LANDMARKS);
				}
				Context::instance().display().RemoveNonpersistentActors();
				Context::instance().display().DeselectAllActors();
                Context::instance().display().deselectAllPoints();
                //Context::instance().invalidateMetadata(true, false, false);	

				if (update == 0){					
					new_landmarks.push_back(name);					
				}
			}
			if (update == 1){
				//updateLandmarkPoints();
			}
			Context::instance().reloadLandmarkDisplay();
			emit Context::instance().metadataChanged();
			Context::instance().display().Refresh(false);
		}
		/*
		void MetaEditor::updateLandmarkPoints(){
			auto updatedActors = Context::instance().display().updatedActors;
			for (auto it = updatedActors.begin(); it != updatedActors.end(); ++it) {
				std::string actorName = it->second->GetName();
				if (actorName.find("L#") != std::string::npos){
					vtkSmartPointer<vtkAlgorithm> algorithm = it->second->GetMapper()->GetInputConnection(0, 0)->GetProducer();
					vtkSmartPointer<vtkSphereSource> srcReference = vtkSphereSource::SafeDownCast(algorithm);
					auto vstr = metaViewManager.explode(actorName, '#');
					Id nodeId = std::stoi(vstr.at(2));
					FEModel& m_fem = Context::instance().project().model().fem();
					auto node = m_fem.get<Node>(nodeId);
					auto center = srcReference->GetCenter();
					node->setCoord(center[0], center[1], center[2]);
					it->second->GetProperty()->SetColor(1.0, 1.0, 1.0);
					Context::instance().display().Render();
					auto nd = m_fem.get<Node>(nodeId);
				}
			}
		}*/

		/// <summary>
		/// Add newly created Joint to FEM
		/// </summary>
		void MetaEditor::addJoint(QString qName, QString contrainedType, QString entity1, int entity1Frame, QString entity2, int entity2Frame, int update){
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();

			std::string name = qName.toStdString();

			if (update == 0){
				EntityJoint newObject(name);
				if (!m_meta.hasJoint(name)){
					m_meta.addJoint(newObject);
				}
				else{
					pInfo() << WARNING << QStringLiteral("Joint with this name already exists, enter an new name");
					return;
				}
			}
			EntityJoint& object = m_meta.joint(name);

			if (contrainedType.toStdString() == "HARD"){
				object.setConstrainedDofType(piper::hbm::BaseJointMetadata::ConstrainedDofType::HARD);
			}
			else{
				object.setConstrainedDofType(piper::hbm::BaseJointMetadata::ConstrainedDofType::SOFT);
			}			
			object.setEntity1(entity1.toStdString());
			object.setEntity2(entity2.toStdString());
			object.setEntity1FrameId(entity1Frame);
			object.setEntity2FrameId(entity2Frame);

			m_meta.addJoint(object);
			new_joints.push_back(name);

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
		void MetaEditor::addGenericMetadata(std::string name, VId vid1D, VId vid2D, VId vid3D, int update){
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();
			FEModelVTK* m_fvtk = m_fem.getFEModelVTK();				

			if (vid1D.size() > 0 || vid2D.size() > 0 || vid3D.size() > 0){
				if (update == 0){
					GenericMetadata newObject(name);
					if (!m_meta.hasGenericmetadata(name)){
						m_meta.addGenericmetadata(newObject);
					}
					else{
						pInfo() << WARNING << QStringLiteral("GenericMetadata with this name already exists, enter an new name");
						return;
					}
				}
				GenericMetadata& object = m_meta.genericmetadata(name);

				if (vid1D.size() > 0){
					GroupElements1DPtr new_ge1D = m_fem.get_GroupElements1DPtr();
					new_ge1D->set(vid1D);
					m_fem.set(new_ge1D);
					VId vid;
					vid.push_back(new_ge1D->getId());
					object.get_groupElement1D() = vid;
				}
				if (vid2D.size() > 0){
					GroupElements2DPtr new_ge2D = m_fem.get_GroupElements2DPtr();
					new_ge2D->set(vid2D);
					m_fem.set(new_ge2D);
					VId vid;
					vid.push_back(new_ge2D->getId());
					object.get_groupElement2D() = vid;
				}
				if (vid3D.size() > 0){
					GroupElements3DPtr new_ge3D = m_fem.get_GroupElements3DPtr();
					new_ge3D->set(vid3D);
					m_fem.set(new_ge3D);
					VId vid;
					vid.push_back(new_ge3D->getId());
					object.get_groupElement3D() = vid;
				}

				if (update == 0){
					new_genericmetadatas.push_back(name);
				}
				else{
					Context::instance().display().RemoveActor(name, true); // Removing previous genericMetdata actor					
				}

				// Creating new genericMetdata actor
				vtkSmartPointer<vtkUnstructuredGrid> mesh = m_fvtk->addGenericMetadataMesh(object, m_fem, false);
				Context::instance().display().AddVtkPointSet(mesh, name, true, DISPLAY_MODE::GENERICMETADATA, true, true);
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

#pragma region ExportMetadata

		void MetaEditor::setEntityExportList(QVariantList names)
		{
			if (!Context::instance().project().model().empty()) {
				entityExportList.clear();
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata::EntityCont const& objs = Context::instance().project().model().metadata().entities();
				for (auto it = names.begin(); it != names.end(); ++it) {
					auto obj = objs.find(it->toString().toStdString());
					if (obj != objs.end()){
						entityExportList.push_back(obj->first);
					}
				}
			}
		}

		void MetaEditor::setLandmarkExportList(QVariantList names)
		{
			if (!Context::instance().project().model().empty()) {
				landmarkExportList.clear();
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata::LandmarkCont const& objs = Context::instance().project().model().metadata().landmarks();
				for (auto it = names.begin(); it != names.end(); ++it) {
					auto obj = objs.find(it->toString().toStdString());
					if (obj != objs.end()){
						landmarkExportList.push_back(obj->first);
					}
				}
			}
		}

		void MetaEditor::setGenericMetadataExportList(QVariantList names)
		{
			if (!Context::instance().project().model().empty()) {
				genericMetadataExportList.clear();
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata::GenericMetadataCont const& objs = Context::instance().project().model().metadata().genericmetadatas();
				for (auto it = names.begin(); it != names.end(); ++it) {
					auto obj = objs.find(it->toString().toStdString());
					if (obj != objs.end()){
						genericMetadataExportList.push_back(obj->first);
					}
				}
			}
		}

		void MetaEditor::setJointExportList(QVariantList names)
		{
			if (!Context::instance().project().model().empty()) {
				jointExportList.clear();
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata::JointCont const& objs = Context::instance().project().model().metadata().joints();
				for (auto it = names.begin(); it != names.end(); ++it) {
					auto obj = objs.find(it->toString().toStdString());
					if (obj != objs.end()){
						jointExportList.push_back(obj->first);
					}
				}
			}
		}

		void MetaEditor::saveMetadataBusyIndicator(const QUrl& modelFile){
			Context::instance().performAsynchronousOperation(std::bind(&MetaEditor::saveMetadata, this, modelFile.toLocalFile().toStdString()), false, false, false, false, false);
		}

		void MetaEditor::writeGroupElementsXML(FEModel& m_fem, std::string name, tinyxml2::XMLDocument &model, tinyxml2::XMLElement* &element, tinyxml2::XMLElement* &xmlPiper, std::vector < std::map<hbm::Id, IdKey> >& IDKeys, VId ge1D, VId ge2D, VId ge3D){
			SId sId1D, sId2D, sId3D;
			for (auto it = ge1D.begin(); it != ge1D.end(); ++it)
				sId1D.insert(m_fem.getGroupElements1D(*it).get().begin(), m_fem.getGroupElements1D(*it).get().end());
			for (auto it = ge2D.begin(); it != ge2D.end(); ++it)
				sId2D.insert(m_fem.getGroupElements2D(*it).get().begin(), m_fem.getGroupElements2D(*it).get().end());
			for (auto it = ge3D.begin(); it != ge3D.end(); ++it)
				sId3D.insert(m_fem.getGroupElements3D(*it).get().begin(), m_fem.getGroupElements3D(*it).get().end());
			
			element = model.NewElement("entity");
			element->SetAttribute("name", name.c_str());

			tinyxml2::XMLElement* gElement = model.NewElement("g1D");
			for (auto it = sId1D.begin(); it != sId1D.end(); ++it){
				tinyxml2::XMLElement* ele = model.NewElement("e");
				ele->SetAttribute("id", IDKeys.at(1).at(*it).infoId().c_str());
				gElement->InsertEndChild(ele);
			}
			element->InsertEndChild(gElement);

			gElement = model.NewElement("g2D");
			for (auto it = sId2D.begin(); it != sId2D.end(); ++it){
				tinyxml2::XMLElement* ele = model.NewElement("e");
				ele->SetAttribute("id", IDKeys.at(2).at(*it).infoId().c_str());
				gElement->InsertEndChild(ele);
			}
			element->InsertEndChild(gElement);

			gElement = model.NewElement("g3D");
			for (auto it = sId3D.begin(); it != sId3D.end(); ++it){
				tinyxml2::XMLElement* ele = model.NewElement("e");
				ele->SetAttribute("id", IDKeys.at(3).at(*it).infoId().c_str());
				gElement->InsertEndChild(ele);
			}
			element->InsertEndChild(gElement);
			xmlPiper->InsertEndChild(element);
		}

		void MetaEditor::writeEntityXML(tinyxml2::XMLDocument &model, tinyxml2::XMLElement* &element, tinyxml2::XMLElement* &xmlPiper, Entity entity, FEModel& m_fem, std::vector < std::map<hbm::Id, IdKey> >& IDKeys){
			VId ge1D = entity.get_groupElement1D();
			VId ge2D = entity.get_groupElement2D();
			VId ge3D = entity.get_groupElement3D();

			writeGroupElementsXML(m_fem, entity.name(), model, element, xmlPiper, IDKeys, ge1D, ge2D, ge3D);
		}

		void MetaEditor::writeGenericMetadataXML(tinyxml2::XMLDocument &model, tinyxml2::XMLElement* &element, tinyxml2::XMLElement* &xmlPiper, GenericMetadata genericMetadata, FEModel& m_fem, std::vector < std::map<hbm::Id, IdKey> >& IDKeys){
			VId ge1D = genericMetadata.get_groupElement1D();
			VId ge2D = genericMetadata.get_groupElement2D();
			VId ge3D = genericMetadata.get_groupElement3D();
			
			writeGroupElementsXML(m_fem, genericMetadata.name(), model, element, xmlPiper, IDKeys, ge1D, ge2D, ge3D);
		}

		void MetaEditor::writeLandmarkXML(tinyxml2::XMLDocument &model, tinyxml2::XMLElement* &element, tinyxml2::XMLElement* &xmlPiper, Landmark landmark, FEModel& m_fem, std::map<hbm::Id, IdKey> nIDKey){
			element = model.NewElement("landmark");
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
				node->SetAttribute("id", nIDKey.at(*it).infoId().c_str());
				gElement->InsertEndChild(node);
			}
			element->InsertEndChild(gElement);
			xmlPiper->InsertEndChild(element);
		}

		void MetaEditor::saveMetadata(std::string const& filePath){
			if (!Context::instance().project().model().empty()) {
				pInfo() << START << QStringLiteral("Saving Metadata...");
				FEModel& m_fem = Context::instance().project().model().fem();
				Metadata& m_meta = Context::instance().project().model().metadata();

				std::map<hbm::Id, IdKey> nIDKey = m_fem.computePiperIdToIdKeyMap<Node>();
				std::map<hbm::Id, IdKey> e1IDKey = m_fem.computePiperIdToIdKeyMap<Element1D>();
				std::map<hbm::Id, IdKey> e2IDKey = m_fem.computePiperIdToIdKeyMap<Element2D>();
				std::map<hbm::Id, IdKey> e3IDKey = m_fem.computePiperIdToIdKeyMap<Element3D>();

				std::vector < std::map<hbm::Id, IdKey> > IDKeys;
				IDKeys.push_back(m_fem.computePiperIdToIdKeyMap<Node>());
				IDKeys.push_back(m_fem.computePiperIdToIdKeyMap<Element1D>());
				IDKeys.push_back(m_fem.computePiperIdToIdKeyMap<Element2D>());
				IDKeys.push_back(m_fem.computePiperIdToIdKeyMap<Element3D>());

				// build tinyxml document
				tinyxml2::XMLDocument model;
				tinyxml2::XMLElement* element;
				model.InsertEndChild(model.NewDeclaration());
				tinyxml2::XMLElement* xmlPiper = model.NewElement("piper");
				std::ostringstream version;
                version << PIPER_VERSION_MAJOR << "." << PIPER_VERSION_MINOR << "." << PIPER_VERSION_PATCH;
				xmlPiper->SetAttribute("version", version.str().c_str());
				xmlPiper->SetAttribute("filetype", "metadata");
				model.InsertEndChild(xmlPiper);
				
				// ------------------------------------------------------------------------------
				//ENTITIES
				// ------------------------------------------------------------------------------
				if (entityExportList.size() > 0){
					for (auto it = entityExportList.begin(); it != entityExportList.end(); ++it){
						writeEntityXML(model, element, xmlPiper, m_meta.entity(*it), m_fem, IDKeys);
					}
				}


				// ------------------------------------------------------------------------------
				//LANDMARKS
				// ------------------------------------------------------------------------------
				if (landmarkExportList.size() > 0){
					for (auto it = landmarkExportList.begin(); it != landmarkExportList.end(); ++it){
						writeLandmarkXML(model, element, xmlPiper, m_meta.landmark(*it), m_fem, nIDKey);
					}
				}

				// ------------------------------------------------------------------------------
				//GENERICMETADATAS
				// ------------------------------------------------------------------------------				
				if (genericMetadataExportList.size() > 0){	
					for (auto it = genericMetadataExportList.begin(); it != genericMetadataExportList.end(); ++it){
						writeGenericMetadataXML(model, element, xmlPiper, m_meta.genericmetadata(*it), m_fem, IDKeys);
					}
				}

				// ------------------------------------------------------------------------------
				//JOINTS
				// ------------------------------------------------------------------------------
				if (jointExportList.size() > 0){
					for (auto it = jointExportList.begin(); it != jointExportList.end(); ++it){
						auto joint = m_meta.joint(*it);
						element = model.NewElement("joint");
						if (joint.getConstrainedDofType() == piper::hbm::BaseJointMetadata::ConstrainedDofType::HARD){
							element->SetAttribute("type", "HARD");
						}
						else{
							element->SetAttribute("type", "SOFT");
						}

						element->SetAttribute("name", joint.name().c_str());

						element->SetAttribute("entity1", joint.getEntity1().c_str());
						element->SetAttribute("entity2", joint.getEntity1().c_str());
						element->SetAttribute("entity1frameid", joint.getEntity1FrameId());
						element->SetAttribute("entity2frameid", joint.getEntity2FrameId());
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
#pragma endregion

#pragma region ImportMetadata
		void MetaEditor::openMetadata(std::string const& filePath){
			if (!Context::instance().project().model().empty()) {				
				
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
				if (!xmlPiper->Attribute("filetype") && xmlPiper->Attribute("filetype") != "metadata"){
					pInfo() << WARNING << QStringLiteral("Invalid Metadata File.");
				}
				else{
					pInfo() << START << QStringLiteral("Loading Metadata...");

					FEModel& m_fem = Context::instance().project().model().fem();

					std::map<hbm::Id, IdKey> nIDKey = m_fem.computePiperIdToIdKeyMap<Node>();
					std::map<hbm::Id, IdKey> e1IDKey = m_fem.computePiperIdToIdKeyMap<Element1D>();
					std::map<hbm::Id, IdKey> e2IDKey = m_fem.computePiperIdToIdKeyMap<Element2D>();
					std::map<hbm::Id, IdKey> e3IDKey = m_fem.computePiperIdToIdKeyMap<Element3D>();

					// Reverse maps
					std::map<IdKey, hbm::Id> nkeyID;
					std::map<IdKey, hbm::Id> e1keyID;
					std::map<IdKey, hbm::Id> e2keyID;
					std::map<IdKey, hbm::Id> e3keyID;

					// Populating reverse maps
					for (auto i = nIDKey.begin(); i != nIDKey.end(); ++i)
						nkeyID[i->second] = i->first;
					for (auto i = e1IDKey.begin(); i != e1IDKey.end(); ++i)
						e1keyID[i->second] = i->first;
					for (auto i = e2IDKey.begin(); i != e2IDKey.end(); ++i)
						e2keyID[i->second] = i->first;
					for (auto i = e3IDKey.begin(); i != e3IDKey.end(); ++i)
						e3keyID[i->second] = i->first;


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
									auto ele = m_fem.get<hbm::Element1D>(e1keyID.at(id));
									vid1D.push_back(ele->getId());
									element = element->NextSiblingElement("e");
								}

								element = child->FirstChildElement("g2D");
								element = element->FirstChildElement("e");
								while (element != nullptr) {
									IdKey id = IdKey(std::atof(element->Attribute("id")));
									auto ele = m_fem.get<hbm::Element2D>(e2keyID.at(id));
									vid2D.push_back(ele->getId());
									element = element->NextSiblingElement("e");
								}

								element = child->FirstChildElement("g3D");
								element = element->FirstChildElement("e");
								while (element != nullptr) {
									IdKey id = IdKey(std::atof(element->Attribute("id")));
									auto ele = m_fem.get<hbm::Element3D>(e3keyID.at(id));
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
									auto node = m_fem.get<hbm::Node>(nkeyID.at(id));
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
									auto ele = m_fem.get<hbm::Element1D>(e1keyID.at(id));
									vid1D.push_back(ele->getId());
									element = element->NextSiblingElement("e");
								}

								element = child->FirstChildElement("g2D");
								element = element->FirstChildElement("e");
								while (element != nullptr) {
									IdKey id = IdKey(std::atof(element->Attribute("id")));
									auto ele = m_fem.get<hbm::Element2D>(e2keyID.at(id));
									vid2D.push_back(ele->getId());
									element = element->NextSiblingElement("e");
								}

								element = child->FirstChildElement("g3D");
								element = element->FirstChildElement("e");
								while (element != nullptr) {
									IdKey id = IdKey(std::atof(element->Attribute("id")));
									auto ele = m_fem.get<hbm::Element3D>(e3keyID.at(id));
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
					emit Context::instance().metadataChanged();
					pInfo() << DONE;
				}
			}
		}

#pragma endregion

		void MetaEditor::selectActor(bool visible, QString name){
			std::string strName = name.toStdString();

			m_actors = Context::instance().display().GetDisplayActors();

			auto it = (*m_actors).find(strName);
			if (it != (*m_actors).end())
			{
				Context::instance().display().SelectActor(((*m_actors)[strName]), APPEND_ACTOR, false);
			}
			Context::instance().display().SelectElementsByEntities();
			Context::instance().display().DeselectAllActors();
		}
		/*
		void MetaEditor::selectLandmarkActors(bool visible, QString name){
			//std::vector<std::string> landmarks = metaViewManager.getLandmarkActorNames(name.toStdString());
			m_actors = Context::instance().display().GetDisplayActors();
			Context::instance().display().DeselectAllActors();
			for (auto const& value : landmarks) {				
				auto it = (*m_actors).find(value);
				if (it != (*m_actors).end())
				{
					Context::instance().display().SelectActor(((*m_actors)[value]), APPEND_ALL, false);
				}
			}
		}
		*/
#pragma region RemoveMetadata
		/*
		void MetaEditor::removeLandmarkActors(std::string name){
			std::vector<std::string> landmarks = metaViewManager.getLandmarkActorNames(name);
			for (auto const& value : landmarks) {
				Context::instance().display().RemoveActor(value, true);
			}
		}
		*/
		void MetaEditor::removeEntity(QString name){
			if (!Context::instance().project().model().empty()) {
				Metadata& m_meta = Context::instance().project().model().metadata();
				m_meta.removeEntity(name.toStdString());

				Context::instance().display().RemoveActor(name.toStdString(), true);
				Context::instance().display().Refresh(false);
				Context::instance().display().RemoveNonpersistentActors();

				emit Context::instance().metadataChanged();
			}
		}

		void MetaEditor::removeLandmark(QString name){
			if (!Context::instance().project().model().empty()) {
				Metadata& m_meta = Context::instance().project().model().metadata();
				m_meta.removeLandmark(name.toStdString());

				//removeLandmarkActors(name.toStdString());	
				Context::instance().reloadLandmarkDisplay();
				Context::instance().display().Refresh(false);
				Context::instance().display().RemoveNonpersistentActors();

				emit Context::instance().metadataChanged();
			}
		}

		void MetaEditor::removeGenericMetadata(QString name){
			if (!Context::instance().project().model().empty()) {
				Metadata& m_meta = Context::instance().project().model().metadata();
				m_meta.removeGenericMetadata(name.toStdString());

				Context::instance().display().RemoveActor(name.toStdString(), true);
				Context::instance().display().Refresh(false);
				Context::instance().display().RemoveNonpersistentActors();

				emit Context::instance().metadataChanged();
			}
		}

		void MetaEditor::removeJoint(QString name){
			if (!Context::instance().project().model().empty()) {
				Metadata& m_meta = Context::instance().project().model().metadata();
				m_meta.removeJoint(name.toStdString());

				Context::instance().display().Refresh(false);
				Context::instance().display().RemoveNonpersistentActors();

				emit Context::instance().metadataChanged();
			}
		}

#pragma endregion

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

		void  MetaEditor::ui_computeSkeleton(){
			piper::ContourGen* pskeleton = ContourGen::getInstance();
			pskeleton->ComputeSkeleton();
		}
	}	
}

