#include "MetaDisplay.h"
#include "common/Context.h"
#include <QQmlContext>
#include <iostream>

#include "lib/hbm/VtkSelectionTools.h"

#include <vtkPlane.h>
#include <vtkCutter.h>
#include <vtkCubeSource.h>
#include <vtkProperty.h>

#include <vtkBox.h>
#include <vtkClipPolyData.h>

#include <vtkGeometryFilter.h>
#include <vtkRendererCollection.h>

namespace piper {

	QQmlApplicationEngine* MetaDisplay::qmlEngine = nullptr;

	MetaDisplay::MetaDisplay(){}

	MetaDisplay::MetaDisplay(std::string displayNameInQML)
	{
		this->RegisterToQmlContextAs(displayNameInQML);
	}

	MetaDisplay::~MetaDisplay()
	{
	}

	void MetaDisplay::RegisterToQmlContextAs(std::string name)
	{
		qmlEngine->rootContext()->setContextProperty(name.c_str(), this);
	}

	void MetaDisplay::test()
	{
		std::cout << "Meta Display Test Funtion \n";
	}

	void MetaDisplay::initialize(VtkDisplay *display){
        this->display = display;
	}

#pragma region Tables

	/// <summary>
	/// Fill Entites QML List
	/// </summary>
	/// <returns>QList of QStings containing Entity Names</returns>
	QList<QString> MetaDisplay::getEntityList(){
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
	QList<QString> MetaDisplay::getLandmarkList(){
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
	QList<int> MetaDisplay::getFrameList(){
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
	QList<int> MetaDisplay::getContourList(int bodyRegionNo, int contourNo){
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
			for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(contourNo)->contour_points.begin(); itt != bodyRegion.at(contourNo)->contour_points.end(); ++itt){
				int contNo = i;
				dataList.append(contNo);
				i++;
			}
		}
		return dataList;
	}

	/// <summary>
	/// Fill GenericMetadata QML List
	/// </summary>
	/// <returns>QList of QStings containing GenericMetadatas Names</returns>
	QList<QString> MetaDisplay::getGenericMetadataList(){
		QList<QString> dataList;
		if (!Context::instance().project().model().empty()) {
			hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
			piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
			Metadata::GenericMetadataCont const& genericMetadatas = Context::instance().project().model().metadata().genericmetadatas();
			for (Metadata::GenericMetadataCont::const_iterator it = genericMetadatas.begin(); it != genericMetadatas.end(); ++it) {
				dataList.append(QString::fromStdString(it->second.name()));
			}
		}
		return dataList;
	}

#pragma endregion

#pragma region DisplayUICalls

	/// <summary>
	/// Show/hide Specific Entity
	/// </summary>
	/// <param name="visible">Integer value indicating the visibility of Entity, 0: Hide, 1: Show</param>
	/// <param name="name">QSting value indicating the name of Entity</param>
	void MetaDisplay::entityDisplay(int visible, QString name){
        display->SetActorVisible(name.toStdString(), visible);
        display->GetRenderWindow()->Render();
	}

    /// <summary>
    /// Show/hide Specific Landmark
    /// </summary>
    /// <param name="visible">Integer value indicating the visibility of Landmark, 0: Hide, 1: Show</param>
    /// <param name="name">QSting value indicating the name of Landmark</param>
    /// <param name="visualizeAsPoints">If set to <c>true</c>, landmarks will be visualized as sets of points that define the landmark.
    /// If set to <c>false</c>, they will be visualized as a single sphere around the point defined by Landmark::position().</param>
    /// TODO Calculate centroid and plot landmarks
    void MetaDisplay::landmarkDisplay(int visible, QString name, bool visualizeAsPoints){
        if (!Context::instance().project().model().empty()) {
            hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
            piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();
            piper::hbm::Metadata& m_meta = m_humanBodyModel.metadata();
            Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
            display->SetActorVisible("full_mesh_landmark_points", visualizeAsPoints);
            display->SetActorVisible("full_mesh_landmark_positions", !visualizeAsPoints);
            for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) 
            {
                if (m_meta.hasLandmark(it->second.name()) && (name == "all" || it->second.name() == name.toStdString())) // only do it for the specified name, or if all are specified
                {
                    if (visualizeAsPoints)
                    {
                        if (visible)
                            display->showFullMeshLandmarkPoints(it->second.name());
                        else
                            display->hideFullMeshLandmarkPoints(it->second.name());
                    }
                    else
                    {
                        if (visible)
                            display->showFullMeshLandmarkPositions(it->second.name());
                        else
                            display->hideFullMeshLandmarkPositions(it->second.name());
                    }
                    display->GetRenderWindow()->Render();
                    if (name != "all")
                        return;
                /*    if (display->GetDisplayActors()->find(it->second.name()) != display->GetDisplayActors()->end())
                    {
                        display->SetActorVisible(it->second.name(), visible);
                        if (name != "all")
                        {
                            display->GetRenderWindow()->Render();
                            return; // return so that we do not do an uneccessary refresh
                        }
                    }
                    else // if it does not exist, create it
                    {
                        vtkSmartPointer<vtkPolyData> LMpolydata = vtkSmartPointer<vtkPolyData>::New(); // polydata to represent the landmark
                        vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New(); // all points the landmark is made of
                        points->Initialize();
                        VId idgroupe = m_meta.landmark(it->second.name()).get_groupNode();
                        for (auto iter = idgroupe.begin(); iter != idgroupe.end(); ++iter){
                            for (auto itt = m_fem.get<GroupNode>(*iter)->get().begin(); itt != m_fem.get<GroupNode>(*iter)->get().end(); ++itt){
                                Node* x = m_fem.get<Node>(*itt);
                                points->InsertNextPoint(x->getCoordX(), x->getCoordY(), x->getCoordZ());
                            }
                        }
                        LMpolydata->SetPoints(points);
                        // add the landmark to the display, an actor will be created for it
                        display->AddVtkPointSet(LMpolydata, it->second.name(), DISPLAY_MODE::LANDMARKS, false, false); // non-pickable - the dummy set with no faces cant be picked on anyway
                        display->HighlightPoints(it->second.name(), false); // turn on points highlighting - will create a glyph (a sphere, using draw.point) for each point of the landmark
                        std::stringstream nameOfhighlighters;
                        nameOfhighlighters << it->second.name() << "_pointHighlights_";
                        // change the display mode of the highlighters to landmark - by default it is SELECTION_HIGHLIGHTERS in current implementation
                        (*(display->GetDisplayActors()))[nameOfhighlighters.str()]->SetDisplayMode((unsigned int)(DISPLAY_MODE::LANDMARKS));

                        if (name != "all")
                            break;
                    }*/
                }
            }
        }
	}

	/// <summary>
	/// Show/hide Specific Frame
	/// </summary>
	/// <param name="visible">Integer value indicating the visibility of Frame, 0: Hide, 1: Show</param>
	/// <param name="name">QSting value indicating the name of Frame</param>
	void MetaDisplay::frameDisplay(int visible, int frameNo){
        std::stringstream name;
        name << "frame_" << frameNo;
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
						// Show Frame if already created
                        if (display->HasFrame(name.str())) {
                            display->SetFrameVisible(name.str(), true);
                            display->GetRenderWindow()->Render();
						}
						else{
							// Create Frame if it does not exist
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

                            display->AddAxesActor(draw.frame(nodeorigin, nodefirstdir, nodeseconddir), name.str());
                            display->Refresh();
						}
					}
					else if (visible == 0){ // no need to check if it exists or not - if it doesnt, nothing will happen
                        display->SetFrameVisible(name.str(), false);
                        display->GetRenderWindow()->Render();
					}
				}
			}
		}
	}

	/// <summary>
	/// Show/hide Specific GenericMetadata
	/// </summary>
	/// <param name="visible">Integer value indicating the visibility of GenericMetadata, 0: Hide, 1: Show</param>
	/// <param name="name">QSting value indicating the name of GenericMetadata</param>
	void MetaDisplay::genericMetadataDisplay(int visible, QString name){
		display->SetActorVisible(name.toStdString(), visible);
		display->GetRenderWindow()->Render();
	}

	/// <summary>
	/// Show/hide a specific Contour Body Region
	/// </summary>
	void MetaDisplay::contourBodyRegionDisplay(int visible, int body_region){
		int i = 0;
		for (auto itt = contourBRSet.at(body_region).begin(); itt != contourBRSet.at(body_region).end(); ++itt)
		{
			if (visible == 1){
				vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->VisibilityOn();
			}
			else{
				vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->VisibilityOff();
			}
			i++;
		}
		display->GetRenderWindow()->Render();
	}

	/// <summary>
	/// Show/hide a specific Contour 
	/// </summary>
	void MetaDisplay::contourDisplay(int visible, int body_region, int contour_no){
		int i = 0;
		for (auto itt = contourBRSet.at(body_region).begin(); itt != contourBRSet.at(body_region).end(); ++itt)
		{
			if (i == contour_no){
				if (visible == 1){
					vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->VisibilityOn();
				}
				else{
					vtkActor::SafeDownCast(contourBRSet.at(body_region).at(i))->VisibilityOff();
				}
			}
			i++;
		}
        display->GetRenderWindow()->Render();
	}

	/// <summary>
	/// Show/hide a specific Contour Point 
	/// </summary>
	void MetaDisplay::contourPointDisplay(int visible, int body_region, int contour_no, int point_no){
        Metadata& m_meta = Context::instance().project().model().metadata();
        std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
        // create a unique name of the contour point
        std::stringstream name;
        name << "contour_point_" << bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordX() << "_" <<
            bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordY() << "_" <<
            bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordZ();

		if (visible == 0){
			display->RemoveActor(name.str()); // remove it from the display if visibility == 0 - don't we want to just set it invisible using SetActorVisible(false)?
		}
		else{
            // create a point actor for it
			cout << bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordX();
			auto actor = draw.point(bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordX(),
                bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordY(),
                bodyRegion.at(contour_no)->contour_points.at(point_no)->getCoordZ());
			actor->GetProperty()->SetColor(1.0, 0.0, 0.0);
            display->AddActor(actor, name.str(), DISPLAY_MODE::POINTS);
		}
        display->Refresh();
	}

#pragma endregion

	/// <summary>
	/// Open Contour from an external .txt/.xml file and create respective actors
	/// </summary>
	/// <param name="visible">Integer value indicating the visibility of Entity, 0: Hide, 1: Show</param>
	/// <param name="name">QSting value indicating the name of Entity</param>
	void MetaDisplay::openContour(std::string const& contourFile){
		QUrl m_contourFile; ///< current contour file
		//Context::log() << START << "Open contour: " << m_contourFile.path() << lendl;
		m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));
		Metadata& m_meta = Context::instance().project().model().metadata();

		m_meta.m_hbm_contours = main_repo.readContour(contourFile, &m_meta.cont_det.contour_map, &vec_spline_new);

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
                        std::stringstream name;
                        name << "contour_BR_" << body_region << "_contourNo_" << i; // I don't know if this name is actually unique, please check /TJ
						auto actor = draw.polyLine(points);
                        display->AddActor(actor, name.str(), DISPLAY_MODE::ENTITIES); // maybe some other display mode?
						contourSet.push_back(actor);
					}
					else{
						//Context::log() << INFO << "Empty Contour Body Region No : " << i << endl;
					}
					i++;
				}
				contourBRSet.push_back(contourSet);
			}
            display->Refresh();
		}
	}

	/// <summary>
	/// Switch case to access a specific Contour Body Region vector from a given integer
	/// </summary>
	std::vector<piper::hbm::Contour*> MetaDisplay::getBodyRegion(piper::hbm::Metadata& m_meta, int body_region){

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

	void MetaDisplay::setOpacity(float value){
        display->SetObjectOpacity("full_model", value);
	}

    void MetaDisplay::setDisplayModeActive(unsigned int displayMode, bool active)
    {
        if (active)
            display->ActivateDisplayMode(displayMode);
        else display->DeactivateDisplayMode(displayMode);
        display->Refresh();
    }
}

