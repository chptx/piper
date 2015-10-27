#include <qquickwindow.h>
#include <qquickitem.h>
#include "iitd.h"
#include "ModelDisplayGLWidget.h"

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
		 modelDisplayGLWidget->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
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
	/*
	void iitd::read_contour(){
		modelDisplayGLWidget->read_contour_file();
	}
	*/
	
	void iitd::setFrameActivated(int const & item,QVariant const & state){
		unsigned int frame_id;
		bool frame_state;
		std::cout <<"At line : "<< __LINE__ << "And func : " << __FUNCTION__ << "\r\n";
        modelDisplayGLWidget->frame_state_updated = true;
	    if (!Context::instance().model().empty()) {
				frame_id = item;
				frame_state = state.toBool();
				modelDisplayGLWidget->PushSelectedCoordFrame(frame_id,frame_state);
				//Forcibly call paintGL
				modelDisplayGLWidget->update();
	        }
	}

	void iitd::displayContour(){
		modelDisplayGLWidget->readContourFile();
		//modelDisplayGLWidget->read_contour_file();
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
		modelDisplayGLWidget->sectionView(clipAxis,clipSide);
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
		modelDisplayGLWidget->sliceView(sliceAxis, sliceDistance);
		modelDisplayGLWidget->update();
		Context::log() << INFO << "Slicing via " << sliceAxis << lendl;
	}

//SLICE VIEW ================================================================================================

	void iitd::updateContours(){
		modelDisplayGLWidget->updateContours();
		modelDisplayGLWidget->update();
	}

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

	void iitd::entityModelDisplay(){
		modelDisplayGLWidget->entityModelDisplay();
		modelDisplayGLWidget->update();
	}

	void iitd::selectiveEntityDisplay(int item){
		//std::string entity_name = item;
		std::cout << item << "\n";
		//modelDisplayGLWidget->entityModelDisplay(entity_name);
		//modelDisplayGLWidget->update();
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
}

}
