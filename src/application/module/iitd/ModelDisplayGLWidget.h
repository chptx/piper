#ifndef _MODELDISPLAYGLWIDGET_H_
#define _MODELDISPLAYGLWIDGET_H_

#include <qopenglwidget.h>
#include <qopenglfunctions.h>
#include <qopenglshaderprogram.h>
#include <QMouseEvent>
#include <QWheelEvent>
#include <qmatrix4x4.h>
#include <qvector3d.h>
#include "common/Context.h"
#include <Eigen/Dense>
#include"hbm/action.h"
#include"hbm/repositioning.h"


#define FEATURE_COORD_FRAMES
#define FEATURE_MOUSE_PICKING

namespace piper {
namespace iit {
	using namespace Eigen;
class ModelDisplayGLWidget : public QOpenGLWidget, public QOpenGLFunctions
{
public:

	ModelDisplayGLWidget();
	~ModelDisplayGLWidget();
	void cleanup();

	std::vector<float> vpoints;
	std::vector<float> cpoints;
	void read_contour_file();

#ifdef FEATURE_COORD_FRAMES
	float frameLineWidth = 3.0;
	float frameLineLength = 0.5;

	void RenderCoordFrames();
	void PushSelectedCoordFrame(unsigned int frame_id,bool frame_state);
#endif
	bool frame_state_updated;

	QOpenGLShaderProgram* m_program, *m_program_quadtri;
	GLuint m_colAttr;
	int flag;

//CONTOURS ==============================================================================================
	float contourLineWidth = 3.0;
	std::vector<piper::hbm::Contour*> bodyRegion;
	void readContourFile();
	void contourDisplay(int body_region, int contour_no = NULL);
	void renderContours();
	void updateContours();
	double contourPoints[9];
	void contourFrames(double contourPoints[9]);
//CONTOURS ==============================================================================================
	
	void entityModelDisplay(std::string entity_name = "ALL");
	
	std::vector<piper::hbm::Node*> vec_node;
	std::vector<piper::hbm::Node*> vec_node_new;
	std::vector<piper::hbm::Node*> vec_spline_new;
	std::map<int, piper::hbm::Plane*> contour_plane;
	std::map<int, piper::hbm::Plane*> contour_plane_new;
	std::map<int, piper::hbm::Contour*> contour_map;
	std::vector<piper::hbm::Contour*> vec_circle_cont;
	std::vector<piper::hbm::Contour*> vec_spline_cont;
	std::vector<piper::hbm::Contour*> vec_poly_cont;

	void repositioning();
	piper::hbm::action act;
	piper::hbm::repositioning repo;

//DEFAULT ==============================================================================================

	void prepare_buffers_elements1D();
	void prepare_buffers_elements2D();
	void prepare_buffers_elements3D();
	void prepare_buffers();

//DEFAULT ==============================================================================================

//ELEMENT TYPE DISPLAY =================================================================================

	void prepare_buffers_elements1D(const QString& elemType, const QString& state);
	void prepare_buffers_elements2D(const QString& elemType, const QString& state);
	void prepare_buffers_elements3D(const QString& elemType, const QString& state);
	void prepare_buffers(const QString& elemType, const QString& state);

//ELEMENT TYPE DISPLAY =================================================================================

//SECTION VIEW =========================================================================================

	void prepare_buffers_elements1D(Vector3d normal , double origin[3] , int clipSide);
	void prepare_buffers_elements2D(Vector3d normal , double origin[3] , int clipSide);
	void prepare_buffers_elements3D(Vector3d normal , double origin[3] , int clipSide);
	void prepare_buffers(Vector3d normal , double origin[3], int clipSide);

	double f1[3], f2[3], f3[3], f0[3];
	Vector3d frame1, frame2, frame3;
	double plane_equation(Vector3d normal, double origin[3], double point[3]);
	void sectionView(int axis = 1, int side = 0);
//SECTION VIEW =========================================================================================

//SLICE VIEW =========================================================================================

void prepare_buffers_elements1D(Vector3d normal, double distance, double origin[3]);
void prepare_buffers_elements2D(Vector3d normal, double distance, double origin[3]);
void prepare_buffers_elements3D(Vector3d normal, double distance, double origin[3]);
void prepare_buffers(Vector3d normal, double distance, double origin[3]);

double plane_parallel(Vector3d normal, double distance, double origin[3], double point[3], bool side);
void sliceView(int axis = 1, int distance = 3);

//SLICE VIEW =========================================================================================

protected:

	void initializeGL();
	void paintGL();
	void resizeGL(int w, int h);
	void mousePressEvent(QMouseEvent*);
	void mouseMoveEvent(QMouseEvent*);
	void wheelEvent(QWheelEvent*);
	void mouseDoubleClickEvent(QMouseEvent* event);

	void render_model();

	void clear_buffers();

	void render_model_buffers();


private:
	
	piper::hbm::HumanBodyModel* m_humanBodyModel;
	piper::hbm::FEModel* m_fem;
	piper::Context& context;

	QSize m_viewportSize;

	
	GLuint m_quadTri;
	GLuint m_posAttr;
	
	GLuint m_barycentric;
	GLuint m_matProjUniform, m_matMvUniform;

	QMatrix4x4 mat_modelview, mat_proj;
	QMatrix4x4 mat_zRot;
	
	QVector3D oview;
	QVector3D iview, jview, kview;
	QMatrix4x4 mat_tx_view;
	QMatrix4x4 mat_scale;


	int xlast, ylast;
	static const int R = 0, G = 255, B = 0;
	float colorR, colorG, colorB;

	// vertex buffers
	std::vector<float> vlines, vtriangles, vquadtriangles;
	std::vector<float> bctriangles, bcquadtriangles;

#ifdef FEATURE_COORD_FRAMES
	std::vector<float> vaxis;
	std::vector<float> caxis;
#endif

	// color buffers
	std::vector<float> clines, ctriangles, cquadtriangles;

};

}
}

#endif
