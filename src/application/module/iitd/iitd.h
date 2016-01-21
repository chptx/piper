#ifndef _IITD_H_
#define _IITD_H_

#include <QQuickItem>
#include <qquickwindow.h>
#include <qquickitem.h>
#include <qapplication.h>
#include <tinyxml/tinyxml2.h>
#include "common/Context.h"
#include "common/message.h"
#include "ModelDisplayGLWidget.h"

namespace piper {
namespace iit {

class iitd : public QQuickItem
{
    Q_OBJECT

private:
	piper::hbm::HumanBodyModel* m_humanBodyModel;
	piper::hbm::FEModel* m_fem;
	piper::Context& context;
	QSize m_viewportSize;
	ModelDisplayGLWidget *modelDisplayGLWidget;

public:
	iitd();
	~iitd();
	//-----
	Q_INVOKABLE void setElementTypeActivated(const QString& elemType, const QString& state);
	piper::hbm::Metadata* m_meta;
	

	int clipAxis = 3, clipSide = 0;
	double sliceDistance = 3;
	Q_INVOKABLE void setClipAxis(int axis);
	Q_INVOKABLE void setClipSide(int side);
	Q_INVOKABLE void clipPlane();

	Q_INVOKABLE void setSliceDistance(int distance);
	Q_INVOKABLE void slicePlane();

	Q_INVOKABLE void updateLine(int thick);
	Q_INVOKABLE void updateContourLine(int thick);

	Q_INVOKABLE void entityModelDisplay();
	Q_INVOKABLE void selectiveEntityDisplay(int const & item, QVariant const & state);
	Q_INVOKABLE void  ToggleEntityDisplay();
	Q_INVOKABLE void  ShowAllEntityDisplay();
	Q_INVOKABLE void  ClearAllEntityDisplay();
	Q_INVOKABLE void setEntityDisplayActivated(QVariant const & state);
	Q_INVOKABLE void setFrameActivated(int const & item,QVariant const & state);

	Q_INVOKABLE void contourDisplay(int body_region);
	int bodyRegionNumb, prevBodyRegionNumb, contourNumb;
	Q_INVOKABLE void singleContourDisplay(int contour_no);
	Q_INVOKABLE void singleContourPointDisplay(int bodyRegion, int contourNo, int pointNo);
	Q_INVOKABLE void removeContourPoint();
	Q_INVOKABLE void addContourPoint();

	Q_INVOKABLE void repositioning();

	Q_INVOKABLE void makeContour();
	Q_INVOKABLE void setBodyRegion(int bodyRegion);

	Q_INVOKABLE void setTool(int tool_id);

	Q_INVOKABLE void makeFrames(int n);
	Q_INVOKABLE void makeFrameContour(int n, int fn);

	Q_INVOKABLE void setModifiedState(int n);

	Q_INVOKABLE void applyState();
	Q_INVOKABLE void setReposFunc(int n);
	Q_INVOKABLE void setReposType(int n);
	Q_INVOKABLE void setReposSide(int n);
	Q_INVOKABLE void setReposAngle(double n);

	Q_INVOKABLE void setReposMap(bool mapping);
	Q_INVOKABLE void setPersMap(bool mapping);

	Q_INVOKABLE void personalize(double a1,  double a2,  double a3,  double a4,  double a5,  double a6,  double
		a7,  double a8,  double a9,  double a10,  double a11,  double a12,  double
		a13,  double a14,  double a15,  double a16,  double a17,  double a18,  double

		b1,  double b2,  double b3,  double b4,  double b5,  double b6,  double
		b7,  double b8,  double b9,  double b10,  double b11,  double b12,  double
		b13,  double b14,  double b15,  double b16,  double b17);

	void openContour(std::string const& modelFile);
	void saveContour(std::string const& modelFile);

	Q_INVOKABLE void addLandmark(const QString& elemType);
	Q_INVOKABLE void addContour();
	Q_INVOKABLE QVariantMap setGebodVals();

public slots:

	void sync();
	void paint();
	void cleanup();
	void openContour(const QUrl& modelFile) { openContour(modelFile.toLocalFile().toStdString()); }
	void saveContour(const QUrl& modelFile) { saveContour(modelFile.toLocalFile().toStdString()); }

private slots:

	void handleWindowChanged(QQuickWindow*);
	
};

}
}

#endif
