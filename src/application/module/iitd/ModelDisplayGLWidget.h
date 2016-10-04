#ifndef _MODELDISPLAYGLWIDGET_H_
#define _MODELDISPLAYGLWIDGET_H_

#include <qopenglwidget.h>
#include <qopenglfunctions_4_3_core.h>
#include <qopenglshaderprogram.h>
#include <QMouseEvent>
#include <QWheelEvent>
#include <qmatrix4x4.h>
#include <qvector3d.h>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <math.h>
#include <Eigen/Dense>
#include "common/Context.h"
#include "common/message.h"
#include "hbm/HumanBodyModel.h"
#include "contours/main_repositioning.h"
#include "contours/ContoursHbmInterface.h"
#include "contours/ParserContourFile.h"
#include "contours/ContoursDeformation.h"
#include "contours/ParseLineSkeleton.h"
#include "../contourDeformation/ContourGen.h"
#include "contours/ParseContourCL.h"
#include "contours/SpinePredictor.h"

#define FEATURE_COORD_FRAMES
//#define FEATURE_MOUSE_PICKING
#define FEATURE_MOUSE_SELECTION


namespace piper {
namespace iit {
class ModelDisplayGLWidget : public QOpenGLWidget, protected QOpenGLFunctions_4_3_Core
{
public:

	ModelDisplayGLWidget();
	~ModelDisplayGLWidget();
	void cleanup();

	hbm::Nodes m_nodes;

	bool MODIFIED_STATE = false;

	std::vector<float> vpoints;
	std::vector<float> cpoints;
	void read_contour_file();

#ifdef FEATURE_COORD_FRAMES
	float frameLineWidth = 3.0;
	float frameLineLength = 0.5;

	void RenderCoordFrames();
	void PushSelectedCoordFrame(unsigned int frame_id,bool frame_state);
	void plotFrame(piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir);
	void EnableEntityDisplay(bool entityDisplayState);
#endif
	bool frame_state_updated;

	QOpenGLShaderProgram* m_program, *m_program_quadtri;
	GLuint m_colAttr;
	int flag;

//CONTOURS ==============================================================================================
	float contourLineWidth = 3.0;
	std::vector<piper::hbm::Contour*> bodyRegion;
	std::vector<piper::hbm::Contour*> getBodyRegion(piper::hbm::Metadata& m_meta, int body_region);
	
	std::string::size_type FindNth(const std::string& str, char c, unsigned n);
	std::string FindExtension(const std::string& uri);
	
	void readContourFile(std::string const& file);
	void contourDisplay(int body_region, int* contour_no = NULL);
	void renderContours();
	double contourPoints[9];
	void contourFrames(double contourPoints[9]);
	//CONTOUR EDITING ================
	double plottedPoint[3];
	int selectedBodyRegionNo = 0, selectedContourNo = 0, selectedContourPtNo = 0;
	void singleContourPointDisplay(int bodyRegion, int contourNo, int pointNo);
	void addContourPoint();
	void removeContourPoint();
	void modifyContourPoint();
//CONTOURS ==============================================================================================
	
	void entityModelDisplay(std::string entity_name = "ALL");
	
	void UpdateEntityDisplayBuffers(unsigned int entity_id, bool entity_state);
	void InvertEntityDisplayState();
	void ResetEntityDisplayState();
	void ClearEntityDisplayState();
	void UpdateTable(int row);

	std::vector<piper::hbm::NodePtr> vec_node;
	std::vector<piper::hbm::NodePtr> vec_node_new;
	std::vector<piper::hbm::NodePtr> vec_spline_new;
	std::map<int, piper::hbm::Plane*> contour_plane;
	std::map<int, piper::hbm::Plane*> contour_plane_new;
	std::map<int, piper::hbm::Contour*> contour_map;
	std::vector<piper::hbm::Contour*> vec_circle_cont;
	std::vector<piper::hbm::Contour*> vec_spline_cont;
	std::vector<piper::hbm::Contour*> vec_poly_cont;
	std::vector<unsigned int> frames;
//	std::map<piper::hbm::Id, piper::hbm::ModCoord> map_mod_coord;

//	std::map<piper::hbm::Id, piper::hbm::BackupCoord> map_backup_coord;

	std::vector<piper::hbm::Contour*> contour_poly;
	std::set<piper::hbm::Id> sidnode;

	int reposFunc = 1, reposType = 0, reposSide = 0;
	bool MAPPING_REPOSITIONING = false, MAPPING_PERSONALIZATION = false;
	double reposAngle = 30.00;
	void repositioning();
	void personalize(std::vector<double> vals);
	void applyState();

//	piper::hbm::action act;
//	piper::hbm::repositioning repo;
	piper::contours::ProcessingFunc repo;
	piper::hbm::HBM_contours m_hbm_contours;
	piper::hbm::contour_detail cont_det;
	piper::hbm::Metadata* m_meta;
	piper::hbm::Plane* m_plane;
	piper::contours::MainRepositioning main_repo;
	piper::contours::ContoursHbmInterface c_interface;
//	piper::hbm::BackupCoord backup;
	piper::contours::ParserContourFile parser;
	piper::contours::ContoursDeformation contdeform;
	piper::contours::ParseLineSkeleton skeleparse;
	piper::contours::ParseContourCL parsecontcl;
	piper::contours::ContoursHbmInterface conthbmint;
	piper::contours::SpinePredictor spinepredict;

	void displayPoints();

	void addContour();

	void pushElement(piper::hbm::Id id, const piper::hbm::ElementType& ElementType, double x = 0, double y = 0, double z = 0, double vbElem[4 * 3] = 0, double vertices[8 * 3] = 0, int i = 0);

	QVariantMap setGebodVals();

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

	void prepare_buffers_elements1D(Eigen::Vector3d normal , double origin[3] , int clipSide);
	void prepare_buffers_elements2D(Eigen::Vector3d normal, double origin[3], int clipSide);
	void prepare_buffers_elements3D(Eigen::Vector3d normal, double origin[3], int clipSide);
	void prepare_buffers(Eigen::Vector3d normal, double origin[3], int clipSide);

	double f0[3], f1[3], f2[3], f3[3], f0_old[3], f1_old[3], f2_old[3], f3_old[3];
	Eigen::Vector3d frame1, frame2, frame3;
	double plane_equation(Eigen::Vector3d normal, double origin[3], double point[3]);
//SECTION VIEW =========================================================================================

//SLICE VIEW =========================================================================================

	void prepare_buffers_elements1D(Eigen::Vector3d normal, double distance, double origin[3]);
	void prepare_buffers_elements2D(Eigen::Vector3d normal, double distance, double origin[3]);
	void prepare_buffers_elements3D(Eigen::Vector3d normal, double distance, double origin[3]);
	void prepare_buffers(Eigen::Vector3d normal, double distance, double origin[3]);

	double plane_parallel(Eigen::Vector3d normal, double distance, double origin[3], double point[3], bool side);

//SLICE VIEW =========================================================================================

//ELEMENTS =========================================================================================

typedef double coord;         // coordinate type
typedef double coord2_t;  // must be big enough to hold 2*max(|coordinate|)^2

struct Point {
	coord x, y;

	bool operator <(const Point &p) const {
		return x < p.x || (x == p.x && y < p.y);
	}
};

struct Line {
	coord x1, y1, z1;
	coord x2, y2, z2;

	piper::hbm::Node P1, P2;
};

struct Plane{
	piper::hbm::Node Origin, Dir1, Dir2;
};

//ELEMENTS =========================================================================================

//ACTIVE ELEMENTS ==================================================================================

Plane active_plane;

//ACTIVE ELEMENTS ==================================================================================

void setTool(int tool_id);

void plotContourRotationAxis();

coord2_t cross(const ModelDisplayGLWidget::Point &O, const ModelDisplayGLWidget::Point &A, const ModelDisplayGLWidget::Point &B);

void pointGenerator(int axis);
std::vector<ModelDisplayGLWidget::Point> convex_hull(std::vector<ModelDisplayGLWidget::Point> P);
std::vector<float> vproj_pts;
std::vector<float> vproj_cpts;
std::vector<float> contour_cpts;
std::vector<float> contour_pts;
void renderNewContour();
std::vector<double> projection(Eigen::Vector3d normal, double origin[3], double point[3]);

int bodyRegionActive;

std::vector<float> vline, cline, vpoint, cpoint, vpointsm, cpointsm, vactivepoint, cactivepoint;
double plane_pt1[3], plane_pt2[3], plane_pt3[3];
void renderLine();
void renderPoint();
void renderPointSm();
void renderActivePoint();

Line screenToWorld(GLfloat winX, GLfloat winY);

void nearestPt(double point[3]);

std::vector<double> ray_intersection(double La[3], double Lb[3], double p1[3], double p2[3], double p3[3]);

void serializePoints(tinyxml2::XMLElement* ele, double x, double y, double z);
void writeXML(std::string const& file);

void makeFrames(int n = 1);
void makeFrameContour(int n = 1, int fn=1);
int ACTIVE_TOOL = 0;

void plotPoint(double o1[3], bool active = false);
void plotPointSm(piper::hbm::Node pt);
void plotLine(double o1[3], double o2[3]);
void plotPlane(double o1[3], double o1_far[3], double o2[3], double o2_far[3]);
void plotPlane(std::vector <piper::hbm::NodePtr> contour, piper::hbm::Node centroid);

double draw_plane_pt1[3], draw_plane_pt1_far[3], draw_plane_pt2[3], draw_plane_pt2_far[3];

void addLandmark(const QString& name);

protected:

	void initializeGL();
	void paintGL();
	void resizeGL(int w, int h);
	void mousePressEvent(QMouseEvent*);
	void mouseMoveEvent(QMouseEvent*);
	void wheelEvent(QWheelEvent*);
	void mouseDoubleClickEvent(QMouseEvent* event);

	void keyPressEvent(QKeyEvent* event);

	void render_model();

	void clear_buffers();
	void clear_entity_color_buffers();
	void clear_entity_buffers();
	void render_model_buffers();

	void prepare_entity_buffers();
	void update_entity_buffers();
	void prepare_entity_color_buffers(unsigned int entity_id, bool entity_selected_state);
	void initializeEntityattributes();
	void render_entity_buffers();

	void addElement(piper::hbm::Element1D const& elem);
	void addElement(piper::hbm::Element2D const& elem);
	void addElement(piper::hbm::Element3D const& elem);

private:
	
	piper::hbm::HumanBodyModel* m_humanBodyModel;
	piper::hbm::FEModel* m_fem;
	piper::Context& context;

	QSize m_viewportSize;

	
	GLuint m_quadTri;
	GLuint m_posAttr;
	GLuint m_nocolormixing;
	
	GLuint m_barycentric;
	GLuint m_matProjUniform, m_matMvUniform;

	GLuint m_ispicking;
	GLuint m_IsEntityDisplayEnabled;
	GLuint m_PickingMatrixID;
	GLuint m_EntitycolAttr;
	GLuint m_PickingquadTri;
	GLuint m_EntityposAttr;
	GLuint m_Pickingbarycentric;
	std::map< int, int> PickingIDCont;
	std::map< int, bool> EntityDisplayState;
	QMatrix4x4 mat_modelview, mat_proj;
	QMatrix4x4 mat_zRot;
	
	QVector3D oview;
	QVector3D iview, jview, kview;
	QMatrix4x4 mat_tx_view;
	QMatrix4x4 mat_scale;


	int xlast, ylast;
	static const int R = 0, G = 255, B = 0;
	float colorR, colorG, colorB;
	float pickingcolorR, pickingcolorG, pickingcolorB;
	bool IsPickingEnabled;
	bool IsEntityDisplayEnabled;
	bool IsEntityBufferPrepared;

	// vertex buffers
	std::vector<float> elt_bar, vtriangles, vquadtriangles;
	std::vector<float> mod_elt_bar, mod_vtriangles, mod_vquadtriangles;
	std::vector<float> bctriangles, bcquadtriangles;

	std::vector<piper::hbm::Id> elt_adr;

	// vertex buffers for entty based selection
	std::vector<float> entity_vlines, entity_vtriangles, entity_vquadtriangles;
	std::vector<float> entity_bctriangles, entity_bcquadtriangles;
#ifdef FEATURE_COORD_FRAMES
	std::vector<float> vaxis;
	std::vector<float> caxis;
#endif
	 GLuint pickingColorID ;

	// color buffers
	std::vector<float> elt_bar_c, ctriangles, cquadtriangles;
	std::vector<float> nodeID_clines, nodeID_ctriangles, nodeID_cquadtriangles;

	std::vector<float> entity_clines, entity_ctriangles, entity_cquadtriangles;
};

}
}

#endif
