#include <qopenglwidget.h>
#include <qopenglfunctions.h>
#include <qopenglshaderprogram.h>
#include <QWheelEvent>
#include <Eigen/Dense>
#include "ModelDisplayGLWidget.h"
#include "common/message.h"
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <math.h>
#include"hbm/action.h"
namespace piper {
namespace iit {
	using namespace hbm;
	using namespace Eigen;

	static const char *vertexShaderSource =
		"attribute highp vec4 posAttr;\n"
		"attribute lowp vec4 colAttr;\n"
		"attribute vec3 barycentric;\n"
		"varying lowp vec3 col;\n"
		"varying vec3 vBC;\n"
		"uniform highp mat4 mat_proj;\n"
		"uniform highp mat4 mat_mv;\n"
		"void main() {\n"
		"   col = colAttr.rgb;\n"
		"   gl_Position = mat_proj * mat_mv * posAttr;\n"
		"	vBC = barycentric;\n"
		"}\n";

	static const char *fragmentShaderSource =
		"#extension GL_OES_standard_derivatives : enable\n"
		"uniform int quadTri;\n"
		"varying vec3 vBC;\n"
		"float edgeFactor(){\n"
		"	vec3 d = fwidth(vBC);\n"
		"	vec3 a3 = smoothstep(vec3(0.0), d*0.95, vBC);\n"
		"	if (quadTri == 0)\n"
		"	{\n"
		"		return min(min(a3.x, a3.y), a3.z);\n"
		"	} else if (quadTri == 1) {\n"
		"		return min(a3.x, a3.z);\n"
		"	}\n"
		"}\n"
		"varying lowp vec3 col;\n"
		"void main() {\n"
		"	gl_FragColor.rgb = mix(vec3(0.0), col, edgeFactor());\n"
        "	gl_FragColor.a = 1.0;\n"
		"}\n";


ModelDisplayGLWidget::ModelDisplayGLWidget() : m_humanBodyModel(0), m_fem(0), context(piper::Context::instance()), m_program(0), xlast(0), ylast(0)
{
		m_humanBodyModel = &context.model();
		m_fem = &(m_humanBodyModel->fem());
        frame_state_updated = false;
}

ModelDisplayGLWidget::~ModelDisplayGLWidget()
{
	makeCurrent();
	cleanup();
	doneCurrent();
}

void ModelDisplayGLWidget::initializeGL()
{
	initializeOpenGLFunctions();

	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	m_program = new QOpenGLShaderProgram(this);
	bool result = m_program->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource);
	result = m_program->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource);
	m_program->link();

	m_quadTri = m_program->uniformLocation("quadTri");
	m_posAttr = m_program->attributeLocation("posAttr");
	m_colAttr = m_program->attributeLocation("colAttr");
	m_barycentric = m_program->attributeLocation("barycentric");

	m_matProjUniform = m_program->uniformLocation("mat_proj");
	m_matMvUniform = m_program->uniformLocation("mat_mv");

	m_program->bind();


	glClearColor(0.25, 0.25, 0.25, 1.0);

	setMouseTracking(false);

	oview = QVector3D(0.0, 0.0, 0.0);

	iview = QVector3D(1.0, 0.0, 0.0);
	jview = QVector3D(0.0, 1.0, 0.0);
	kview = QVector3D(0.0, 0.0, -1.0);

	colorR = R / 255.0;
	colorG = G / 255.0;
	colorB = B / 255.0;
	prepare_buffers();
}

void ModelDisplayGLWidget::paintGL()
{
	m_program->setUniformValue(m_matProjUniform, mat_proj);
	m_program->setUniformValue(m_matMvUniform, mat_modelview);


	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	render_model_buffers();
	RenderCoordFrames();
	renderContours();
}

void ModelDisplayGLWidget::resizeGL(int w, int h)
{
	mat_proj.setToIdentity();
	int ratio = w / h;
	mat_proj.ortho(-w*ratio, w*ratio, h, -h, -5000, 5000);

	glViewport(0, 0, w, h);
}

void ModelDisplayGLWidget::mousePressEvent(QMouseEvent* event)
{
	xlast = event->x();
	ylast = event->y();
}

#ifdef FEATURE_MOUSE_PICKING



void ModelDisplayGLWidget::mouseDoubleClickEvent(QMouseEvent* event)
{

	glm::vec3 screenPos;
	glm::vec3 ModelCoords;
	glm::mat4 modelviewMatrix;
	glm::mat4 projectionMatrix;
	glm::vec4 viewport;
	float modelview[16];
	float projection[16];
	
	if ( event->button() == Qt::LeftButton )
    {
		screenPos.x = event->x();
		screenPos.y = event->y();
		screenPos.z = 0;
		viewport = glm::vec4(0.0f, 0.0f, size().width(), size().height());
		mat_modelview.copyDataTo(modelview);
		mat_proj.copyDataTo(projection);
		modelviewMatrix = glm::make_mat4(modelview);
		projectionMatrix =  glm::make_mat4(projection);
		ModelCoords = glm::unProject(screenPos, modelviewMatrix, projectionMatrix, viewport); 
		std::cout<< "x"<< ModelCoords.x <<"y: "<< ModelCoords.y << "z:" << ModelCoords.z << "\r\n";

	}        

}

#endif


void ModelDisplayGLWidget::mouseMoveEvent(QMouseEvent* event)
{
	int x = event->x();
	int y = event->y();

	int dx = (x - xlast);
	int dy = (y - ylast);

	float factor = 0.1;

	if (event->buttons() & Qt::MiddleButton)
	{

		mat_modelview.translate(dx * iview.x() + (-dy) * jview.x(),
								dx * iview.y() + (-dy) * jview.y(),
								dx * iview.z() + (-dy) * jview.z() );

		update();
	}
	else if (event->buttons() & Qt::RightButton)
	{
		//QMatrix4x4 mat_tx_rotate;

		if (event->modifiers() & Qt::ControlModifier )
		{
			float zangle = factor * dx;

			// rotate about Z-axis
			mat_modelview.rotate(zangle, kview.x(), kview.y(), kview.z());

			// apply equal and inverse rotation to X and Y view axes
			mat_tx_view.setToIdentity();
			mat_tx_view.rotate(-zangle, kview.x(), kview.y(), kview.z());

			iview = mat_tx_view * iview;
			jview = mat_tx_view * jview;
		}
		else
		{
			float xangle = factor * dy;
			float yangle = factor * dx;

			// rotate about X-axis
			mat_modelview.rotate(xangle, iview.x(), iview.y(), iview.z());

			// apply equal and inverse rotation to Y and Z view axes
			mat_tx_view.setToIdentity();
			mat_tx_view.rotate(-xangle, iview.x(), iview.y(), iview.z());

			jview = mat_tx_view * jview;
			kview = mat_tx_view * kview;

			// rotate about Y-axis
			mat_modelview.rotate(yangle, jview.x(), jview.y(), jview.z());

			// apply equal and inverse rotation to Z and X view axes
			mat_tx_view.setToIdentity();
			mat_tx_view.rotate(-yangle, jview.x(), jview.y(), jview.z());

			iview = mat_tx_view * iview;
			kview = mat_tx_view * kview;
		}

		update();
	}

	xlast = x;
	ylast = y;
}

void ModelDisplayGLWidget::wheelEvent(QWheelEvent* event)
{
	QPoint numDegrees = event->angleDelta() / 8;
	QPoint numSteps = numDegrees / 15;

	if (numSteps.y() > 0)
	{
		mat_modelview.scale(1.25);
	}
	else
	{
		mat_modelview.scale(0.75);
	}

	update();
}

void ModelDisplayGLWidget::clear_buffers()
{
	vlines.clear();
	vtriangles.clear();
	vquadtriangles.clear();

	bctriangles.clear();
	bcquadtriangles.clear();

	clines.clear();
	ctriangles.clear();
	cquadtriangles.clear();
	caxis.clear();
}

//DEFAULT ==============================================================================================

void ModelDisplayGLWidget::prepare_buffers_elements1D()
{
		using namespace piper::hbm;

		const Nodes& nodes = m_fem->getNodes();

		const Elements1D& elements1D = m_fem->getElements1D();

		std::vector<float>* pvb = NULL;
		std::vector<float>* pcb = NULL;

		for (Elements1D::const_iterator it = elements1D.begin(); it != elements1D.end(); ++it)
		{
			const Id& id = elements1D.curId(it);

			const Element1D* pElement1D = elements1D.curDef(it);
			
			const ElemDef& elemDef = pElement1D->get();

			if (pElement1D->getType() == ElementType::ELT_BAR)
			{
				pvb = &vlines;
				pcb = &clines;
			}

			if (!pvb || !pcb)
			{
				continue;
			}

			int i = 0;
			
			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getContainer().find(id);
				
				if (iter != nodes.getContainer().end())
				{
					Node* pNode = iter->second;

					pvb->push_back(pNode->getCoordX());
					pvb->push_back(pNode->getCoordY());
					pvb->push_back(pNode->getCoordZ());

					pcb->push_back(colorR);
					pcb->push_back(colorG);
					pcb->push_back(colorB);
				}
				++i;
			}
		}
}

void ModelDisplayGLWidget::prepare_buffers_elements2D()
{
		using namespace piper::hbm;

		const Nodes& nodes = m_fem->getNodes();
		const Elements2D& elements2D = m_fem->getElements2D();

		float vbElem[4*3];
		float vbElem2[4*3];

		int numElementsTriThick = 0, numElementsQuadThick = 0;

		for (Elements2D::const_iterator it = elements2D.begin(); it != elements2D.end(); ++it)
		{
			const Id& id = elements2D.curId(it);

			const Element2D* pElement2D = elements2D.curDef(it);
			
			const ElemDef& elemDef = pElement2D->get();

			int i = 0;
			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getContainer().find(id);
				
				if (iter != nodes.getContainer().end())
				{
					Node* pNode = iter->second;

					vbElem[3*i + 0] = pNode->getCoordX();
					vbElem[3*i + 1] = pNode->getCoordY();
					vbElem[3*i + 2] = pNode->getCoordZ();
				}
				
				++i;
			}
			if (pElement2D->getType() == ElementType::ELT_TRI)
			{
				for (int i = 0; i < 3; ++i)
				{
					// push vertex coords into vtriangles
					vtriangles.push_back(vbElem[3*i + 0]);
					vtriangles.push_back(vbElem[3*i + 1]);
					vtriangles.push_back(vbElem[3*i + 2]);

					// push color rgb into ctriangles
					ctriangles.push_back(colorR);
					ctriangles.push_back(colorG);
					ctriangles.push_back(colorB);

					// push barycentric coords into bctriangles
					QVector3D p(vbElem[3*( (i+0) % 3 ) + 0], vbElem[3*( (i+0) % 3 ) + 1], vbElem[3*( (i+0) % 3 ) + 2]);
					QVector3D v1(vbElem[3*( (i+1) % 3 ) + 0], vbElem[3*( (i+1) % 3 ) + 1], vbElem[3*( (i+1) % 3 ) + 2]);
					QVector3D v2(vbElem[3*( (i+2) % 3 ) + 0], vbElem[3*( (i+2) % 3 ) + 1], vbElem[3*( (i+2) % 3 ) + 2]);

					float h = p.distanceToLine(v1, v2-v1);

					for (int n = 0; n < i; ++n)
					{
						bctriangles.push_back(0.0);
					}
					bctriangles.push_back(h);
					for (int n = 0; n < 2-i; ++n)
					{
						bctriangles.push_back(0.0);
					}
				}
			}
			else if (pElement2D->getType() == ElementType::ELT_TRI_THICK)
			{
				++numElementsTriThick;
			}
			else if (pElement2D->getType() == ElementType::ELT_QUAD)
			{
				int ii[3] = { 0, 1, 2};

				for (int tri = 0; tri < 2; ++tri)
				{
					for (int i = 0; i < 3; ++i)
					{
						// push vertex coords into vquadtriangles
						vquadtriangles.push_back(vbElem[3*ii[i] + 0]);
						vquadtriangles.push_back(vbElem[3*ii[i] + 1]);
						vquadtriangles.push_back(vbElem[3*ii[i] + 2]);

						// push color rgb into cquadtriangles
						cquadtriangles.push_back(colorR);
						cquadtriangles.push_back(colorG);
						cquadtriangles.push_back(colorB);

						// push barycentric coords into bcquadtriangles
						QVector3D p(vbElem[3*( ii[(i+0) % 3] ) + 0], vbElem[3*( ii[(i+0) % 3] ) + 1], vbElem[3*( ii[(i+0) % 3] ) + 2]);
						QVector3D v1(vbElem[3*( ii[(i+1) % 3] ) + 0], vbElem[3*( ii[(i+1) % 3] ) + 1], vbElem[3*( ii[(i+1) % 3] ) + 2]);
						QVector3D v2(vbElem[3*( ii[(i+2) % 3] ) + 0], vbElem[3*( ii[(i+2) % 3] ) + 1], vbElem[3*( ii[(i+2) % 3] ) + 2]);

						float h = p.distanceToLine(v1, v2-v1);

						for (int n = 0; n < i; ++n)
						{
							bcquadtriangles.push_back(0.0);
						}
						bcquadtriangles.push_back(h);
						for (int n = 0; n < 2-i; ++n)
						{
							bcquadtriangles.push_back(0.0);
						}
					}
					ii[0] = 2;
					ii[1] = 3;
					ii[2] = 0;
				}

			}
			else if (pElement2D->getType() == ElementType::ELT_QUAD_THICK)
			{
				++numElementsQuadThick;
			}
		}
}

void ModelDisplayGLWidget::prepare_buffers_elements3D()
{
		using namespace piper::hbm;

		const Nodes& nodes = m_fem->getNodes();

		const Elements3D& elements3D = m_fem->getElements3D();

		float vertices[8*3];
		//float colors[8*3];
		for (Elements3D::const_iterator it = elements3D.begin(); it != elements3D.end(); ++it)
		{
			const Id& id = elements3D.curId(it);

			const Element3D* pElement3D = elements3D.curDef(it);
			
			const ElemDef& elemDef = pElement3D->get();

			int i = 0;
			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getContainer().find(id);
				
				if (iter != nodes.getContainer().end())
				{
					Node* pNode = iter->second;

					vertices[3*i + 0] = pNode->getCoordX();
					vertices[3*i + 1] = pNode->getCoordY();
					vertices[3*i + 2] = pNode->getCoordZ();
				}
				
				++i;
			}

			if ( pElement3D->getType() == ElementType::ELT_TETRA )
			{
				for (int i = 0; i < 4; ++i)
				{
					for (int j = 0; j < 3; ++j)
					{
						// push coords of vertex j of triangle i into vtriangles
						vtriangles.push_back(vertices[ ((i+j) % 4) * 3 + 0 ]);
						vtriangles.push_back(vertices[ ((i+j) % 4) * 3 + 1 ]);
						vtriangles.push_back(vertices[ ((i+j) % 4) * 3 + 2 ]);

						// push barycentric coords into bctriangles
						QVector3D p(vertices[3*( (i+0) % 4 ) + 0], vertices[3*( (i+0) % 4 ) + 1], vertices[3*( (i+0) % 4 ) + 2]);
						QVector3D v1(vertices[3*( (i+1) % 4 ) + 0], vertices[3*( (i+1) % 4 ) + 1], vertices[3*( (i+1) % 4 ) + 2]);
						QVector3D v2(vertices[3*( (i+2) % 4 ) + 0], vertices[3*( (i+2) % 4 ) + 1], vertices[3*( (i+2) % 4 ) + 2]);

						float h = p.distanceToLine(v1, v2-v1);

						for (int n = 0; n < j; ++n)
						{
							bctriangles.push_back(0.0);
						}
						bctriangles.push_back(h);
						for (int n = 0; n < 2-j; ++n)
						{
							bctriangles.push_back(0.0);
						}

						// push color rgb of vertex j of triangle i into ctriangles
						ctriangles.push_back(colorR);
						ctriangles.push_back(colorG);
						ctriangles.push_back(colorB);
					}

				}
			}
			else if ( pElement3D->getType() == ElementType::ELT_PENTA )
			{
				int itri[3];

				for (int i = 0; i < 2; ++i)
				{
					itri[0] = i*3;
					itri[1] = i*3 + 1;
					itri[2] = i*3 + 2;

					for (int j = 0; j < 3; ++j)
					{
						// push coords of vertex j of triangle i into vtriangles
						vtriangles.push_back(vertices[ 3 * itri[j] + 0 ]);
						vtriangles.push_back(vertices[ 3 * itri[j] + 1 ]);
						vtriangles.push_back(vertices[ 3 * itri[j] + 2 ]);

						// push barycentric coords into bctriangles
						QVector3D p(vertices[3*( itri[(j+0) % 3] ) + 0], vertices[3*( itri[(j+0) % 3] ) + 1], vertices[3*( itri[(j+0) % 3] ) + 2]);
						QVector3D v1(vertices[3*( itri[(j+1) % 3] ) + 0], vertices[3*( itri[(j+1) % 3] ) + 1], vertices[3*( itri[(j+1) % 3] ) + 2]);
						QVector3D v2(vertices[3*( itri[(j+2) % 3] ) + 0], vertices[3*( itri[(j+2) % 3] ) + 1], vertices[3*( itri[(j+2) % 3] ) + 2]);

						float h = p.distanceToLine(v1, v2-v1);

						for (int n = 0; n < j; ++n)
						{
							bctriangles.push_back(0.0);
						}
						bctriangles.push_back(h);
						for (int n = 0; n < 2-j; ++n)
						{
							bctriangles.push_back(0.0);
						}

						// push color rgb of vertex j of triangle i into ctriangles
						ctriangles.push_back(colorR);
						ctriangles.push_back(colorG);
						ctriangles.push_back(colorB);
					}

				}

				int iquad[4];
				for (int i = 0; i < 3; ++i)
				{
					iquad[0] = i;
					iquad[1] = i+3;
					iquad[2] = ( (i+1) % 3 ) + 3;
					iquad[3] = (i+1) % 3;

					int itri[3];
					for (int j = 0; j < 2; ++j)
					{
						itri[0] = iquad[(2*j + 0) % 4];
						itri[1] = iquad[(2*j + 1) % 4];
						itri[2] = iquad[(2*j + 2) % 4];
						
						for (int i = 0; i < 3; ++i)
						{
							// push vertex coords into vquadtriangles
							vquadtriangles.push_back(vertices[3*itri[i] + 0]);
							vquadtriangles.push_back(vertices[3*itri[i] + 1]);
							vquadtriangles.push_back(vertices[3*itri[i] + 2]);

							// push color rgb into cquadtriangles
							cquadtriangles.push_back(colorR);
							cquadtriangles.push_back(colorG);
							cquadtriangles.push_back(colorB);

							// push barycentric coords into bcquadtriangles
							QVector3D p(vertices[3*( itri[(i+0) % 3] ) + 0], vertices[3*( itri[(i+0) % 3] ) + 1], vertices[3*( itri[(i+0) % 3] ) + 2]);
							QVector3D v1(vertices[3*( itri[(i+1) % 3] ) + 0], vertices[3*( itri[(i+1) % 3] ) + 1], vertices[3*( itri[(i+1) % 3] ) + 2]);
							QVector3D v2(vertices[3*( itri[(i+2) % 3] ) + 0], vertices[3*( itri[(i+2) % 3] ) + 1], vertices[3*( itri[(i+2) % 3] ) + 2]);

							float h = p.distanceToLine(v1, v2-v1);

							for (int n = 0; n < i; ++n)
							{
								bcquadtriangles.push_back(0.0);
							}
							bcquadtriangles.push_back(h);
							for (int n = 0; n < 2-i; ++n)
							{
								bcquadtriangles.push_back(0.0);
							}
						}

					}
				}

			}
			else if ( pElement3D->getType() == ElementType::ELT_PYRA ){}
			else if ( pElement3D->getType() == ElementType::ELT_HEXA )
			{
				int iquad[4];
				for (int i = 0; i < 6; ++i)
				{
					if (i < 4)
					{
						iquad[0] = i;
						iquad[1] = (i+1) % 4;
						iquad[2] = ( (i+1) % 4 ) + 4;
						iquad[3] = i + 4;
					} else if (i == 4) {
						iquad[0] = 1;
						iquad[1] = 0;
						iquad[2] = 3;
						iquad[3] = 2;
					} else if (i == 5) {
						iquad[0] = 4;
						iquad[1] = 5;
						iquad[2] = 6;
						iquad[3] = 7;
					}

					int itri[3];
					for (int j = 0; j < 2; ++j)
					{
						if (j % 2 == 0)
						{
							itri[0] = iquad[0];
							itri[1] = iquad[1];
							itri[2] = iquad[2];
						} else {
							itri[0] = iquad[2];
							itri[1] = iquad[3];
							itri[2] = iquad[0];
						}

						
						for (int i = 0; i < 3; ++i)
						{
							// push vertex coords into vquadtriangles
							vquadtriangles.push_back(vertices[3*itri[i] + 0]);
							vquadtriangles.push_back(vertices[3*itri[i] + 1]);
							vquadtriangles.push_back(vertices[3*itri[i] + 2]);

							// push color rgb into cquadtriangles
							cquadtriangles.push_back(colorR);
							cquadtriangles.push_back(colorG);
							cquadtriangles.push_back(colorB);

							// push barycentric coords into bcquadtriangles
							QVector3D p(vertices[3*( itri[(i+0) % 3] ) + 0], vertices[3*( itri[(i+0) % 3] ) + 1], vertices[3*( itri[(i+0) % 3] ) + 2]);
							QVector3D v1(vertices[3*( itri[(i+1) % 3] ) + 0], vertices[3*( itri[(i+1) % 3] ) + 1], vertices[3*( itri[(i+1) % 3] ) + 2]);
							QVector3D v2(vertices[3*( itri[(i+2) % 3] ) + 0], vertices[3*( itri[(i+2) % 3] ) + 1], vertices[3*( itri[(i+2) % 3] ) + 2]);

							float h = p.distanceToLine(v1, v2-v1);

							for (int n = 0; n < i; ++n)
							{
								bcquadtriangles.push_back(0.0);
							}
							bcquadtriangles.push_back(h);
							for (int n = 0; n < 2-i; ++n)
							{
								bcquadtriangles.push_back(0.0);
							}
						}

					}
				}

			}
		}

}

void ModelDisplayGLWidget::prepare_buffers()
{
	prepare_buffers_elements3D();
	prepare_buffers_elements2D();
	prepare_buffers_elements1D();
}

//DEFAULT ==============================================================================================

//ELEMENT TYPE DISPLAY =================================================================================

void ModelDisplayGLWidget::prepare_buffers_elements1D(const QString& elemType, const QString& state)
{
	if(elemType == "bars"){
		if(state == "true"){
			using namespace piper::hbm;

			const Nodes& nodes = m_fem->getNodes();

			const Elements1D& elements1D = m_fem->getElements1D();

			std::vector<float>* pvb = NULL;
			std::vector<float>* pcb = NULL;

			for (Elements1D::const_iterator it = elements1D.begin(); it != elements1D.end(); ++it)
			{
				const Id& id = elements1D.curId(it);

				const Element1D* pElement1D = elements1D.curDef(it);
			
				const ElemDef& elemDef = pElement1D->get();

				if (pElement1D->getType() == ElementType::ELT_BAR)
				{
					pvb = &vlines;
					pcb = &clines;
				}

				if (!pvb || !pcb)
				{
					continue;
				}

				int i = 0;
			
				for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
				{
					const Id& id = *it;

					auto iter = nodes.getContainer().find(id);
				
					if (iter != nodes.getContainer().end())
					{
						Node* pNode = iter->second;

						pvb->push_back(pNode->getCoordX());
						pvb->push_back(pNode->getCoordY());
						pvb->push_back(pNode->getCoordZ());

						pcb->push_back(colorR);
						pcb->push_back(colorG);
						pcb->push_back(colorB);
					}
					++i;
				}
			}
		}
		else {
			vlines.clear();
			clines.clear();
		}
	}
}

void ModelDisplayGLWidget::prepare_buffers_elements2D(const QString& elemType, const QString& state)
{
	if(elemType == "triangles" || elemType == "quads"){
			using namespace piper::hbm;

			const Nodes& nodes = m_fem->getNodes();
			const Elements2D& elements2D = m_fem->getElements2D();

			float vbElem[4*3];
			float vbElem2[4*3];

			int numElementsTriThick = 0, numElementsQuadThick = 0;

			for (Elements2D::const_iterator it = elements2D.begin(); it != elements2D.end(); ++it)
			{
				const Id& id = elements2D.curId(it);

				const Element2D* pElement2D = elements2D.curDef(it);
			
				const ElemDef& elemDef = pElement2D->get();

				int i = 0;
				for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
				{
					const Id& id = *it;

					auto iter = nodes.getContainer().find(id);
				
					if (iter != nodes.getContainer().end())
					{
						Node* pNode = iter->second;

						vbElem[3*i + 0] = pNode->getCoordX();
						vbElem[3*i + 1] = pNode->getCoordY();
						vbElem[3*i + 2] = pNode->getCoordZ();
					}
				
					++i;
				}
				if (elemType == "triangles" && pElement2D->getType() == ElementType::ELT_TRI)
				{
					if(state=="true"){
						for (int i = 0; i < 3; ++i)
						{
							// push vertex coords into vtriangles
							vtriangles.push_back(vbElem[3*i + 0]);
							vtriangles.push_back(vbElem[3*i + 1]);
							vtriangles.push_back(vbElem[3*i + 2]);

							// push color rgb into ctriangles
							ctriangles.push_back(colorR);
							ctriangles.push_back(colorG);
							ctriangles.push_back(colorB);

							// push barycentric coords into bctriangles
							QVector3D p(vbElem[3*( (i+0) % 3 ) + 0], vbElem[3*( (i+0) % 3 ) + 1], vbElem[3*( (i+0) % 3 ) + 2]);
							QVector3D v1(vbElem[3*( (i+1) % 3 ) + 0], vbElem[3*( (i+1) % 3 ) + 1], vbElem[3*( (i+1) % 3 ) + 2]);
							QVector3D v2(vbElem[3*( (i+2) % 3 ) + 0], vbElem[3*( (i+2) % 3 ) + 1], vbElem[3*( (i+2) % 3 ) + 2]);

							float h = p.distanceToLine(v1, v2-v1);

							for (int n = 0; n < i; ++n)
							{
								bctriangles.push_back(0.0);
							}
							bctriangles.push_back(h);
							for (int n = 0; n < 2-i; ++n)
							{
								bctriangles.push_back(0.0);
							}
						}
					}else{
						vtriangles.clear();
						ctriangles.clear();
					}
				}
				else if (elemType == "triangles" && pElement2D->getType() == ElementType::ELT_TRI_THICK)
				{
					if(state=="true"){
						++numElementsTriThick;
					}else{
						vtriangles.clear();
						ctriangles.clear();
					}
				}
				else if (elemType == "quads" && pElement2D->getType() == ElementType::ELT_QUAD)
				{
					if(state=="true"){
						int ii[3] = { 0, 1, 2};

						for (int tri = 0; tri < 2; ++tri)
						{
							for (int i = 0; i < 3; ++i)
							{
								// push vertex coords into vquadtriangles
								vquadtriangles.push_back(vbElem[3*ii[i] + 0]);
								vquadtriangles.push_back(vbElem[3*ii[i] + 1]);
								vquadtriangles.push_back(vbElem[3*ii[i] + 2]);

								// push color rgb into cquadtriangles
								cquadtriangles.push_back(colorR);
								cquadtriangles.push_back(colorG);
								cquadtriangles.push_back(colorB);

								// push barycentric coords into bcquadtriangles
								QVector3D p(vbElem[3*( ii[(i+0) % 3] ) + 0], vbElem[3*( ii[(i+0) % 3] ) + 1], vbElem[3*( ii[(i+0) % 3] ) + 2]);
								QVector3D v1(vbElem[3*( ii[(i+1) % 3] ) + 0], vbElem[3*( ii[(i+1) % 3] ) + 1], vbElem[3*( ii[(i+1) % 3] ) + 2]);
								QVector3D v2(vbElem[3*( ii[(i+2) % 3] ) + 0], vbElem[3*( ii[(i+2) % 3] ) + 1], vbElem[3*( ii[(i+2) % 3] ) + 2]);

								float h = p.distanceToLine(v1, v2-v1);

								for (int n = 0; n < i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
								bcquadtriangles.push_back(h);
								for (int n = 0; n < 2-i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
							}
							ii[0] = 2;
							ii[1] = 3;
							ii[2] = 0;
						}
					}else{
						vquadtriangles.clear();
						bcquadtriangles.clear();
						cquadtriangles.clear();
					}

				}
				else if (elemType == "quads" && pElement2D->getType() == ElementType::ELT_QUAD_THICK)
				{
					if(state=="true"){
						++numElementsQuadThick;
					}else{
						vquadtriangles.clear();
						bcquadtriangles.clear();
						cquadtriangles.clear();
					}
				}
			}
	}
}

void ModelDisplayGLWidget::prepare_buffers_elements3D(const QString& elemType, const QString& state)
{
	if(elemType == "pyramids" || elemType == "pentahedra" || elemType == "hexahedra" || elemType == "tetrahedra"){
		if(state=="true"){
			using namespace piper::hbm;

			const Nodes& nodes = m_fem->getNodes();

			const Elements3D& elements3D = m_fem->getElements3D();

			float vertices[8*3];
			//float colors[8*3];
			for (Elements3D::const_iterator it = elements3D.begin(); it != elements3D.end(); ++it)
			{
				const Id& id = elements3D.curId(it);

				const Element3D* pElement3D = elements3D.curDef(it);
			
				const ElemDef& elemDef = pElement3D->get();

				int i = 0;
				for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
				{
					const Id& id = *it;

					auto iter = nodes.getContainer().find(id);
				
					if (iter != nodes.getContainer().end())
					{
						Node* pNode = iter->second;

						vertices[3*i + 0] = pNode->getCoordX();
						vertices[3*i + 1] = pNode->getCoordY();
						vertices[3*i + 2] = pNode->getCoordZ();
					}
				
					++i;
				}

				if (elemType == "tetrahedra" && pElement3D->getType() == ElementType::ELT_TETRA )
				{
					for (int i = 0; i < 4; ++i)
					{
						for (int j = 0; j < 3; ++j)
						{
							// push coords of vertex j of triangle i into vtriangles
							vtriangles.push_back(vertices[ ((i+j) % 4) * 3 + 0 ]);
							vtriangles.push_back(vertices[ ((i+j) % 4) * 3 + 1 ]);
							vtriangles.push_back(vertices[ ((i+j) % 4) * 3 + 2 ]);

							// push barycentric coords into bctriangles
							QVector3D p(vertices[3*( (i+0) % 4 ) + 0], vertices[3*( (i+0) % 4 ) + 1], vertices[3*( (i+0) % 4 ) + 2]);
							QVector3D v1(vertices[3*( (i+1) % 4 ) + 0], vertices[3*( (i+1) % 4 ) + 1], vertices[3*( (i+1) % 4 ) + 2]);
							QVector3D v2(vertices[3*( (i+2) % 4 ) + 0], vertices[3*( (i+2) % 4 ) + 1], vertices[3*( (i+2) % 4 ) + 2]);

							float h = p.distanceToLine(v1, v2-v1);

							for (int n = 0; n < j; ++n)
							{
								bctriangles.push_back(0.0);
							}
							bctriangles.push_back(h);
							for (int n = 0; n < 2-j; ++n)
							{
								bctriangles.push_back(0.0);
							}

							// push color rgb of vertex j of triangle i into ctriangles
							ctriangles.push_back(colorR);
							ctriangles.push_back(colorG);
							ctriangles.push_back(colorB);
						}

					}
				}
				else if (elemType == "pentahedra" && pElement3D->getType() == ElementType::ELT_PENTA )
				{
					int itri[3];

					for (int i = 0; i < 2; ++i)
					{
						itri[0] = i*3;
						itri[1] = i*3 + 1;
						itri[2] = i*3 + 2;

						for (int j = 0; j < 3; ++j)
						{
							// push coords of vertex j of triangle i into vtriangles
							vtriangles.push_back(vertices[ 3 * itri[j] + 0 ]);
							vtriangles.push_back(vertices[ 3 * itri[j] + 1 ]);
							vtriangles.push_back(vertices[ 3 * itri[j] + 2 ]);

							// push barycentric coords into bctriangles
							QVector3D p(vertices[3*( itri[(j+0) % 3] ) + 0], vertices[3*( itri[(j+0) % 3] ) + 1], vertices[3*( itri[(j+0) % 3] ) + 2]);
							QVector3D v1(vertices[3*( itri[(j+1) % 3] ) + 0], vertices[3*( itri[(j+1) % 3] ) + 1], vertices[3*( itri[(j+1) % 3] ) + 2]);
							QVector3D v2(vertices[3*( itri[(j+2) % 3] ) + 0], vertices[3*( itri[(j+2) % 3] ) + 1], vertices[3*( itri[(j+2) % 3] ) + 2]);

							float h = p.distanceToLine(v1, v2-v1);

							for (int n = 0; n < j; ++n)
							{
								bctriangles.push_back(0.0);
							}
							bctriangles.push_back(h);
							for (int n = 0; n < 2-j; ++n)
							{
								bctriangles.push_back(0.0);
							}

							// push color rgb of vertex j of triangle i into ctriangles
							ctriangles.push_back(colorR);
							ctriangles.push_back(colorG);
							ctriangles.push_back(colorB);
						}

					}

					int iquad[4];
					for (int i = 0; i < 3; ++i)
					{
						iquad[0] = i;
						iquad[1] = i+3;
						iquad[2] = ( (i+1) % 3 ) + 3;
						iquad[3] = (i+1) % 3;

						int itri[3];
						for (int j = 0; j < 2; ++j)
						{
							itri[0] = iquad[(2*j + 0) % 4];
							itri[1] = iquad[(2*j + 1) % 4];
							itri[2] = iquad[(2*j + 2) % 4];
						
							for (int i = 0; i < 3; ++i)
							{
								// push vertex coords into vquadtriangles
								vquadtriangles.push_back(vertices[3*itri[i] + 0]);
								vquadtriangles.push_back(vertices[3*itri[i] + 1]);
								vquadtriangles.push_back(vertices[3*itri[i] + 2]);

								// push color rgb into cquadtriangles
								cquadtriangles.push_back(colorR);
								cquadtriangles.push_back(colorG);
								cquadtriangles.push_back(colorB);

								// push barycentric coords into bcquadtriangles
								QVector3D p(vertices[3*( itri[(i+0) % 3] ) + 0], vertices[3*( itri[(i+0) % 3] ) + 1], vertices[3*( itri[(i+0) % 3] ) + 2]);
								QVector3D v1(vertices[3*( itri[(i+1) % 3] ) + 0], vertices[3*( itri[(i+1) % 3] ) + 1], vertices[3*( itri[(i+1) % 3] ) + 2]);
								QVector3D v2(vertices[3*( itri[(i+2) % 3] ) + 0], vertices[3*( itri[(i+2) % 3] ) + 1], vertices[3*( itri[(i+2) % 3] ) + 2]);

								float h = p.distanceToLine(v1, v2-v1);

								for (int n = 0; n < i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
								bcquadtriangles.push_back(h);
								for (int n = 0; n < 2-i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
							}

						}
					}

				}
				else if (elemType == "pyramids" && pElement3D->getType() == ElementType::ELT_PYRA )
				{}
				else if (elemType == "hexahedra" && pElement3D->getType() == ElementType::ELT_HEXA )
				{
					int iquad[4];
					for (int i = 0; i < 6; ++i)
					{
						if (i < 4)
						{
							iquad[0] = i;
							iquad[1] = (i+1) % 4;
							iquad[2] = ( (i+1) % 4 ) + 4;
							iquad[3] = i + 4;
						} else if (i == 4) {
							iquad[0] = 1;
							iquad[1] = 0;
							iquad[2] = 3;
							iquad[3] = 2;
						} else if (i == 5) {
							iquad[0] = 4;
							iquad[1] = 5;
							iquad[2] = 6;
							iquad[3] = 7;
						}

						int itri[3];
						for (int j = 0; j < 2; ++j)
						{
							if (j % 2 == 0)
							{
								itri[0] = iquad[0];
								itri[1] = iquad[1];
								itri[2] = iquad[2];
							} else {
								itri[0] = iquad[2];
								itri[1] = iquad[3];
								itri[2] = iquad[0];
							}

						
							for (int i = 0; i < 3; ++i)
							{
								// push vertex coords into vquadtriangles
								vquadtriangles.push_back(vertices[3*itri[i] + 0]);
								vquadtriangles.push_back(vertices[3*itri[i] + 1]);
								vquadtriangles.push_back(vertices[3*itri[i] + 2]);

								// push color rgb into cquadtriangles
								cquadtriangles.push_back(colorR);
								cquadtriangles.push_back(colorG);
								cquadtriangles.push_back(colorB);

								// push barycentric coords into bcquadtriangles
								QVector3D p(vertices[3*( itri[(i+0) % 3] ) + 0], vertices[3*( itri[(i+0) % 3] ) + 1], vertices[3*( itri[(i+0) % 3] ) + 2]);
								QVector3D v1(vertices[3*( itri[(i+1) % 3] ) + 0], vertices[3*( itri[(i+1) % 3] ) + 1], vertices[3*( itri[(i+1) % 3] ) + 2]);
								QVector3D v2(vertices[3*( itri[(i+2) % 3] ) + 0], vertices[3*( itri[(i+2) % 3] ) + 1], vertices[3*( itri[(i+2) % 3] ) + 2]);

								float h = p.distanceToLine(v1, v2-v1);

								for (int n = 0; n < i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
								bcquadtriangles.push_back(h);
								for (int n = 0; n < 2-i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
							}

						}
					}
				}
			}
		}else{
			vquadtriangles.clear();
			bcquadtriangles.clear();
			cquadtriangles.clear();
		}
	}
}

void ModelDisplayGLWidget::prepare_buffers(const QString& elemType, const QString& state)
{
	prepare_buffers_elements3D(elemType, state);
	prepare_buffers_elements2D(elemType, state);
	prepare_buffers_elements1D(elemType, state);
}

//ELEMENT TYPE DISPLAY =================================================================================

//SECTION VIEW =========================================================================================

void ModelDisplayGLWidget::prepare_buffers_elements1D(Vector3d normal , double origin[3] , int clipSide)
{
		using namespace piper::hbm;

		const Nodes& nodes = m_fem->getNodes();

		const Elements1D& elements1D = m_fem->getElements1D();

		std::vector<float>* pvb = NULL;
		std::vector<float>* pcb = NULL;

		for (Elements1D::const_iterator it = elements1D.begin(); it != elements1D.end(); ++it)
		{
			const Id& id = elements1D.curId(it);

			const Element1D* pElement1D = elements1D.curDef(it);
			
			const ElemDef& elemDef = pElement1D->get();

			if (pElement1D->getType() == ElementType::ELT_BAR)
			{
				pvb = &vlines;
				pcb = &clines;
			}

			if (!pvb || !pcb)
			{
				continue;
			}

			int i = 0;
			
			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getContainer().find(id);
				
				if (iter != nodes.getContainer().end())
				{
					Node* pNode = iter->second;
					double p[] = {pNode->getCoordX(),pNode->getCoordY(),pNode->getCoordZ()};
					double d = plane_equation(normal , origin , p);
					if(clipSide == 1){
						if(d >= 0){
							pvb->push_back(pNode->getCoordX());
							pvb->push_back(pNode->getCoordY());
							pvb->push_back(pNode->getCoordZ());

							pcb->push_back(colorR);
							pcb->push_back(colorG);
							pcb->push_back(colorB);
						}
					}else{
						if(d <= 0){
							pvb->push_back(pNode->getCoordX());
							pvb->push_back(pNode->getCoordY());
							pvb->push_back(pNode->getCoordZ());

							pcb->push_back(colorR);
							pcb->push_back(colorG);
							pcb->push_back(colorB);
						}
					}
				}
				++i;
			}
		}
}

void ModelDisplayGLWidget::prepare_buffers_elements2D(Vector3d normal , double origin[3] , int clipSide)
{
	using namespace piper::hbm;

	const Nodes& nodes = m_fem->getNodes();
	const Elements2D& elements2D = m_fem->getElements2D();

	float vbElem[4*3];
	float vbElem2[4*3];

	int numElementsTriThick = 0, numElementsQuadThick = 0;

	for (Elements2D::const_iterator it = elements2D.begin(); it != elements2D.end(); ++it)
	{
		const Id& id = elements2D.curId(it);

		const Element2D* pElement2D = elements2D.curDef(it);
			
		const ElemDef& elemDef = pElement2D->get();

		int i = 0;
		for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
		{
			const Id& id = *it;

			auto iter = nodes.getContainer().find(id);
				
			if (iter != nodes.getContainer().end())
			{
				Node* pNode = iter->second;

				vbElem[3*i + 0] = pNode->getCoordX();
				vbElem[3*i + 1] = pNode->getCoordY();
				vbElem[3*i + 2] = pNode->getCoordZ();
			}
				
			++i;
		}
		if (pElement2D->getType() == ElementType::ELT_TRI)
		{
			int checker = 0;
			for (int i = 0; i < 3; ++i){
				double p[] = { vbElem[3 * i + 0], vbElem[3 * i + 1], vbElem[3 * i + 2] };
				double d = plane_equation(normal, origin, p);
				if (clipSide == 1){
					if (d < 0){
						checker++;
					}
				}
				else{
					if (d > 0){
						checker++;
					}
				}
			}
			if (checker == 0){
				for (int i = 0; i < 3; ++i)
				{
					// push vertex coords into vtriangles
					vtriangles.push_back(vbElem[3 * i + 0]);
					vtriangles.push_back(vbElem[3 * i + 1]);
					vtriangles.push_back(vbElem[3 * i + 2]);

					// push color rgb into ctriangles
					ctriangles.push_back(colorR);
					ctriangles.push_back(colorG);
					ctriangles.push_back(colorB);

					// push barycentric coords into bctriangles
					QVector3D p(vbElem[3 * ((i + 0) % 3) + 0], vbElem[3 * ((i + 0) % 3) + 1], vbElem[3 * ((i + 0) % 3) + 2]);
					QVector3D v1(vbElem[3 * ((i + 1) % 3) + 0], vbElem[3 * ((i + 1) % 3) + 1], vbElem[3 * ((i + 1) % 3) + 2]);
					QVector3D v2(vbElem[3 * ((i + 2) % 3) + 0], vbElem[3 * ((i + 2) % 3) + 1], vbElem[3 * ((i + 2) % 3) + 2]);

					float h = p.distanceToLine(v1, v2 - v1);

					for (int n = 0; n < i; ++n)
					{
						bctriangles.push_back(0.0);
					}
					bctriangles.push_back(h);
					for (int n = 0; n < 2 - i; ++n)
					{
						bctriangles.push_back(0.0);
					}
				}
			}
		}
		else if (pElement2D->getType() == ElementType::ELT_TRI_THICK)
		{
			++numElementsTriThick;
		}
		else if (pElement2D->getType() == ElementType::ELT_QUAD)
		{
			int ii[3] = { 0, 1, 2};

			for (int tri = 0; tri < 2; ++tri)
			{
				int checker = 0;
				for (int i = 0; i < 3; ++i){
					double p[] = { vbElem[3 * ii[i] + 0], vbElem[3 * ii[i] + 1], vbElem[3 * ii[i] + 2] };
					double d = plane_equation(normal, origin, p);
					if (clipSide == 1){
						if (d < 0){
							checker++;
						}
					}
					else{
						if (d > 0){
							checker++;
						}
					}
				}
				if (checker == 0){
					for (int i = 0; i < 3; ++i)
					{
						// push vertex coords into vquadtriangles
						vquadtriangles.push_back(vbElem[3 * ii[i] + 0]);
						vquadtriangles.push_back(vbElem[3 * ii[i] + 1]);
						vquadtriangles.push_back(vbElem[3 * ii[i] + 2]);

						// push color rgb into cquadtriangles
						cquadtriangles.push_back(colorR);
						cquadtriangles.push_back(colorG);
						cquadtriangles.push_back(colorB);

						// push barycentric coords into bcquadtriangles
						QVector3D p(vbElem[3 * (ii[(i + 0) % 3]) + 0], vbElem[3 * (ii[(i + 0) % 3]) + 1], vbElem[3 * (ii[(i + 0) % 3]) + 2]);
						QVector3D v1(vbElem[3 * (ii[(i + 1) % 3]) + 0], vbElem[3 * (ii[(i + 1) % 3]) + 1], vbElem[3 * (ii[(i + 1) % 3]) + 2]);
						QVector3D v2(vbElem[3 * (ii[(i + 2) % 3]) + 0], vbElem[3 * (ii[(i + 2) % 3]) + 1], vbElem[3 * (ii[(i + 2) % 3]) + 2]);

						float h = p.distanceToLine(v1, v2 - v1);

						for (int n = 0; n < i; ++n)
						{
							bcquadtriangles.push_back(0.0);
						}
						bcquadtriangles.push_back(h);
						for (int n = 0; n < 2 - i; ++n)
						{
							bcquadtriangles.push_back(0.0);
						}
					}
				}
			}
			ii[0] = 2;
			ii[1] = 3;
			ii[2] = 0;
		}
		else if (pElement2D->getType() == ElementType::ELT_QUAD_THICK)
		{
			++numElementsQuadThick;
		}
	}
}

void ModelDisplayGLWidget::prepare_buffers_elements3D(Vector3d normal , double origin[3] , int clipSide)
{
		using namespace piper::hbm;

		const Nodes& nodes = m_fem->getNodes();

		const Elements3D& elements3D = m_fem->getElements3D();

		float vertices[8*3];
		//float colors[8*3];
		for (Elements3D::const_iterator it = elements3D.begin(); it != elements3D.end(); ++it)
		{
			const Id& id = elements3D.curId(it);

			const Element3D* pElement3D = elements3D.curDef(it);
			
			const ElemDef& elemDef = pElement3D->get();

			int i = 0;
			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getContainer().find(id);
				
				if (iter != nodes.getContainer().end())
				{
					Node* pNode = iter->second;

					vertices[3*i + 0] = pNode->getCoordX();
					vertices[3*i + 1] = pNode->getCoordY();
					vertices[3*i + 2] = pNode->getCoordZ();
				}
				
				++i;
			}

			if ( pElement3D->getType() == ElementType::ELT_TETRA )
			{
				for (int i = 0; i < 4; ++i)
				{
					int checker = 0;
					for (int j = 0; j < 3; ++j){
						double p[] = { vertices[((i + j) % 4) * 3 + 0], vertices[((i + j) % 4) * 3 + 1], vertices[((i + j) % 4) * 3 + 2] };
						double d = plane_equation(normal, origin, p);
						if (clipSide == 1){
							if (d < 0){
								checker++;
							}
						}
						else{
							if (d > 0){
								checker++;
							}
						}
					}
					if (checker == 0){
						for (int j = 0; j < 3; ++j)
						{
							// push coords of vertex j of triangle i into vtriangles
							vtriangles.push_back(vertices[((i + j) % 4) * 3 + 0]);
							vtriangles.push_back(vertices[((i + j) % 4) * 3 + 1]);
							vtriangles.push_back(vertices[((i + j) % 4) * 3 + 2]);

							// push barycentric coords into bctriangles
							QVector3D p(vertices[3 * ((i + 0) % 4) + 0], vertices[3 * ((i + 0) % 4) + 1], vertices[3 * ((i + 0) % 4) + 2]);
							QVector3D v1(vertices[3 * ((i + 1) % 4) + 0], vertices[3 * ((i + 1) % 4) + 1], vertices[3 * ((i + 1) % 4) + 2]);
							QVector3D v2(vertices[3 * ((i + 2) % 4) + 0], vertices[3 * ((i + 2) % 4) + 1], vertices[3 * ((i + 2) % 4) + 2]);

							float h = p.distanceToLine(v1, v2 - v1);

							for (int n = 0; n < j; ++n)
							{
								bctriangles.push_back(0.0);
							}
							bctriangles.push_back(h);
							for (int n = 0; n < 2 - j; ++n)
							{
								bctriangles.push_back(0.0);
							}

							// push color rgb of vertex j of triangle i into ctriangles
							ctriangles.push_back(colorR);
							ctriangles.push_back(colorG);
							ctriangles.push_back(colorB);
						}
					}
				}
			}
			else if ( pElement3D->getType() == ElementType::ELT_PENTA )
			{
				int itri[3];

				for (int i = 0; i < 2; ++i)
				{
					itri[0] = i*3;
					itri[1] = i*3 + 1;
					itri[2] = i*3 + 2;

					int checker = 0;
					for (int j = 0; j < 3; ++j){
						double p[] = { vertices[3 * itri[j] + 0], vertices[3 * itri[j] + 1], vertices[3 * itri[j] + 2] };
						double d = plane_equation(normal, origin, p);
						if (clipSide == 1){
							if (d < 0){
								checker++;
							}
						}
						else{
							if (d > 0){
								checker++;
							}
						}
					}

					if (checker == 0){
						for (int j = 0; j < 3; ++j)
						{
							// push coords of vertex j of triangle i into vtriangles
							vtriangles.push_back(vertices[3 * itri[j] + 0]);
							vtriangles.push_back(vertices[3 * itri[j] + 1]);
							vtriangles.push_back(vertices[3 * itri[j] + 2]);

							// push barycentric coords into bctriangles
							QVector3D p(vertices[3 * (itri[(j + 0) % 3]) + 0], vertices[3 * (itri[(j + 0) % 3]) + 1], vertices[3 * (itri[(j + 0) % 3]) + 2]);
							QVector3D v1(vertices[3 * (itri[(j + 1) % 3]) + 0], vertices[3 * (itri[(j + 1) % 3]) + 1], vertices[3 * (itri[(j + 1) % 3]) + 2]);
							QVector3D v2(vertices[3 * (itri[(j + 2) % 3]) + 0], vertices[3 * (itri[(j + 2) % 3]) + 1], vertices[3 * (itri[(j + 2) % 3]) + 2]);

							float h = p.distanceToLine(v1, v2 - v1);

							for (int n = 0; n < j; ++n)
							{
								bctriangles.push_back(0.0);
							}
							bctriangles.push_back(h);
							for (int n = 0; n < 2 - j; ++n)
							{
								bctriangles.push_back(0.0);
							}

							// push color rgb of vertex j of triangle i into ctriangles
							ctriangles.push_back(colorR);
							ctriangles.push_back(colorG);
							ctriangles.push_back(colorB);

						}
					}

				}

				int iquad[4];
				for (int i = 0; i < 3; ++i)
				{
					iquad[0] = i;
					iquad[1] = i+3;
					iquad[2] = ( (i+1) % 3 ) + 3;
					iquad[3] = (i+1) % 3;

					int itri[3];
					for (int j = 0; j < 2; ++j)
					{
						itri[0] = iquad[(2*j + 0) % 4];
						itri[1] = iquad[(2*j + 1) % 4];
						itri[2] = iquad[(2*j + 2) % 4];
						
						int checker = 0;
						for (int i = 0; i < 3; ++i){
							double p[] = { vertices[3 * itri[i] + 0], vertices[3 * itri[i] + 0], vertices[3 * itri[i] + 0] };
							double d = plane_equation(normal, origin, p);
							if (clipSide == 1){
								if (d < 0){
									checker++;
								}
							}
							else{
								if (d > 0){
									checker++;
								}
							}
						}

						if (checker == 0){
							for (int i = 0; i < 3; ++i)
							{
								// push vertex coords into vquadtriangles
								vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
								vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
								vquadtriangles.push_back(vertices[3 * itri[i] + 2]);

								// push color rgb into cquadtriangles
								cquadtriangles.push_back(colorR);
								cquadtriangles.push_back(colorG);
								cquadtriangles.push_back(colorB);

								// push barycentric coords into bcquadtriangles
								QVector3D p(vertices[3 * (itri[(i + 0) % 3]) + 0], vertices[3 * (itri[(i + 0) % 3]) + 1], vertices[3 * (itri[(i + 0) % 3]) + 2]);
								QVector3D v1(vertices[3 * (itri[(i + 1) % 3]) + 0], vertices[3 * (itri[(i + 1) % 3]) + 1], vertices[3 * (itri[(i + 1) % 3]) + 2]);
								QVector3D v2(vertices[3 * (itri[(i + 2) % 3]) + 0], vertices[3 * (itri[(i + 2) % 3]) + 1], vertices[3 * (itri[(i + 2) % 3]) + 2]);

								float h = p.distanceToLine(v1, v2 - v1);

								for (int n = 0; n < i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
								bcquadtriangles.push_back(h);
								for (int n = 0; n < 2 - i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}

							}
						}
					}
				}

			}
			else if ( pElement3D->getType() == ElementType::ELT_PYRA )
			{}
			else if ( pElement3D->getType() == ElementType::ELT_HEXA )
			{
				int iquad[4];
				for (int i = 0; i < 6; ++i)
				{
					if (i < 4)
					{
						iquad[0] = i;
						iquad[1] = (i+1) % 4;
						iquad[2] = ( (i+1) % 4 ) + 4;
						iquad[3] = i + 4;
					} else if (i == 4) {
						iquad[0] = 1;
						iquad[1] = 0;
						iquad[2] = 3;
						iquad[3] = 2;
					} else if (i == 5) {
						iquad[0] = 4;
						iquad[1] = 5;
						iquad[2] = 6;
						iquad[3] = 7;
					}

					int itri[3];
					for (int j = 0; j < 2; ++j)
					{
						if (j % 2 == 0)
						{
							itri[0] = iquad[0];
							itri[1] = iquad[1];
							itri[2] = iquad[2];
						} else {
							itri[0] = iquad[2];
							itri[1] = iquad[3];
							itri[2] = iquad[0];
						}


						int checker = 0;
						for (int i = 0; i < 3; ++i){
							double p[] = { vertices[3 * itri[i] + 0], vertices[3 * itri[i] + 1], vertices[3 * itri[i] + 2] };
							double d = plane_equation(normal, origin, p);
							if (clipSide == 1){
								if (d < 0){
									checker++;
								}
							}
							else{
								if (d > 0){
									checker++;
								}
							}
						}
						
						if (checker == 0){
							for (int i = 0; i < 3; ++i)
							{
								// push vertex coords into vquadtriangles
								vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
								vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
								vquadtriangles.push_back(vertices[3 * itri[i] + 2]);

								// push color rgb into cquadtriangles
								cquadtriangles.push_back(colorR);
								cquadtriangles.push_back(colorG);
								cquadtriangles.push_back(colorB);

								// push barycentric coords into bcquadtriangles
								QVector3D p(vertices[3 * (itri[(i + 0) % 3]) + 0], vertices[3 * (itri[(i + 0) % 3]) + 1], vertices[3 * (itri[(i + 0) % 3]) + 2]);
								QVector3D v1(vertices[3 * (itri[(i + 1) % 3]) + 0], vertices[3 * (itri[(i + 1) % 3]) + 1], vertices[3 * (itri[(i + 1) % 3]) + 2]);
								QVector3D v2(vertices[3 * (itri[(i + 2) % 3]) + 0], vertices[3 * (itri[(i + 2) % 3]) + 1], vertices[3 * (itri[(i + 2) % 3]) + 2]);

								float h = p.distanceToLine(v1, v2 - v1);

								for (int n = 0; n < i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
								bcquadtriangles.push_back(h);
								for (int n = 0; n < 2 - i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
							}
						}

					}
				}

			}
		}

}

void ModelDisplayGLWidget::prepare_buffers(Vector3d normal , double origin[3] , int clipSide)
{
	clear_buffers();
	prepare_buffers_elements3D(normal , origin , clipSide);
	prepare_buffers_elements2D(normal , origin , clipSide);
	prepare_buffers_elements1D(normal , origin , clipSide);
}

double ModelDisplayGLWidget::plane_equation(Vector3d normal, double origin[3], double point[3]){
	double d;
	d = (normal[0] * origin[0]) + (normal[1] * origin[1]) + (normal[2] * origin[2]);
	return ((normal[0] * point[0]) + (normal[1] * point[1]) + (normal[2] * point[2]) - d);
}

void ModelDisplayGLWidget::sectionView(int axis, int side){
	clear_buffers();
	switch (axis){
	case 1:
		prepare_buffers(frame1, f0, side);
		break;
	case 2:
		prepare_buffers(frame2, f0, side);
		break;
	case 3:
		prepare_buffers(frame3, f0, side);
		break;
	}
}

//SECTION VIEW =========================================================================================

//SLICE VIEW =========================================================================================

void ModelDisplayGLWidget::prepare_buffers_elements1D(Vector3d normal, double distance, double origin[3])
{
	using namespace piper::hbm;

	const Nodes& nodes = m_fem->getNodes();

	const Elements1D& elements1D = m_fem->getElements1D();

	std::vector<float>* pvb = NULL;
	std::vector<float>* pcb = NULL;

	for (Elements1D::const_iterator it = elements1D.begin(); it != elements1D.end(); ++it)
	{
		const Id& id = elements1D.curId(it);

		const Element1D* pElement1D = elements1D.curDef(it);

		const ElemDef& elemDef = pElement1D->get();

		if (pElement1D->getType() == ElementType::ELT_BAR)
		{
			pvb = &vlines;
			pcb = &clines;
		}

		if (!pvb || !pcb)
		{
			continue;
		}

		int i = 0;

		for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
		{
			const Id& id = *it;

			auto iter = nodes.getContainer().find(id);

			if (iter != nodes.getContainer().end())
			{
				Node* pNode = iter->second;
				double p[] = { pNode->getCoordX(), pNode->getCoordY(), pNode->getCoordZ() };
				double d = plane_parallel(normal, distance, origin, p, 1);
				double d2 = plane_parallel(normal, distance, origin, p, 0);
				if (d <= 0 && d2 >= 0){
					pvb->push_back(pNode->getCoordX());
					pvb->push_back(pNode->getCoordY());
					pvb->push_back(pNode->getCoordZ());

					pcb->push_back(colorR);
					pcb->push_back(colorG);
					pcb->push_back(colorB);
				}
			}
			++i;
		}
	}
}

void ModelDisplayGLWidget::prepare_buffers_elements2D(Vector3d normal, double distance, double origin[3])
{
	using namespace piper::hbm;

	const Nodes& nodes = m_fem->getNodes();
	const Elements2D& elements2D = m_fem->getElements2D();

	float vbElem[4 * 3];
	float vbElem2[4 * 3];

	int numElementsTriThick = 0, numElementsQuadThick = 0;

	for (Elements2D::const_iterator it = elements2D.begin(); it != elements2D.end(); ++it)
	{
		const Id& id = elements2D.curId(it);

		const Element2D* pElement2D = elements2D.curDef(it);

		const ElemDef& elemDef = pElement2D->get();

		int i = 0;
		for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
		{
			const Id& id = *it;

			auto iter = nodes.getContainer().find(id);

			if (iter != nodes.getContainer().end())
			{
				Node* pNode = iter->second;

				vbElem[3 * i + 0] = pNode->getCoordX();
				vbElem[3 * i + 1] = pNode->getCoordY();
				vbElem[3 * i + 2] = pNode->getCoordZ();
			}

			++i;
		}
		if (pElement2D->getType() == ElementType::ELT_TRI)
		{
			int checker = 0;
			for (int i = 0; i < 3; ++i){
				double p[] = { vbElem[3 * i + 0], vbElem[3 * i + 1], vbElem[3 * i + 2] };
				double d = plane_parallel(normal, distance, origin, p, 1);
				if (d >= 0){
					checker++;
				}
				d = plane_parallel(normal, distance, origin, p, 0);
				if (d <= 0){
					checker++;
				}
			}
			if (checker == 0){
				for (int i = 0; i < 3; ++i)
				{
					// push vertex coords into vtriangles
					vtriangles.push_back(vbElem[3 * i + 0]);
					vtriangles.push_back(vbElem[3 * i + 1]);
					vtriangles.push_back(vbElem[3 * i + 2]);

					// push color rgb into ctriangles
					ctriangles.push_back(colorR);
					ctriangles.push_back(colorG);
					ctriangles.push_back(colorB);

					// push barycentric coords into bctriangles
					QVector3D p(vbElem[3 * ((i + 0) % 3) + 0], vbElem[3 * ((i + 0) % 3) + 1], vbElem[3 * ((i + 0) % 3) + 2]);
					QVector3D v1(vbElem[3 * ((i + 1) % 3) + 0], vbElem[3 * ((i + 1) % 3) + 1], vbElem[3 * ((i + 1) % 3) + 2]);
					QVector3D v2(vbElem[3 * ((i + 2) % 3) + 0], vbElem[3 * ((i + 2) % 3) + 1], vbElem[3 * ((i + 2) % 3) + 2]);

					float h = p.distanceToLine(v1, v2 - v1);

					for (int n = 0; n < i; ++n)
					{
						bctriangles.push_back(0.0);
					}
					bctriangles.push_back(h);
					for (int n = 0; n < 2 - i; ++n)
					{
						bctriangles.push_back(0.0);
					}
				}
			}
		}
		else if (pElement2D->getType() == ElementType::ELT_TRI_THICK)
		{
			++numElementsTriThick;
		}
		else if (pElement2D->getType() == ElementType::ELT_QUAD)
		{
			int ii[3] = { 0, 1, 2 };

			for (int tri = 0; tri < 2; ++tri)
			{
				int checker = 0;
				for (int i = 0; i < 3; ++i){
					double p[] = { vbElem[3 * ii[i] + 0], vbElem[3 * ii[i] + 1], vbElem[3 * ii[i] + 2] };
					double d = plane_parallel(normal, distance, origin, p, 1);
					if (d >= 0){
						checker++;
					}
					d = plane_parallel(normal, distance, origin, p, 0);
					if (d <= 0){
						checker++;
					}
				}
				if (checker == 0){
					for (int i = 0; i < 3; ++i)
					{
						// push vertex coords into vquadtriangles
						vquadtriangles.push_back(vbElem[3 * ii[i] + 0]);
						vquadtriangles.push_back(vbElem[3 * ii[i] + 1]);
						vquadtriangles.push_back(vbElem[3 * ii[i] + 2]);

						// push color rgb into cquadtriangles
						cquadtriangles.push_back(colorR);
						cquadtriangles.push_back(colorG);
						cquadtriangles.push_back(colorB);

						// push barycentric coords into bcquadtriangles
						QVector3D p(vbElem[3 * (ii[(i + 0) % 3]) + 0], vbElem[3 * (ii[(i + 0) % 3]) + 1], vbElem[3 * (ii[(i + 0) % 3]) + 2]);
						QVector3D v1(vbElem[3 * (ii[(i + 1) % 3]) + 0], vbElem[3 * (ii[(i + 1) % 3]) + 1], vbElem[3 * (ii[(i + 1) % 3]) + 2]);
						QVector3D v2(vbElem[3 * (ii[(i + 2) % 3]) + 0], vbElem[3 * (ii[(i + 2) % 3]) + 1], vbElem[3 * (ii[(i + 2) % 3]) + 2]);

						float h = p.distanceToLine(v1, v2 - v1);

						for (int n = 0; n < i; ++n)
						{
							bcquadtriangles.push_back(0.0);
						}
						bcquadtriangles.push_back(h);
						for (int n = 0; n < 2 - i; ++n)
						{
							bcquadtriangles.push_back(0.0);
						}
					}
				}
			}
			ii[0] = 2;
			ii[1] = 3;
			ii[2] = 0;
		}
		else if (pElement2D->getType() == ElementType::ELT_QUAD_THICK)
		{
			++numElementsQuadThick;
		}
	}
}

void ModelDisplayGLWidget::prepare_buffers_elements3D(Vector3d normal, double distance, double origin[3])
{
	using namespace piper::hbm;

	const Nodes& nodes = m_fem->getNodes();

	const Elements3D& elements3D = m_fem->getElements3D();

	float vertices[8 * 3];
	//float colors[8*3];
	for (Elements3D::const_iterator it = elements3D.begin(); it != elements3D.end(); ++it)
	{
		const Id& id = elements3D.curId(it);

		const Element3D* pElement3D = elements3D.curDef(it);

		const ElemDef& elemDef = pElement3D->get();

		int i = 0;
		for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
		{
			const Id& id = *it;

			auto iter = nodes.getContainer().find(id);

			if (iter != nodes.getContainer().end())
			{
				Node* pNode = iter->second;

				vertices[3 * i + 0] = pNode->getCoordX();
				vertices[3 * i + 1] = pNode->getCoordY();
				vertices[3 * i + 2] = pNode->getCoordZ();
			}

			++i;
		}

		if (pElement3D->getType() == ElementType::ELT_TETRA)
		{
			for (int i = 0; i < 4; ++i)
			{
				int checker = 0;
				for (int j = 0; j < 3; ++j){
					double p[] = { vertices[((i + j) % 4) * 3 + 0], vertices[((i + j) % 4) * 3 + 1], vertices[((i + j) % 4) * 3 + 2] };
					double d = plane_parallel(normal, distance, origin, p, 1);
					if (d >= 0){
						checker++;
					}
					d = plane_parallel(normal, distance, origin, p, 0);
					if (d <= 0){
						checker++;
					}
				}
				if (checker == 0){
					for (int j = 0; j < 3; ++j)
					{
						// push coords of vertex j of triangle i into vtriangles
						vtriangles.push_back(vertices[((i + j) % 4) * 3 + 0]);
						vtriangles.push_back(vertices[((i + j) % 4) * 3 + 1]);
						vtriangles.push_back(vertices[((i + j) % 4) * 3 + 2]);

						// push barycentric coords into bctriangles
						QVector3D p(vertices[3 * ((i + 0) % 4) + 0], vertices[3 * ((i + 0) % 4) + 1], vertices[3 * ((i + 0) % 4) + 2]);
						QVector3D v1(vertices[3 * ((i + 1) % 4) + 0], vertices[3 * ((i + 1) % 4) + 1], vertices[3 * ((i + 1) % 4) + 2]);
						QVector3D v2(vertices[3 * ((i + 2) % 4) + 0], vertices[3 * ((i + 2) % 4) + 1], vertices[3 * ((i + 2) % 4) + 2]);

						float h = p.distanceToLine(v1, v2 - v1);

						for (int n = 0; n < j; ++n)
						{
							bctriangles.push_back(0.0);
						}
						bctriangles.push_back(h);
						for (int n = 0; n < 2 - j; ++n)
						{
							bctriangles.push_back(0.0);
						}

						// push color rgb of vertex j of triangle i into ctriangles
						ctriangles.push_back(colorR);
						ctriangles.push_back(colorG);
						ctriangles.push_back(colorB);
					}
				}
			}
		}
		else if (pElement3D->getType() == ElementType::ELT_PENTA)
		{
			int itri[3];

			for (int i = 0; i < 2; ++i)
			{
				itri[0] = i * 3;
				itri[1] = i * 3 + 1;
				itri[2] = i * 3 + 2;

				int checker = 0;
				for (int j = 0; j < 3; ++j){
					double p[] = { vertices[3 * itri[j] + 0], vertices[3 * itri[j] + 1], vertices[3 * itri[j] + 2] };
					double d = plane_parallel(normal, distance, origin, p, 1);
					if (d >= 0){
						checker++;
					}
					d = plane_parallel(normal, distance, origin, p, 0);
					if (d <= 0){
						checker++;
					}
				}

				if (checker == 0){
					for (int j = 0; j < 3; ++j)
					{
						// push coords of vertex j of triangle i into vtriangles
						vtriangles.push_back(vertices[3 * itri[j] + 0]);
						vtriangles.push_back(vertices[3 * itri[j] + 1]);
						vtriangles.push_back(vertices[3 * itri[j] + 2]);

						// push barycentric coords into bctriangles
						QVector3D p(vertices[3 * (itri[(j + 0) % 3]) + 0], vertices[3 * (itri[(j + 0) % 3]) + 1], vertices[3 * (itri[(j + 0) % 3]) + 2]);
						QVector3D v1(vertices[3 * (itri[(j + 1) % 3]) + 0], vertices[3 * (itri[(j + 1) % 3]) + 1], vertices[3 * (itri[(j + 1) % 3]) + 2]);
						QVector3D v2(vertices[3 * (itri[(j + 2) % 3]) + 0], vertices[3 * (itri[(j + 2) % 3]) + 1], vertices[3 * (itri[(j + 2) % 3]) + 2]);

						float h = p.distanceToLine(v1, v2 - v1);

						for (int n = 0; n < j; ++n)
						{
							bctriangles.push_back(0.0);
						}
						bctriangles.push_back(h);
						for (int n = 0; n < 2 - j; ++n)
						{
							bctriangles.push_back(0.0);
						}

						// push color rgb of vertex j of triangle i into ctriangles
						ctriangles.push_back(colorR);
						ctriangles.push_back(colorG);
						ctriangles.push_back(colorB);

					}
				}

			}

			int iquad[4];
			for (int i = 0; i < 3; ++i)
			{
				iquad[0] = i;
				iquad[1] = i + 3;
				iquad[2] = ((i + 1) % 3) + 3;
				iquad[3] = (i + 1) % 3;

				int itri[3];
				for (int j = 0; j < 2; ++j)
				{
					itri[0] = iquad[(2 * j + 0) % 4];
					itri[1] = iquad[(2 * j + 1) % 4];
					itri[2] = iquad[(2 * j + 2) % 4];

					int checker = 0;
					for (int i = 0; i < 3; ++i){
						double p[] = { vertices[3 * itri[i] + 0], vertices[3 * itri[i] + 0], vertices[3 * itri[i] + 0] };
						double d = plane_parallel(normal, distance, origin, p, 1);
						if (d >= 0){
							checker++;
						}
						d = plane_parallel(normal, distance, origin, p, 0);
						if (d <= 0){
							checker++;
						}
					}

					if (checker == 0){
						for (int i = 0; i < 3; ++i)
						{
							// push vertex coords into vquadtriangles
							vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
							vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
							vquadtriangles.push_back(vertices[3 * itri[i] + 2]);

							// push color rgb into cquadtriangles
							cquadtriangles.push_back(colorR);
							cquadtriangles.push_back(colorG);
							cquadtriangles.push_back(colorB);

							// push barycentric coords into bcquadtriangles
							QVector3D p(vertices[3 * (itri[(i + 0) % 3]) + 0], vertices[3 * (itri[(i + 0) % 3]) + 1], vertices[3 * (itri[(i + 0) % 3]) + 2]);
							QVector3D v1(vertices[3 * (itri[(i + 1) % 3]) + 0], vertices[3 * (itri[(i + 1) % 3]) + 1], vertices[3 * (itri[(i + 1) % 3]) + 2]);
							QVector3D v2(vertices[3 * (itri[(i + 2) % 3]) + 0], vertices[3 * (itri[(i + 2) % 3]) + 1], vertices[3 * (itri[(i + 2) % 3]) + 2]);

							float h = p.distanceToLine(v1, v2 - v1);

							for (int n = 0; n < i; ++n)
							{
								bcquadtriangles.push_back(0.0);
							}
							bcquadtriangles.push_back(h);
							for (int n = 0; n < 2 - i; ++n)
							{
								bcquadtriangles.push_back(0.0);
							}

						}
					}
				}
			}

		}
		else if (pElement3D->getType() == ElementType::ELT_PYRA)
		{
		}
		else if (pElement3D->getType() == ElementType::ELT_HEXA)
		{
			int iquad[4];
			for (int i = 0; i < 6; ++i)
			{
				if (i < 4)
				{
					iquad[0] = i;
					iquad[1] = (i + 1) % 4;
					iquad[2] = ((i + 1) % 4) + 4;
					iquad[3] = i + 4;
				}
				else if (i == 4) {
					iquad[0] = 1;
					iquad[1] = 0;
					iquad[2] = 3;
					iquad[3] = 2;
				}
				else if (i == 5) {
					iquad[0] = 4;
					iquad[1] = 5;
					iquad[2] = 6;
					iquad[3] = 7;
				}

				int itri[3];
				for (int j = 0; j < 2; ++j)
				{
					if (j % 2 == 0)
					{
						itri[0] = iquad[0];
						itri[1] = iquad[1];
						itri[2] = iquad[2];
					}
					else {
						itri[0] = iquad[2];
						itri[1] = iquad[3];
						itri[2] = iquad[0];
					}


					int checker = 0;
					for (int i = 0; i < 3; ++i){
						double p[] = { vertices[3 * itri[i] + 0], vertices[3 * itri[i] + 1], vertices[3 * itri[i] + 2] };
						double d = plane_parallel(normal, distance, origin, p, 1);
						if (d >= 0){
							checker++;
						}
						d = plane_parallel(normal, distance, origin, p, 0);
						if (d <= 0){
							checker++;
						}
					}

					if (checker == 0){
						for (int i = 0; i < 3; ++i)
						{
							// push vertex coords into vquadtriangles
							vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
							vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
							vquadtriangles.push_back(vertices[3 * itri[i] + 2]);

							// push color rgb into cquadtriangles
							cquadtriangles.push_back(colorR);
							cquadtriangles.push_back(colorG);
							cquadtriangles.push_back(colorB);

							// push barycentric coords into bcquadtriangles
							QVector3D p(vertices[3 * (itri[(i + 0) % 3]) + 0], vertices[3 * (itri[(i + 0) % 3]) + 1], vertices[3 * (itri[(i + 0) % 3]) + 2]);
							QVector3D v1(vertices[3 * (itri[(i + 1) % 3]) + 0], vertices[3 * (itri[(i + 1) % 3]) + 1], vertices[3 * (itri[(i + 1) % 3]) + 2]);
							QVector3D v2(vertices[3 * (itri[(i + 2) % 3]) + 0], vertices[3 * (itri[(i + 2) % 3]) + 1], vertices[3 * (itri[(i + 2) % 3]) + 2]);

							float h = p.distanceToLine(v1, v2 - v1);

							for (int n = 0; n < i; ++n)
							{
								bcquadtriangles.push_back(0.0);
							}
							bcquadtriangles.push_back(h);
							for (int n = 0; n < 2 - i; ++n)
							{
								bcquadtriangles.push_back(0.0);
							}
						}
					}

				}
			}

		}
	}

}

void ModelDisplayGLWidget::prepare_buffers(Vector3d normal, double distance, double origin[3])
{
	clear_buffers();
	prepare_buffers_elements3D(normal, distance, origin);
	prepare_buffers_elements2D(normal, distance, origin);
	prepare_buffers_elements1D(normal, distance, origin);
}

double ModelDisplayGLWidget::plane_parallel(Vector3d normal, double distance, double origin[3], double point[3], bool side){
	double nbar = sqrt((normal[0] * normal[0]) + (normal[1] * normal[1]) + (normal[2] * normal[2]));
	double p[3];
	if (side){
		p[0] = origin[0] + ((distance*normal[0]) / nbar);				p[1] = origin[1] + ((distance*normal[1]) / nbar);				p[2] = origin[2] + ((distance*normal[2]) / nbar);
	}
	else{
		p[0] = origin[0] - ((distance*normal[0]) / nbar);				p[1] = origin[1] - ((distance*normal[1]) / nbar);				p[2] = origin[2] - ((distance*normal[2]) / nbar);
	}
	return (normal[0] * (point[0] - p[0]) + normal[1] * (point[1] - p[1]) + normal[2] * (point[2] - p[2]));
}

void ModelDisplayGLWidget::sliceView(int axis, int distance){
	clear_buffers();
	switch (axis){
	case 1:
		prepare_buffers(frame1, distance, f0);
		break;
	case 2:
		prepare_buffers(frame2, distance, f0);
		break;
	case 3:
		prepare_buffers(frame3, distance, f0);
		break;
	}
}

//SLICE VIEW =========================================================================================

void ModelDisplayGLWidget::render_model_buffers()
{
		m_program->enableAttributeArray(m_posAttr);
		m_program->enableAttributeArray(m_colAttr);

		m_program->setUniformValue(m_quadTri, 0);

		// render GL_LINES

		m_program->setAttributeArray(m_posAttr, GL_FLOAT, vlines.data(), 3);
		m_program->setAttributeArray(m_colAttr, GL_FLOAT, clines.data(), 3);

		std::vector<float>::size_type numLineVertices = vlines.size() / 3;
		glDrawArrays(GL_LINES, 0, numLineVertices);

		// render GL_TRIANGLES
		m_program->enableAttributeArray(m_barycentric);
		m_program->setAttributeArray(m_posAttr, GL_FLOAT, vtriangles.data(), 3);
		m_program->setAttributeArray(m_colAttr, GL_FLOAT, ctriangles.data(), 3);
		m_program->setAttributeArray(m_barycentric, GL_FLOAT, bctriangles.data(), 3);

		std::vector<float>::size_type numTriangleVertices = vtriangles.size() / 3;
		glDrawArrays(GL_TRIANGLES, 0, numTriangleVertices);

		m_program->disableAttributeArray(m_barycentric);
		
		// render GL_TRIANGLES for quads

		m_program->enableAttributeArray(m_barycentric);
		m_program->setAttributeArray(m_posAttr, GL_FLOAT, vquadtriangles.data(), 3);
		m_program->setAttributeArray(m_colAttr, GL_FLOAT, cquadtriangles.data(), 3);
		m_program->setAttributeArray(m_barycentric, GL_FLOAT, bcquadtriangles.data(), 3);
		m_program->setUniformValue(m_quadTri, 1);

		std::vector<float>::size_type numQuadTriangleVertices = vquadtriangles.size() / 3;
		glDrawArrays(GL_TRIANGLES, 0, numQuadTriangleVertices);

		m_program->disableAttributeArray(m_barycentric);



		// render wireframes in black
		m_program->disableAttributeArray(m_colAttr);
		m_program->disableAttributeArray(m_posAttr);
}

void ModelDisplayGLWidget::cleanup()
{
	m_program->release();
	delete m_program;
	m_program = 0;
}

#ifdef FEATURE_COORD_FRAMES

void ModelDisplayGLWidget::PushSelectedCoordFrame(unsigned int frame_id,bool frame_state)
{
		std::vector<float>* pcoordframebuffer = NULL;
		std::vector<float>* pcb = NULL;
		unsigned int frame_begin, frame_end;
		

		if (m_fem->getNbFrames() > 0) {

			//std::cout << "Nb of  frames: " << m_fem->getNbFrames() << "\r\n";
			pcoordframebuffer = &vaxis;
			pcb = &caxis;  

			const Frames& coordframes = m_fem->getFrames();
			for (Frames::const_iterator it = coordframes.begin(); it != coordframes.end(); ++it)
			{

				const Id& id = coordframes.curId(it);
				if(id == frame_id )
				{

                    if(frame_state == true)
					{
						const Frame* pFrame = coordframes.curDef(it);
   
						//Get Origin
						const Id& originId = pFrame->getOriginId();
						Node const& nodeorigin = m_fem->getNode(originId);

						//Get First dir
						const Id& firstdirid = pFrame->getFirstDirectionId();
						Node const& nodefirstdir = m_fem->getNode(firstdirid);

						//Get Second point in plane
						const Id& seconddirid = pFrame->getPlaneId();
						Node const& nodeseconddir= m_fem->getNode(seconddirid);

						Vector3d First((nodefirstdir.getCoordX() - nodeorigin.getCoordX()) , (nodefirstdir.getCoordY() - nodeorigin.getCoordX()),(nodefirstdir.getCoordZ() - nodeorigin.getCoordX() ));	
						Vector3d Second((nodeseconddir.getCoordX() - nodeorigin.getCoordX()) , (nodeseconddir.getCoordY() - nodeorigin.getCoordX()),(nodeseconddir.getCoordZ() - nodeorigin.getCoordX() ));

						//Get Third Direction
						Vector3d Third = First.cross(Second);

						//Get Second Dir
						Second = Third.cross(First);
					
						//Scale according to widget window
						int widget_width = size().width();
						First.normalize();
						Second.normalize();
						Third.normalize();

						First *= (widget_width*frameLineLength);
						Second *= (widget_width*frameLineLength);
						Third *= (widget_width*frameLineLength);

						//Push Origin -1
						pcoordframebuffer->push_back(nodeorigin.getCoordX());
						pcoordframebuffer->push_back(nodeorigin.getCoordY());
						pcoordframebuffer->push_back(nodeorigin.getCoordZ());

						// Push R
						pcb->push_back(1.0);
						pcb->push_back(0);
						pcb->push_back(0);  

						//Push First Direction
						pcoordframebuffer->push_back(nodeorigin.getCoordX() + First.x());
						pcoordframebuffer->push_back(nodeorigin.getCoordY() + First.y());
						pcoordframebuffer->push_back(nodeorigin.getCoordZ() + First.z());

						pcb->push_back(1.0);
						pcb->push_back(0);
						pcb->push_back(0);  

				
						//Push Origin - 2
						pcoordframebuffer->push_back(nodeorigin.getCoordX());
						pcoordframebuffer->push_back(nodeorigin.getCoordY());
						pcoordframebuffer->push_back(nodeorigin.getCoordZ());

						//Push G
						pcb->push_back(0);
						pcb->push_back(1.0);
						pcb->push_back(0);  

						//Push Second Direction
						pcoordframebuffer->push_back(nodeorigin.getCoordX() + Second.x());
						pcoordframebuffer->push_back(nodeorigin.getCoordY() + Second.y());
						pcoordframebuffer->push_back(nodeorigin.getCoordZ() + Second.z());

						pcb->push_back(0);
						pcb->push_back(1.0);
						pcb->push_back(0);  

						//Push Origin - 3
						pcoordframebuffer->push_back(nodeorigin.getCoordX());
						pcoordframebuffer->push_back(nodeorigin.getCoordY());
						pcoordframebuffer->push_back(nodeorigin.getCoordZ());
					
						//Push B
						pcb->push_back(0);
						pcb->push_back(0);
						pcb->push_back(1.0); 

						//Push third Direction
						pcoordframebuffer->push_back(nodeorigin.getCoordX() + Third.x());
						pcoordframebuffer->push_back(nodeorigin.getCoordY() + Third.y());
						pcoordframebuffer->push_back(nodeorigin.getCoordZ() + Third.z());

						pcb->push_back(0);
						pcb->push_back(0);
						pcb->push_back(1.0); 
				
						// CLIPPING ===========================================

						f0[0] =  nodeorigin.getCoordX();		f0[1] =  nodeorigin.getCoordY();		f0[2] =  nodeorigin.getCoordZ();
						f1[0] =  nodefirstdir.getCoordX();		f1[1] =  nodefirstdir.getCoordY();		f1[2] =  nodefirstdir.getCoordZ();
						f2[0] =  nodeseconddir.getCoordX();		f2[1] =  nodeseconddir.getCoordY();		f2[2] =  nodeseconddir.getCoordZ();
						f3[0] =  Third.x();						f3[1] =  Third.y();						f3[2] =  Third.z();



						frame1 = First;		frame2 = Second;	frame3 = Third;

						// CLIPPING ===========================================

#ifdef DEBUG_COORDFRAMES
						std::cout << "Origin coordx " << nodeorigin.getCoordX() << "\r\n";
						std::cout << "Origin coordy " << nodeorigin.getCoordX() << "\r\n";
						std::cout << "Origin coordz " << nodeorigin.getCoordX() << "\r\n";  
				
						std::cout << "First Direction coordx " << First.getCoordX() << "\r\n";
						std::cout << "First Direction coordy " << First.getCoordY() << "\r\n";  
						std::cout << "First Direction coordx " << First.getCoordZ() << "\r\n";

						std::cout << "Second Direction coordy " << Second.getCoordX() << "\r\n";
						std::cout << "Second Direction coordz " << Second.getCoordY() << "\r\n";  
						std::cout << "Second Direction coordx " << Second.getCoordZ() << "\r\n";

						std::cout << "Third Direction coordy " << Third.getCoordX() << "\r\n";
						std::cout << "Third Direction coordz " << Third.getCoordY() << "\r\n"; 
						std::cout << "Third Direction coordz " << Third.getCoordZ() << "\r\n";  
#endif
					
					}

                    if(frame_state == false)
					{
						//TODO: Improve frame clearing
						//frame_begin = pcoordframebuffer->begin() + frame_id*18;
						//frame_end = frame_begin + 18;
						//pcoordframebuffer->erase(pcoordframebuffer->begin() + frame_id*18 , pcoordframebuffer->begin() + frame_id*18 + 19 );
						vaxis.clear();
						caxis.clear();
					}
				}

			}

		}

 }

 void ModelDisplayGLWidget::RenderCoordFrames()
{
		m_program->enableAttributeArray(m_posAttr);
		m_program->enableAttributeArray(m_colAttr);
		
		//Change line width
		glLineWidth(frameLineWidth);
		m_program->setAttributeArray(m_posAttr, GL_FLOAT, vaxis.data(), 3);
		m_program->setAttributeArray(m_colAttr, GL_FLOAT, caxis.data(), 3);
		std::vector<float>::size_type numLineVertices2 = vaxis.size() / 3;
		glDrawArrays(GL_LINES, 0, numLineVertices2);  
		
		//Reset line width
		//glLineWidth(1.f);
		
		// render wireframes in black -- not sure about the two statements below.
		//m_program->disableAttributeArray(m_colAttr);
		//m_program->disableAttributeArray(m_posAttr);
}

#endif

void ModelDisplayGLWidget::read_contour_file()
{
	std::string filename = "Contour_Input.txt";
	FEModel* femodel;
	const int MAXLEN = 512;//
	char line[MAXLEN];//
	std::vector<float>* pcoordcontourbuffer = NULL;
	std::vector<float>* ccoordcontourbuffer = NULL;
	pcoordcontourbuffer = &vpoints;
	ccoordcontourbuffer = &cpoints;
	std::ifstream k_file(filename);//
	enum parser_state_t { INIT, READPOINT, READPLANE, READCOORD, READCIRCLE, READPOLY, READCUBIC };
	enum parser_state_t parser_state = INIT;
	int i=0,j=0,k=0;
	std::map<int,Node*> hash_point; //
	//map<int,Plane*> contour_plane;
	std::vector<Node*> p_vec;
	std::streampos pos;
	bool poly = false;
	int iii =0;
	while(!k_file.eof()) //
	{
		if(poly)
		{
			k_file.seekg(pos);
			p_vec.clear();
		}
		k_file.getline(line, MAXLEN, '\n');
		
		if (line[0] == '*') {				// state change (new section)
			poly = false;
			if (!strcmp(line+1, "POINT"))
			{
				parser_state = READPOINT;
			}
			else
			{
				std::ofstream initt("init.txt");
			}
		} 
		else if (line[0] == '$')
		{		// comments (ignore)
		} 
		else {// read data
			switch (parser_state)
			{
			case READPOINT:
				{
					int point_id; //
					double x, y, z; //
					std::istringstream iss_line(line); //
					iss_line >> point_id >> x >> y >> z; //
					//std::cout << x << y << z << "\r\n";
					pcoordcontourbuffer->push_back(-x);
					pcoordcontourbuffer->push_back(-y);
					pcoordcontourbuffer->push_back(-z);
					ccoordcontourbuffer->push_back(1);
					ccoordcontourbuffer->push_back(0);
					ccoordcontourbuffer->push_back(0);
					iii++;
					Id newid = Node::getIdfromIdFormat( IdFormat( "Contour_Nodes", point_id));
					std::ofstream node_piperid("piperid.txt");
					node_piperid << newid  << "endl" << point_id ;
					node_piperid.close();
					Node* newnode = new Node(newid,x,y,z);
					try{
						throw "error";
					femodel->set<Node> (newnode);
					}catch(const char *e){
						std::ofstream error_t("hello.txt");
						error_t << "aay error";
					}
					hash_point.insert(std::pair<int,Node*>(point_id,newnode)); //
					break;
				}
			}
		}
	}
}

void ModelDisplayGLWidget::readContourFile(){
	Metadata& m_meta = Context::instance().model().metadata(); //shortcut
	Context::log() << QStringLiteral("Checking model...") << endl;
	m_meta.read_contour("Contour_Input.txt", &vec_node_new, &contour_plane_new, &vec_spline_new, &contour_map, &m_meta.m_hbm_contours);
}

void ModelDisplayGLWidget::repositioning(){
	//std::cout << "Repos started \n";

	FEModel const& fem = Context::instance().model().fem(); //shortcut
	FEModel& fem1 = Context::instance().model().fem(); //shortcut



	/* Repositioning */

	float angle = 58.44;

	Entity const& entity = Context::instance().model().metadata().entity("hip_set");
	std::set<Id> sidnodes; //stores node ids in a set
	sidnodes = repo.getnodesbypart(entity, sidnodes, fem);

	Entity const& entity2 = Context::instance().model().metadata().entity("lower_leg");
	std::set<Id> tempselector;
	tempselector = repo.getnodesbypart(entity2, tempselector, fem);

	act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1);
}

void ModelDisplayGLWidget::renderContours(){
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);

	//Change line width
	glLineWidth(contourLineWidth);
	//render contour points
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, vpoints.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, cpoints.data(), 3);
	std::vector<float>::size_type numLineVerticess = vpoints.size() / 3;
	glDrawArrays(GL_LINE_STRIP, 0, numLineVerticess);
}

void ModelDisplayGLWidget::updateContours(){
	Metadata& m_meta = Context::instance().model().metadata(); //shortcut
	m_meta.update_contours(&contour_map, &m_meta.m_hbm_contours);
	vpoints.clear();
}

void ModelDisplayGLWidget::contourDisplay(int body_region , int contour_no){
	Metadata& m_meta = Context::instance().model().metadata(); //shortcut

	 if(!Context::instance().model().empty()) {		 
		
		Metadata& m_meta = Context::instance().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		int i = 0;

		std::vector<float>* pcoordcontourbuffer = NULL;
		std::vector<float>* ccoordcontourbuffer = NULL;
		pcoordcontourbuffer = &vpoints;
		ccoordcontourbuffer = &cpoints;

		std::vector<piper::hbm::Contour*> bodyRegion;
		switch(body_region){
			case 1:		bodyRegion = m_meta.m_hbm_contours.Right_Foot;	break;
			case 2:		bodyRegion = m_meta.m_hbm_contours.Left_Foot;	break;
			case 3:		bodyRegion = m_meta.m_hbm_contours.Right_Ankle_to_Calf;	break;
			case 4:		bodyRegion = m_meta.m_hbm_contours.Left_Ankle_to_Calf;	break;
			case 5:		bodyRegion = m_meta.m_hbm_contours.Right_Knee_lower;	break;
			case 6:		bodyRegion = m_meta.m_hbm_contours.Left_Knee_lower;	break;
			case 7:		bodyRegion = m_meta.m_hbm_contours.Right_Knee_upper;	break;
			case 8:		bodyRegion = m_meta.m_hbm_contours.Left_Knee_upper;	break;
			case 9:		bodyRegion = m_meta.m_hbm_contours.Right_Thigh;	break;
			case 10:	bodyRegion = m_meta.m_hbm_contours.Left_Thigh;	break;
			case 11:	bodyRegion = m_meta.m_hbm_contours.Hip;	break;
			case 12:	bodyRegion = m_meta.m_hbm_contours.Abdomen;	break;
			case 13:	bodyRegion = m_meta.m_hbm_contours.Thorax;	break;
			case 14:	bodyRegion = m_meta.m_hbm_contours.Neck;	break;
			case 15:	bodyRegion = m_meta.m_hbm_contours.Head;	break;
			case 16:	bodyRegion = m_meta.m_hbm_contours.Right_Palm;	break;
			case 17:	bodyRegion = m_meta.m_hbm_contours.Left_Palm;	break;
			case 18:	bodyRegion = m_meta.m_hbm_contours.Right_Forearm;	break;
			case 19:	bodyRegion = m_meta.m_hbm_contours.Left_Forearm;	break;
			case 20:	bodyRegion = m_meta.m_hbm_contours.Right_Elbow_lower;	break;
			case 21:	bodyRegion = m_meta.m_hbm_contours.Left_Elbow_lower;	break;
			case 22:	bodyRegion = m_meta.m_hbm_contours.Right_Elbow_upper;	break;
			case 23:	bodyRegion = m_meta.m_hbm_contours.Left_Elbow_upper;	break;
			case 24:	bodyRegion = m_meta.m_hbm_contours.Right_Biceps;	break;
			case 25:	bodyRegion = m_meta.m_hbm_contours.Left_Biceps;	break;
			case 26:	bodyRegion = m_meta.m_hbm_contours.Right_biceps_to_shoulder;	break;
			case 27:	bodyRegion = m_meta.m_hbm_contours.Left_biceps_to_shoulder;	break;
			case 28:	bodyRegion = m_meta.m_hbm_contours.Hip_right;	break;
			case 29:	bodyRegion = m_meta.m_hbm_contours.Hip_left;	break;
			case 30:	bodyRegion = m_meta.m_hbm_contours.Keypoints;	break;
			case 31:	bodyRegion = m_meta.m_hbm_contours.Right_Abdomen;	break;
			case 32:	bodyRegion = m_meta.m_hbm_contours.Left_Abdomen;	break;
			case 33:	bodyRegion = m_meta.m_hbm_contours.Right_Thorax;	break;
			case 34:	bodyRegion = m_meta.m_hbm_contours.Left_Thorax;	break;
		}
		if(bodyRegion.size()){
			float x , y , z;
			if (contour_no == NULL){
				for (std::vector<piper::hbm::Contour*>::iterator it = bodyRegion.begin(); it != bodyRegion.end(); ++it){
					int j = 0;
					int contouroriginstr = bodyRegion.at(i)->contid;
					if (bodyRegion.at(i)->contour_points.size()){
						int flag = 0; 
						for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(i)->contour_points.begin(); itt != bodyRegion.at(i)->contour_points.end(); ++itt){
							x = bodyRegion.at(i)->contour_points.at(j)->getCoordX();
							y = bodyRegion.at(i)->contour_points.at(j)->getCoordY();
							z = bodyRegion.at(i)->contour_points.at(j)->getCoordZ();
							pcoordcontourbuffer->push_back(-x);
							pcoordcontourbuffer->push_back(-y);
							pcoordcontourbuffer->push_back(-z);
							ccoordcontourbuffer->push_back(1);
							ccoordcontourbuffer->push_back(0);
							ccoordcontourbuffer->push_back(0);
							flag++;
							j++;
						}
					}
					else{
						Context::log() << "Empty" << endl;
					}
					i++;
				}
				renderContours();
				//vpoints.clear();
			}
			else{
				if (bodyRegion.at(contour_no)->contour_points.size()){
					int flag = 0;
					int j = 0;
					for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(contour_no)->contour_points.begin(); itt != bodyRegion.at(contour_no)->contour_points.end(); ++itt){
						x = bodyRegion.at(contour_no)->contour_points.at(j)->getCoordX();
						y = bodyRegion.at(contour_no)->contour_points.at(j)->getCoordY();
						z = bodyRegion.at(contour_no)->contour_points.at(j)->getCoordZ();
						pcoordcontourbuffer->push_back(-x);
						pcoordcontourbuffer->push_back(-y);
						pcoordcontourbuffer->push_back(-z);
						if (j < 9){
							contourPoints[j] = -x;
							contourPoints[j + 1] = -y;
							contourPoints[j + 2] = -z;
							j = j + 3;
						}
						ccoordcontourbuffer->push_back(1);
						ccoordcontourbuffer->push_back(0);
						ccoordcontourbuffer->push_back(0);
						flag++;
					}
					renderContours();
					contourFrames(contourPoints);
				}
				else{
					Context::log() << "Empty" << endl;
				}
				//vpoints.clear();
			}
		}
   }
}

void ModelDisplayGLWidget::entityModelDisplay(std::string entity_name){
	using namespace piper::hbm;

	clear_buffers();

	if (!Context::instance().model().empty()) {
		Metadata::EntityCont const& entities = Context::instance().model().metadata().entities();

		int numElementsTriThick = 0, numElementsQuadThick = 0;

		float vbElem[4 * 3];
		float vbElem2[4 * 3];

		for (auto it = entities.begin(); it != entities.end(); ++it) {
			if (entity_name == "ALL" || entity_name == it->second.name()){
				VId const& container = it->second.getEnvelopNodes(*m_fem);
				int j = 0;
				for (auto itt = container.begin(); itt != container.end(); ++itt) {

					// 2D ELEMENT /////////////////////////////////////////////////////////////////////////////////////////////////////////////
					const Element2D pElement2D = m_fem->getElement2D(container.at(j));
					const ElemDef& elemDef = pElement2D.get();
					int i = 0;
					for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
					{
						const Id& id = *it;

						auto pNode = m_fem->getNode(id);

						vbElem[3 * i + 0] = pNode.getCoordX();
						vbElem[3 * i + 1] = pNode.getCoordY();
						vbElem[3 * i + 2] = pNode.getCoordZ();

						++i;
					}

					if (pElement2D.getType() == ElementType::ELT_TRI)
					{
						for (int i = 0; i < 3; ++i)
						{
							// push vertex coords into vtriangles
							vtriangles.push_back(vbElem[3 * i + 0]);
							vtriangles.push_back(vbElem[3 * i + 1]);
							vtriangles.push_back(vbElem[3 * i + 2]);

							// push color rgb into ctriangles
							ctriangles.push_back(colorR);
							ctriangles.push_back(colorG);
							ctriangles.push_back(colorB);

							// push barycentric coords into bctriangles
							QVector3D p(vbElem[3 * ((i + 0) % 3) + 0], vbElem[3 * ((i + 0) % 3) + 1], vbElem[3 * ((i + 0) % 3) + 2]);
							QVector3D v1(vbElem[3 * ((i + 1) % 3) + 0], vbElem[3 * ((i + 1) % 3) + 1], vbElem[3 * ((i + 1) % 3) + 2]);
							QVector3D v2(vbElem[3 * ((i + 2) % 3) + 0], vbElem[3 * ((i + 2) % 3) + 1], vbElem[3 * ((i + 2) % 3) + 2]);

							float h = p.distanceToLine(v1, v2 - v1);

							for (int n = 0; n < i; ++n)
							{
								bctriangles.push_back(0.0);
							}
							bctriangles.push_back(h);
							for (int n = 0; n < 2 - i; ++n)
							{
								bctriangles.push_back(0.0);
							}
						}
					}
					else if (pElement2D.getType() == ElementType::ELT_TRI_THICK)
					{
						++numElementsTriThick;
					}
					else if (pElement2D.getType() == ElementType::ELT_QUAD)
					{
						int ii[3] = { 0, 1, 2 };

						for (int tri = 0; tri < 2; ++tri)
						{
							for (int i = 0; i < 3; ++i)
							{
								// push vertex coords into vquadtriangles
								vquadtriangles.push_back(vbElem[3 * ii[i] + 0]);
								vquadtriangles.push_back(vbElem[3 * ii[i] + 1]);
								vquadtriangles.push_back(vbElem[3 * ii[i] + 2]);

								// push color rgb into cquadtriangles
								cquadtriangles.push_back(colorR);
								cquadtriangles.push_back(colorG);
								cquadtriangles.push_back(colorB);

								// push barycentric coords into bcquadtriangles
								QVector3D p(vbElem[3 * (ii[(i + 0) % 3]) + 0], vbElem[3 * (ii[(i + 0) % 3]) + 1], vbElem[3 * (ii[(i + 0) % 3]) + 2]);
								QVector3D v1(vbElem[3 * (ii[(i + 1) % 3]) + 0], vbElem[3 * (ii[(i + 1) % 3]) + 1], vbElem[3 * (ii[(i + 1) % 3]) + 2]);
								QVector3D v2(vbElem[3 * (ii[(i + 2) % 3]) + 0], vbElem[3 * (ii[(i + 2) % 3]) + 1], vbElem[3 * (ii[(i + 2) % 3]) + 2]);

								float h = p.distanceToLine(v1, v2 - v1);

								for (int n = 0; n < i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
								bcquadtriangles.push_back(h);
								for (int n = 0; n < 2 - i; ++n)
								{
									bcquadtriangles.push_back(0.0);
								}
							}
							ii[0] = 2;
							ii[1] = 3;
							ii[2] = 0;
						}

					}
					else if (pElement2D.getType() == ElementType::ELT_QUAD_THICK)
					{
						++numElementsQuadThick;
					}
					// 2D ELEMENT /////////////////////////////////////////////////////////////////////////////////////////////////////////////

					// 3D ELEMENT /////////////////////////////////////////////////////////////////////////////////////////////////////////////
					const Element3D pElement3D = m_fem->getElement3D(container.at(j));

					const ElemDef& elemDef3D = pElement3D.get();
					float vertices[8 * 3];
					i = 0;
					for (ElemDef::const_iterator it = elemDef3D.begin(); it != elemDef3D.end(); ++it)
					{
						const Id& id = *it;

						auto pNode = m_fem->getNode(id);

						vertices[3 * i + 0] = pNode.getCoordX();
						vertices[3 * i + 1] = pNode.getCoordY();
						vertices[3 * i + 2] = pNode.getCoordZ();

						++i;
					}

					if (pElement3D.getType() == ElementType::ELT_TETRA)
					{
						for (int i = 0; i < 4; ++i)
						{
							for (int j = 0; j < 3; ++j)
							{
								// push coords of vertex j of triangle i into vtriangles
								vtriangles.push_back(vertices[((i + j) % 4) * 3 + 0]);
								vtriangles.push_back(vertices[((i + j) % 4) * 3 + 1]);
								vtriangles.push_back(vertices[((i + j) % 4) * 3 + 2]);

								// push barycentric coords into bctriangles
								QVector3D p(vertices[3 * ((i + 0) % 4) + 0], vertices[3 * ((i + 0) % 4) + 1], vertices[3 * ((i + 0) % 4) + 2]);
								QVector3D v1(vertices[3 * ((i + 1) % 4) + 0], vertices[3 * ((i + 1) % 4) + 1], vertices[3 * ((i + 1) % 4) + 2]);
								QVector3D v2(vertices[3 * ((i + 2) % 4) + 0], vertices[3 * ((i + 2) % 4) + 1], vertices[3 * ((i + 2) % 4) + 2]);

								float h = p.distanceToLine(v1, v2 - v1);

								for (int n = 0; n < j; ++n)
								{
									bctriangles.push_back(0.0);
								}
								bctriangles.push_back(h);
								for (int n = 0; n < 2 - j; ++n)
								{
									bctriangles.push_back(0.0);
								}

								// push color rgb of vertex j of triangle i into ctriangles
								ctriangles.push_back(colorR);
								ctriangles.push_back(colorG);
								ctriangles.push_back(colorB);
							}

						}
					}
					else if (pElement3D.getType() == ElementType::ELT_PENTA)
					{
						int itri[3];

						for (int i = 0; i < 2; ++i)
						{
							itri[0] = i * 3;
							itri[1] = i * 3 + 1;
							itri[2] = i * 3 + 2;

							for (int j = 0; j < 3; ++j)
							{
								// push coords of vertex j of triangle i into vtriangles
								vtriangles.push_back(vertices[3 * itri[j] + 0]);
								vtriangles.push_back(vertices[3 * itri[j] + 1]);
								vtriangles.push_back(vertices[3 * itri[j] + 2]);

								// push barycentric coords into bctriangles
								QVector3D p(vertices[3 * (itri[(j + 0) % 3]) + 0], vertices[3 * (itri[(j + 0) % 3]) + 1], vertices[3 * (itri[(j + 0) % 3]) + 2]);
								QVector3D v1(vertices[3 * (itri[(j + 1) % 3]) + 0], vertices[3 * (itri[(j + 1) % 3]) + 1], vertices[3 * (itri[(j + 1) % 3]) + 2]);
								QVector3D v2(vertices[3 * (itri[(j + 2) % 3]) + 0], vertices[3 * (itri[(j + 2) % 3]) + 1], vertices[3 * (itri[(j + 2) % 3]) + 2]);

								float h = p.distanceToLine(v1, v2 - v1);

								for (int n = 0; n < j; ++n)
								{
									bctriangles.push_back(0.0);
								}
								bctriangles.push_back(h);
								for (int n = 0; n < 2 - j; ++n)
								{
									bctriangles.push_back(0.0);
								}

								// push color rgb of vertex j of triangle i into ctriangles
								ctriangles.push_back(colorR);
								ctriangles.push_back(colorG);
								ctriangles.push_back(colorB);
							}

						}

						int iquad[4];
						for (int i = 0; i < 3; ++i)
						{
							iquad[0] = i;
							iquad[1] = i + 3;
							iquad[2] = ((i + 1) % 3) + 3;
							iquad[3] = (i + 1) % 3;

							int itri[3];
							for (int j = 0; j < 2; ++j)
							{
								itri[0] = iquad[(2 * j + 0) % 4];
								itri[1] = iquad[(2 * j + 1) % 4];
								itri[2] = iquad[(2 * j + 2) % 4];

								for (int i = 0; i < 3; ++i)
								{
									// push vertex coords into vquadtriangles
									vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
									vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
									vquadtriangles.push_back(vertices[3 * itri[i] + 2]);

									// push color rgb into cquadtriangles
									cquadtriangles.push_back(colorR);
									cquadtriangles.push_back(colorG);
									cquadtriangles.push_back(colorB);

									// push barycentric coords into bcquadtriangles
									QVector3D p(vertices[3 * (itri[(i + 0) % 3]) + 0], vertices[3 * (itri[(i + 0) % 3]) + 1], vertices[3 * (itri[(i + 0) % 3]) + 2]);
									QVector3D v1(vertices[3 * (itri[(i + 1) % 3]) + 0], vertices[3 * (itri[(i + 1) % 3]) + 1], vertices[3 * (itri[(i + 1) % 3]) + 2]);
									QVector3D v2(vertices[3 * (itri[(i + 2) % 3]) + 0], vertices[3 * (itri[(i + 2) % 3]) + 1], vertices[3 * (itri[(i + 2) % 3]) + 2]);

									float h = p.distanceToLine(v1, v2 - v1);

									for (int n = 0; n < i; ++n)
									{
										bcquadtriangles.push_back(0.0);
									}
									bcquadtriangles.push_back(h);
									for (int n = 0; n < 2 - i; ++n)
									{
										bcquadtriangles.push_back(0.0);
									}
								}

							}
						}

					}
					else if (pElement3D.getType() == ElementType::ELT_PYRA){}
					else if (pElement3D.getType() == ElementType::ELT_HEXA)
					{
						int iquad[4];
						for (int i = 0; i < 6; ++i)
						{
							if (i < 4)
							{
iquad[0] = i;
iquad[1] = (i + 1) % 4;
iquad[2] = ((i + 1) % 4) + 4;
iquad[3] = i + 4;
							}
							else if (i == 4) {
								iquad[0] = 1;
								iquad[1] = 0;
								iquad[2] = 3;
								iquad[3] = 2;
							}
							else if (i == 5) {
								iquad[0] = 4;
								iquad[1] = 5;
								iquad[2] = 6;
								iquad[3] = 7;
							}

							int itri[3];
							for (int j = 0; j < 2; ++j)
							{
								if (j % 2 == 0)
								{
									itri[0] = iquad[0];
									itri[1] = iquad[1];
									itri[2] = iquad[2];
								}
								else {
									itri[0] = iquad[2];
									itri[1] = iquad[3];
									itri[2] = iquad[0];
								}


								for (int i = 0; i < 3; ++i)
								{
									// push vertex coords into vquadtriangles
									vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
									vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
									vquadtriangles.push_back(vertices[3 * itri[i] + 2]);

									// push color rgb into cquadtriangles
									cquadtriangles.push_back(colorR);
									cquadtriangles.push_back(colorG);
									cquadtriangles.push_back(colorB);

									// push barycentric coords into bcquadtriangles
									QVector3D p(vertices[3 * (itri[(i + 0) % 3]) + 0], vertices[3 * (itri[(i + 0) % 3]) + 1], vertices[3 * (itri[(i + 0) % 3]) + 2]);
									QVector3D v1(vertices[3 * (itri[(i + 1) % 3]) + 0], vertices[3 * (itri[(i + 1) % 3]) + 1], vertices[3 * (itri[(i + 1) % 3]) + 2]);
									QVector3D v2(vertices[3 * (itri[(i + 2) % 3]) + 0], vertices[3 * (itri[(i + 2) % 3]) + 1], vertices[3 * (itri[(i + 2) % 3]) + 2]);

									float h = p.distanceToLine(v1, v2 - v1);

									for (int n = 0; n < i; ++n)
									{
										bcquadtriangles.push_back(0.0);
									}
									bcquadtriangles.push_back(h);
									for (int n = 0; n < 2 - i; ++n)
									{
										bcquadtriangles.push_back(0.0);
									}
								}

							}
						}

					}

					// 3D ELEMENT /////////////////////////////////////////////////////////////////////////////////////////////////////////////

					j++;
				}
			}
		}
	}
}

void ModelDisplayGLWidget::contourFrames(double contourPoints[9])
{
	Vector3d First((contourPoints[3] - contourPoints[0]), (contourPoints[4] - contourPoints[1]), (contourPoints[5] - contourPoints[2]));
	Vector3d Second((contourPoints[6] - contourPoints[0]), (contourPoints[7] - contourPoints[1]), (contourPoints[8] - contourPoints[2]));

	//Get Third Direction
	Vector3d Third = First.cross(Second);

	//Get Second Dir
	Second = Third.cross(First);

	// CLIPPING ===========================================

	f0[0] = contourPoints[0];		f0[1] = contourPoints[1];		f0[2] = contourPoints[2];
	f1[0] = contourPoints[3];		f1[1] = contourPoints[4];		f1[2] = contourPoints[5];
	f2[0] = contourPoints[6];		f2[1] = contourPoints[7];		f2[2] = contourPoints[8];
	f3[0] = Third.x();				f3[1] = Third.y();				f3[2] = Third.z();

	frame1 = First;		frame2 = Second;	frame3 = Third;

	// CLIPPING ===========================================

	for (int i = 0; i < 9; i++){
		std::cout << i << " :: " << contourPoints[i] << "\n";
	}

}

}
}
