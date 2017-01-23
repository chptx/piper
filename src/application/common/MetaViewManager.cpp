#include "MetaViewManager.h"
#include "Context.h"
#include <QQmlContext>
#include <iostream>

#include "lib/hbm/VtkSelectionTools.h"
#include "lib/contours/main_repositioning.h"

#include <vtkPlane.h>
#include <vtkCutter.h>
#include <vtkCubeSource.h>
#include <vtkProperty.h>

#include <vtkBox.h>
#include <vtkClipPolyData.h>

#include <vtkGeometryFilter.h>
#include <vtkRendererCollection.h>

#include "anatomyDB/query.h"
#include "anatomyDB/check.h"

namespace piper {

	MetaViewManager::MetaViewManager(){}

	MetaViewManager::~MetaViewManager()
	{
	}

#pragma region Tables

	/// <summary>
	/// Fill Entites QML List
	/// </summary>
	/// <returns>QList of QStings containing Entity Names</returns>
	QList<QString> MetaViewManager::getEntityList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
			for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
				dataList.append(QString::fromStdString(it->second.name()));
			}
		}
		return dataList;
	}

	QList<QString> MetaViewManager::getAnatomyDBEntityList(){
		QList<QString> list;
		std::vector<std::string> entityList;
		anatomydb::getAnatomicalEntityList(entityList);
		for (unsigned int i = 0; i < entityList.size(); i++)
			list.append(QString::fromStdString(entityList.at(i)));
		return list;
	}

	/// Fill Landmarks QML List
	/// </summary>
	/// <returns>QList of QStings containing Landmark Names</returns>
	QList<QString> MetaViewManager::getLandmarkList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
			for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) {
				dataList.append(QString::fromStdString(it->second.name()));
			}
		}
		return dataList;
	}

	/// <summary>
	/// Fill Landmark Types QML List
	/// </summary>
	/// <returns>QList of QStings containing Landmark Types</returns>
	QList<QString> MetaViewManager::getLandmarkTypeList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
			for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) {
				switch (it->second.type()){
				case Landmark::Type::POINT:{
					dataList.append(QString::fromStdString("POINT"));
					break;
				}
				case Landmark::Type::BARYCENTER:{
					dataList.append(QString::fromStdString("BARYCENTER"));
					break;
				}
				case Landmark::Type::SPHERE:{
					dataList.append(QString::fromStdString("SPHERE"));
					break;
				}
				case Landmark::Type::IITD_WORKAROUND_GOUPNODE:{
					dataList.append(QString::fromStdString("IITD_WORKAROUND_GOUPNODE"));
					break;
				}
				}
			}
		}
		return dataList;
	}

	/// <summary>
	/// Fill Frames QML List
	/// </summary>
	/// <returns>QList of QStings containing Frame Names</returns>
	QList<int> MetaViewManager::getFrameList(){
		QList<int> dataList;
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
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
	/// Fill Joints QML List
	/// </summary>
	/// <returns>QList of QStings containing Joint Names</returns>
	QList<QString> MetaViewManager::getJointList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::JointCont const& joints = Context::instance().project().model().metadata().joints();
			for (Metadata::JointCont::const_iterator it = joints.begin(); it != joints.end(); ++it) {
				dataList.append(QString::fromStdString(it->second.name()));
			}
		}
		return dataList;
	}

	/// <summary>
	/// Fill Joint Entity 1 QML List
	/// </summary>
	/// <returns>QList of QStings containing Joint Entity 1 Names</returns>
	QList<QString> MetaViewManager::getJointEntity1List(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::JointCont const& joints = Context::instance().project().model().metadata().joints();
			for (Metadata::JointCont::const_iterator it = joints.begin(); it != joints.end(); ++it) {
				dataList.append(QString::fromStdString(it->second.getEntity1()));
			}
		}
		return dataList;
	}


	/// <summary>
	/// Fill Joint Entity 2 QML List
	/// </summary>
	/// <returns>QList of QStings containing Joint Entity 2 Names</returns>
	QList<QString> MetaViewManager::getJointEntity2List(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::JointCont const& joints = Context::instance().project().model().metadata().joints();
			for (Metadata::JointCont::const_iterator it = joints.begin(); it != joints.end(); ++it) {
				dataList.append(QString::fromStdString(it->second.getEntity2()));
			}
		}
		return dataList;
	}

	/// <summary>
	/// Fill Joint Entity 1 Frame QML List
	/// </summary>
	/// <returns>QList of QStings containing Joint Entity 1 Frame Names</returns>
	QList<QString> MetaViewManager::getJointEntity1FrameList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::JointCont const& joints = Context::instance().project().model().metadata().joints();
			for (Metadata::JointCont::const_iterator it = joints.begin(); it != joints.end(); ++it) {
				dataList.append(QString::fromStdString(std::to_string(it->second.getEntity1FrameId())));
			}
		}
		return dataList;
	}

	/// <summary>
	/// Fill Joint Entity 2 Frame QML List
	/// </summary>
	/// <returns>QList of QStings containing Joint Entity 2 Frame Names</returns>
	QList<QString> MetaViewManager::getJointEntity2FrameList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::JointCont const& joints = Context::instance().project().model().metadata().joints();
			for (Metadata::JointCont::const_iterator it = joints.begin(); it != joints.end(); ++it) {
				dataList.append(QString::fromStdString(std::to_string(it->second.getEntity2FrameId())));
			}
		}
		return dataList;
	}

	/// <summary>
	/// Fill Contours QML List
	/// </summary>
	/// <returns>QList of QStings containing Contour Nubmers</returns>
	QList<int> MetaViewManager::getContourList(int bodyRegionNo, int contourNo){
		QList<int> dataList;
		Metadata& m_meta = Context::instance().project().model().metadata();
		std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, bodyRegionNo);
		int i = 0;
        if (contourNo == 0){
			for (std::vector<piper::hbm::Contour*>::iterator it = bodyRegion.begin(); it != bodyRegion.end(); it++){
				dataList.append(bodyRegion.at(i)->contid);
				i++;
			}
		}
		else{
			for (std::vector<piper::hbm::NodePtr>::iterator itt = bodyRegion.at(contourNo)->contour_points.begin(); itt != bodyRegion.at(contourNo)->contour_points.end(); ++itt){
				int contNo = i;
				dataList.append(contNo);
				i++;
			}
		}
		return dataList;
	}

	QVariantMap  MetaViewManager::ui_getUndefinedContourCLElements(){
		QVariantMap map;
		Metadata& m_meta = Context::instance().project().model().metadata();
		std::map<std::string, std::vector<std::string>> undefined = m_meta.ctrl_line.undefinedCLElements;
		typedef std::map<std::string, std::vector<std::string>>::iterator it_type;
		for (it_type iterator = undefined.begin(); iterator != undefined.end(); iterator++) {
			QList<QString> row;
			std::cout << iterator->first << " ";
			std::istringstream iss(iterator->second.at(0));
			std::string sub;
			do{
				iss >> sub;
			} while (iss);
			if (sub == "Landmark"){
				std::cout << "Landmark" << std::endl;
				if (m_meta.hasLandmark(iterator->first)){
					undefined.erase(iterator);
					continue;
				}
			}
			else if (sub == "Entity"){
				std::cout << "Entity" << std::endl;
				if (m_meta.hasEntity(iterator->first)){
					undefined.erase(iterator);
					continue;
				}
			}
			for (unsigned int i = 0; i < iterator->second.size(); i++){
				row.append(QString::fromStdString(iterator->second.at(i)));
			}
			map.insert(QString::fromStdString(iterator->first), QVariant(row));
		}
		return map;
	} 



	/// <summary>
	/// Fill Target QML List
	/// </summary>
	/// <returns>QList of QStings containing Target Names</returns>
	QList<QString> MetaViewManager::getTargetList(){
		QList<QString> dataList;
		// Target
		if (!Context::instance().project().target().empty()) {
			TargetList const& targetList = Context::instance().project().target();
			for (hbm::AnthropometricLengthTarget const& target : targetList.anthropometricLength)
				dataList.append(QString::fromStdString(target.name()));
			for (hbm::AnthropometricBodySectiontarget const& target : targetList.anthropometricBodySection)
				dataList.append(QString::fromStdString(target.name()) );
			for (hbm::FixedBoneTarget const& target : targetList.fixedBone)
				dataList.append(QString::fromStdString(target.name()) );
			for (hbm::LandmarkTarget const& target : targetList.landmark)
				dataList.append(QString::fromStdString(target.name()) );
			for (hbm::JointTarget const& target : targetList.joint)
				dataList.append(QString::fromStdString(target.name()));
			for (hbm::FrameToFrameTarget const& target : targetList.frameToFrame)
				dataList.append(QString::fromStdString(target.name()) );
			for (hbm::ScalingParameterTarget const& target : targetList.scalingparameter)
				dataList.append(QString::fromStdString(target.name())) ;
			 
		}
		return dataList;
	}
	

	/// <summary>
	/// Fill Target Type QML List
	/// </summary>
	/// <returns>QList of QStings containing Target Names</returns>
	QList<QString> MetaViewManager::getTargetTypeList(){
		QList<QString> dataList;
		// Target
		if (!Context::instance().project().target().empty()) {
			TargetList const& targetList = Context::instance().project().target();
			for (hbm::AnthropometricLengthTarget const& target : targetList.anthropometricLength)
				dataList.append(QString::fromStdString(target.type()));
			for (hbm::AnthropometricBodySectiontarget const& target : targetList.anthropometricBodySection)
				dataList.append(QString::fromStdString(target.type()));
			for (hbm::FixedBoneTarget const& target : targetList.fixedBone)
				dataList.append(QString::fromStdString(target.type()));
			for (hbm::LandmarkTarget const& target : targetList.landmark)
				dataList.append(QString::fromStdString(target.type()));
			for (hbm::JointTarget const& target : targetList.joint)
				dataList.append(QString::fromStdString(target.type()));
			for (hbm::FrameToFrameTarget const& target : targetList.frameToFrame)
				dataList.append(QString::fromStdString(target.type()));
			for (hbm::ScalingParameterTarget const& target : targetList.scalingparameter)
				dataList.append(QString::fromStdString(target.type()));
		}
		return dataList;
	}

	/// <summary>
	/// Fill GenericMetadata QML List
	/// </summary>
	/// <returns>QList of QStings containing GenericMetadatas Names</returns>
	QList<QString> MetaViewManager::getGenericMetadataList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			Metadata::GenericMetadataCont const& genericMetadatas = Context::instance().project().model().metadata().genericmetadatas();
			for (Metadata::GenericMetadataCont::const_iterator it = genericMetadatas.begin(); it != genericMetadatas.end(); ++it) {
				dataList.append(QString::fromStdString(it->second.name()));
			}
		}
		return dataList;
	}

	/// <summary>
	/// Fill Control Points QML List
	/// </summary>
	/// <returns>QList of QStings containing Control Point Names</returns>
	QList<QString> MetaViewManager::getControlPointList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			auto const& objs = Context::instance().project().model().metadata().interactionControlPoints();
			for (auto it = objs.begin(); it != objs.end(); ++it)
			{				
				dataList.append(QString::fromStdString(it->second.name()));
			}
		}
		return dataList;		
	}

	/// <summary>
	/// Fill Control Points Role QML List
	/// </summary>
	/// <returns>QList of QStings containing Control Point Roles</returns>
	QList<QString> MetaViewManager::getControlPointRoleList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			auto const& objs = Context::instance().project().model().metadata().interactionControlPoints();
			for (auto it = objs.begin(); it != objs.end(); ++it)
			{
				dataList.append(QString::fromStdString(it->second.getControlPointRoleStr()));
			}
		}
		return dataList;
	}

	/*<summary>
	Fill All Landmarks from anatomy DB to QML List
	</summary>
	<returns>QList of QStrings containing All Landmarks of anatomy DB</returns>*/
	QList<QString> MetaViewManager::getAnatomyDBLandmarksList(){
		std::vector<std::string> landmarkList;
		QList<QString> dataList;
		anatomydb::getLandmarkList(landmarkList);
		for (int i = 0; i < landmarkList.size(); i++) {
			//pInfo() << landmarkList[i];
			dataList.append(QString::fromStdString(landmarkList[i]));
		}
		return dataList;

	}

	/*<summary>
	Fill All joints from anatomy DB to QML List
	</summary>
	<returns>QList of QStrings containing All Landmarks of anatomy DB</returns>*/
	QList<QString>  MetaViewManager::getAnatomyDBJointList(){
		std::vector<std::string> jointList;
		QList<QString> dataList;
		anatomydb::getJointList(jointList);
		for (int i = 0; i < jointList.size(); i++) {
			 dataList.append(QString::fromStdString(jointList[i]));
		}
		return dataList;
	}


	 

	/*<summary>
	Fill the description from  anatomy DB
	</summary>
	<returns>QString containing the description from anatomy DB</returns>*/
	QString MetaViewManager::getAnatomyDBDescription(QString entityName){
		std::string description;
		QString data;
		description = anatomydb::getEntityDescription(entityName.toStdString());
		if (description == "")
			description = "Description not available";
		return QString::fromStdString(description);

	}

#pragma endregion

#pragma region DisplayUICalls


    void MetaViewManager::entityDisplay(bool visible, QString name){
        Context::instance().display().SetActorVisible(name.toStdString(), visible);
        if (Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::ENTITIES))
            Context::instance().display().Render();
	}	

	void MetaViewManager::landmarkDisplay(bool visible, QString name, bool visualizeAsPoints){
		if (!Context::instance().project().model().empty()) {
			//toggleLandmarkDisplay(name.toStdString(), visible);

			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata& m_meta = Context::instance().project().model().metadata();
			Metadata::LandmarkCont const& landmarks = m_meta.landmarks();

			Context::instance().display().SetActorVisible(CONTEXT_MODEL_LANDMARKS_BY_POINTS_NAME, visualizeAsPoints);
			Context::instance().display().SetActorVisible(CONTEXT_MODEL_LANDMARKS_BY_POS_NAME, !visualizeAsPoints);

			for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it)
			{
				if (name == "all" || it->second.name() == name.toStdString()) // only do it for the specified name, or if all are specified
				{
					if (visualizeAsPoints)
					{
						if (visible)
							m_fem.getFEModelVTK()->activateLandmarkPoints(it->second.name());
						else
							m_fem.getFEModelVTK()->deactivateLandmarkPoints(it->second.name());
					}
					else
					{
						if (visible)
							m_fem.getFEModelVTK()->activateLandmarkPositions(it->second.name());
						else
							m_fem.getFEModelVTK()->deactivateMeshLandmarkPositions(it->second.name());
					}
					if (name != "all")
						break;
				}
            }
			if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::LANDMARKS))
			{
                Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::LANDMARKS);
                Context::instance().display().Refresh(false);
			}
            else
                Context::instance().display().Render();
		}
	}

    void MetaViewManager::landmarkDisplayList(QVariantList landmarkNames, QVariantList landmarkVisibility,  bool visualizeAsPoints)
    {
        if (!Context::instance().project().model().empty()) {
            FEModel& m_fem = Context::instance().project().model().fem();
            Metadata& m_meta = Context::instance().project().model().metadata();
            Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();

            Context::instance().display().SetActorVisible(CONTEXT_MODEL_LANDMARKS_BY_POINTS_NAME, visualizeAsPoints);
            Context::instance().display().SetActorVisible(CONTEXT_MODEL_LANDMARKS_BY_POS_NAME, !visualizeAsPoints);

            auto itVisible = landmarkVisibility.begin();
            for (auto itName = landmarkNames.begin(); itName != landmarkNames.end(); ++itName, ++itVisible)
            {
                if (m_meta.hasLandmark(itName->toString().toStdString()))
                {
				//	toggleLandmarkDisplay(itName->toString().toStdString(), itVisible->toBool());
					
					if (visualizeAsPoints)
                    {
                        if (itVisible->toBool())
							m_fem.getFEModelVTK()->activateLandmarkPoints(itName->toString().toStdString());
                        else
                            m_fem.getFEModelVTK()->deactivateLandmarkPoints(itName->toString().toStdString());
                    }
                    else
                    {
                        if (itVisible->toBool())
							m_fem.getFEModelVTK()->activateLandmarkPositions(itName->toString().toStdString());
                        else
                            m_fem.getFEModelVTK()->deactivateMeshLandmarkPositions(itName->toString().toStdString());
                    }
                }
            }
			if (!Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::LANDMARKS))
			{
				Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::LANDMARKS);
			}
			Context::instance().display().Refresh(false);
        }
    }

	void MetaViewManager::toggleLandmarkDisplay(std::string name, bool visible){
		bool flag = false;
		auto m_actors = Context::instance().display().GetDisplayActors();
		for (auto it = m_actors->begin(); it != m_actors->end(); ++it)
		{
			if (it->first.find("L#") != string::npos) {
				auto vstr = explode(it->first, '#');
				if (vstr.at(1) == name){
					flag = true;
					Context::instance().display().SetActorVisible(it->first, visible);
				}
			}
		}

		if (!flag){
			FEModel& m_fem = Context::instance().project().model().fem();			
			Metadata& m_meta = Context::instance().project().model().metadata();
			Landmark landmark = m_meta.landmark(name);			
			/*
			VId group = landmark.get_groupNode();
			SId sId;
			for (auto it = group.begin(); it != group.end(); ++it)
				sId.insert(m_fem.getGroupNode(*it).get().begin(), m_fem.getGroupNode(*it).get().end());

			for (auto it = sId.begin(); it != sId.end(); ++it){
				std::string setname = "L#" + name + "#" + std::to_string(*it);
				auto node = m_fem.get<hbm::Node>(*it);
				vtkSmartPointer<VtkDisplayActor> pointActor = draw.point(node->getCoordX(), node->getCoordY(), node->getCoordZ(), 2);
				Context::instance().display().AddActor(pointActor, setname, true, DISPLAY_MODE::LANDMARKS, true, false);
				Context::instance().display().Render();
				Context::instance().display().SetActorVisible(setname, visible);
			}*/
			Coord coord = landmark.position(m_fem);
			vtkSmartPointer<VtkDisplayActor> pointActor = draw.point(coord[0], coord[1], coord[2], 2);
			std::string idString = "#position";
			if (landmark.type() == Landmark::Type::POINT){
				VId group = landmark.get_groupNode();
				SId sId;
				for (auto it = group.begin(); it != group.end(); ++it)
					sId.insert(m_fem.getGroupNode(*it).get().begin(), m_fem.getGroupNode(*it).get().end());

				for (auto it = sId.begin(); it != sId.end(); ++it){
					idString = "#" + std::to_string(*it);
				}
			}
			Context::instance().display().AddActor(pointActor, "L#" + name + idString, true, DISPLAY_MODE::LANDMARKS, true, false);
			Context::instance().display().Refresh(false);
		}
	}
    
    void MetaViewManager::frameDisplay(bool visible, int frameNo){
        std::stringstream name;
        name << "frame_" << frameNo;
		FEModel& m_fem = Context::instance().project().model().fem();
		if (m_fem.getNbFrames() > 0) {
			const Frames& coordframes = m_fem.getFrames();
			for (Frames::const_iterator it = coordframes.begin(); it != coordframes.end(); ++it)
			{
                const Id& id = coordframes.curId(it);
                const FramePtr pFrame = coordframes.curDef(it);
				if (id == frameNo && pFrame->isCompletelyDefined())
				{
					if (visible)
					{
						// Show Frame if already created
                        if (Context::instance().display().HasFrame(name.str())) {
                            Context::instance().display().SetFrameVisible(name.str(), true);
                            Context::instance().display().Render();
						}
                        else{  // Create Frame if it does not exist
                            Node const& nodeorigin = m_fem.getNode(pFrame->getOriginId());
                            Node const& nodefirstdir = m_fem.getNode(pFrame->getFirstDirectionId());
                            Node const& nodeseconddir = m_fem.getNode(pFrame->getPlaneId());

                            Context::instance().display().AddAxesActor(draw.frame(nodeorigin, nodefirstdir, nodeseconddir), name.str(), false);
                            Context::instance().display().Refresh(false);
						}
					}
					else if (visible == 0){ // no need to check if it exists or not - if it doesnt, nothing will happen
                        Context::instance().display().SetFrameVisible(name.str(), false);
                        Context::instance().display().Render();
					}
                    break;
				}
			}
		}
	}

    void MetaViewManager::frameDisplayList(QVariantList frameNumbers, QVariantList frameVisibility)
    {
        FEModel& m_fem = Context::instance().project().model().fem();
        if (m_fem.getNbFrames() > 0) {
            const Frames& coordframes = m_fem.getFrames();
            auto itVisible = frameVisibility.begin();
            for (auto it = frameNumbers.begin(); it != frameNumbers.end(); ++it, ++itVisible)
            {
                unsigned int id = it->toUInt();
                if (id < coordframes.getMaxId())
                {
                    std::stringstream name;
                    name << "frame_" << id;
                    if (itVisible->toBool())
                    {
                        // Show Frame if already created
                        if (Context::instance().display().HasFrame(name.str())) {
                            Context::instance().display().SetFrameVisible(name.str(), true);
                            Context::instance().display().Render();
                        }
                        else{
                            // Create Frame if it does not exist
                            const FramePtr pFrame = coordframes.getEntity(id);
                            if (pFrame->isCompletelyDefined())
                            {
                                Node const& nodeorigin = m_fem.getNode(pFrame->getOriginId());
                                Node const& nodefirstdir = m_fem.getNode(pFrame->getFirstDirectionId());
                                Node const& nodeseconddir = m_fem.getNode(pFrame->getPlaneId());

                                Context::instance().display().AddAxesActor(draw.frame(nodeorigin, nodefirstdir, nodeseconddir), name.str(), false);
                                Context::instance().display().Refresh(false);
                            }
                        }
                    }
                    else { // no need to check if it exists or not - if it doesnt, nothing will happen
                        Context::instance().display().SetFrameVisible(name.str(), false);
                    }
                }
            }
            Context::instance().display().Render();
        }
    }


	void MetaViewManager::jointDisplay(bool visible, QString name){
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::JointCont const& joints = Context::instance().project().model().metadata().joints();
			for (Metadata::JointCont::const_iterator it = joints.begin(); it != joints.end(); ++it) {
				if (it->second.name() == name.toStdString()){
					frameDisplay(visible, it->second.getEntity1FrameId());
					frameDisplay(visible, it->second.getEntity2FrameId());
				}
			}
		}
	}

    void MetaViewManager::jointDisplayList(QVariantList jointNames, QVariantList jointVisibility)
    {
        if (!Context::instance().project().model().empty()) {
            FEModel& m_fem = Context::instance().project().model().fem();
            Metadata::JointCont const& joints = Context::instance().project().model().metadata().joints();
            auto itVisible = jointVisibility.begin();
            for (auto it = jointNames.begin(); it != jointNames.end(); ++it, ++itVisible) {
                auto joint = joints.find(it->toString().toStdString());
                if (joint != joints.end()){
                    frameDisplay(itVisible->toBool(), joint->second.getEntity1FrameId());
                    frameDisplay(itVisible->toBool(), joint->second.getEntity2FrameId());
                }
            }
        }
    }

    void MetaViewManager::genericMetadataDisplay(bool visible, QString name){
		Context::instance().display().SetActorVisible(name.toStdString(), visible);
		if (Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::GENERICMETADATA))
			Context::instance().display().Render();
		else // if entities are not active, activate them and refresh the display
		{
			Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::GENERICMETADATA);
			Context::instance().display().Refresh();
		}
	}

	void MetaViewManager::controlPointDisplayList(QVariantList names, QVariantList visibility)
	{
		if (!Context::instance().project().model().empty()) {
			auto objs = Context::instance().project().model().metadata().interactionControlPoints();
			auto itVisible = visibility.begin();
			for (auto itNames = names.begin(); itNames != names.end(); itNames++, itVisible++)
			{
				for (auto obj : objs){
					if (obj.second.name() == itNames->toString().toStdString()){
						for (Id id : obj.second.getGroupNodeId()){
							std::string actorName = "CP#" + itNames->toString().toStdString() + to_string(id);
							if (!itVisible->toBool()){
								Context::instance().display().SetActorVisible(actorName, false);
							}
							else{
								if (Context::instance().display().HasActor(actorName)){
									Context::instance().display().SetActorVisible(actorName, true);
								}
								else{
									FEModel& m_fem = Context::instance().project().model().fem();
									auto node = m_fem.get<Node>(id);
									vtkSmartPointer<VtkDisplayActor> pointActor = draw.point(node->getCoordX(), node->getCoordY(), node->getCoordZ(), 3, 1.0, 0.0, 0.0);
									Context::instance().display().AddActor(pointActor, actorName, false, DISPLAY_MODE::POINTS, true, false);

									if (Context::instance().display().IsDisplayModeActive(DISPLAY_MODE::POINTS))
										Context::instance().display().Refresh();
									else
									{
										Context::instance().display().ActivateDisplayMode(DISPLAY_MODE::POINTS);
										Context::instance().display().Refresh();
									}
								}
							}
						}
					}
				}
			}
			Context::instance().display().Render();
		}
	}


    void MetaViewManager::targetDisplay(bool visible, QString name, QString type){
		if (!Context::instance().project().model().empty()) {
			TargetList targetList = Context::instance().project().target();
			if (type.toStdString() == "Landmark"){
				for (hbm::LandmarkTarget target : targetList.landmark){
					if (target.name() == name.toStdString()){
						if (visible){
							Context::instance().display().SetActorVisible("T_" + name.toStdString(), false);
						}
						else{
							if (Context::instance().display().HasActor("T_" + name.toStdString())){
								Context::instance().display().SetActorVisible("T_" + name.toStdString(), true);
							}
							else{
								hbm::LandmarkTarget::ValueType value = target.value();
								vtkSmartPointer<VtkDisplayActor> pointActor = draw.point(value[0], value[1], value[2], 3);
								Context::instance().display().AddActor(pointActor, "T_" + name.toStdString(), false, DISPLAY_MODE::POINTS, true, false);								
							}
						}
						Context::instance().display().Render();
					}
				}
			}
		}		
	}

    void MetaViewManager::targetDisplayList(QVariantList targetNames, QVariantList targetVisibility, QVariantList targetTypes)
    {
        if (!Context::instance().project().model().empty()) {
            TargetList targetList = Context::instance().project().target();
            auto itType = targetTypes.begin();
            auto itVisible = targetVisibility.begin();
            for (auto itNames = targetNames.begin(); itNames != targetNames.end(); itNames++, itVisible++, itType++)
            {
                if (itType->toString().toStdString() == "Landmark"){
                    for (hbm::LandmarkTarget target : targetList.landmark){
                        if (target.name() == itType->toString().toStdString()){
                            if (itVisible->toBool()){
                                Context::instance().display().SetActorVisible("T_" + itType->toString().toStdString(), false);
                            }
                            else{
                                if (Context::instance().display().HasActor("T_" + itType->toString().toStdString())){
                                    Context::instance().display().SetActorVisible("T_" + itType->toString().toStdString(), true);
                                }
                                else{
                                    hbm::LandmarkTarget::ValueType value = target.value();
                                    vtkSmartPointer<VtkDisplayActor> pointActor = draw.point(value[0], value[1], value[2], 3);
                                    Context::instance().display().AddActor(pointActor, "T_" + itType->toString().toStdString(), false, DISPLAY_MODE::POINTS, true, false);
                                    Context::instance().display().Refresh();
                                }
                            }
                        }
                    }
                }
            }
            Context::instance().display().Render();
        }
    }

	/// <summary>
	/// Show/hide a specific Contour Body Region
	/// </summary>
    void MetaViewManager::contourBodyRegionDisplay(bool visible, int body_region){
		int i = 0;
		for (auto itt = contourBRSet.at(body_region).begin(); itt != contourBRSet.at(body_region).end(); ++itt)
		{
			if (visible){
				vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->VisibilityOn();
			}
			else{
				vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->VisibilityOff();
			}
			i++;
		}
		Context::instance().display().Render();
	}

	/// <summary>
	/// Show/hide a specific Contour 
	/// </summary>
    void MetaViewManager::contourDisplay(bool visible, int body_region, int contour_no){
		int i = 0;
		for (auto itt = contourBRSet.at(body_region).begin(); itt != contourBRSet.at(body_region).end(); ++itt)
		{
			if (i == contour_no){
				if (visible){
					vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->VisibilityOn();
				}
				else{
					vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->VisibilityOff();
				}
			}
			i++;
		}
        Context::instance().display().Render();
	}

	/// <summary>
	/// Show/hide a specific Contour Point 
	/// </summary>
    void MetaViewManager::contourPointDisplay(bool visible, int body_region, int contour_no, int point_no){
        Metadata& m_meta = Context::instance().project().model().metadata();
        std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
        // create a unique name of the contour point
        std::stringstream name;
        name << "contour_point_" << bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordX() << "_" <<
            bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordY() << "_" <<
            bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordZ();

		if (visible){
			Context::instance().display().RemoveActor(name.str()); // remove it from the display if visibility == 0 - don't we want to just set it invisible using SetActorVisible(false)?
		}
		else{
            // create a point actor for it
			cout << bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordX();
			auto actor = draw.point(bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordX(),
                bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordY(),
                bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordZ());
			actor->GetProperty()->SetColor(1.0, 0.0, 0.0);
            Context::instance().display().AddActor(actor, name.str(), false, DISPLAY_MODE::POINTS);
		}
        Context::instance().display().Refresh();
	}

#pragma endregion

	/// <summary>
	/// Open Contour from an external .txt/.xml file and create respective actors
	/// </summary>
	/// <param name="visible">Integer value indicating the visibility of Entity, 0: Hide, 1: Show</param>
	/// <param name="name">QSting value indicating the name of Entity</param>
	void MetaViewManager::openContour(std::string const& contourFile){
		QUrl m_contourFile; ///< current contour file
		m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));
		Metadata& m_meta = Context::instance().project().model().metadata();

        m_meta.m_hbm_contours = piper::contours::MainRepositioning::readContour(contourFile, &m_meta.cont_det.contour_map, &vec_spline_new);

		if (!Context::instance().project().model().empty()) {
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
					else{
						//Context::log() << INFO << "Empty Contour Body Region No : " << i << endl;
					}
					i++;
				}
				contourBRSet.push_back(contourSet);
			}
            Context::instance().display().Refresh();
		}
	}

	/// <summary>
	/// Switch case to access a specific Contour Body Region vector from a given integer
	/// </summary>
	std::vector<piper::hbm::Contour*> MetaViewManager::getBodyRegion(piper::hbm::Metadata& m_meta, int body_region){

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

	void MetaViewManager::setFullModelOpacity(float value){
        Context::instance().display().SetDisplayModeOpacity(DISPLAY_MODE::FULL_MESH, value);
        Context::instance().display().Render();
	}

    void MetaViewManager::setEntitiesOpacity(float value) {
        Context::instance().display().SetDisplayModeOpacity(DISPLAY_MODE::ENTITIES, value);
        Context::instance().display().Render();
    }

    void MetaViewManager::setDisplayModeActive(unsigned int displayMode, bool active)
    {
        if (active)
            Context::instance().display().ActivateDisplayMode(displayMode);
        else Context::instance().display().DeactivateDisplayMode(displayMode);
        Context::instance().display().Refresh();
    }

	void MetaViewManager::changeColor(QString color, QString name, float alpha)
	{
		Context::instance().display().SetObjectColor(name.toStdString(), HexadecimalToRGB(color.toStdString()).at(0), HexadecimalToRGB(color.toStdString()).at(1), HexadecimalToRGB(color.toStdString()).at(2), alpha);
		Context::instance().display().GetRenderWindow()->Render();

		std::vector<std::string> landmarks = getLandmarkActorNames(name.toStdString());
		if (landmarks.size() > 0){
			for (auto const& value : landmarks) {
				Context::instance().display().SetObjectColor(value, HexadecimalToRGB(color.toStdString()).at(0), HexadecimalToRGB(color.toStdString()).at(1), HexadecimalToRGB(color.toStdString()).at(2), alpha);
				Context::instance().display().GetRenderWindow()->Render();
			}
		}
	}

	void MetaViewManager::changeRadius(QString name, float radius)
	{
		std::vector<std::string> landmarks = getLandmarkActorNames(name.toStdString());
		if (landmarks.size() > 0){
			for (auto const& value : landmarks) {
				Context::instance().display().SetObjectRadius(value, radius);
				Context::instance().display().GetRenderWindow()->Render();
			}
		}
	}

	float MetaViewManager::HexadecimalToDecimal(string hex) {
		float hexLength = hex.length();
		float dec = 0;

		for (int i = 0; i < hexLength; ++i)
		{
			char b = hex[i];

			if (b >= 48 && b <= 57)
				b -= 48;
			else if (b >= 65 && b <= 70)
				b -= 55;

			dec += b * pow(16, ((hexLength - i) - 1));
		}

		return (float)dec / 255;
	}

	std::vector<float> MetaViewManager::HexadecimalToRGB(std::string hex) {
		if (hex[0] == '#')
			hex = hex.erase(0, 1);

		std::vector<float> rgb;

		rgb.push_back((float)HexadecimalToDecimal(hex.substr(0, 2)));
		rgb.push_back((float)HexadecimalToDecimal(hex.substr(2, 2)));
		rgb.push_back((float)HexadecimalToDecimal(hex.substr(4, 2)));

		return rgb;
	}

	bool MetaViewManager::getIsModelChanged(){
		return is_model_changed;
	}

	void MetaViewManager::setIsModelChanged(bool val){
		is_model_changed = val;
	}

	std::vector<std::string> MetaViewManager::explode(const std::string& str, const char& ch) {
		string next;
		vector<string> result;

		// For each character in the string
		for (string::const_iterator it = str.begin(); it != str.end(); it++) {
			// If we've hit the terminal character
			if (*it == ch) {
				// If we have some characters accumulated
				if (!next.empty()) {
					// Add them to the result vector
					result.push_back(next);
					next.clear();
				}
			}
			else {
				// Accumulate the next character into the sequence
				next += *it;
			}
		}
		if (!next.empty())
			result.push_back(next);
		return result;
	}

	QVariantMap MetaViewManager::ui_getContourCLTree(){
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

	QList<QString> MetaViewManager::ui_getAnatomyDBLandmarks(){
		QList<QString> list;
		std::vector<std::string> landmarkList;
		anatomydb::getLandmarkList(landmarkList);
		for (unsigned int i = 0; i < landmarkList.size(); i++)
			list.append(QString::fromStdString(landmarkList.at(i)));
		return list;
	}

	QString MetaViewManager::ui_getLandmarkDescriptionFromAnatomyDB(QString name){
		return QString::fromStdString(anatomydb::getEntityDescription(name.toStdString()));
	}

	QString MetaViewManager::ui_getBRDescription(QString name){
		ContourCLbr* br = getBodyRegionObject(name.toStdString());
		return QString::fromStdString(br->description);
	}

	QString MetaViewManager::ui_getJointDescription(QString jt){
		ContourCLj* joint = getJointObject(jt.toStdString());
		return QString::fromStdString(joint->joint_description);
	}

	QList<double> MetaViewManager::ui_getJointTangentMagnitude(QString jt){
		QList<double> tangentMagnitude;
		ContourCLj* joint = getJointObject(jt.toStdString());
		tangentMagnitude.append(0);
		tangentMagnitude.append(0);
		return tangentMagnitude;
	}

	void MetaViewManager::ui_setJointTangentMagnitude(QString jt, int position,  double tangent_value){
		ContourCLj* joint = getJointObject(jt.toStdString());

	}

	ContourCLbr* MetaViewManager::getBodyRegionObject(std::string name){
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

	ContourCLj* MetaViewManager::getJointObject(std::string name){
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

	QList<QString> MetaViewManager::ui_getCtrlPtLandmarks(QString name){
		//std::cout << "\n ui_getCtrlPtLandmarks called for "+name.toStdString();
		QList<QString> list;
		ContourCLbr* br = getBodyRegionObject(name.toStdString());
		//std:cout << "\n" << br->name <<" body region selected";
		for (unsigned int i = 0; i < br->cplandmarks.size(); i++)
			list.append(QString::fromStdString(br->cplandmarks.at(i)));
		return list;
	}

	void MetaViewManager::ui_addCtrlPtLandmark(QString bodyRegion, QString name, QString desc){
		//std::cout << "\n ui_addCtrlPtLandmark called for " + bodyRegion.toStdString();
		ContourCLbr* br = getBodyRegionObject(bodyRegion.toStdString());
		//std:cout << "\n" << br->name << " body region selected";
		br->cplandmarks.push_back(name.toStdString());
		br->cplandmarks_info.push_back(desc.toStdString());
	}

	void MetaViewManager::ui_removeCtrlPtLandmark(QString bodyRegion, QString name){
		//std::cout << "\n ui_removeCtrlPtLandmark called for " + bodyRegion.toStdString();
		ContourCLbr* br = getBodyRegionObject(bodyRegion.toStdString());
		string landmark = name.toStdString();
		string desc;
		//std:cout << "\n" << br->name << " body region selected";
		for (unsigned int i = 0; i < br->cplandmarks.size(); i++)
			if (br->cplandmarks.at(i) == landmark)
				desc = br->cplandmarks_info.at(i);
		br->cplandmarks.erase(std::remove(br->cplandmarks.begin(), br->cplandmarks.end(), name.toStdString()), br->cplandmarks.end());
		br->cplandmarks_info.erase(std::remove(br->cplandmarks_info.begin(), br->cplandmarks_info.end(), desc), br->cplandmarks_info.end());
	}

	void MetaViewManager::ui_moveUpCtrlLandmark(QString bodyRegion, QString name){
		//std::cout << "\n ui_moveUpCtrlLandmark called for " + bodyRegion.toStdString();
		string landmark = name.toStdString();
		ContourCLbr* br = getBodyRegionObject(bodyRegion.toStdString());
		std::vector<std::string> cplandmarks = br->cplandmarks;
		for (unsigned int i = 1; i < br->cplandmarks.size(); i++){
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

	void MetaViewManager::ui_moveDownCtrlLandmark(QString bodyRegion, QString name){
		//std::cout << "\n ui_moveDownCtrlLandmark called for " + bodyRegion.toStdString();
		string landmark = name.toStdString();
		ContourCLbr* br = getBodyRegionObject(bodyRegion.toStdString());
		std::vector<std::string> cplandmarks = br->cplandmarks;
		for (unsigned int i = 0; i < br->cplandmarks.size() - 1; i++){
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

	QString MetaViewManager::ui_getSkingm(QString name){
		ContourCLbr* br = getBodyRegionObject(name.toStdString());
		if (br->skingenericmetadata != "")
			return QString::fromStdString(br->skingenericmetadata);
		else
			return QString::fromStdString("");
	}
	void MetaViewManager::ui_setSkingm(QString brname, QString entity){
		ContourCLbr* br = getBodyRegionObject(brname.toStdString());
		br->skingenericmetadata = entity.toStdString();
	}


	QList<QString> MetaViewManager::ui_getCplLandmarksDesc(QString name){
		std::cout << "\nDescriptions for Cpl Landmark of " << name.toStdString();
		QList<QString> list;
		ContourCLbr* br = getBodyRegionObject(name.toStdString());
		for (unsigned int i = 0; i < br->cplandmarks_info.size(); i++){
			if (br->cplandmarks_info.at(i).size() != 0)
				list.append(QString::fromStdString(br->cplandmarks_info.at(i)));
			else
				list.append(QString::fromStdString(""));
		}
		return list;
	}

	QList<QString> MetaViewManager::ui_getSplineInfo(QString name){
		//std::cout << "\n\n ui_getSplineInfo called for " + name.toStdString();
		QList<QString> list;
		ContourCLj* joint = getJointObject(name.toStdString());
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

	void MetaViewManager::ui_addSplineInfo(QString jt, QString name){
		//std::cout << "\n\n ui_addSplineInfo called for " + jt.toStdString();
		QList<QString> list;
		ContourCLj* joint = getJointObject(jt.toStdString());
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

	void MetaViewManager::ui_removeSplineInfo(QString jt, QString name){
		//std::cout << "\n\n ui_removeSplLandmark called for " + jt.toStdString();
		QList<QString> list;
		ContourCLj* joint = getJointObject(jt.toStdString());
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

	void MetaViewManager::ui_moveUpSplineLandmark(QString jt, QString name){
		string landmark = name.toStdString();
		string temp;
		ContourCLj* joint = getJointObject(jt.toStdString());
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

	void MetaViewManager::ui_moveDownSplineLandmark(QString jt, QString name){
		string landmark = name.toStdString();
		string temp;
		ContourCLj* joint = getJointObject(jt.toStdString());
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

	QList<QString> MetaViewManager::ui_getSplineDesc(QString jt){

		QList<QString> list;
		ContourCLj* joint = getJointObject(jt.toStdString());
		//std::cout << "\n ui_getSplineDesc called for " << jt.toStdString() << "\t size : " << joint->spline_vec_info.size() << "\t";
		for (unsigned int i = 0; i < joint->spline_vec_info.size(); i++)
			if (joint->spline_vec_info.at(i).size() != 0)
				list.append(QString::fromStdString(joint->spline_vec_info.at(i)));
			else
				list.append(QString::fromStdString(""));
		return list;
	}

	QList<QString> MetaViewManager::ui_getFlexionAxesLandmarks(QString name){
		std::cout << "\n\n ui_getFlexionAxesLandmarks called for " + name.toStdString() << "\n Flex  axes landmarks : ";
		QList<QString> list;
		ContourCLj* joint = getJointObject(name.toStdString());
		for (unsigned int i = 0; i < joint->flexionaxeslandmarks.size(); i++){
			list.append(QString::fromStdString(joint->flexionaxeslandmarks.at(i)));
			std::cout << "\t" << joint->flexionaxeslandmarks.at(i);
		}
		return list;
	}

	void MetaViewManager::ui_addFlexionAxesLandmark(QString name, QString newValue){
		std::cout << "\n\n ui_addFlexionAxesLandmark called for " + name.toStdString();
		ContourCLj* joint = getJointObject(name.toStdString());
		joint->flexionaxeslandmarks.push_back(newValue.toStdString());
		joint->flexionaxeslandmarks_info.push_back("");
	}

	void MetaViewManager::ui_removeFlexionAxesLandmarks(QString j, QString name){
		std::cout << "\n\n ui_removeFlexionAxesLandmarks called for " + name.toStdString();
		ContourCLj* joint = getJointObject(j.toStdString());
		for (unsigned int i = 0; i < joint->flexionaxeslandmarks.size(); i++){
			if (joint->flexionaxeslandmarks.at(i) == name.toStdString())
				joint->flexionaxeslandmarks_info.erase(joint->flexionaxeslandmarks_info.begin() + i);
		}
		joint->flexionaxeslandmarks.erase(std::remove(joint->flexionaxeslandmarks.begin(), joint->flexionaxeslandmarks.end(), name.toStdString()), joint->flexionaxeslandmarks.end());
	}

	QList<QString> MetaViewManager::ui_getFlexionAxesLandmarksDesc(QString jt){
		QList<QString> list;
		ContourCLj* joint = getJointObject(jt.toStdString());
		for (unsigned int i = 0; i < joint->flexionaxeslandmarks_info.size(); i++)
			if (joint->flexionaxeslandmarks_info.at(i).size() != 0)
				list.append(QString::fromStdString(joint->flexionaxeslandmarks_info.at(i)));
			else
				list.append(QString::fromStdString(""));
		return list;
	}

	QList<QString> MetaViewManager::ui_getTwistAxesLandmarks(QString name){
		std::cout << "\n\n ui_getFlexionAxesLandmarks called for " + name.toStdString() << "\n Flex  axes landmarks : ";
		QList<QString> list;
		ContourCLj* joint = getJointObject(name.toStdString());
		for (unsigned int i = 0; i < joint->twistaxeslandmarks.size(); i++){
			list.append(QString::fromStdString(joint->twistaxeslandmarks.at(i)));
			std::cout << "\t" << joint->twistaxeslandmarks.at(i);
		}
		return list;
	}

	void MetaViewManager::ui_addTwistAxesLandmark(QString name, QString newValue){
		std::cout << "\n\n ui_addFlexionAxesLandmark called for " + name.toStdString();
		ContourCLj* joint = getJointObject(name.toStdString());
		joint->twistaxeslandmarks.push_back(newValue.toStdString());
		joint->twistaxeslandmarks_info.push_back("");
	}

	void MetaViewManager::ui_removeTwistAxesLandmarks(QString j, QString name){
		std::cout << "\n\n ui_removeFlexionAxesLandmarks called for " + name.toStdString();
		ContourCLj* joint = getJointObject(j.toStdString());
		for (unsigned int i = 0; i < joint->twistaxeslandmarks.size(); i++){
			if (joint->twistaxeslandmarks.at(i) == name.toStdString())
				joint->twistaxeslandmarks_info.erase(joint->twistaxeslandmarks_info.begin() + i);
		}
		joint->twistaxeslandmarks.erase(std::remove(joint->twistaxeslandmarks.begin(), joint->twistaxeslandmarks.end(), name.toStdString()), joint->twistaxeslandmarks.end());
	}

	QList<QString> MetaViewManager::ui_getTwistAxesLandmarksDesc(QString jt){
		QList<QString> list;
		ContourCLj* joint = getJointObject(jt.toStdString());
		for (unsigned int i = 0; i < joint->twistaxeslandmarks_info.size(); i++)
			if (joint->twistaxeslandmarks_info.at(i).size() != 0)
				list.append(QString::fromStdString(joint->twistaxeslandmarks_info.at(i)));
			else
				list.append(QString::fromStdString(""));
		return list;
	}

	QList<QString> MetaViewManager::ui_getJointCircumference(QString name){
		//std::cout << "\n\n ui_getSplLandmarks called for " + name.toStdString();
		QList<QString> list;
		ContourCLj* joint = getJointObject(name.toStdString());
		for (unsigned int i = 0; i < joint->joint_circum_vec.size(); i++)
			list.append(QString::fromStdString(joint->joint_circum_vec.at(i)));
		return list;
	}

	void MetaViewManager::ui_addJointCircumference(QString name, QString newValue){
		ContourCLj* joint = getJointObject(name.toStdString());
		joint->joint_circum_vec.push_back(newValue.toStdString());
		joint->joint_circum_vec_info.push_back("");
	}

	void MetaViewManager::ui_removeJointCircumference(QString j, QString name){
		ContourCLj* joint = getJointObject(j.toStdString());
		for (unsigned int i = 0; i < joint->joint_circum_vec.size(); i++){
			if (joint->joint_circum_vec.at(i) == name.toStdString())
				joint->joint_circum_vec_info.at(i) = "";
		}
		joint->joint_circum_vec.erase(std::remove(joint->joint_circum_vec.begin(), joint->joint_circum_vec.end(), name.toStdString()), joint->joint_circum_vec.end());
	}

	QList<QString> MetaViewManager::ui_getBRCircumference(QString name){
		//std::cout << "\n ui_getBRCircumference called for " + name.toStdString();
		ContourCLbr* br = getBodyRegionObject(name.toStdString());
		QList<QString> list;
		//std:cout << "\n" << br->name << " body region selected";
		for (unsigned int i = 0; i < br->circumfvec.size(); i++)
			list.append(QString::fromStdString(br->circumfvec.at(i)));
		return list;
	}

	void MetaViewManager::ui_addBRCircumference(QString br, QString newValue){
		//std::cout << "\n ui_setBRCircumference called for " + br.toStdString();
		ContourCLbr* b = getBodyRegionObject(br.toStdString());
		//std:cout << "\n" << b->name << " body region selected\n";
		b->circumfvec.push_back(newValue.toStdString());
	}

	void MetaViewManager::ui_removeBRCircumference(QString bodyRegion, QString name){
		//std::cout << "\n ui_removeCtrlPtLandmark called for " + bodyRegion.toStdString();
		ContourCLbr* br = getBodyRegionObject(bodyRegion.toStdString());
		for (unsigned int i = 0; i < br->circumfvec_info.size(); i++){
			if (br->circumfvec.at(i) == name.toStdString())
				br->circumfvec_info.at(i) = "";
		}
		br->circumfvec.erase(std::remove(br->circumfvec.begin(), br->circumfvec.end(), name.toStdString()), br->circumfvec.end());
	}

	QList<QString> MetaViewManager::ui_getBRCircumDesc(QString name){
		QList<QString> list;
		ContourCLbr* br = getBodyRegionObject(name.toStdString());
		for (unsigned int i = 0; i < br->circumfvec_info.size(); i++)
			list.append(QString::fromStdString(br->circumfvec_info.at(i)));
		return list;
	}

	QList<QString> MetaViewManager::ui_getJointCircumDesc(QString jt){
		QList<QString> list;
		ContourCLj* joint = getJointObject(jt.toStdString());
		//for (unsigned int i = 0; i<joint->cir)
		return list;
	}

	void MetaViewManager::ui_highlightCLElement(QString name, QString type){
		if (type.toStdString() == "landmark"){

		}
		if (type.toStdString() == "entity"){

		}
	}

	/// <summary>
	/// Get the type of the landmark 
	/// </summary>
	/// <returns>QSting of the Landmark Type</returns>
	QString MetaViewManager::getTypeOfLandmark(QString name){
		std::string landmark = name.toStdString();
		if (!Context::instance().project().model().empty()) {
			FEModel& m_fem = Context::instance().project().model().fem();
			Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
			for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) {
				if (it->second.name() == landmark)
					switch (it->second.type()){
						case Landmark::Type::POINT:{
							return(QString::fromStdString("POINT"));
							break;
						}
						case Landmark::Type::BARYCENTER:{
							return(QString::fromStdString("BARYCENTER"));
							break;
						}
						case Landmark::Type::IITD_WORKAROUND_GOUPNODE:{
							return(QString::fromStdString("IITD_WORKAROUND_GOUPNODE"));
							break;
                        }
                        default:
                        case Landmark::Type::SPHERE:{
                            return(QString::fromStdString("SPHERE"));
                            break;
                        }
					}
			}
		}
        return "";
	}

	std::vector<std::string> MetaViewManager::getLandmarkActorNames(std::string name){
		std::vector<std::string> landmarks;
		auto m_actors = Context::instance().display().GetDisplayActors();
		for (auto it = m_actors->begin(); it != m_actors->end(); ++it)
		{
			if (it->first.find("L#") != std::string::npos) {
				auto vstr = explode(it->first, '#');
				if (vstr.at(1) == name){
					landmarks.push_back(it->first);
				}
			}
		}
		return landmarks;
	}

	void MetaViewManager::displayOriginAxis(bool visible){
		if (visible){
			double nodeorigin[3] = { 1, 0, 0 };
			double nodefirstdir[3] = { 0, 1, 0 };
			double nodeseconddir[3] = { 0, 0, 1 };

			double v1[3] = { (nodefirstdir[0] - nodeorigin[0]), (nodefirstdir[1] - nodeorigin[1]), (nodefirstdir[2] - nodeorigin[2]) };
			double v2[3] = { 1, 0, 0 };
			double dot = vtkMath::Dot(v1, v2);
			double lenSq1 = v1[0] * v1[0] + v1[1] * v1[1] + v1[2] * v1[2];
			double lenSq2 = v2[0] * v2[0] + v2[1] * v2[1] + v2[2] * v2[2];
			double angleX = vtkMath::DegreesFromRadians(acos(dot / sqrt(lenSq1 * lenSq2)));

			double vy1[3] = { (nodeseconddir[0] - nodeorigin[0]), (nodeseconddir[1] - nodeorigin[1]), (nodeseconddir[2] - nodeorigin[2]) };
			double vy2[3] = { 0, 1, 0 };
			double doty = vtkMath::Dot(vy1, vy2);
			double ylenSq1 = vy1[0] * vy1[0] + vy1[1] * vy1[1] + vy1[2] * vy1[2];
			double ylenSq2 = vy2[0] * vy2[0] + vy2[1] * vy2[1] + vy2[2] * vy2[2];
			double angleY = vtkMath::DegreesFromRadians(acos(doty / sqrt(ylenSq1 * ylenSq2)));

			double thirddir[3];
			vtkMath::Cross(vy1, vy2, thirddir);

			double vz1[3] = { (thirddir[0] - 0), (thirddir[1] - 0), (thirddir[2] - 0) };
			double vz2[3] = { 0, 0, 1 };
			double dotz = vtkMath::Dot(vz1, vz2);
			double zlenSq1 = vz1[0] * vz1[0] + vz1[1] * vz1[1] + vz1[2] * vz1[2];
			double zlenSq2 = vz2[0] * vz2[0] + vz2[1] * vz2[1] + vz2[2] * vz2[2];
			double angleZ = vtkMath::DegreesFromRadians(acos(dotz / sqrt(zlenSq1 * zlenSq2)));

			vtkSmartPointer<vtkAxesActor> axes = vtkSmartPointer<vtkAxesActor>::New();

			// axis label		
			axes->SetXAxisLabelText("");
			axes->SetYAxisLabelText("");
			axes->SetZAxisLabelText("");

			double v[3] = { 100.0, 100.0, 100.0 };
			axes->SetTotalLength(v);

			Context::instance().display().AddAxesActor(axes, "Origin_Axis", false);
		}
		else{
			Context::instance().display().RemoveActor("Origin_Axis");
		}
		Context::instance().display().Refresh(false);
	}

}

