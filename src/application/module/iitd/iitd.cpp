#include <qquickwindow.h>
#include <qquickitem.h>
#include <qapplication.h>
#include "iitd.h"
#include "ModelDisplayGLWidget.h"
#include <tinyxml/tinyxml2.h>
#include "common/message.h"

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
		modelDisplayGLWidget->readContourFile(contourFile);
		modelDisplayGLWidget->update();
	}

	void iitd::saveContour(std::string const& contourFile){
		m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));
		Context::log() << START << "Saving contour: " << m_contourFile.path() << lendl;
		modelDisplayGLWidget->writeXML(contourFile);
	}

	void iitd::setModifiedState(int n){
		if (n == 1){
			modelDisplayGLWidget->MODIFIED_STATE = true;
		}
		else{
			modelDisplayGLWidget->MODIFIED_STATE = false;
		}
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

	void iitd::setSliceDistance(int distance){
		sliceDistance = distance;
		Context::log() << INFO << sliceDistance << lendl;
	}

	void iitd::slicePlane(){
		switch (clipAxis){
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
		Context::log() << INFO << "Slicing via " << clipAxis << lendl;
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

	void iitd::applyState(){
		modelDisplayGLWidget->applyState();
	}

	//NEW CONTOUR ================================================================================================

	void iitd::makeContour(){
		modelDisplayGLWidget->pointGenerator(clipAxis);
		modelDisplayGLWidget->update();
	}

	void iitd::setBodyRegion(int bodyRegion){
		modelDisplayGLWidget->bodyRegionActive = bodyRegion;
		Context::log() << INFO << "Set Body region " << modelDisplayGLWidget->bodyRegionActive << lendl;
	}
	//NEW CONTOUR ================================================================================================

	void iitd::setTool(int tool_id){
		modelDisplayGLWidget->ACTIVE_TOOL = tool_id;
		switch (tool_id){
			case 0:
				std::cout << "Activating NONE Tool \n";
				QApplication::setOverrideCursor(QCursor(Qt::ArrowCursor));
				break;
			case 1:
				std::cout << "Activating PLOT POINT Tool \n";
				QApplication::setOverrideCursor(QCursor(Qt::CrossCursor));
				break;
			case 2:
				std::cout << "Activating PLOT LINE Tool \n";
				QApplication::setOverrideCursor(QCursor(Qt::CrossCursor));
				break;
			case 3:
				std::cout << "Activating PLOT PLANE Tool \n";
				QApplication::setOverrideCursor(QCursor(Qt::CrossCursor));
				break;
			case 4:
				std::cout << "Activating EDIT CONTOUR MODE \n";
				QApplication::setOverrideCursor(QCursor(Qt::CrossCursor));
				modelDisplayGLWidget->vpoint.clear();
				modelDisplayGLWidget->cpoint.clear();
				modelDisplayGLWidget->contourDisplay(bodyRegionNumb, contourNumb);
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
	void iitd::setReposMap(bool mapping){
		modelDisplayGLWidget->MAPPING_REPOSITIONING = mapping;
	}
	void iitd::setPersMap(bool mapping){
		modelDisplayGLWidget->MAPPING_PERSONALIZATION = mapping;
	}
	void iitd::personalize(double a1, double a2, double a3, double a4, double a5, double a6, 
		double a7, double a8, double a9, double a10, double a11, double a12, 
		double a13, double a14, double a15, double a16, double a17, double a18,

		double b1, double b2, double b3, double b4, double b5, double b6,
		double b7, double b8, double b9, double b10, double b11, double b12,
		double b13, double b14, double b15, double b16, double b17)
	{

		std::vector<double> vals;

		vals.push_back(a1); vals.push_back(a2); vals.push_back(a3); vals.push_back(a4); vals.push_back(a5); vals.push_back(a6);
		vals.push_back(a7); vals.push_back(a8); vals.push_back(a9); vals.push_back(a10); vals.push_back(a11); vals.push_back(a12);
		vals.push_back(a13); vals.push_back(a14); vals.push_back(a15); vals.push_back(a16); vals.push_back(a17); vals.push_back(a18);

		vals.push_back(b1); vals.push_back(b2); vals.push_back(b3); vals.push_back(b4); vals.push_back(b5); vals.push_back(b6);
		vals.push_back(b7); vals.push_back(b8); vals.push_back(b9); vals.push_back(b10); vals.push_back(b11); vals.push_back(b12);
		vals.push_back(b13); vals.push_back(b14); vals.push_back(b15); vals.push_back(b16); vals.push_back(b17);

		modelDisplayGLWidget->personalize(vals);
		modelDisplayGLWidget->update();

	}

	void iitd::addLandmark(const QString& name){
		modelDisplayGLWidget->addLandmark(name);
	}

}

}
