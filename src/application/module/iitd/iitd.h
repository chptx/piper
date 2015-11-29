#ifndef _IITD_H_
#define _IITD_H_

#include <QQuickItem>
#include "common/Context.h"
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
	QUrl m_contourFile; ///< current contour file

public:
	iitd();
	~iitd();
	//-----
	Q_INVOKABLE void setElementTypeActivated(const QString& elemType, const QString& state);
	piper::hbm::Metadata* m_meta;
	

	int clipAxis = 1, clipSide = 0;
	int sliceAxis = 1; double sliceDistance = 3;
	Q_INVOKABLE void setClipAxis(int axis);
	Q_INVOKABLE void setClipSide(int side);
	Q_INVOKABLE void clipPlane();

	Q_INVOKABLE void setSliceAxis(int axis);
	Q_INVOKABLE void setSliceDistance(int distance);
	Q_INVOKABLE void slicePlane();

	Q_INVOKABLE void updateLine(int thick , int length);
	Q_INVOKABLE void updateContourLine(int thick);

	Q_INVOKABLE void entityModelDisplay();
	Q_INVOKABLE void selectiveEntityDisplay(int const & item, QVariant const & state);
	Q_INVOKABLE void  ToggleEntityDisplay();
	Q_INVOKABLE void  ShowAllEntityDisplay();
	Q_INVOKABLE void  ClearAllEntityDisplay();
	Q_INVOKABLE void setEntityDisplayActivated(QVariant const & state);
	Q_INVOKABLE void setFrameActivated(int const & item,QVariant const & state);

	Q_INVOKABLE void readContours2();
	Q_INVOKABLE void contourDisplay(int body_region);
	int bodyRegionNumb, prevBodyRegionNumb, contourNumb;
	Q_INVOKABLE void singleContourDisplay(int contour_no);
	Q_INVOKABLE void singleContourPointDisplay(int bodyRegion, int contourNo, int pointNo);
	Q_INVOKABLE void removeContourPoint();
	Q_INVOKABLE void addContourPoint();

	Q_INVOKABLE void repositioning();

	Q_INVOKABLE void writeXML();
	Q_INVOKABLE void readXML();

	Q_INVOKABLE void projectPoints();
	Q_INVOKABLE void makeContour();
	Q_INVOKABLE void setBodyRegion(int bodyRegion);

	Q_INVOKABLE void sectionBetween();
	Q_INVOKABLE void sliceBetween();

	Q_INVOKABLE void setTool(int tool_id);

	Q_INVOKABLE void makeFrames(int n);
	Q_INVOKABLE void makeFrameContour(int n, int fn);

	Q_INVOKABLE void setModifiedState(int n);


	Q_INVOKABLE void setReposFunc(int n);
	Q_INVOKABLE void setReposType(int n);
	Q_INVOKABLE void setReposSide(int n);
	Q_INVOKABLE void setReposAngle(double n);

	void openContour(std::string const& modelFile);

public slots:

	void sync();
	void paint();
	void cleanup();
	void openContour(const QUrl& modelFile) { openContour(modelFile.toLocalFile().toStdString()); }

private slots:

	void handleWindowChanged(QQuickWindow*);
	
};

}
}

#endif
