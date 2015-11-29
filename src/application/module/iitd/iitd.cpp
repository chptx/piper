#include <qquickwindow.h>
#include <qquickitem.h>
#include "iitd.h"
#include "ModelDisplayGLWidget.h"
#include <tinyxml/tinyxml2.h>
#include "common/message.h"
#include "common/XMLValidationProcess.h"

namespace piper {
namespace iit {
	using namespace std;
	using namespace hbm;

	iitd::iitd() : m_humanBodyModel(0), m_fem(0), context(piper::Context::instance()), modelDisplayGLWidget(0)
	{
		connect( this, SIGNAL(windowChanged(QQuickWindow*)), this, SLOT(handleWindowChanged(QQuickWindow*)) );

		m_humanBodyModel = &context.model();
		m_fem = &(m_humanBodyModel->fem());

		 modelDisplayGLWidget = new ModelDisplayGLWidget;
		 modelDisplayGLWidget->setWindowFlags(Qt::WindowStaysOnTopHint);
		 modelDisplayGLWidget->move(130,280);
		 //modelDisplayGLWidget->adjustSize();
		 modelDisplayGLWidget->resize(1000, 565);
		 modelDisplayGLWidget->show();
		 clipAxis=0, clipSide=0;
	}

	iitd::~iitd()
	{
		delete modelDisplayGLWidget;
	}

	void iitd::sync()
	{
		connect( window(), SIGNAL(beforeRendering()), this, SLOT(paint()), Qt::DirectConnection );
		m_viewportSize = window()->size() * window()->devicePixelRatio();

	}

	void iitd::paint(){}

	void iitd::cleanup(){}

	void iitd::handleWindowChanged(QQuickWindow* win)
	{
		if (win)
		{
			connect( win, SIGNAL(beforeSynchronizing()), this, SLOT(sync()), Qt::DirectConnection);
			connect(win, SIGNAL(sceneGraphInvalidated()), this, SLOT(cleanup()), Qt::DirectConnection);
		}
	}

	void iitd::setElementTypeActivated(const QString& elemType, const QString& state){
        Context::log() << INFO << elemType << QStringLiteral(" :: ") << state << lendl;
		modelDisplayGLWidget->prepare_buffers(elemType , state);
		modelDisplayGLWidget->update();
	}
	
	void iitd::setFrameActivated(int const & item,QVariant const & state){
		unsigned int frame_id;
		bool frame_state;
        modelDisplayGLWidget->frame_state_updated = true;
	    if (!Context::instance().model().empty()) {
				frame_id = item;
				frame_state = state.toBool();
				modelDisplayGLWidget->PushSelectedCoordFrame(frame_id,frame_state);
				//Forcibly call paintGL
				modelDisplayGLWidget->update();
	        }
	}

	void iitd::selectiveEntityDisplay(int const & item, QVariant const & state){
		unsigned int entity_id;
		bool entity_state;
		if (!Context::instance().model().empty()) {
			entity_id = item;
			entity_state = state.toBool();
			std::cout << entity_id << entity_state << "\n";
			modelDisplayGLWidget->UpdateEntityDisplayBuffers(entity_id, entity_state);
		}
		modelDisplayGLWidget->update();
	}

	void iitd::ToggleEntityDisplay()
	{
		if (!Context::instance().model().empty()) {
	
			modelDisplayGLWidget->InvertEntityDisplayState();
		}
		modelDisplayGLWidget->update();
	}

	void iitd::ShowAllEntityDisplay()
	{
		if (!Context::instance().model().empty()) {

			modelDisplayGLWidget->ResetEntityDisplayState();
		}
		modelDisplayGLWidget->update();
	}


	void iitd::ClearAllEntityDisplay()
	{
		if (!Context::instance().model().empty()) {

			modelDisplayGLWidget->ClearEntityDisplayState();
		}
		modelDisplayGLWidget->update();
	}

	void iitd::openContour(std::string const& contourFile){
		m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));

		Context::log() << START << "Open contour: " << m_contourFile.path() << lendl;
		// validity check
		XMLValidationProcess xmllint(m_contourFile.toLocalFile());
		if (!xmllint.canBeStarted()) {
			Context::log() << WARNING << "Contour file validity cannot be started" << lendl;
		}
		else if (!xmllint.isValid()) {
			Context::log() << ERRORMSG << "Contour file is not valid" << lendl;
			Context::log() << xmllint.readAllStandardOutput() << lendl;
			return;
		}

		modelDisplayGLWidget->readContourFile(contourFile);
		modelDisplayGLWidget->update();
	}

	void iitd::readContours2(){
		modelDisplayGLWidget->readContourFile2();
		modelDisplayGLWidget->update();
	}

	void iitd::setModifiedState(int n){
		modelDisplayGLWidget->MODIFIED_STATE = n;
		modelDisplayGLWidget->update();
	}

//SECTION VIEW ==============================================================================================

	void iitd::setClipAxis(int axis){
		clipAxis = axis;
		Context::log() << INFO << clipAxis << lendl;
	}

	void iitd::setClipSide(int side){
		clipSide = side;
		Context::log() << INFO << clipSide << lendl;
	}

	void iitd::clipPlane(){
		if (clipAxis == NULL){
			clipAxis = 1;
		}
		if (clipSide == NULL){
			clipSide = 0;
		}

		switch (clipAxis){
		case 1:
			modelDisplayGLWidget->prepare_buffers(modelDisplayGLWidget->frame1, modelDisplayGLWidget->f0, clipSide);
			break;
		case 2:
			modelDisplayGLWidget->prepare_buffers(modelDisplayGLWidget->frame2, modelDisplayGLWidget->f0, clipSide);
			break;
		case 3:
			modelDisplayGLWidget->prepare_buffers(modelDisplayGLWidget->frame3, modelDisplayGLWidget->f0, clipSide);
			break;
		}

		modelDisplayGLWidget->update();
		Context::log() << INFO << "Clipping via " << clipAxis << lendl;
	}

//SECTION VIEW ==============================================================================================

//SLICE VIEW ================================================================================================

	void iitd::setSliceAxis(int axis){
		sliceAxis = axis;
		Context::log() << INFO << sliceAxis << lendl;
	}

	void iitd::setSliceDistance(int distance){
		sliceDistance = distance;
		Context::log() << INFO << sliceDistance << lendl;
	}

	void iitd::slicePlane(){
		switch (sliceAxis){
		case 1:
			modelDisplayGLWidget->prepare_buffers(modelDisplayGLWidget->frame1, sliceDistance, modelDisplayGLWidget->f0);
			break;
		case 2:
			modelDisplayGLWidget->prepare_buffers(modelDisplayGLWidget->frame2, sliceDistance, modelDisplayGLWidget->f0);
			break;
		case 3:
			modelDisplayGLWidget->prepare_buffers(modelDisplayGLWidget->frame3, sliceDistance, modelDisplayGLWidget->f0);
			break;
		}
		modelDisplayGLWidget->update();
		Context::log() << INFO << "Slicing via " << sliceAxis << lendl;
	}

//SLICE VIEW ================================================================================================

	void iitd::contourDisplay(int body_region){
		modelDisplayGLWidget->contourDisplay(body_region);
		bodyRegionNumb = body_region;
		prevBodyRegionNumb = 0;
		modelDisplayGLWidget->update();
	}

	void iitd::singleContourDisplay(int contour_no){
		contourNumb = contour_no;
		if (prevBodyRegionNumb == 0){
			modelDisplayGLWidget->vpoints.clear();
			prevBodyRegionNumb = bodyRegionNumb;
		}
		modelDisplayGLWidget->contourDisplay(bodyRegionNumb, contourNumb);
		modelDisplayGLWidget->update();
	}

	void iitd::removeContourPoint(){
		modelDisplayGLWidget->removeContourPoint();
	}

	void iitd::addContourPoint(){
		modelDisplayGLWidget->addContourPoint();
	}

	void iitd::singleContourPointDisplay(int bodyRegion, int contourNo, int pointNo){
		modelDisplayGLWidget->singleContourPointDisplay(bodyRegion, contourNo, pointNo);
	}

void iitd::setEntityDisplayActivated(QVariant const & state){

	bool entity_display_state;
    if (!Context::instance().model().empty()) {
			entity_display_state = state.toBool();
			modelDisplayGLWidget->EnableEntityDisplay(entity_display_state);
			
			//Forcibly call paintGL, this will render the HBM in entity display MODE
			modelDisplayGLWidget->update();
        }
}
	void iitd::entityModelDisplay(){
		modelDisplayGLWidget->entityModelDisplay();
		modelDisplayGLWidget->update();
	}


	void iitd::updateLine(int thick, int length){
		modelDisplayGLWidget->frameLineWidth = thick;
		modelDisplayGLWidget->frameLineLength = length;
		modelDisplayGLWidget->update();
	}

	void iitd::updateContourLine(int thick){
		modelDisplayGLWidget->contourLineWidth = thick;
		modelDisplayGLWidget->update();
	}

	void iitd::repositioning(){
		modelDisplayGLWidget->repositioning();
		modelDisplayGLWidget->prepare_buffers();
		modelDisplayGLWidget->update();
	}

	void iitd::writeXML(){
		modelDisplayGLWidget->writeXML();
	}
	void iitd::readXML(){
		modelDisplayGLWidget->readXML();
	}
	//NEW CONTOUR ================================================================================================
	void iitd::projectPoints(){
		modelDisplayGLWidget->vproj_pts.clear();
		modelDisplayGLWidget->vproj_cpts.clear();
		modelDisplayGLWidget->update();
	}

	void iitd::makeContour(){
		modelDisplayGLWidget->pointGenerator(sliceAxis);
		modelDisplayGLWidget->update();
	}

	void iitd::setBodyRegion(int bodyRegion){
		modelDisplayGLWidget->bodyRegionActive = bodyRegion;
		Context::log() << INFO << "Set Body region " << modelDisplayGLWidget->bodyRegionActive << lendl;
	}

	void iitd::sectionBetween(){
		if (clipSide == NULL){
			clipSide = 0;
		}
		modelDisplayGLWidget->sectionBetween(modelDisplayGLWidget->draw_plane_pt1, modelDisplayGLWidget->draw_plane_pt1_far, modelDisplayGLWidget->draw_plane_pt2, modelDisplayGLWidget->draw_plane_pt2_far, clipSide);
		modelDisplayGLWidget->update();
	}

	void iitd::sliceBetween(){
		modelDisplayGLWidget->sliceBetween(modelDisplayGLWidget->draw_plane_pt1, modelDisplayGLWidget->draw_plane_pt1_far, modelDisplayGLWidget->draw_plane_pt2, modelDisplayGLWidget->draw_plane_pt2_far, sliceDistance);
		modelDisplayGLWidget->update();
	}
	//NEW CONTOUR ================================================================================================

	void iitd::setTool(int tool_id){
		modelDisplayGLWidget->ACTIVE_TOOL = tool_id;
		switch (tool_id){
			case 0:
				std::cout << "Activating NONE Tool \n";
				break;
			case 1:
				std::cout << "Activating PLOT POINT Tool \n";
				break;
			case 2:
				std::cout << "Activating PLOT LINE Tool \n";
				break;
			case 3:
				std::cout << "Activating PLOT PLANE Tool \n";
				break;
		}
	}

	void iitd::makeFrames(int n){
		modelDisplayGLWidget->makeFrames(n);
	}

	void iitd::makeFrameContour(int n, int fn){
		modelDisplayGLWidget->makeFrameContour(n, fn);
	}

	void iitd::setReposFunc(int n){
		modelDisplayGLWidget->reposFunc = n;
	}
	void iitd::setReposType(int n){
		modelDisplayGLWidget->reposType = n;
	}
	void iitd::setReposSide(int n){
		modelDisplayGLWidget->reposSide = n;
	}
	void iitd::setReposAngle(double n){
		modelDisplayGLWidget->reposAngle = n;
	}

}

}
