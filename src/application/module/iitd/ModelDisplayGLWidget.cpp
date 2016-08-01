#include <qopenglwidget.h>
#include <qopenglfunctions_4_3_core.h>
#include <qopenglshaderprogram.h>
#include <QWheelEvent>
#include <qqmlengine.h>
#include <qqmlcomponent.h>
#include <qqmlproperty.h>
#include <QQuickItem>
#include <QQuickView>
#include <Eigen/Dense>

#include "common/logging.h"

#include "ModelDisplayGLWidget.h"
#include "ContourDisplay.h"

#define PI 3.1415926535897932384626433832795
using namespace	piper::hbm;
using namespace Eigen;
using namespace std;
namespace piper {
namespace iit {

	static const char *vertexShaderSource =
		"#version 430 core\n"
		"uniform int IsEntityDisplayEnabled;\n"
		"uniform int IsPickingEnabled;\n"
		"in highp vec4 posAttr;\n"
		"in highp vec4 entity_posAttr;\n"
		"in lowp vec4 colAttr;\n"
		"in lowp vec4 entity_colAttr;\n"
		"in vec3 barycentric;\n"
		"in vec3 entity_barycentric;\n"
		"out lowp vec3 col;\n"
		"out vec3 vBC;\n"
		"uniform highp mat4 mat_proj;\n"
		"uniform highp mat4 mat_mv;\n"
		"void main() {\n"
		"	if (IsEntityDisplayEnabled == 0)\n"
		"	{\n"
		"		col = colAttr.rgb;\n"
		"		gl_Position = mat_proj * mat_mv * posAttr;\n"
		"		vBC = barycentric;\n"
		"	} else if (IsEntityDisplayEnabled == 1) {\n"
		"		if (IsPickingEnabled == 0)\n"
		"		{\n"
		"			vBC = entity_barycentric;\n"
		"		}\n"
		"		col = entity_colAttr.rgb;\n"
		"		gl_Position = mat_proj * mat_mv * entity_posAttr;\n"
		"	}\n"
		"}\n";

	static const char *fragmentShaderSource =
		"#version 430 core\n"
		"#extension GL_OES_standard_derivatives : enable\n"
		"uniform int IsEntityDisplayEnabled;\n"
		"uniform int IsPickingEnabled;\n"
		"uniform int noColorMixing;\n"
		"uniform int quadTri;\n"
		"out vec4 FragColor;\n"
		"in vec3 vBC;\n"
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
		"in lowp vec3 col;\n"
		"void main() {\n"
		"	if (IsPickingEnabled == 0)\n"
		"	{\n"
		"		if (noColorMixing == 0) {\n"
		"			FragColor.rgb = mix(vec3(0.0), col, edgeFactor());\n"
		"		} else {\n"
		"			FragColor.rgb = col;\n"
		"		}\n"
		"		FragColor.a = 1.0;\n"
		"	} else if (IsPickingEnabled == 1) {\n"
		"		FragColor = vec4(col, 1.0);\n"
		"	}\n"
		"}\n";

ModelDisplayGLWidget::ModelDisplayGLWidget() : m_humanBodyModel(0), m_fem(0), context(piper::Context::instance()), m_program(0), xlast(0), ylast(0)
{
        m_humanBodyModel = &context.project().model();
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

	// round points
	glEnable(GL_POINT_SMOOTH);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	m_program = new QOpenGLShaderProgram(this);
	bool result = m_program->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource);
	result = m_program->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource);
	m_program->link();

	m_quadTri = m_program->uniformLocation("quadTri");
	m_posAttr = m_program->attributeLocation("posAttr");
	m_colAttr = m_program->attributeLocation("colAttr");
	m_barycentric = m_program->attributeLocation("barycentric");
	m_nocolormixing = m_program->uniformLocation("noColorMixing");

	m_matProjUniform = m_program->uniformLocation("mat_proj");
	m_matMvUniform = m_program->uniformLocation("mat_mv");

	initializeEntityattributes();

	result = m_program->bind();

	cout << "Result of binding m_program" << result << "\r\n";

	glClearColor(0.6, 0.9, 1, 1.0);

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


void ModelDisplayGLWidget::initializeEntityattributes()
{
	//Set picking to false state initially 
	IsPickingEnabled = false;

	IsEntityDisplayEnabled = false;

	IsEntityBufferPrepared = false;

	//Entity based positions
	m_EntityposAttr = m_program->attributeLocation("entity_posAttr");
	
	//Entity based color for picking.
	m_EntitycolAttr = m_program->attributeLocation("entity_colAttr");

	m_PickingquadTri = m_program->uniformLocation("quadTri");

	//State variable in Shaders for enabling entity based display
	m_IsEntityDisplayEnabled = m_program->uniformLocation("IsEntityDisplayEnabled");

	m_Pickingbarycentric = m_program->attributeLocation("entity_barycentric");

	//State variable in Shaders for enabling picking fo entities
	m_ispicking = m_program->uniformLocation("IsPickingEnabled");

}


void ModelDisplayGLWidget::paintGL()
{
	m_program->setUniformValue(m_matProjUniform, mat_proj);
	m_program->setUniformValue(m_matMvUniform, mat_modelview);


	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	if(IsEntityDisplayEnabled == true)
	{
		render_entity_buffers();
	}
	else{
		render_model_buffers();
		RenderCoordFrames();
		renderContours();
		renderNewContour();
		renderLine();
		renderPoint();
		renderPointSm();
		renderActivePoint();
	}
	
}

void ModelDisplayGLWidget::resizeGL(int w, int h)
{
	mat_proj.setToIdentity();
	int ratio = w / h;
	mat_proj.ortho(-w*ratio, w*ratio, -h, h, -5000, 5000);

	glViewport(0, 0, w, h);
}

void ModelDisplayGLWidget::mousePressEvent(QMouseEvent* event)
{
	xlast = event->x();
	ylast = event->y();
}

#ifdef FEATURE_MOUSE_SELECTION

void ModelDisplayGLWidget::addElement(Element1D const& elem)
{	
	vector<float>* pvb = NULL;
	vector<float>* pcb = NULL;
	ElemDef const& elemDef = elem.get();
	
    // add element nodes
	if (elem.getType() == ElementType::ELT_BAR) {
		
		pvb = &entity_vlines;
		pcb = &entity_clines;
		
		for (auto it = elemDef.begin(); it!=elemDef.end(); ++it) {
			Node const& node = m_fem->getNode(*it);
			
			pvb->push_back(node.getCoordX());
			pvb->push_back(node.getCoordY());
			pvb->push_back(node.getCoordZ());

			pcb->push_back(pickingcolorR);
			pcb->push_back(pickingcolorG);
			pcb->push_back(pickingcolorB);
		}
			
	}


}

void ModelDisplayGLWidget::addElement(Element2D const& elem)
{
	float vbElem[4*3];

    ElemDef const& elemDef = elem.get();
    // add element nodes
	int i = 0;
    for (auto it = elemDef.begin(); it!=elemDef.end(); ++it){
		Node const& node = m_fem->getNode(*it);
		vbElem[3*i + 0] = node.getCoordX();
		vbElem[3*i + 1] = node.getCoordY();
		vbElem[3*i + 2] = node.getCoordZ();
		++i;
	}

	if (elem.getType() == ElementType::ELT_TRI)
	{
		for (int i = 0; i < 3; ++i)
		{
			// push vertex coords into vtriangles
			entity_vtriangles.push_back(vbElem[3*i + 0]);
			entity_vtriangles.push_back(vbElem[3*i + 1]);
			entity_vtriangles.push_back(vbElem[3*i + 2]);

			// push color rgb into ctriangles
			entity_ctriangles.push_back(pickingcolorR);
			entity_ctriangles.push_back(pickingcolorG);
			entity_ctriangles.push_back(pickingcolorB);

			// push barycentric coords into bctriangles
			QVector3D p(vbElem[3*( (i+0) % 3 ) + 0], vbElem[3*( (i+0) % 3 ) + 1], vbElem[3*( (i+0) % 3 ) + 2]);
			QVector3D v1(vbElem[3*( (i+1) % 3 ) + 0], vbElem[3*( (i+1) % 3 ) + 1], vbElem[3*( (i+1) % 3 ) + 2]);
			QVector3D v2(vbElem[3*( (i+2) % 3 ) + 0], vbElem[3*( (i+2) % 3 ) + 1], vbElem[3*( (i+2) % 3 ) + 2]);

			float h = p.distanceToLine(v1, v2-v1);

			for (int n = 0; n < i; ++n)
			{
				entity_bctriangles.push_back(0.0);
			}
			
			entity_bctriangles.push_back(h);
			for (int n = 0; n < 2-i; ++n)
			{
				entity_bctriangles.push_back(0.0);
			}
		}
	}
	else if (elem.getType() == ElementType::ELT_QUAD)
	{
		int ii[3] = { 0, 1, 2};
		for (int tri = 0; tri < 2; ++tri)
			{
				for (int i = 0; i < 3; ++i)
				{

					// push vertex coords into vquadtriangles
					entity_vquadtriangles.push_back(vbElem[3*ii[i] + 0]);
					entity_vquadtriangles.push_back(vbElem[3*ii[i] + 1]);
					entity_vquadtriangles.push_back(vbElem[3*ii[i] + 2]);
					
					// push color rgb into cquadtriangles
					entity_cquadtriangles.push_back(pickingcolorR);
					entity_cquadtriangles.push_back(pickingcolorG);
					entity_cquadtriangles.push_back(pickingcolorB);
					
					// push barycentric coords into bcquadtriangles
					QVector3D p(vbElem[3*( ii[(i+0) % 3] ) + 0], vbElem[3*( ii[(i+0) % 3] ) + 1], vbElem[3*( ii[(i+0) % 3] ) + 2]);
					QVector3D v1(vbElem[3*( ii[(i+1) % 3] ) + 0], vbElem[3*( ii[(i+1) % 3] ) + 1], vbElem[3*( ii[(i+1) % 3] ) + 2]);
					QVector3D v2(vbElem[3*( ii[(i+2) % 3] ) + 0], vbElem[3*( ii[(i+2) % 3] ) + 1], vbElem[3*( ii[(i+2) % 3] ) + 2]);
					
					float h = p.distanceToLine(v1, v2-v1);
					
					for (int n = 0; n < i; ++n)
					{
						entity_bcquadtriangles.push_back(0.0);
					}
					entity_bcquadtriangles.push_back(h);
					for (int n = 0; n < 2-i; ++n)
					{
						entity_bcquadtriangles.push_back(0.0);
					}
				}
					ii[0] = 2;
					ii[1] = 3;
					ii[2] = 0;
			}

		}

			
}

void ModelDisplayGLWidget::addElement(Element3D const& elem)
{
    ElemDef const& elemDef = elem.get();
	float vertices[8*3];
    
	// add element nodes
	int i = 0;
    for (auto it = elemDef.begin(); it!=elemDef.end(); ++it){
		Node const& node = m_fem->getNode(*it);
		vertices[3*i + 0] = node.getCoordX();
		vertices[3*i + 1] = node.getCoordY();
		vertices[3*i + 2] = node.getCoordZ();		
		++i;
	}

	if ( elem.getType() == ElementType::ELT_TETRA )
			{
				for (int i = 0; i < 4; ++i)
				{
					for (int j = 0; j < 3; ++j)
					{
						// push coords of vertex j of triangle i into vtriangles
						entity_vtriangles.push_back(vertices[ ((i+j) % 4) * 3 + 0 ]);
						entity_vtriangles.push_back(vertices[ ((i+j) % 4) * 3 + 1 ]);
						entity_vtriangles.push_back(vertices[ ((i+j) % 4) * 3 + 2 ]);

						// push barycentric coords into bctriangles
						QVector3D p(vertices[3*( (i+0) % 4 ) + 0], vertices[3*( (i+0) % 4 ) + 1], vertices[3*( (i+0) % 4 ) + 2]);
						QVector3D v1(vertices[3*( (i+1) % 4 ) + 0], vertices[3*( (i+1) % 4 ) + 1], vertices[3*( (i+1) % 4 ) + 2]);
						QVector3D v2(vertices[3*( (i+2) % 4 ) + 0], vertices[3*( (i+2) % 4 ) + 1], vertices[3*( (i+2) % 4 ) + 2]);

						float h = p.distanceToLine(v1, v2-v1);

						for (int n = 0; n < j; ++n)
						{
							entity_bctriangles.push_back(0.0);
						}
						entity_bctriangles.push_back(h);
						for (int n = 0; n < 2-j; ++n)
						{
							entity_bctriangles.push_back(0.0);
						}

						// push color rgb of vertex j of triangle i into ctriangles
						entity_ctriangles.push_back(pickingcolorR);
						entity_ctriangles.push_back(pickingcolorG);
						entity_ctriangles.push_back(pickingcolorB);
					}

				}
			}
			else if (  elem.getType() == ElementType::ELT_PENTA )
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
						entity_vtriangles.push_back(vertices[ 3 * itri[j] + 0 ]);
						entity_vtriangles.push_back(vertices[ 3 * itri[j] + 1 ]);
						entity_vtriangles.push_back(vertices[ 3 * itri[j] + 2 ]);

						// push barycentric coords into bctriangles
						QVector3D p(vertices[3*( itri[(j+0) % 3] ) + 0], vertices[3*( itri[(j+0) % 3] ) + 1], vertices[3*( itri[(j+0) % 3] ) + 2]);
						QVector3D v1(vertices[3*( itri[(j+1) % 3] ) + 0], vertices[3*( itri[(j+1) % 3] ) + 1], vertices[3*( itri[(j+1) % 3] ) + 2]);
						QVector3D v2(vertices[3*( itri[(j+2) % 3] ) + 0], vertices[3*( itri[(j+2) % 3] ) + 1], vertices[3*( itri[(j+2) % 3] ) + 2]);

						float h = p.distanceToLine(v1, v2-v1);

						for (int n = 0; n < j; ++n)
						{
							entity_bctriangles.push_back(0.0);
						}
						entity_bctriangles.push_back(h);
						for (int n = 0; n < 2-j; ++n)
						{
							entity_bctriangles.push_back(0.0);
						}

						// push color rgb of vertex j of triangle i into ctriangles
						entity_ctriangles.push_back(pickingcolorR);
						entity_ctriangles.push_back(pickingcolorG);
						entity_ctriangles.push_back(pickingcolorB);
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
							entity_vquadtriangles.push_back(vertices[3*itri[i] + 0]);
							entity_vquadtriangles.push_back(vertices[3*itri[i] + 1]);
							entity_vquadtriangles.push_back(vertices[3*itri[i] + 2]);

							// push color rgb into cquadtriangles
							entity_cquadtriangles.push_back(pickingcolorR);
							entity_cquadtriangles.push_back(pickingcolorG);
							entity_cquadtriangles.push_back(pickingcolorB);

							// push barycentric coords into bcquadtriangles
							QVector3D p(vertices[3*( itri[(i+0) % 3] ) + 0], vertices[3*( itri[(i+0) % 3] ) + 1], vertices[3*( itri[(i+0) % 3] ) + 2]);
							QVector3D v1(vertices[3*( itri[(i+1) % 3] ) + 0], vertices[3*( itri[(i+1) % 3] ) + 1], vertices[3*( itri[(i+1) % 3] ) + 2]);
							QVector3D v2(vertices[3*( itri[(i+2) % 3] ) + 0], vertices[3*( itri[(i+2) % 3] ) + 1], vertices[3*( itri[(i+2) % 3] ) + 2]);

							float h = p.distanceToLine(v1, v2-v1);

							for (int n = 0; n < i; ++n)
							{
								entity_bcquadtriangles.push_back(0.0);
							}
							entity_bcquadtriangles.push_back(h);
							for (int n = 0; n < 2-i; ++n)
							{
								entity_bcquadtriangles.push_back(0.0);
							}
						}

					}
				}

			}
			else if ( elem.getType() == ElementType::ELT_HEXA )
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
							entity_vquadtriangles.push_back(vertices[3*itri[i] + 0]);
							entity_vquadtriangles.push_back(vertices[3*itri[i] + 1]);
							entity_vquadtriangles.push_back(vertices[3*itri[i] + 2]);

							// push color rgb into cquadtriangles
							entity_cquadtriangles.push_back(pickingcolorR);
							entity_cquadtriangles.push_back(pickingcolorG);
							entity_cquadtriangles.push_back(pickingcolorB);

							// push barycentric coords into bcquadtriangles
							QVector3D p(vertices[3*( itri[(i+0) % 3] ) + 0], vertices[3*( itri[(i+0) % 3] ) + 1], vertices[3*( itri[(i+0) % 3] ) + 2]);
							QVector3D v1(vertices[3*( itri[(i+1) % 3] ) + 0], vertices[3*( itri[(i+1) % 3] ) + 1], vertices[3*( itri[(i+1) % 3] ) + 2]);
							QVector3D v2(vertices[3*( itri[(i+2) % 3] ) + 0], vertices[3*( itri[(i+2) % 3] ) + 1], vertices[3*( itri[(i+2) % 3] ) + 2]);

							float h = p.distanceToLine(v1, v2-v1);

							for (int n = 0; n < i; ++n)
							{
								entity_bcquadtriangles.push_back(0.0);
							}
							entity_bcquadtriangles.push_back(h);
							for (int n = 0; n < 2-i; ++n)
							{
								entity_bcquadtriangles.push_back(0.0);
							}
						}

					}
				}

			}
}

glm::vec3 getColorID(unsigned int colID )
{
	int r = (colID & 0x000000FF) >>  0;
	int g = (colID & 0x0000FF00) >>  8;
	int b = (colID & 0x00FF0000) >> 16;
	
	return glm::vec3( r / 255.0f, g / 255.0f, b / 255.0f );
}

void ModelDisplayGLWidget::UpdateEntityDisplayBuffers(unsigned int entity_id,bool entity_state)
{
	cout << __LINE__ << "\r\n";
	//clear_entity_color_buffers();
	clear_entity_buffers();

	//Update the display state of entity
	map<int, bool>::iterator it = EntityDisplayState.find(entity_id);
	if (it != EntityDisplayState.end())
		it->second = entity_state;
	update_entity_buffers();
	cout << __LINE__ << "\r\n";
}

void ModelDisplayGLWidget::InvertEntityDisplayState()
{
	clear_entity_buffers();

	//Invert the display state of entity
	for (map<int, bool>::iterator it = EntityDisplayState.begin(); it != EntityDisplayState.end(); ++it) {
		it->second = !it->second;
	}

	update_entity_buffers();
	
}

void ModelDisplayGLWidget::ResetEntityDisplayState()
{
	clear_entity_buffers();

	//Invert the display state of entity
	for (map<int, bool>::iterator it = EntityDisplayState.begin(); it != EntityDisplayState.end(); ++it) {
		it->second = false;
	}

	update_entity_buffers();
}

void ModelDisplayGLWidget::ClearEntityDisplayState()
{
	clear_entity_buffers();
}

void ModelDisplayGLWidget::update_entity_buffers()
{
	Metadata::EntityCont const& entities = m_humanBodyModel->metadata().entities();

	int element1dcount = 0;
	int element2dcount = 0;
	int element3dcount = 0;


	int entity_count = entities.size();
	cout << "entity_count " << entity_count << "\r\n";

	//For each entitiy call this 
	unsigned int i = 0;
	unsigned int j = 0;
	for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {	
		++i;
		j = i*(0x00FFFFFF / entity_count);

		//do not push an entity if hide selected from UI
		map<int, bool>::iterator State_it = EntityDisplayState.find(i-1);
		//cout << "i-1 = " << i-1 << "\r\n";
		//cout << "State_it->second = " << State_it->second << "\r\n";
		if (State_it->second == true)
			continue;
		PickingIDCont.insert(pair<int, int>(j, i-1));
		VId const& groupElement1D = it->second.get_groupElement1D();
        VId const& groupElement2D = it->second.get_groupElement2D();
        VId const& groupElement3D = it->second.get_groupElement3D();


		glm::vec3 colorID = getColorID(j);

		pickingcolorR = colorID.r;
		pickingcolorG = colorID.g;
		pickingcolorB = colorID.b;


		//Push 2D elements for a particular entity
		for (auto it = groupElement2D.begin(); it != groupElement2D.end(); ++it) {
			VId sid = m_fem->getGroupElements2D().getEntity(*it)->get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				Element2D const& elem = m_fem->getElement2D(*it);
				element2dcount++;
				addElement(elem);
			}
		}

		//Push 3D elements for a particular entity
		for (auto it = groupElement3D.begin(); it != groupElement3D.end(); ++it) {
			VId sid = m_fem->getGroupElements3D().getEntity(*it)->get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				Element3D const& elem = *(m_fem->get<Element3D>(*it));
				element3dcount++;
				addElement(elem);
			}
		}

		//Push 1D elements for a particular entity
		for (auto it = groupElement1D.begin(); it != groupElement1D.end(); ++it) {
			VId sid = m_fem->getGroupElements1D().getEntity(*it)->get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				Element1D const& elem = *(m_fem->get<Element1D>(*it));
				element1dcount++;
				addElement(elem);
			}
		}


	}


}

void ModelDisplayGLWidget::prepare_entity_buffers()
{
	Metadata::EntityCont const& entities = m_humanBodyModel->metadata().entities();
		
	int element1dcount = 0;
	int element2dcount = 0;
	int element3dcount = 0;
	

	IsEntityBufferPrepared = true;
	int entity_count = entities.size();
	cout << "entity_count "<< entity_count << "\r\n";

	//For each entitiy call this 
	 unsigned int i = 0;
	 unsigned int j = 0;
	 for(Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it ) {
		 //false implies it has to be displayed
		 EntityDisplayState.insert(pair<int, bool>(i, false));
		 ++i; 
		 j = i*( 0x00FFFFFF/entity_count );
		 PickingIDCont.insert(pair<int, int>(j,i-1));
		 VId const& groupElement1D =  it->second.get_groupElement1D();
         VId const& groupElement2D = it->second.get_groupElement2D();
         VId const& groupElement3D = it->second.get_groupElement3D();


		 glm::vec3 colorID = getColorID(j); 

		 pickingcolorR = colorID.r;
		 pickingcolorG = colorID.g;
		 pickingcolorB = colorID.b;
 

		 //Push 2D elements for a particular entity
		 for (auto it = groupElement2D.begin(); it != groupElement2D.end(); ++it) {
			VId sid = m_fem->getGroupElements2D().getEntity(*it)->get();
			for(auto it=sid.begin(); it!=sid.end(); ++it) {
				Element2D const& elem = m_fem->getElement2D(*it);
				element2dcount++;
				addElement(elem);
			}
		 }

		//Push 3D elements for a particular entity
		 for (auto it = groupElement3D.begin(); it != groupElement3D.end(); ++it) {
			 VId sid = m_fem->getGroupElements3D().getEntity(*it)->get();
			 for(auto it=sid.begin(); it!=sid.end(); ++it) {
				 Element3D const& elem = *(m_fem->get<Element3D>(*it));
				 element3dcount++;
				 addElement(elem);
			 }
		 }
		 
		 //Push 1D elements for a particular entity
		 for (auto it = groupElement1D.begin(); it != groupElement1D.end(); ++it) {
			 VId sid = m_fem->getGroupElements1D().getEntity(*it)->get();
			 for(auto it=sid.begin(); it!=sid.end(); ++it) {
				 Element1D const& elem = *(m_fem->get<Element1D>(*it));
				 element1dcount++;
				 addElement(elem);
			 }
		 }
		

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
		if (ACTIVE_TOOL == 4){
			vpoint.clear();
			cpoint.clear();
			vaxis.clear();
			caxis.clear();

			ModelDisplayGLWidget::Line line = screenToWorld(x, y);
			double near_point[3] = { line.x1, line.y1, line.z1 };
			double far_point[3] = { line.x2, line.y2, line.z2 };
			vector<double> pt = ray_intersection(near_point, far_point, plane_pt1, plane_pt2, plane_pt3);
			double point[3] = { pt.at(0), pt.at(1), pt.at(2) };

			double xDif = pt.at(0) - active_plane.Origin.getCoordX();
			double yDif = pt.at(1) - active_plane.Origin.getCoordY();
			double zDif = pt.at(2) - active_plane.Origin.getCoordZ();

			active_plane.Origin.setCoord(pt.at(0), pt.at(1), pt.at(2));

			//Dir1 =====

			double xl = active_plane.Dir1.getCoordX();
			double yl = active_plane.Dir1.getCoordY();
			double zl = active_plane.Dir1.getCoordZ();

			xl = active_plane.Dir1.getCoordX() + xDif;
			yl = active_plane.Dir1.getCoordX() + yDif;
			zl = active_plane.Dir1.getCoordX() + zDif;

			active_plane.Dir1.setCoord(xl,yl,zl);

			//Dir2 =====

			xl = active_plane.Dir2.getCoordX();
			yl = active_plane.Dir2.getCoordY();
			zl = active_plane.Dir2.getCoordZ();

			xl = active_plane.Dir2.getCoordX() + xDif;
			yl = active_plane.Dir2.getCoordX() + yDif;
			zl = active_plane.Dir2.getCoordX() + zDif;

			active_plane.Dir2.setCoord(xl, yl, zl);

			plotFrame(active_plane.Origin, active_plane.Dir1, active_plane.Dir2);
		}
		else{
			mat_modelview.translate(dx * iview.x() + (-dy) * jview.x(),
				dx * iview.y() + (-dy) * jview.y(),
				dx * iview.z() + (-dy) * jview.z());
		}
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
			if (ACTIVE_TOOL == 4){
				vaxis.clear();
				caxis.clear();

				ModelDisplayGLWidget::Line line = screenToWorld(x, y);
				double near_point[3] = { line.x1, line.y1, line.z1 };
				double far_point[3] = { line.x2, line.y2, line.z2 };
				vector<double> pt = ray_intersection(near_point, far_point, plane_pt1, plane_pt2, plane_pt3);
				double point[3] = { pt.at(0), pt.at(1), pt.at(2) };

				double xDif = pt.at(0) - active_plane.Origin.getCoordX();
				double yDif = pt.at(1) - active_plane.Origin.getCoordY();
				double zDif = pt.at(2) - active_plane.Origin.getCoordZ();

				active_plane.Dir1.setCoord(pt.at(0), pt.at(1), pt.at(2));

				//Dir1 =====

				double xl = active_plane.Dir1.getCoordX();
				double yl = active_plane.Dir1.getCoordY();
				double zl = active_plane.Dir1.getCoordZ();

				xl = active_plane.Dir1.getCoordX() + xDif;
				yl = active_plane.Dir1.getCoordX() + yDif;
				zl = active_plane.Dir1.getCoordX() + zDif;

				active_plane.Dir1.setCoord(xl, yl, zl);

				plotFrame(active_plane.Origin, active_plane.Dir1, active_plane.Dir2);
			}
			else{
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
	elt_bar.clear();
	vtriangles.clear();
	vquadtriangles.clear();

	mod_elt_bar.clear();
	mod_vtriangles.clear();
	mod_vquadtriangles.clear();

	bctriangles.clear();
	bcquadtriangles.clear();

	elt_bar_c.clear();
	ctriangles.clear();
	cquadtriangles.clear();
	caxis.clear();

	contour_pts.clear();
	contour_cpts.clear();

	vproj_pts.clear();
	vproj_cpts.clear();
}

void ModelDisplayGLWidget::clear_entity_color_buffers()
{
	entity_clines.clear();
	entity_ctriangles.clear();
	entity_cquadtriangles.clear();
}

void ModelDisplayGLWidget::clear_entity_buffers()
{
	entity_vlines.clear();
	entity_vtriangles.clear();
	entity_vquadtriangles.clear();

	entity_bctriangles.clear();
	entity_bcquadtriangles.clear();

	entity_clines.clear();
	entity_ctriangles.clear();
	entity_cquadtriangles.clear();

	IsEntityBufferPrepared = false;
}

//This functionality is not working properly as of now
void ModelDisplayGLWidget::UpdateTable(int row)
{

#if 0	
	// Using QQuickView
	QQuickView view;
	view.setSource(QUrl::fromLocalFile("../../piper/src/application/module/iitd/DisplayTab.qml"));
	QObject *object = view.rootObject();



	QObject *table = object->findChild<QObject*>("entitytable");

	if (table != NULL)
		cout << "Okay" << "\r\n";
	else
		cout << "Not Okay" << "\r\n";

	table->setProperty("selection", row);
	//QVariant higlighter = table->property("selection");





	QVariant returnedValue;
	QMetaObject::invokeMethod(object, "highlightTablerow",
		Q_RETURN_ARG(QVariant, returnedValue),
		Q_ARG(QVariant, row));

	qDebug() << "QML function returned:" << returnedValue.toString();

	delete object;

#endif


}

void ModelDisplayGLWidget::EnableEntityDisplay(bool entityDisplayState)
{
	if (!IsEntityBufferPrepared)
	prepare_entity_buffers();

	//Set state of entity display
	IsEntityDisplayEnabled = entityDisplayState;

}

void ModelDisplayGLWidget::pushElement(piper::hbm::Id id, const piper::hbm::ElementType& elementType, double x, double y, double z, double vbElem[4 * 3], double vertices[8 * 3], int i){
	elt_adr.push_back(id);
    if (elementType == ElementType::ELT_BAR){
		if (MODIFIED_STATE == true){
			mod_elt_bar.push_back(x);
			mod_elt_bar.push_back(y);
			mod_elt_bar.push_back(z);
		}else{
			elt_bar.push_back(x);
			elt_bar.push_back(y);
			elt_bar.push_back(z);
		}

		elt_bar_c.push_back(colorR);
		elt_bar_c.push_back(colorG);
		elt_bar_c.push_back(colorB);
	}
    else if (elementType == ElementType::ELT_TRI){
		for (int i = 0; i < 3; ++i)
		{
			if (MODIFIED_STATE == true){
				// push vertex coords into vtriangles
				mod_vtriangles.push_back(vbElem[3 * i + 0]);
				mod_vtriangles.push_back(vbElem[3 * i + 1]);
				mod_vtriangles.push_back(vbElem[3 * i + 2]);
			}
			else{
				// push vertex coords into vtriangles
				vtriangles.push_back(vbElem[3 * i + 0]);
				vtriangles.push_back(vbElem[3 * i + 1]);
				vtriangles.push_back(vbElem[3 * i + 2]);
			}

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
    else if (elementType == ElementType::ELT_QUAD){
		int ii[3] = { 0, 1, 2 };
		for (int i = 0; i < 3; ++i)
		{
			if (MODIFIED_STATE == true){
				// push vertex coords into vquadtriangles
				mod_vquadtriangles.push_back(vbElem[3 * ii[i] + 0]);
				mod_vquadtriangles.push_back(vbElem[3 * ii[i] + 1]);
				mod_vquadtriangles.push_back(vbElem[3 * ii[i] + 2]);
			}
			else{
				// push vertex coords into vquadtriangles
				vquadtriangles.push_back(vbElem[3 * ii[i] + 0]);
				vquadtriangles.push_back(vbElem[3 * ii[i] + 1]);
				vquadtriangles.push_back(vbElem[3 * ii[i] + 2]);
			}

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
    else if (elementType == ElementType::ELT_TETRA){
		for (int j = 0; j < 3; ++j)
		{
			if (MODIFIED_STATE == true){
				// push coords of vertex j of triangle i into vtriangles
				mod_vtriangles.push_back(vertices[((i + j) % 4) * 3 + 0]);
				mod_vtriangles.push_back(vertices[((i + j) % 4) * 3 + 1]);
				mod_vtriangles.push_back(vertices[((i + j) % 4) * 3 + 2]);
			}
			else{
				// push coords of vertex j of triangle i into vtriangles
				vtriangles.push_back(vertices[((i + j) % 4) * 3 + 0]);
				vtriangles.push_back(vertices[((i + j) % 4) * 3 + 1]);
				vtriangles.push_back(vertices[((i + j) % 4) * 3 + 2]);
			}
			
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
    else if (elementType == ElementType::ELT_PENTA){
		int itri[3] = { int(x), int(y), int(z) };
		for (int j = 0; j < 3; ++j)
		{
			if (MODIFIED_STATE == true){
				// push coords of vertex j of triangle i into vtriangles
				mod_vtriangles.push_back(vertices[3 * itri[j] + 0]);
				mod_vtriangles.push_back(vertices[3 * itri[j] + 1]);
				mod_vtriangles.push_back(vertices[3 * itri[j] + 2]);
			}
			else{
				// push coords of vertex j of triangle i into vtriangles
				vtriangles.push_back(vertices[3 * itri[j] + 0]);
				vtriangles.push_back(vertices[3 * itri[j] + 1]);
				vtriangles.push_back(vertices[3 * itri[j] + 2]);
			}
			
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

		for (int i = 0; i < 3; ++i)
		{
			if (MODIFIED_STATE == true){
				// push vertex coords into vquadtriangles
				mod_vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
				mod_vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
				mod_vquadtriangles.push_back(vertices[3 * itri[i] + 2]);
			}
			else{
				// push vertex coords into vquadtriangles
				vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
				vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
				vquadtriangles.push_back(vertices[3 * itri[i] + 2]);
			}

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
    else if (elementType == ElementType::ELT_HEXA){
		int itri[3] = { int(x), int(y), int(z) };
		for (int i = 0; i < 3; ++i)
		{
			if (MODIFIED_STATE == true){
				// push vertex coords into vquadtriangles
				mod_vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
				mod_vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
				mod_vquadtriangles.push_back(vertices[3 * itri[i] + 2]);
			}
			else{
				// push vertex coords into vquadtriangles
				vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
				vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
				vquadtriangles.push_back(vertices[3 * itri[i] + 2]);
			}
			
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

//DEFAULT ==============================================================================================

void ModelDisplayGLWidget::prepare_buffers_elements1D()
{
		using namespace piper::hbm;

		const Nodes& nodes = m_fem->getNodes();

		const Elements1D& elements1D = m_fem->getElements1D();

		vector<float>* pvb = NULL;
		vector<float>* pcb = NULL;
		vector<float>* pnodeIDcb = NULL;


		for (Elements1D::const_iterator it = elements1D.begin(); it != elements1D.end(); ++it)
		{
			const Id& id = elements1D.curId(it);

			const Element1D* pElement1D = elements1D.curDef(it);
			
			const ElemDef& elemDef = pElement1D->get();

			if (pElement1D->getType() == ElementType::ELT_BAR)
			{
				int i = 0;
				for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
				{
					const Id& id = *it;

					auto iter = nodes.getEntity(id);
				
					if (iter != nullptr)
					{
						const Node* pNode = iter;

						pushElement(pNode->getId(),ElementType::ELT_BAR, pNode->getCoordX(), pNode->getCoordY(), pNode->getCoordZ());

					}
					++i;
				}
				pnodeIDcb = &nodeID_clines;
			}

			if (!pvb || !pcb)
			{
				continue;
			}

			
		}
}

void ModelDisplayGLWidget::prepare_buffers_elements2D()
{
		using namespace piper::hbm;

		const Nodes& nodes = m_fem->getNodes();
		const Elements2D& elements2D = m_fem->getElements2D();

		double vbElem[4*3];
		float cbElem[4*3];

		int numElementsTriThick = 0, numElementsQuadThick = 0;

		for (Elements2D::const_iterator it = elements2D.begin(); it != elements2D.end(); ++it)
		{
			const Id& id = elements2D.curId(it);

			const Element2D* pElement2D = elements2D.curDef(it);
			
			const ElemDef& elemDef = pElement2D->get();

			int i = 0;
			piper::hbm::Id vecid;
			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getEntity(id);
				
				if (iter != nullptr)
				{
					const Node* pNode = iter;
					vecid = pNode->getId();
					vbElem[3*i + 0] = pNode->getCoordX();
					vbElem[3*i + 1] = pNode->getCoordY();
					vbElem[3*i + 2] = pNode->getCoordZ();

					//Init Node IDs as colors
					glm::vec3 colorID = getColorID(pNode->getId());
					cbElem[3 * i + 0] = colorID.r;
					cbElem[3 * i + 1] = colorID.g;
					cbElem[3 * i + 2] = colorID.b;
				}
				
				++i;
			}
			if (pElement2D->getType() == ElementType::ELT_TRI)
			{
				pushElement(vecid, ElementType::ELT_TRI, 0, 0, 0, vbElem);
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
					pushElement(vecid, ElementType::ELT_QUAD, 0, 0, 0, vbElem);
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

		double vertices[8*3];
		float colors[8*3];
		for (Elements3D::const_iterator it = elements3D.begin(); it != elements3D.end(); ++it)
		{
			const Id& id = elements3D.curId(it);

			const Element3D* pElement3D = elements3D.curDef(it);
			
			const ElemDef& elemDef = pElement3D->get();

			piper::hbm::Id vecid;

			int i = 0;
			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getEntity(id);
				
				if (iter != nullptr)
				{
					const Node* pNode = iter;

					vecid = pNode->getId();

					vertices[3*i + 0] = pNode->getCoordX();
					vertices[3*i + 1] = pNode->getCoordY();
					vertices[3*i + 2] = pNode->getCoordZ();

					//Init Node IDs as colors
					glm::vec3 colorID = getColorID(pNode->getId());
					colors[3 * i + 0] = colorID.r;
					colors[3 * i + 1] = colorID.g;
					colors[3 * i + 2] = colorID.b;


				}
				
				++i;
			}

			if ( pElement3D->getType() == ElementType::ELT_TETRA )
			{
				for (int i = 0; i < 4; ++i)
				{
					pushElement(vecid, ElementType::ELT_TETRA, 0, 0, 0, 0, vertices, i);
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

					pushElement(vecid, ElementType::ELT_PENTA, itri[0], itri[1], itri[2], 0, vertices);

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
						itri[0] = iquad[(2 * j + 0) % 4];
						itri[1] = iquad[(2 * j + 1) % 4];
						itri[2] = iquad[(2 * j + 2) % 4];
						pushElement(vecid, ElementType::ELT_PENTA, itri[0], itri[1], itri[2], 0, vertices);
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

						
						pushElement(vecid, ElementType::ELT_HEXA, itri[0], itri[1], itri[2], 0, vertices);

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

			for (Elements1D::const_iterator it = elements1D.begin(); it != elements1D.end(); ++it)
			{
				const Id& id = elements1D.curId(it);

				const Element1D* pElement1D = elements1D.curDef(it);
			
				const ElemDef& elemDef = pElement1D->get();

				if (pElement1D->getType() == ElementType::ELT_BAR)
				{
					int i = 0;

					for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
					{
						const Id& id = *it;

						auto iter = nodes.getEntity(id);

						if (iter != nullptr)
						{
							const Node* pNode = iter;
							pushElement(pNode->getId(), ElementType::ELT_BAR, pNode->getCoordX(), pNode->getCoordY(), pNode->getCoordZ());
						}
						++i;
					}
				}
			}
		}
		else {
			elt_bar.clear();
			elt_bar_c.clear();
		}
	}
}

void ModelDisplayGLWidget::prepare_buffers_elements2D(const QString& elemType, const QString& state)
{
	if(elemType == "triangles" || elemType == "quads"){
			using namespace piper::hbm;

			const Nodes& nodes = m_fem->getNodes();
			const Elements2D& elements2D = m_fem->getElements2D();

			double vbElem[4*3];

			int numElementsTriThick = 0, numElementsQuadThick = 0;

			for (Elements2D::const_iterator it = elements2D.begin(); it != elements2D.end(); ++it)
			{
				const Id& id = elements2D.curId(it);

				const Element2D* pElement2D = elements2D.curDef(it);
			
				const ElemDef& elemDef = pElement2D->get();

				Id vecid;

				int i = 0;
				for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
				{
					const Id& id = *it;

					auto iter = nodes.getEntity(id);
				
					if (iter != nullptr)
					{
						const Node* pNode = iter;
						vecid = pNode->getId();
						vbElem[3*i + 0] = pNode->getCoordX();
						vbElem[3*i + 1] = pNode->getCoordY();
						vbElem[3*i + 2] = pNode->getCoordZ();
					}
				
					++i;
				}
				if (elemType == "triangles" && pElement2D->getType() == ElementType::ELT_TRI)
				{
					if(state=="true"){
						pushElement(vecid, ElementType::ELT_TRI, 0, 0, 0, vbElem);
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
							pushElement(vecid, ElementType::ELT_QUAD, 0, 0, 0, vbElem);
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

			double vertices[8*3];
			//float colors[8*3];
			for (Elements3D::const_iterator it = elements3D.begin(); it != elements3D.end(); ++it)
			{
				const Id& id = elements3D.curId(it);

				const Element3D* pElement3D = elements3D.curDef(it);
			
				const ElemDef& elemDef = pElement3D->get();

				int i = 0;
				piper::hbm::Id vecid;
				for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
				{
					const Id& id = *it;

					auto iter = nodes.getEntity(id);
				
					if (iter != nullptr)
					{
						const Node* pNode = iter;
						vecid = pNode->getId();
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
						pushElement(vecid, ElementType::ELT_TETRA, 0, 0, 0, 0, vertices, i);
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

						pushElement(vecid, ElementType::ELT_PENTA, itri[0], itri[1], itri[2], 0, vertices);

					}

					int iquad[4];
					for (int i = 0; i < 3; ++i)
					{
						iquad[0] = i;
						iquad[1] = i+3;
						iquad[2] = ( (i+1) % 3 ) + 3;
						iquad[3] = (i+1) % 3;

						pushElement(vecid, ElementType::ELT_PENTA, itri[0], itri[1], itri[2], 0, vertices);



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
							pushElement(vecid, ElementType::ELT_PENTA, itri[0], itri[1], itri[2], 0, vertices);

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

						
							pushElement(vecid, ElementType::ELT_HEXA, itri[0], itri[1], itri[2], 0, vertices);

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

	for (Elements1D::const_iterator it = elements1D.begin(); it != elements1D.end(); ++it)
	{
		const Id& id = elements1D.curId(it);
		const Element1D* pElement1D = elements1D.curDef(it);
		const ElemDef& elemDef = pElement1D->get();

		if (pElement1D->getType() == ElementType::ELT_BAR)
		{
			int i = 0;
			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getEntity(id);
				
				if (iter != nullptr)
				{
					const Node* pNode = iter;
					double p[] = { pNode->getCoordX(), pNode->getCoordY(), pNode->getCoordZ() };
					double d = plane_equation(normal, origin, p);
					if (clipSide == 1){
						if (d >= 0){
							pushElement(pNode->getId(), ElementType::ELT_BAR, p[0], p[1], p[2]);
						}
					}
					else{
						if (d <= 0){
							pushElement(pNode->getId(), ElementType::ELT_BAR, p[0], p[1], p[2]);
						}
					}
				}
				++i;
			}
		}
	}
}

void ModelDisplayGLWidget::prepare_buffers_elements2D(Vector3d normal , double origin[3] , int clipSide)
{
	using namespace piper::hbm;

	const Nodes& nodes = m_fem->getNodes();
	const Elements2D& elements2D = m_fem->getElements2D();

	double vbElem[4*3];

	int numElementsTriThick = 0, numElementsQuadThick = 0;

	for (Elements2D::const_iterator it = elements2D.begin(); it != elements2D.end(); ++it)
	{
		const Id& id = elements2D.curId(it);

		const Element2D* pElement2D = elements2D.curDef(it);
			
		const ElemDef& elemDef = pElement2D->get();
		Id vecid;
		int i = 0;
		for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
		{
			const Id& id = *it;

			auto iter = nodes.getEntity(id);
				
			if (iter != nullptr)
			{
				const Node* pNode = iter;
				vecid = pNode->getId();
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
				pushElement(vecid, ElementType::ELT_TRI, 0, 0, 0, vbElem);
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
					pushElement(vecid, ElementType::ELT_QUAD, 0, 0, 0, vbElem);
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

		double vertices[8*3];

		for (Elements3D::const_iterator it = elements3D.begin(); it != elements3D.end(); ++it)
		{
			const Id& id = elements3D.curId(it);

			const Element3D* pElement3D = elements3D.curDef(it);
			
			const ElemDef& elemDef = pElement3D->get();
			Id vecid;
			int i = 0;
			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getEntity(id);
				
				if (iter != nullptr)
				{
					const Node* pNode = iter;
					vecid = pNode->getId();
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
						pushElement(vecid, ElementType::ELT_TETRA, 0, 0, 0, 0, vertices, i);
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
						pushElement(vecid, ElementType::ELT_PENTA, itri[0], itri[1], itri[2], 0, vertices);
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
							pushElement(vecid, ElementType::ELT_PENTA, itri[0], itri[1], itri[2], 0, vertices);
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
							pushElement(vecid, ElementType::ELT_HEXA, itri[0], itri[1], itri[2], 0, vertices);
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

//SECTION VIEW =========================================================================================

//SLICE VIEW =========================================================================================

void ModelDisplayGLWidget::prepare_buffers_elements1D(Vector3d normal, double distance, double origin[3])
{
	using namespace piper::hbm;

	const Nodes& nodes = m_fem->getNodes();

	const Elements1D& elements1D = m_fem->getElements1D();

	for (Elements1D::const_iterator it = elements1D.begin(); it != elements1D.end(); ++it)
	{
		const Id& id = elements1D.curId(it);

		const Element1D* pElement1D = elements1D.curDef(it);

		const ElemDef& elemDef = pElement1D->get();

		if (pElement1D->getType() == ElementType::ELT_BAR)
		{
			int i = 0;

			for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
			{
				const Id& id = *it;

				auto iter = nodes.getEntity(id);

				if (iter != nullptr)
				{
					const Node* pNode = iter;
					double p[] = { pNode->getCoordX(), pNode->getCoordY(), pNode->getCoordZ() };
					double d = plane_parallel(normal, distance, origin, p, 1);
					double d2 = plane_parallel(normal, distance, origin, p, 0);
					if (d <= 0 && d2 >= 0){
						pushElement(pNode->getId(), ElementType::ELT_BAR, p[0], p[1], p[2]);

						vector<double> proj_pt = projection(normal, origin, p);
						vproj_pts.push_back(proj_pt[0]);
						vproj_pts.push_back(proj_pt[1]);
						vproj_pts.push_back(proj_pt[2]);
						vproj_cpts.push_back(colorR);
						vproj_cpts.push_back(colorG);
						vproj_cpts.push_back(colorB);
					}
				}
				++i;
			}
		}
	}
}

void ModelDisplayGLWidget::prepare_buffers_elements2D(Vector3d normal, double distance, double origin[3])
{
	using namespace piper::hbm;

	const Nodes& nodes = m_fem->getNodes();
	const Elements2D& elements2D = m_fem->getElements2D();

	double vbElem[4 * 3];

	int numElementsTriThick = 0, numElementsQuadThick = 0;

	for (Elements2D::const_iterator it = elements2D.begin(); it != elements2D.end(); ++it)
	{
		const Id& id = elements2D.curId(it);

		const Element2D* pElement2D = elements2D.curDef(it);

		const ElemDef& elemDef = pElement2D->get();
		Id vecid;
		int i = 0;
		for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
		{
			const Id& id = *it;

			auto iter = nodes.getEntity(id);

			if (iter != nullptr)
			{
				const Node* pNode = iter;
				vecid = pNode->getId();
				vbElem[3 * i + 0] = pNode->getCoordX();
				vbElem[3 * i + 1] = pNode->getCoordY();
				vbElem[3 * i + 2] = pNode->getCoordZ();
			}

			++i;
		}
		if (pElement2D->getType() == ElementType::ELT_TRI)
		{
			int checker = 0;
			double p[3];
			for (int i = 0; i < 3; ++i){
				p[0] = vbElem[3 * i + 0]; p[1] = vbElem[3 * i + 1]; p[2] = vbElem[3 * i + 2];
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
				pushElement(vecid, ElementType::ELT_TRI, 0, 0, 0, vbElem);

				vector<double> proj_pt = projection(normal, origin, p);
				vproj_pts.push_back(proj_pt[0]);
				vproj_pts.push_back(proj_pt[1]);
				vproj_pts.push_back(proj_pt[2]);
				vproj_cpts.push_back(colorR);
				vproj_cpts.push_back(colorG);
				vproj_cpts.push_back(colorB);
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
				double p[3];
				for (int i = 0; i < 3; ++i){
					p[0] = vbElem[3 * ii[i] + 0]; p[1] = vbElem[3 * ii[i] + 1]; p[2] = vbElem[3 * ii[i] + 2];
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
					pushElement(vecid, ElementType::ELT_QUAD, 0, 0, 0, vbElem);

					vector<double> proj_pt = projection(normal, origin, p);
					vproj_pts.push_back(proj_pt[0]);
					vproj_pts.push_back(proj_pt[1]);
					vproj_pts.push_back(proj_pt[2]);
					vproj_cpts.push_back(colorR);
					vproj_cpts.push_back(colorG);
					vproj_cpts.push_back(colorB);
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

	double vertices[8 * 3];

	for (Elements3D::const_iterator it = elements3D.begin(); it != elements3D.end(); ++it)
	{
		const Id& id = elements3D.curId(it);

		const Element3D* pElement3D = elements3D.curDef(it);

		const ElemDef& elemDef = pElement3D->get();
		Id vecid;
		int i = 0;
		for (ElemDef::const_iterator it = elemDef.begin(); it != elemDef.end(); ++it)
		{
			const Id& id = *it;

			auto iter = nodes.getEntity(id);

			if (iter != nullptr)
			{
				const Node* pNode = iter;
				vecid = pNode->getId();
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
				double p[3];
				for (int j = 0; j < 3; ++j){
					p[0] = vertices[((i + j) % 4) * 3 + 0]; p[1] = vertices[((i + j) % 4) * 3 + 1]; p[2] = vertices[((i + j) % 4) * 3 + 2];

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
					pushElement(vecid, ElementType::ELT_TETRA, 0, 0, 0, 0, vertices, i);

					vector<double> proj_pt = projection(normal, origin, p);
					vproj_pts.push_back(proj_pt[0]);
					vproj_pts.push_back(proj_pt[1]);
					vproj_pts.push_back(proj_pt[2]);
					vproj_cpts.push_back(colorR);
					vproj_cpts.push_back(colorG);
					vproj_cpts.push_back(colorB);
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
				double p[3];
				for (int j = 0; j < 3; ++j){
					p[0] = vertices[3 * itri[j] + 0]; p[1] = vertices[3 * itri[j] + 1];p[2] = vertices[3 * itri[j] + 2];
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
					pushElement(vecid, ElementType::ELT_PENTA, itri[0], itri[1], itri[2], 0, vertices);

					vector<double> proj_pt = projection(normal, origin, p);
					vproj_pts.push_back(proj_pt[0]);
					vproj_pts.push_back(proj_pt[1]);
					vproj_pts.push_back(proj_pt[2]);
					vproj_cpts.push_back(colorR);
					vproj_cpts.push_back(colorG);
					vproj_cpts.push_back(colorB);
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
					double p[3];
					for (int i = 0; i < 3; ++i){
						p[0] = vertices[3 * itri[i] + 0]; p[1] = vertices[3 * itri[i] + 0]; p[2] = vertices[3 * itri[i] + 0];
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
						pushElement(vecid, ElementType::ELT_PENTA, itri[0], itri[1], itri[2], 0, vertices);

						vector<double> proj_pt = projection(normal, origin, p);
						vproj_pts.push_back(proj_pt[0]);
						vproj_pts.push_back(proj_pt[1]);
						vproj_pts.push_back(proj_pt[2]);
						vproj_cpts.push_back(colorR);
						vproj_cpts.push_back(colorG);
						vproj_cpts.push_back(colorB);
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
					double p[3];
					for (int i = 0; i < 3; ++i){
						p[0] = vertices[3 * itri[i] + 0];p[1] = vertices[3 * itri[i] + 1];p[2] = vertices[3 * itri[i] + 2];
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
						pushElement(vecid, ElementType::ELT_HEXA, itri[0], itri[1], itri[2], 0, vertices);

						vector<double> proj_pt = projection(normal, origin, p);
						vproj_pts.push_back(proj_pt[0]);
						vproj_pts.push_back(proj_pt[1]);
						vproj_pts.push_back(proj_pt[2]);
						vproj_cpts.push_back(colorR);
						vproj_cpts.push_back(colorG);
						vproj_cpts.push_back(colorB);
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

//SLICE VIEW =========================================================================================

void ModelDisplayGLWidget::render_model_buffers()
{
		if (IsPickingEnabled) {
			m_program->setUniformValue(m_ispicking, 1);
		}
		else {
			m_program->setUniformValue(m_ispicking, 0);			
		}

		m_program->setUniformValue(m_IsEntityDisplayEnabled, 0);
		m_program->enableAttributeArray(m_posAttr);

		m_program->enableAttributeArray(m_colAttr);

		m_program->setUniformValue(m_quadTri, 0);

		if (MODIFIED_STATE == true){
			// render GL_LINES

			m_program->setAttributeArray(m_posAttr, GL_FLOAT, mod_elt_bar.data(), 3);

			if (IsPickingEnabled) {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, nodeID_clines.data(), 3);
			}
			else {

				m_program->setAttributeArray(m_colAttr, GL_FLOAT, elt_bar_c.data(), 3);
			}


			vector<float>::size_type numLineVertices = mod_elt_bar.size() / 3;
			glDrawArrays(GL_LINES, 0, numLineVertices);

			// render GL_TRIANGLES
			m_program->enableAttributeArray(m_barycentric);
			m_program->setAttributeArray(m_posAttr, GL_FLOAT, mod_vtriangles.data(), 3);

			if (IsPickingEnabled) {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, nodeID_ctriangles.data(), 3);
			}
			else {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, ctriangles.data(), 3);
			}

			m_program->setAttributeArray(m_barycentric, GL_FLOAT, bctriangles.data(), 3);

			vector<float>::size_type numTriangleVertices = mod_vtriangles.size() / 3;
			glDrawArrays(GL_TRIANGLES, 0, numTriangleVertices);

			m_program->disableAttributeArray(m_barycentric);

			// render GL_TRIANGLES for quads

			m_program->enableAttributeArray(m_barycentric);
			m_program->setAttributeArray(m_posAttr, GL_FLOAT, mod_vquadtriangles.data(), 3);

			if (IsPickingEnabled) {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, nodeID_cquadtriangles.data(), 3);
			}
			else {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, cquadtriangles.data(), 3);
			}
			m_program->setAttributeArray(m_barycentric, GL_FLOAT, bcquadtriangles.data(), 3);
			m_program->setUniformValue(m_quadTri, 1);

			vector<float>::size_type numQuadTriangleVertices = mod_vquadtriangles.size() / 3;
			glDrawArrays(GL_TRIANGLES, 0, numQuadTriangleVertices);

			m_program->disableAttributeArray(m_barycentric);
		}
		else{

			// render GL_LINES

			m_program->setAttributeArray(m_posAttr, GL_FLOAT, elt_bar.data(), 3);

			if (IsPickingEnabled) {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, nodeID_clines.data(), 3);
			}
			else {

				m_program->setAttributeArray(m_colAttr, GL_FLOAT, elt_bar_c.data(), 3);
			}


			vector<float>::size_type numLineVertices = elt_bar.size() / 3;
			glDrawArrays(GL_LINES, 0, numLineVertices);

			// render GL_TRIANGLES
			m_program->enableAttributeArray(m_barycentric);
			m_program->setAttributeArray(m_posAttr, GL_FLOAT, vtriangles.data(), 3);

			if (IsPickingEnabled) {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, nodeID_ctriangles.data(), 3);
			}
			else {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, ctriangles.data(), 3);
			}

			m_program->setAttributeArray(m_barycentric, GL_FLOAT, bctriangles.data(), 3);

			vector<float>::size_type numTriangleVertices = vtriangles.size() / 3;
			glDrawArrays(GL_TRIANGLES, 0, numTriangleVertices);

			m_program->disableAttributeArray(m_barycentric);

			// render GL_TRIANGLES for quads

			m_program->enableAttributeArray(m_barycentric);
			m_program->setAttributeArray(m_posAttr, GL_FLOAT, vquadtriangles.data(), 3);

			if (IsPickingEnabled) {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, nodeID_cquadtriangles.data(), 3);
			}
			else {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, cquadtriangles.data(), 3);
			}
			m_program->setAttributeArray(m_barycentric, GL_FLOAT, bcquadtriangles.data(), 3);
			m_program->setUniformValue(m_quadTri, 1);

			vector<float>::size_type numQuadTriangleVertices = vquadtriangles.size() / 3;
			glDrawArrays(GL_TRIANGLES, 0, numQuadTriangleVertices);

			m_program->disableAttributeArray(m_barycentric);
			
		}



		// render wireframes in black
		m_program->disableAttributeArray(m_colAttr);
		m_program->disableAttributeArray(m_posAttr);
}

void ModelDisplayGLWidget::render_entity_buffers()
{

	if(IsPickingEnabled)
	{
		m_program->setUniformValue(m_ispicking, 1);
		//Turn it off for the next mouse double click
		IsPickingEnabled = false;
	}else {

		m_program->setUniformValue(m_ispicking, 0);
	}
	m_program->setUniformValue(m_IsEntityDisplayEnabled, 1);

	m_program->setUniformValue(m_PickingquadTri, 0);
	m_program->enableAttributeArray(m_EntityposAttr);
	m_program->enableAttributeArray(m_EntitycolAttr);

	// render GL_LINES
	m_program->setAttributeArray(m_EntityposAttr, GL_FLOAT, entity_vlines.data(), 3);
	m_program->setAttributeArray(m_EntitycolAttr, GL_FLOAT, entity_clines.data(), 3);

	vector<float>::size_type numLineVertices = entity_vlines.size() / 3;
	glDrawArrays(GL_LINES, 0, numLineVertices);
	m_program->disableAttributeArray(m_Pickingbarycentric);

	// render GL_TRIANGLES
	m_program->enableAttributeArray(m_Pickingbarycentric);
	m_program->setAttributeArray(m_EntityposAttr, GL_FLOAT, entity_vtriangles.data(), 3);
	m_program->setAttributeArray(m_EntitycolAttr, GL_FLOAT, entity_ctriangles.data(), 3);
	m_program->setAttributeArray(m_Pickingbarycentric, GL_FLOAT, entity_bctriangles.data(), 3);

	vector<float>::size_type numTriangleVertices = entity_vtriangles.size() / 3;
	glDrawArrays(GL_TRIANGLES, 0, numTriangleVertices);
	
	// render GL_TRIANGLES for quads
	m_program->enableAttributeArray(m_Pickingbarycentric);
	m_program->setAttributeArray(m_EntityposAttr, GL_FLOAT, entity_vquadtriangles.data(), 3);
	m_program->setAttributeArray(m_EntitycolAttr, GL_FLOAT, entity_cquadtriangles.data(), 3);
	m_program->setAttributeArray(m_Pickingbarycentric, GL_FLOAT, entity_bcquadtriangles.data(), 3);
	m_program->setUniformValue(m_PickingquadTri, 1);
	
	vector<float>::size_type numQuadTriangleVertices = entity_vquadtriangles.size() / 3;
	glDrawArrays(GL_TRIANGLES, 0, numQuadTriangleVertices);

	
	m_program->disableAttributeArray(m_Pickingbarycentric);
	m_program->disableAttributeArray(m_EntitycolAttr);
	m_program->disableAttributeArray(m_EntityposAttr);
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
	unsigned int frame_begin, frame_end;
		

	if (m_fem->getNbFrames() > 0) {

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

					plotFrame(nodeorigin, nodefirstdir, nodeseconddir);
				
					// CLIPPING ===========================================

					Vector3d First((nodefirstdir.getCoordX() - nodeorigin.getCoordX()), (nodefirstdir.getCoordY() - nodeorigin.getCoordX()), (nodefirstdir.getCoordZ() - nodeorigin.getCoordX()));
					Vector3d Second((nodeseconddir.getCoordX() - nodeorigin.getCoordX()), (nodeseconddir.getCoordY() - nodeorigin.getCoordX()), (nodeseconddir.getCoordZ() - nodeorigin.getCoordX()));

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

					if (&f0[0] == NULL){
						f0_old[0] = nodeorigin.getCoordX();		f0_old[1] = nodeorigin.getCoordY();		f0_old[2] = nodeorigin.getCoordZ();
						f1_old[0] = nodefirstdir.getCoordX();	f1_old[1] = nodefirstdir.getCoordY();	f1_old[2] = nodefirstdir.getCoordZ();
						f2_old[0] = nodefirstdir.getCoordX();	f2_old[1] = nodefirstdir.getCoordY();	f2_old[2] = nodefirstdir.getCoordZ();
						f3_old[0] = nodefirstdir.getCoordX();	f3_old[1] = nodefirstdir.getCoordY();	f3_old[2] = nodefirstdir.getCoordZ();
					}
					else{
						f0_old[0] = f0[0];					f0_old[1] = f0[1];					f0_old[2] = f0[2];
						f1_old[0] = f1[0];					f1_old[1] = f1[1];					f1_old[2] = f1[2];
						f2_old[0] = f2[0];					f2_old[1] = f2[1];					f2_old[2] = f2[2];
						f3_old[0] = f3[0];					f3_old[1] = f3[1];					f3_old[2] = f3[2];
					}

					f0[0] = nodeorigin.getCoordX();			f0[1] = nodeorigin.getCoordY();			f0[2] = nodeorigin.getCoordZ();
					f1[0] = nodefirstdir.getCoordX();		f1[1] = nodefirstdir.getCoordY();		f1[2] = nodefirstdir.getCoordZ();
					f2[0] = nodeseconddir.getCoordX();		f2[1] = nodeseconddir.getCoordY();		f2[2] = nodeseconddir.getCoordZ();
					f3[0] = Third.x();						f3[1] = Third.y();						f3[2] = Third.z();

					frame1 = First;		frame2 = Second;	frame3 = Third;

					// CLIPPING ===========================================
					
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

void  ModelDisplayGLWidget::plotFrame(piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir){

	vector<float>* pcoordframebuffer = NULL;
	vector<float>* pcb = NULL;

	pcoordframebuffer = &vaxis;
	pcb = &caxis;

	Vector3d First((nodefirstdir.getCoordX() - nodeorigin.getCoordX()), (nodefirstdir.getCoordY() - nodeorigin.getCoordX()), (nodefirstdir.getCoordZ() - nodeorigin.getCoordX()));
	Vector3d Second((nodeseconddir.getCoordX() - nodeorigin.getCoordX()), (nodeseconddir.getCoordY() - nodeorigin.getCoordX()), (nodeseconddir.getCoordZ() - nodeorigin.getCoordX()));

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


	//Push Origin -1 -ve
	pcoordframebuffer->push_back(nodeorigin.getCoordX());
	pcoordframebuffer->push_back(nodeorigin.getCoordY());
	pcoordframebuffer->push_back(nodeorigin.getCoordZ());

	// Push R
	pcb->push_back(1.0);
	pcb->push_back(0);
	pcb->push_back(0);

	//Push First Direction
	pcoordframebuffer->push_back(nodeorigin.getCoordX() - First.x());
	pcoordframebuffer->push_back(nodeorigin.getCoordY() - First.y());
	pcoordframebuffer->push_back(nodeorigin.getCoordZ() - First.z());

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

	//Push Origin - 2 -ve
	pcoordframebuffer->push_back(nodeorigin.getCoordX());
	pcoordframebuffer->push_back(nodeorigin.getCoordY());
	pcoordframebuffer->push_back(nodeorigin.getCoordZ());

	//Push G
	pcb->push_back(0);
	pcb->push_back(1.0);
	pcb->push_back(0);

	//Push Second Direction
	pcoordframebuffer->push_back(nodeorigin.getCoordX() - Second.x());
	pcoordframebuffer->push_back(nodeorigin.getCoordY() - Second.y());
	pcoordframebuffer->push_back(nodeorigin.getCoordZ() - Second.z());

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

	//Push Origin - 3 -ve
	pcoordframebuffer->push_back(nodeorigin.getCoordX());
	pcoordframebuffer->push_back(nodeorigin.getCoordY());
	pcoordframebuffer->push_back(nodeorigin.getCoordZ());

	//Push B
	pcb->push_back(0);
	pcb->push_back(0);
	pcb->push_back(1.0);

	//Push third Direction
	pcoordframebuffer->push_back(nodeorigin.getCoordX() - Third.x());
	pcoordframebuffer->push_back(nodeorigin.getCoordY() - Third.y());
	pcoordframebuffer->push_back(nodeorigin.getCoordZ() - Third.z());

	pcb->push_back(0);
	pcb->push_back(0);
	pcb->push_back(1.0);
}

void ModelDisplayGLWidget::RenderCoordFrames()
{
		m_program->enableAttributeArray(m_posAttr);
		m_program->enableAttributeArray(m_colAttr);
		m_program->setUniformValue(m_nocolormixing, 1);

		//Change line width
		glLineWidth(frameLineWidth);
		m_program->setAttributeArray(m_posAttr, GL_FLOAT, vaxis.data(), 3);
		m_program->setAttributeArray(m_colAttr, GL_FLOAT, caxis.data(), 3);
		vector<float>::size_type numLineVertices2 = vaxis.size() / 3;
		glDrawArrays(GL_LINES, 0, numLineVertices2);  
		//Reset line width
		//glLineWidth(1.f);
		
		m_program->setUniformValue(m_nocolormixing, 0);
		m_program->disableAttributeArray(m_colAttr);
		m_program->disableAttributeArray(m_posAttr);
}

#endif

void ModelDisplayGLWidget::repositioning(){
    FEModel const& fem = Context::instance().project().model().fem(); //shortcut
    FEModel& fem1 = Context::instance().project().model().fem(); //shortcut

    Metadata& m_meta = Context::instance().project().model().metadata(); //shortcut
	double flexion_angle = reposAngle;


	switch (reposFunc){
	case 1:{

		switch (reposSide){
			case 0:{
				cout << "Starting Left Knee Repositioning\n";

				//Knee Left
				m_meta.setids.clear();

				if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("full_left_leg_flesh") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a") && m_meta.hasLandmark("femur_anatomical_axis_b")){
                    pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle ;
#ifdef TIMING_ANALYSIS
					high_resolution_clock::time_point t1 = high_resolution_clock::now();
#endif
					main_repo.Left_Leg_Repositioning(flexion_angle, fem1, m_meta);

//					main_repo.srrrLeft_Leg_Repositioning(flexion_angle, fem1,  m_meta);
//					main_repo.srrfootLeft_Leg_Repositioning(flexion_angle, fem1,  m_meta);
//					main_repo.srrankle2calfLeft_Leg_Repositioning(flexion_angle, fem1,  m_meta);
//					main_repo.srrkneeLeft_Leg_Repositioning(flexion_angle, fem1, m_meta);

					
#ifdef TIMING_ANALYSIS
					high_resolution_clock::time_point t2 = high_resolution_clock::now();
					auto duration = duration_cast<microseconds>( t2 - t1 ).count();
					std::cout << "Left_Leg_Repositioning Duration:  " << duration<< std::endl;
#endif



#ifdef TIMING_ANALYSIS
             t1 = high_resolution_clock::now();
#endif
			 main_repo.Delaunay_Left_Leg_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);

//					main_repo.srrrDelaunay_Left_Leg_Repositioning(fem1, m_meta,  MAPPING_REPOSITIONING);
//			 main_repo.srrrfootDelaunay_Left_Leg_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);
#ifdef TIMING_ANALYSIS
					t2 = high_resolution_clock::now();
               duration = duration_cast<microseconds>( t2 - t1 ).count();
              std::cout << "Delaunay_Left_Leg_Repositioning Duration:  " << duration<< std::endl;

#endif



//					act.OnFlexionLeftLegKnee(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
//					act.OnFlexionLeftLegKneeFoot(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


					//			m_meta.setids = sidnode;
					m_meta.m_hbm_contours.clear();
					contour_poly.clear();
					contour_plane_new.clear();

                    //			pInfo() << timeEndPeriod ;
                    pInfo() << "Left Knee Repositioning ends for angle " << flexion_angle ;

				}
				else{
					pCritical() << "Missing metadata name for Left Knee Repositioning" ;
				}
				break;
			}
			case 1:{
				cout << "Starting Right Knee Repositioning\n";
				//Knee Right
				m_meta.setids.clear();
				if (m_meta.hasLandmark("three_yo_knee")){
					std::cout << "hey";
					if (m_meta.hasLandmark("femur_flexion_axis_a_right") && m_meta.hasLandmark("femur_flexion_axis_b_right") && m_meta.hasLandmark("femur_twist_axis_a_right") && m_meta.hasLandmark("femur_twist_axis_b_right") && m_meta.hasLandmark("three_yo_knee") && m_meta.hasLandmark("calf_contours_twist_axis_a_right") && m_meta.hasLandmark("calf_contours_twist_axis_b_right") && m_meta.hasLandmark("femur_anatomical_axis_a_right") && m_meta.hasLandmark("femur_anatomical_axis_b_right")){
                        pInfo() << "Right Knee Repositioning starts for angle " << flexion_angle ;
                        //			pInfo() << time ;


						SId nid_content_right_leg;
						if (m_meta.hasLandmark("three_yo_knee"))
						{
							VId idgroupe = m_meta.landmark("three_yo_knee").get_groupNode();
							//meta_ent.landmark("femur_flexion_axis_a").groupNode;
							for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
								nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
						}


						main_repo.Right_Leg_Repositioning_child(flexion_angle, fem, m_meta, &m_meta.m_hbm_contours);
						main_repo.Delaunay_Right_Leg_Repositioning_child(flexion_angle, &nid_content_right_leg, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);
						//					act.OnFlexionLeftLegKneeR(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
						//					act.OnFlexionLeftLegKneeFootR(flexion_angle, &nid_content_right_leg, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);
						m_meta.setids = nid_content_right_leg;

						//			m_meta.setids = sidnode;
						m_meta.m_hbm_contours.clear();
						contour_poly.clear();
						contour_plane_new.clear();

                        //			pInfo() << timeEndPeriod ;
                        pInfo() << "Right Knee Repositioning ends for angle " << flexion_angle ;

					}
					else{
						pCritical() << "Missing metadata name for Child's Right Knee Repositioning" ;
					}
				}
				else{
					if (m_meta.hasLandmark("femur_flexion_axis_a_right") && m_meta.hasLandmark("femur_flexion_axis_b_right") && m_meta.hasLandmark("femur_twist_axis_a_right") && m_meta.hasLandmark("femur_twist_axis_b_right") && m_meta.hasGenericmetadata("right_flesh_leg") && m_meta.hasLandmark("calf_contours_twist_axis_a_right") && m_meta.hasLandmark("calf_contours_twist_axis_b_right") && m_meta.hasLandmark("femur_anatomical_axis_a_right") && m_meta.hasLandmark("femur_anatomical_axis_b_right")){
						pInfo() << "Right Knee Repositioning starts for angle " << flexion_angle << endl;
						//			pInfo() << time ;


						SId nid_content_right_leg;
						if (m_meta.hasGenericmetadata("right_flesh_leg"))
						{
							VId idgroupe = m_meta.genericmetadata("right_flesh_leg").get_groupNode();
							//meta_ent.landmark("femur_flexion_axis_a").groupNode;
							for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
								nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
						}


/*						SId nid_content_right_leg;
						if (m_meta.hasLandmark("right_flesh_leg"))
						{
                            VId idgroupe = m_meta.landmark("right_flesh_leg").get_groupNode();
							//meta_ent.landmark("femur_flexion_axis_a").groupNode;
							for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
								nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
						}
*/
						main_repo.Right_Leg_Repositioning(flexion_angle, fem,  m_meta, &m_meta.m_hbm_contours);
						main_repo.Delaunay_Right_Leg_Repositioning(&nid_content_right_leg,  fem1, m_meta, MAPPING_REPOSITIONING);
						//					act.OnFlexionLeftLegKneeR(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
						//					act.OnFlexionLeftLegKneeFootR(flexion_angle, &nid_content_right_leg, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);

						m_meta.setids = nid_content_right_leg;

						//			m_meta.setids = sidnode;
						m_meta.m_hbm_contours.clear();
						contour_poly.clear();
						contour_plane_new.clear();

                        //			pInfo() << timeEndPeriod ;
                        pInfo() << "Right Knee Repositioning ends for angle " << flexion_angle ;

					}
					else{
						pCritical() << "Missing metadata name for Right Knee Repositioning" ;
					}
				}
				break;
			}
		}

		break;
	}
	case 2:{
		//Hip


		if (m_meta.hasEntity("hip_part_set") && m_meta.hasEntity("lower_full_leg_hip") && m_meta.hasLandmark("flexion_axis_hip_a") && m_meta.hasLandmark("flexion_axis_hip_b")){

            pInfo() << "Left Hip Repositioning starts for angle " << flexion_angle ;
            //			pInfo() << timeBeginPeriod ;

			float angle = flexion_angle;
			// hip_part_set
			Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");
			std::set<Id> sidnodes; //stores node ids in a set
			sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
			Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");
			//  lower_full_leg_hip
			std::set<Id> tempselector;
			tempselector = repo.getnodesbypart(entity2, tempselector, fem);
			std::set<Id> hip_test;
			hip_test.insert(tempselector.begin(), tempselector.end());
			hip_test.insert(sidnodes.begin(), sidnodes.end());
			/* backup_concept*/
			std::vector<Node*> hip_node_set;
			for (auto it = hip_test.begin(); it != hip_test.end(); it++)
			{
				hip_node_set.push_back(fem1.get<Node>(*it));
				double cordiZ = fem.get<Node>(*it)->getCoordZ();
				double cordiX = fem.get<Node>(*it)->getCoordX();
				double cordiY = fem.get<Node>(*it)->getCoordY();
				ModCoord modcord(cordiX, cordiY, cordiZ, *it);
				m_meta.map_mod_coord[*it] = modcord;
			}
			/*backup_concept*/




			//			main_repo.DelaunayHipRepositioning(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_PERSONALIZATION);


			//@a			main_repo.Left_Hip_Repositioning(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);



			//@b			main_repo.HipContourRepos(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);


			//			main_repo.ReposContourHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
			std::ofstream size("size.txt");

			size << vec_spline_new.size();

			main_repo.ReposContourHip2(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);

			main_repo.DelaunayPersonalizationHip(&hip_test, fem1, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


			//			act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
			//			m_meta.setids = hip_test;
            //			pInfo() << timeEndPeriod ;
			m_meta.setids = hip_test;
			m_meta.m_hbm_contours.clear();
			contour_poly.clear();
			contour_plane_new.clear();

            pInfo() << "Left Hip Repositioning ends for angle " << flexion_angle ;

		}
		else{
			pCritical() << "missing mertadata name" ;
		}
		break;

	}
	case 3:{
		//Upper

//@		if (m_meta.hasGenericmetadata("Right_KneeFlesh")){

//@			main_repo.curve_fitting_2(fem1, m_meta);

//@			main_repo.convxhull_detection(fem1, m_meta);

		 
//@		}
//		parser.ReadHbmSkeletonHierarchy();
//		std::cout << std::endl << "hey" << std::endl;

		std::vector<hbm::Id> abc;
		abc.push_back(m_meta.m_hbm_contours.Left_Thigh.at(2)->contour_points.at(1)->getId());
		abc.push_back(m_meta.m_hbm_contours.Left_Thigh.at(3)->contour_points.at(12)->getId());
		abc.push_back(m_meta.m_hbm_contours.Left_Thigh.at(4)->contour_points.at(20)->getId());





		hbm::Id tu = c_interface.register_new_frame(abc, fem1);
		
		std::cout << "Id22:  " << tu << std::endl;



		hbm::Frame* as = new Frame();
		as = fem1.get<Frame>(tu);
		std::cout << "getId : " << as->getId();
//		std::cout << "1:  " <<  as->getFirstDirectionId();
		std::cout << "2:  " << as->getPlaneId();
		std::cout << "3:  " << as->getOriginId();
		std::ofstream generic("generic_metadata.txt");

		Metadata::GenericMetadataCont const& genericmetadatas = Context::instance().project().model().metadata().genericmetadatas();
		for (Metadata::GenericMetadataCont::const_iterator it = genericmetadatas.begin(); it != genericmetadatas.end(); ++it) {
			SId nid_contentnode;
			SId nid_contentele2d;
			SId nid_contentele1d;
			SId nid_contentele3d; 
			if (m_meta.hasGenericmetadata(it->first))
			{

				VId idgroupe3d = m_meta.genericmetadata(it->first).get_groupElement3D();
				VId idgroupenod = m_meta.genericmetadata(it->first).get_groupNode();
				generic << std::endl << "name: ";
				generic << it->first << std::endl;

				VId idgroupe = m_meta.genericmetadata(it->first).get_groupElement2D();
				generic << "idgroupe2d size: " << idgroupe.size() << std::endl;
				for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
					nid_contentele2d.insert(fem1.getGroupElements2D(*it).get().begin(), fem1.getGroupElements2D(*it).get().end());
				generic << "size nidcontent2d: " << nid_contentele2d.size() << std::endl;
				

				VId idgroupe1d = m_meta.genericmetadata(it->first).get_groupElement1D();
				generic << "idgroupe2d size: " << idgroupe1d.size() << std::endl;
				for (auto it = idgroupe1d.begin(); it != idgroupe1d.end(); ++it)
					nid_contentele1d.insert(fem1.getGroupElements1D(*it).get().begin(), fem1.getGroupElements1D(*it).get().end());
				generic << "size nidcontent1d " << nid_contentele1d.size() << std::endl;
				


				generic << "sizeee 3d is: " << idgroupe3d.size() << std::endl;
				for (auto it = idgroupe3d.begin(); it != idgroupe3d.end(); ++it)
					nid_contentele3d.insert(fem1.getGroupElements3D(*it).get().begin(), fem1.getGroupElements3D(*it).get().end());
				generic << "size nidcontent3d " << nid_contentele3d.size() << std::endl;
				

				generic << "sizeee nodes is: " << idgroupenod.size() << std::endl;
				for (auto it = idgroupenod.begin(); it != idgroupenod.end(); ++it)
					nid_contentnode.insert(fem1.getGroupNode(*it).get().begin(), fem1.getGroupNode(*it).get().end());
				generic << "size nidcontentnode " << nid_contentnode.size() << std::endl;
			    

				generic << std::endl << std::endl;
				

			}
		}



		/*

		Entity const& entity2 = Context::instance().project().model().metadata().entity("Right_tibia");

		VId a = entity2.get_groupGroup();


		VId b = entity2.get_groupElement2D();
		VId c = entity2.get_groupElement3D();


		std::cout << a.size() << std::endl;
		std::cout << b.size() << std::endl;
		std::cout << c.size() << std::endl;
		*/


		/*
		FEModel& fem1 = Context::instance().project().model().fem(); //shortcut

		Metadata& m_meta = Context::instance().project().model().metadata(); //shortcut
		parser.parseHbmSkeleton(fem1, m_meta);

		*/
		
//		parser.ReadHbmSkeletonHierarchy();
//		parser.parseTree();
//		std::cout << "hey";
		/*
		if (m_meta.hasEntity("Pelvic_skeleton")){
			SId nidcontent;
			nidcontent = c_interface.getEntityNodeids(fem1,m_meta,"Pelvic_skeleton");
			std::cout << nidcontent.size();
		}
		else{
			pCritical() << "missing Right_KneeFlesh metadata name" ;
		}
		*/
///		parser.WriteContourXml();
		break;
	}
	case 4:{
		//Elbow
//		main_repo.tetgenerationop();
		FEModel const& fem = Context::instance().project().model().fem(); //shortcut
		FEModel& fem1 = Context::instance().project().model().fem(); //shortcut

		Metadata& m_meta = Context::instance().project().model().metadata(); //shortcut

//@@		main_repo.CubicBezier(fem1,m_meta);




		


		pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle << endl;
//@@	std::vector<hbm::Node*> input_spline_points;
//@@	main_repo.generic_repos_hinge_joint(flexion_angle, fem1, m_meta, input_spline_points);

		



//@		main_repo.shortest_distance_of_point_from_spline(m_meta);
//@@@		main_repo.shortest_distance_of_line_from_spline(m_meta);
//@@@		main_repo.shortest_distance_of_point_from_spline_independent(m_meta);







		/***************HingJointContourPreprocessing***************/

		std::ofstream modelWidget("Model_widget.txt");
		std::vector<hbm::Contour*> A;
		std::vector<hbm::Contour*> B;
		std::vector<hbm::Contour*> J1;
		std::vector<hbm::Contour*> J2;

		
		//For Knee
		for (int i = 0; i < m_meta.m_hbm_contours.Left_Thigh.size(); i++){
			A.push_back(m_meta.m_hbm_contours.Left_Thigh.at(i));
		}
		
		for (int i = 0; i < m_meta.m_hbm_contours.Left_Ankle_to_Calf.size(); i++){
			B.push_back(m_meta.m_hbm_contours.Left_Ankle_to_Calf.at(i));
		}

		for (int i = 0; i < m_meta.m_hbm_contours.Left_Foot.size(); i++){
			B.push_back(m_meta.m_hbm_contours.Left_Foot.at(i));
		}
		for (int i = 0; i < 2; i++){
			J1.push_back(m_meta.m_hbm_contours.Left_Knee_lower.at(i));
		}
		for (int i = 2; i < 5; i++){
			J2.push_back(m_meta.m_hbm_contours.Left_Knee_lower.at(i));
		}
		
		/* for foot */
	/*	int size_right_ankle = m_meta.m_hbm_contours.Right_Ankle_to_Calf.size();		/// Size of Left Foot Contours 
		for (int j = size_right_ankle - 4; j < size_right_ankle; j++){
			A.push_back(m_meta.m_hbm_contours.Right_Ankle_to_Calf.at(j));
		}
		A.push_back(m_meta.m_hbm_contours.Right_Foot.at(14));
		for (int j = 0; j < 8; j++){
			B.push_back(m_meta.m_hbm_contours.Right_Foot.at(j));
		}
		for (int j = 12; j < 14; j++){
			J1.push_back(m_meta.m_hbm_contours.Right_Foot.at(j));
		}
		for (int j = 8; j < 12; j++){
			J2.push_back(m_meta.m_hbm_contours.Right_Foot.at(j));
		}
		*/
		modelWidget << "A size" << A.size() << std::endl;
		modelWidget << "B size" << B.size() << std::endl;
		modelWidget << "J1 size" << J1.size() << std::endl;
		modelWidget << "J2 size" << J2.size() << std::endl;

		main_repo.preProcessHingJointContours(A, B, J1, J2, m_meta);
		/* for knee */
		
		double initial_angle = 58.68;
		
		/* for foot */
	///	double initial_angle = 0;
		
		flexion_angle = main_repo.HingJointAnglePreprocessing(flexion_angle, initial_angle);
		modelWidget << "flexion angle" << flexion_angle << std::endl;

		Eigen::MatrixXd splineMat(4,3);

		/* for knee */
		
		splineMat << 434.65955 - 457.04715 / 4, -109.00997 + 30.77372 / 4, -57.960609 + 56.682649 / 4
			, 451.62830 + 206.63 / 6, -136.33018 + 15.3426 / 6, -22.662910 + 235.45 / 6
			, 457.04715 / 1.5, -30.77372 / 1.5, -56.682649 / 1.5
			, +206.63 / 1.2, +15.3426 / 1.2, 235.45 / 1.2;
		
		/* for foot */
		/*
		splineMat << 662.826, 114.76, 206.35
			, 793.4, 130.5, 211.5
			, 69.152, 7.022, 71.89
			, 102.89, 35.8967, -87.8919;
		*/
		/* for knee */
		
		std::string axis_name_a = "femur_flexion_axis_a";
		std::string axis_name_b = "femur_flexion_axis_b";
		
		/* for knee */
		/* for foot*/
		
//		std::string axis_name_a = "foot_flexion_axis_a_right";
//		std::string axis_name_b = "foot_flexion_axis_b_right";

///		std::string axis_name_a = "foot_abduction_axis_a_right";
///		std::string axis_name_b = "foot_abduction_axis_b_right";


		std::cout << axis_name_a << "   " << axis_name_b << std::endl;
		//double flexion_angle, hbm::FEModel& fem, hbm::Metadata& meta_ent, std::string axis_name_a, std::string axis_name_b, Eigen::MatrixXd splineMat
		main_repo.HingJointContourRepos(flexion_angle, fem1, m_meta, axis_name_a, axis_name_b, splineMat);




		/***************HingJointContourPreprocessing***************/













		/***** testing for generic metadata **********************************/
/*		SId nid_content_right_leg;
		if (m_meta.hasGenericmetadata("right_flesh_leg"))
		{
			std::cout << "yes";
			
			VId idgroupe = m_meta.genericmetadata("right_flesh_leg").get_groupNode();
			std::cout << idgroupe.size() << std::endl;
			idgroupe = m_meta.genericmetadata("right_flesh_leg").get_groupNode();
			std::cout << idgroupe.size() << std::endl;


			std::cout << idgroupe.size() << std::endl;
			//meta_ent.landmark("femur_flexion_axis_a").groupNode;
			for (auto it = idgroupe.begin(); it != idgroupe.end(); ++it)
				nid_content_right_leg.insert(fem.get<GroupNode>(*it)->get().begin(), fem.get<GroupNode>(*it)->get().end());
		}

		std::cout << nid_content_right_leg.size(); 
*/		/***** testing for generic metadata **********************************/

		
		
//@@			main_repo.Left_Foot_Repos(flexion_angle, fem1, m_meta);


//@@@		main_repo.rightFootRepos(flexion_angle, fem1, m_meta);
		/*
		
		cout << "Starting Left Knee Repositioning\n";

		//Knee Left
		m_meta.setids.clear();

		if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("full_left_leg_flesh") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a_left") && m_meta.hasLandmark("femur_anatomical_axis_b_left") && m_meta.hasLandmark("tibia_anatomical_axis_a_left") && m_meta.hasLandmark("tibia_anatomical_axis_b_left")){
			Context::log() << "Left Knee Repositioning starts for angle " << flexion_angle << lendl;

			main_repo.Left_Knee_Spline_Repositioning(flexion_angle, fem1, m_meta);


			//					act.OnFlexionLeftLegKnee(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
			//					act.OnFlexionLeftLegKneeFoot(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


			//			m_meta.setids = sidnode;
			m_meta.m_hbm_contours.clear();
			contour_poly.clear();
			contour_plane_new.clear();

			//			Context::log() << timeEndPeriod << lendl;
			Context::log() << "Left Knee Repositioning ends for angle " << flexion_angle << lendl;

		}
		else{
			Context::log() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << lendl;
		}
		*/
		
		break;








		/*
		if (m_meta.hasEntity("hip_part_set") && m_meta.hasEntity("lower_full_leg_hip") && m_meta.hasLandmark("lhip_thigh_inter_a") && m_meta.hasLandmark("lhip_thigh_inter_b") && m_meta.hasLandmark("lhip_thigh_inter_c") && m_meta.hasLandmark("rhip_thigh_inter_a") && m_meta.hasLandmark("rhip_thigh_inter_b") && m_meta.hasLandmark("rhip_thigh_inter_c")){

            pInfo() << "Knee Repositioning starts for angle " << flexion_angle ;
            //			pInfo() << timeBeginPeriod ;

			float angle = flexion_angle;
			// hip_part_set
            Entity const& entity = Context::instance().project().model().metadata().entity("hip_part_set");
			std::set<Id> sidnodes; //stores node ids in a set
			sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
            Entity const& entity2 = Context::instance().project().model().metadata().entity("lower_full_leg_hip");
			//  lower_full_leg_hip
			std::set<Id> tempselector;
			tempselector = repo.getnodesbypart(entity2, tempselector, fem);
			std::set<Id> hip_test;
			hip_test.insert(tempselector.begin(), tempselector.end());
			hip_test.insert(sidnodes.begin(), sidnodes.end());
			std::vector<Node*> hip_node_set;
			for (auto it = hip_test.begin(); it != hip_test.end(); it++)
			{
				hip_node_set.push_back(fem1.get<Node>(*it));
				double cordiZ = fem.get<Node>(*it)->getCoordZ();
				double cordiX = fem.get<Node>(*it)->getCoordX();
				double cordiY = fem.get<Node>(*it)->getCoordY();
				ModCoord modcord(cordiX, cordiY, cordiZ, *it);
				m_meta.map_mod_coord[*it] = modcord;
			}
			act.OnFlexionLeftHipR(angle, vec_spline_new, sidnodes, tempselector, fem, fem1, &m_meta.map_mod_coord, m_meta);
			m_meta.setids.clear();
			//			m_meta.setids = hip_test;
            //			pInfo() << timeEndPeriod ;
			m_meta.m_hbm_contours.clear();
			contour_poly.clear();
			contour_plane_new.clear();

            pInfo() << "Knee Repositioning starts for angle " << flexion_angle ;

		}
		else{
			pCritical() << "missing mertadata name" ;
		}
		*/

	}
	case 5:{
















		//Right_Foot
		//right_flesh_leg
		std::ofstream logger("twist_elbow.txt");
		double angle = flexion_angle;

		std::set<hbm::Id> skin;
		skin = c_interface.getGenericMetadataNodeids(fem1, m_meta, "skin_neck_2d");
		logger << "radius " << skin.size() << std::endl;

		std::set<hbm::Id> oct;
		oct = c_interface.getGenericMetadataNodeids(fem1, m_meta, "oct_3d");
		logger << "radius " << oct.size() << std::endl;

		std::set<hbm::Id> c1;
		c1 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c1_3d");
		logger << "radius " << c1.size() << std::endl;

		std::set<hbm::Id> c2;
		c2 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c2_3d");
		logger << "radius " << c2.size() << std::endl;

		std::set<hbm::Id> c3;
		c3 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c3_3d");
		logger << "radius " << c3.size() << std::endl;

		std::set<hbm::Id> c4;
		c4 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c4_3d");
		logger << "radius " << c4.size() << std::endl;

		std::set<hbm::Id> c5;
		c5 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c5_3d");
		logger << "radius " << c5.size() << std::endl;

		std::set<hbm::Id> c6;
		c6 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c6_3d");
		logger << "radius " << c6.size() << std::endl;

		std::set<hbm::Id> c7;
		c7 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "c7_3d");
		logger << "radius " << c7.size() << std::endl;

		std::set<hbm::Id> t1;
		t1 = c_interface.getGenericMetadataNodeids(fem1, m_meta, "t1_3d");
		logger << "radius " << t1.size() << std::endl;

		std::set<hbm::Id> head;
		head = c_interface.getGenericMetadataNodeids(fem1, m_meta, "full_head_3d_2d");
		logger << "head " << head.size() << std::endl;

		std::set<hbm::Id> neck_fleshID;
		neck_fleshID = c_interface.getGenericMetadataNodeids(fem1, m_meta, "neck_flesh");
		logger << "neck " << neck_fleshID.size() << std::endl;

		head.insert(neck_fleshID.begin(), neck_fleshID.end());
		logger << "head new" << head.size() << std::endl;


		vector<Node*> octn;
		vector<Node*> c1n;
		vector<Node*> c2n;
		vector<Node*> c3n;
		vector<Node*> c4n;
		vector<Node*> c5n;
		vector<Node*> c6n;
		vector<Node*> c7n;
		vector<Node*> t1n;


		vector<Node* > cstore;
		// contains centroids of vertebrae
		vector<Node* > neck_flesh;
		vector<vector<Node*> > all_nodes;
		// all vertebrae nodes
		vector<Node* > cubicPart;

		for (auto it = c1.begin(); it != c1.end(); it++)
		{
			c1n.push_back(fem1.get<Node>(*it));
		}
		all_nodes.push_back(c1n);
//		cstore.push_back(main_repo.cent(c1n));
//		std::cout << std::endl << "x: " << c1node->getCoordX() << "  y:" << c1node->getCoordY() << "  z:" << c1node->getCoordZ() << std::endl;



		for (auto it = c2.begin(); it != c2.end(); it++)
		{
			c2n.push_back(fem1.get<Node>(*it));
		}
		all_nodes.push_back(c2n);
/*		SId c2_cent = conthbmint.getLandmarkNodeids(fem1,m_meta,"c2_cent");
		Node* c2node = new Node();
		for (auto it = c2_cent.begin(); it != c2_cent.end(); it++)
		{
			c2node = fem1.get<Node>(*it);
		}
		cstore.push_back(c2node);
		std::cout << std::endl << "x: " << c2node->getCoordX() << "  y:" << c2node->getCoordY() << "  z:" << c2node->getCoordZ() << std::endl;
		*/
		
		
		for (auto it = c3.begin(); it != c3.end(); it++)
		{
			c3n.push_back(fem1.get<Node>(*it));
		}
		all_nodes.push_back(c3n);
/*		SId c3_cent = conthbmint.getLandmarkNodeids(fem1, m_meta, "c3_cent");
		Node* c3node = new Node();
		for (auto it = c3_cent.begin(); it != c3_cent.end(); it++)
		{
			c3node = fem1.get<Node>(*it);
		}
		cstore.push_back(c3node);
		std::cout << std::endl << "x: " << c3node->getCoordX() << "  y:" << c3node->getCoordY() << "  z:" << c3node->getCoordZ() << std::endl;
		*/


		for (auto it = c4.begin(); it != c4.end(); it++)
		{
			c4n.push_back(fem1.get<Node>(*it));
		}
		all_nodes.push_back(c4n);
/*		SId c4_cent = conthbmint.getLandmarkNodeids(fem1, m_meta, "c4_cent");
		Node* c4node = new Node();
		for (auto it = c4_cent.begin(); it != c4_cent.end(); it++)
		{
			c4node = fem1.get<Node>(*it);
		}
		cstore.push_back(c4node);
		std::cout << std::endl << "x: " << c4node->getCoordX() << "  y:" << c4node->getCoordY() << "  z:" << c4node->getCoordZ() << std::endl;
*/
		for (auto it = c5.begin(); it != c5.end(); it++)
		{
			c5n.push_back(fem1.get<Node>(*it));
		}
		all_nodes.push_back(c5n);
/*		SId c5_cent = conthbmint.getLandmarkNodeids(fem1, m_meta, "c5_cent");
		Node* c5node = new Node();
		for (auto it = c5_cent.begin(); it != c5_cent.end(); it++)
		{
			c5node = fem1.get<Node>(*it);
		}
		cstore.push_back(c5node);
		std::cout << std::endl << "x: " << c5node->getCoordX() << "  y:" << c5node->getCoordY() << "  z:" << c5node->getCoordZ() << std::endl;
*/
		for (auto it = c6.begin(); it != c6.end(); it++)
		{
			c6n.push_back(fem1.get<Node>(*it));
		}
		all_nodes.push_back(c6n);
/*		SId c6_cent = conthbmint.getLandmarkNodeids(fem1, m_meta, "c6_cent");
		Node* c6node = new Node();
		for (auto it = c6_cent.begin(); it != c6_cent.end(); it++)
		{
			c6node = fem1.get<Node>(*it);
		}
		cstore.push_back(c6node);
		std::cout << std::endl << "x: " << c6node->getCoordX() << "  y:" << c6node->getCoordY() << "  z:" << c6node->getCoordZ() << std::endl;
*/
		for (auto it = c7.begin(); it != c7.end(); it++)
		{
			c7n.push_back(fem1.get<Node>(*it));
		}
		all_nodes.push_back(c7n);
/*		SId c7_cent = conthbmint.getLandmarkNodeids(fem1, m_meta, "c7_cent");
		Node* c7node = new Node();
		for (auto it = c7_cent.begin(); it != c7_cent.end(); it++)
		{
			c7node = fem1.get<Node>(*it);
		}
		cstore.push_back(c7node);
		std::cout << std::endl << "x: " << c7node->getCoordX() << "  y:" << c7node->getCoordY() << "  z:" << c7node->getCoordZ() << std::endl;
*/
		for (auto it = t1.begin(); it != t1.end(); it++)
		{
			t1n.push_back(fem1.get<Node>(*it));
		}
		all_nodes.push_back(t1n);
/*		SId t1_cent = conthbmint.getLandmarkNodeids(fem1, m_meta, "t1_cent");
		Node* t1node = new Node();
		for (auto it = t1_cent.begin(); it != t1_cent.end(); it++)
		{
			t1node = fem1.get<Node>(*it);
		}
		cstore.push_back(t1node);
		std::cout << std::endl << "x: " << t1node->getCoordX() << "  y:" << t1node->getCoordY() << "  z:" << t1node->getCoordZ() << std::endl;
*/
		/*				std::set<hbm::Id> neck_skinID;
		Entity const& entity = Context::instance().project().model().metadata().entity("Skin_Thorax");

		neck_skinID = repo.getnodesbypart(entity, neck_skinID, fem);
		logger << "head " << neck_skinID.size() << std::endl;
		*/
		//				main_repo.neck_lateral4(angle,  skin, oct, c1, c2, c3, c4, c5, c6, c7, t1, head, neck_fleshID, fem, fem1, m_meta);

		std::cout << m_meta.yahoo;
						std::cout << "head: " << m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
						std::cout << "neck: " << m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name << std::endl;

	main_repo.neck_lateralContours(angle, oct, c1, c2, c3, c4, c5, c6, c7, t1, fem, fem1, m_meta);


////						main_repo.NeckLateralContourCL(angle, oct, c1, c2, c3, c4, c5, c6, c7, t1,  fem1, m_meta,cstore,all_nodes);


						std::vector<hbm::Contour*> heading;
			//			m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->name;
						heading = m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
						std::cout << heading.size();


						std::vector<hbm::Contour*> necking;
						necking = m_meta.ctrl_line.root->childrenjts.at(0)->childbodyregion->childrenjts.at(0)->childbodyregion->brcont;
						std::cout << std::endl << necking.size();
//		main_repo.neck_twist(angle, skin, oct, c1, c2, c3, c4, c5, c6, c7, t1, head, fem, fem1, m_meta);




//		main_repo.Delaunay_neck_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);

		//				main_repo.neck_lateral4(angle, skin, oct, c1, c2, c3, c4, c5, c6, c7, t1, head, neck_fleshID, fem, fem1, m_meta);

		/*
		if (m_meta.hasLandmark("foot_flexion_axis_a_right") && m_meta.hasLandmark("foot_flexion_axis_b_right") && m_meta.hasGenericmetadata("Right_Foot")){
		pInfo() << "Right Foot Repositioning starts for angle " << flexion_angle << endl;
		main_repo.rightFootRepos(flexion_angle, fem1, m_meta);
		}
		else{
		pInfo() << ERRORMSG << "missing metadata name" << endl;


		*/






		/*************************************Left Knee Spline**********************************************/
		/*
		//Left Knee
		//		main_repo.tetgenerationop();
		FEModel const& fem = Context::instance().project().model().fem(); //shortcut
		FEModel& fem1 = Context::instance().project().model().fem(); //shortcut

		Metadata& m_meta = Context::instance().project().model().metadata(); //shortcut

//@		main_repo.CubicBezier(fem1,m_meta);  (knee)

//@		main_repo.Left_Foot_Repos(flexion_angle, fem1, m_meta);  (foot)


//@		main_repo.rightFootRepos(flexion_angle, fem1, m_meta);   (foot)

		cout << "Starting Left Knee Repositioning\n";

		//Knee Left
		m_meta.setids.clear();

		if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("full_left_leg_flesh") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a_left") && m_meta.hasLandmark("femur_anatomical_axis_b_left") && m_meta.hasLandmark("tibia_anatomical_axis_a_left") && m_meta.hasLandmark("tibia_anatomical_axis_b_left")){
		pInfo() << "Left Knee Repositioning starts for angle " << flexion_angle << endl;

		main_repo.Left_Knee_Spline_Repositioning(flexion_angle, fem1, m_meta);
		main_repo.Delaunay_Left_Leg_Repositioning(fem1, m_meta, MAPPING_REPOSITIONING);


		//					act.OnFlexionLeftLegKnee(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
		//					act.OnFlexionLeftLegKneeFoot(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


		//			m_meta.setids = sidnode;
		m_meta.m_hbm_contours.clear();
		contour_poly.clear();
		contour_plane_new.clear();

		//			Context::log() << timeEndPeriod << lendl;
		pInfo() << "Left Knee Repositioning ends for angle " << flexion_angle << endl;

		}
		else{
		pInfo() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << endl;
		}
		

		*/
		/*************************************Left Knee Spline*********************************/


/*		cout << "Starting Left Knee Repositioning\n";

		//Knee Left
		m_meta.setids.clear();

		if (m_meta.hasLandmark("femur_flexion_axis_a") && m_meta.hasLandmark("femur_flexion_axis_b") && m_meta.hasLandmark("femur_twist_axis_a") && m_meta.hasLandmark("femur_twist_axis_b") && m_meta.hasEntity("full_left_leg_flesh") && m_meta.hasLandmark("calf_contours_twist_axis_a") && m_meta.hasLandmark("calf_contours_twist_axis_b") && m_meta.hasLandmark("femur_anatomical_axis_a_left") && m_meta.hasLandmark("femur_anatomical_axis_b_left") && m_meta.hasLandmark("tibia_anatomical_axis_a_left") && m_meta.hasLandmark("tibia_anatomical_axis_b_left")){
			Context::log() << "Left Knee Repositioning starts for angle " << flexion_angle << lendl;

			main_repo.Left_Knee_Spline_Repositioning(flexion_angle, fem1, m_meta);


			//					act.OnFlexionLeftLegKnee(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord);
			//					act.OnFlexionLeftLegKneeFoot(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_REPOSITIONING);


			//			m_meta.setids = sidnode;
			m_meta.m_hbm_contours.clear();
			contour_poly.clear();
			contour_plane_new.clear();

			//			Context::log() << timeEndPeriod << lendl;
			Context::log() << "Left Knee Repositioning ends for angle " << flexion_angle << lendl;

		}
		else{
			Context::log() << ERRORMSG << "Missing metadata name for Left Knee Repositioning" << lendl;
		}

		*/
		break;


	}
	case 6:{
		//Right_Foot
		//right_flesh_leg


//		bool z = parsecontcl.readSkeletonXml(fem1, m_meta);

		bool z = parsecontcl.readContourCLxml(fem1, m_meta);
		
		cout << z;

//		m_meta.ctrl_line.printSkele();


		std::ofstream abc("abc.txt");
		ContourCLbr* temp = m_meta.ctrl_line.root;

		std::queue<ContourCLbr*> local;
		local.push(m_meta.ctrl_line.root);

		while (local.size() != 0){
			ContourCLbr* temp1 = local.front();
			std::cout << std::endl << temp1->name;
			for (int i = 0; i < temp1->cplandmarks.size(); i++){
				std::cout << temp1->cplandmarks.at(i) << std::endl;
				abc << temp1->cplandmarks.at(i) << std::endl;
				SId nx = conthbmint.getLandmarkNodeids(fem1,m_meta,temp1->cplandmarks.at(i));

				

				for (auto it = nx.begin(); it != nx.end(); it++)
				{
					Node* ns = new Node;
					ns = fem1.get<Node>(*it);
					abc << temp1->cplandmarks.at(i) << " :  " << ns->getId() << "  : " << ns->getCoordX() << "  :  " << ns->getCoordY() << std::endl;

				}
			}

			abc << "circum: " <<  temp1->circumf << std::endl;
			abc << "genericmetada(entity): " << temp1->skingenericmetadata << std::endl;
			local.pop();

			for (int i = 0; i < temp1->childrenjts.size(); i++){
				std::cout << temp1->childrenjts.size() << std::endl;
				std::cout << std::endl << temp1->childrenjts.at(i)->name << std::endl;
				abc << temp1->childrenjts.size() << std::endl;
				abc << std::endl << temp1->childrenjts.at(i)->name << std::endl;

				if (!temp1->childrenjts.at(i)->special_landmark1.empty()){
					std::cout << temp1->childrenjts.at(i)->special_landmark1 << std::endl;
				}
				if (!temp1->childrenjts.at(i)->special_landmark2.empty()){
					std::cout << temp1->childrenjts.at(i)->special_landmark2 << std::endl;
				}
				if (!temp1->childrenjts.at(i)->entityjointname.empty()){
					std::cout << temp1->childrenjts.at(i)->entityjointname << std::endl;
				}
				if (!temp1->childrenjts.at(i)->joint_splinep0.empty()){
					std::cout << temp1->childrenjts.at(i)->joint_splinep0 << std::endl;
				}

				if (!temp1->childrenjts.at(i)->joint_splinep1.empty()){
					std::cout << temp1->childrenjts.at(i)->joint_splinep1 << std::endl;
				}
				if (!temp1->childrenjts.at(i)->joint_splinet1.empty()){
					std::cout << temp1->childrenjts.at(i)->joint_splinet1 << std::endl;
				}
				if (!temp1->childrenjts.at(i)->joint_splinet2.empty()){
					std::cout << temp1->childrenjts.at(i)->joint_splinet2 << std::endl;
				}
				if (!temp1->childrenjts.at(i)->circum.empty()){
					std::cout << temp1->childrenjts.at(i)->circum << std::endl;
					abc << temp1->childrenjts.at(i)->circum << std::endl;
				}


				//					std::cout << std::endl << temp1->childrenjts.at(i)->childbodyregion->name << std::endl;
				local.push(temp1->childrenjts.at(i)->childbodyregion);
				//					std::cout << temp1->childrenjts.size() << "i" << i <<std::endl;
			}
		}

		abc << m_meta.ctrl_line.root->childrenjts.at(1)->childbodyregion->childrenjts.at(0)->jointcont.size();


		std::ofstream display_points("disp.k");
		std::vector<Node> c_point;
		for (int i = 0; i < vec_spline_new.size(); i++){
			c_point.push_back(*vec_spline_new.at(i));
		}
		
		for (int i = 0; i < m_meta.m_hbm_contours.full_body.size(); i++){
			for (int j = 0; j < m_meta.m_hbm_contours.full_body.at(i).size(); j++){
				for (int k = 0; k < m_meta.m_hbm_contours.full_body.at(i).at(j)->final_contour_points.size(); k++){
					c_point.push_back(m_meta.m_hbm_contours.full_body.at(i).at(j)->final_contour_points.at(k));
				}
			}
		}
		
		int knum = 0;
		for (int j = 0; j<c_point.size(); j++)
		{
			display_points << endl << setw(8) << knum++ << setw(16) << c_point.at(j).getCoordX() << setw(16) << c_point.at(j).getCoordY() << setw(16) << c_point.at(j).getCoordZ();
		}

		
		Frame* p = new Frame();
		std::cout << fem1.getNbFrames() << std::endl;
//		p->setId(c_point.at(5).getId());
//		p->setOrigin(0.00);
		std::cout << std::endl << "1";
		SId flexa;
		flexa = repo.getLandmarks(fem1, m_meta, "femur_flexion_axis_a");
		Coord coord = fem1.get<Node>(*flexa.begin())->get();
		Node* flexnode = new Node();
		std::cout << std::endl << "2";
		flexnode->setCoord(coord[0], coord[1], coord[2]);
//		vectors foot_flexion_axis_a_right(coord[0], coord[1], coord[2]);
		Id flexid = flexnode->getId();
		p->setOrigin(flexid);
		std::cout << std::endl << "3";

		flexa = repo.getLandmarks(fem1, m_meta, "femur_flexion_axis_b");
		coord = fem1.get<Node>(*flexa.begin())->get();
		Node* flexnode2 = new Node();
		flexnode2->setCoord(coord[0], coord[1], coord[2]);
		std::cout << std::endl << "4";
		//		vectors foot_flexion_axis_a_right(coord[0], coord[1], coord[2]);
		flexid = flexnode2->getId();
		p->setFirstDirection(flexid);
//		p->setSecondDirection(c_point.at(1).getId());

		flexa = repo.getLandmarks(fem1, m_meta, "thighl_proximal");
		coord = fem1.get<Node>(*flexa.begin())->get();
		std::cout << std::endl << "5";
		Node* thighlp = new Node();
		thighlp->setCoord(coord[0], coord[1], coord[2]);

		flexa = repo.getLandmarks(fem1, m_meta, "thighl_distal");
		coord = fem1.get<Node>(*flexa.begin())->get();
		Node* thighld = new Node();
		thighld->setCoord(coord[0], coord[1], coord[2]);
		std::cout << std::endl << "6";

		double x1, y1, z1;

		x1 = thighlp->getCoordX() - thighld->getCoordX();
		y1 = thighlp->getCoordY() - thighld->getCoordY();
		z1 = thighlp->getCoordZ() - thighld->getCoordZ();
//		Id orgid = p->getOriginId();
//		Node* asd = fem1.get<Node>(orgid);
		std::cout << std::endl << "7";
		x1 = x1 + flexnode->getCoordX();
		y1 = y1 + flexnode->getCoordY();
		z1 = z1 + flexnode->getCoordZ();

		std::cout << std::endl << "8";
		Node* dir3 = new Node();
		coord[0] = x1;
		coord[1] = y1;
		coord[2] = z1;
		dir3->setCoord(coord[0],coord[1],coord[2]);

		Id dir3id = dir3->getId();
		p->setSecondDirection(dir3id);


		std::cout << std::endl << "9";
		fem1.set<Frame>(p);
		std::cout << fem1.getNbFrames();

//		frames_vec.push_back(axis_id);
//		parser.xmlparser();
		Id ij = p->getId();
		Frame* x = new Frame();
		x = fem1.get<Frame>(ij);
		std::cout << std::endl << "origin :" << x->getOriginId() << "  first dir " << x->getFirstDirectionId() << "  second dir" << p->getPlaneId();




		std::ofstream axes("axes.txt");

		flexa = repo.getLandmarks(fem1, m_meta, "lowerleg_proximal");
		coord = fem1.get<Node>(*flexa.begin())->get();
		axes << "ankle2calfp " << coord[0] << "  " << coord[1] << "  " << coord[2] << std::endl;
			 
		flexa = repo.getLandmarks(fem1, m_meta, "lowerleg_distal");
		coord = fem1.get<Node>(*flexa.begin())->get();
		axes << "ankle2calfd " << coord[0] << "  " << coord[1] << "  " << coord[2] << std::endl;

		flexa = repo.getLandmarks(fem1, m_meta, "footl_proximal");
		coord = fem1.get<Node>(*flexa.begin())->get();
		axes << "footl_p " << coord[0] << "  " << coord[1] << "  " << coord[2] << std::endl;

		flexa = repo.getLandmarks(fem1, m_meta, "footl_distal");
		coord = fem1.get<Node>(*flexa.begin())->get();
		axes << "footld " << coord[0] << "  " << coord[1] << "  " << coord[2] << std::endl;
		
		break;
	}
	}





	
	MODIFIED_STATE = true;
}

void ModelDisplayGLWidget::applyState(){

	mod_elt_bar.clear();
	mod_vtriangles.clear();
	mod_vquadtriangles.clear();

    FEModel const& fem = Context::instance().project().model().fem(); //shortcut
    FEModel& fem1 = Context::instance().project().model().fem(); //shortcut

    Metadata& m_meta = Context::instance().project().model().metadata(); //shortcut

	double cordiX, cordiY, cordiZ;
	sidnode = m_meta.setids;
	for (auto iter = sidnode.begin(); iter != sidnode.end(); iter++){
		cordiX = fem1.get<Node>(*iter)->getCoordX();
		cordiY = fem1.get<Node>(*iter)->getCoordY();
		cordiZ = fem1.get<Node>(*iter)->getCoordZ();

		double u1 = m_meta.map_mod_coord[*iter].modx;
		double u2 = m_meta.map_mod_coord[*iter].mody;
		double u3 = m_meta.map_mod_coord[*iter].modz;
		double a1, a2, a3;



		if (!MODIFIED_STATE){

			Node* newnodem = new Node();
			Id idm = newnodem->getId(); //piper id attributed to the new node
			newnodem->setCoord(u1, u2, u3);

			m_meta.map_mod_coord[*iter].modx = fem1.get<Node>(*iter)->getCoordX();
			m_meta.map_mod_coord[*iter].mody = fem1.get<Node>(*iter)->getCoordY();
			m_meta.map_mod_coord[*iter].modz = fem1.get<Node>(*iter)->getCoordZ();

			a1 = newnodem->getCoordX();
			a2 = newnodem->getCoordY();
			a3 = newnodem->getCoordZ();

			fem1.get<Node>(*iter)->setCoord(a1, a2, a3);




		}

	}
	m_meta.setids.clear();
	m_meta.map_mod_coord.clear();
}

void ModelDisplayGLWidget::personalize(std::vector<double> vals){

    FEModel const& fem = Context::instance().project().model().fem(); //shortcut
    FEModel& fem1 = Context::instance().project().model().fem(); //shortcut

    Metadata& m_meta = Context::instance().project().model().metadata(); //shortcut
	std::cout << "entering" << std::endl;
    pInfo() << "Parallelization starts" ;
	main_repo.Personalization(fem, &m_meta.m_hbm_contours, m_meta.cont_det, vals, m_meta);
//	act.Personalization2(&sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, m_meta.cont_det, vals);

	std::set<Id> totnodes;
    Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();
	for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
    Entity const& entity = Context::instance().project().model().metadata().entity(it->second.name());
	std::set<Id> sidnodes; //stores node ids in a set
	sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
	totnodes.insert(sidnodes.begin(),sidnodes.end());
	}
	cout << totnodes.size() << std::endl;

	sidnode = totnodes;

	main_repo.DelaunayPersonalization(&sidnode,  fem1,  &m_meta.map_mod_coord, MAPPING_PERSONALIZATION);
//	act.delaunaypersona(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &m_meta.map_mod_coord, MAPPING_PERSONALIZATION);
	m_meta.setids.clear();
//	m_meta.setids = totnodes;
	contour_poly.clear();
	m_meta.m_hbm_contours.clear();
	contour_plane_new.clear();
    pInfo() << "Parallelization ends" ;

	MODIFIED_STATE = true;
}

void ModelDisplayGLWidget::renderContours(){
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);
	m_program->setUniformValue(m_nocolormixing, 1);

	//Change line width
	glLineWidth(contourLineWidth);
	//render contour points
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, vpoints.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, cpoints.data(), 3);
	vector<float>::size_type numLineVerticess = vpoints.size() / 3;
	glDrawArrays(GL_LINES, 0, numLineVerticess);

	m_program->setUniformValue(m_nocolormixing, 0);
	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

vector<piper::hbm::Contour*> ModelDisplayGLWidget::getBodyRegion(piper::hbm::Metadata& m_meta, int body_region){
    vector<piper::hbm::Contour*> bodyRegion;
    if (!Context::instance().project().model().empty()) {
		switch (body_region){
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
    }
    return bodyRegion;
}

void ModelDisplayGLWidget::contourDisplay(int body_region , int* contour_no){
     if(!Context::instance().project().model().empty()) {
        Metadata& m_meta = Context::instance().project().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		int i = 0;

		vector<float>* pcoordcontourbuffer = NULL;
		vector<float>* ccoordcontourbuffer = NULL;

		pcoordcontourbuffer = &vpoints;
		ccoordcontourbuffer = &cpoints;

		vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
		selectedBodyRegionNo = body_region;

		if(bodyRegion.size()){
			float x , y , z, xi, yi, zi;
			if (contour_no == NULL){
				for (vector<piper::hbm::Contour*>::iterator it = bodyRegion.begin(); it != bodyRegion.end(); ++it){
					int j = 0;
					int contouroriginstr = bodyRegion.at(i)->contid;
					if (bodyRegion.at(i)->contour_points.size()){
						int flag = 0; 
						for (vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(i)->contour_points.begin(); itt != bodyRegion.at(i)->contour_points.end(); ++itt){
							x = bodyRegion.at(i)->contour_points.at(j)->getCoordX();
							y = bodyRegion.at(i)->contour_points.at(j)->getCoordY();
							z = bodyRegion.at(i)->contour_points.at(j)->getCoordZ();
							pcoordcontourbuffer->push_back(x);
							pcoordcontourbuffer->push_back(y);
							pcoordcontourbuffer->push_back(z);
							ccoordcontourbuffer->push_back(1);
							ccoordcontourbuffer->push_back(0);
							ccoordcontourbuffer->push_back(0);

							if (flag == 0){
								xi = x;
								yi = y;
								zi = z;
							}
							else{
								pcoordcontourbuffer->push_back(x);
								pcoordcontourbuffer->push_back(y);
								pcoordcontourbuffer->push_back(z);
								ccoordcontourbuffer->push_back(1);
								ccoordcontourbuffer->push_back(0);
								ccoordcontourbuffer->push_back(0);
							}

							if (flag == bodyRegion.at(i)->contour_points.size() - 1){
								pcoordcontourbuffer->push_back(xi);
								pcoordcontourbuffer->push_back(yi);
								pcoordcontourbuffer->push_back(zi);
								ccoordcontourbuffer->push_back(1);
								ccoordcontourbuffer->push_back(0);
								ccoordcontourbuffer->push_back(0);
							}

							flag++;
							j++;
						}
					}
					else{
                        pInfo() << "Empty" << endl;
					}
					i++;
				}
				renderContours();
				//vpoints.clear();
			}
			else{
				selectedContourNo = *contour_no;
				if (bodyRegion.at(*contour_no)->contour_points.size()){
					int flag = 0;
					int j = 0;
					for (vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(*contour_no)->contour_points.begin(); itt != bodyRegion.at(*contour_no)->contour_points.end(); ++itt){
						x = bodyRegion.at(*contour_no)->contour_points.at(j)->getCoordX();
						y = bodyRegion.at(*contour_no)->contour_points.at(j)->getCoordY();
						z = bodyRegion.at(*contour_no)->contour_points.at(j)->getCoordZ();
						pcoordcontourbuffer->push_back(x);
						pcoordcontourbuffer->push_back(y);
						pcoordcontourbuffer->push_back(z);

						ccoordcontourbuffer->push_back(1);
						ccoordcontourbuffer->push_back(0);
						ccoordcontourbuffer->push_back(0);

						if (flag == 0){
							xi = x;
							yi = y;
							zi = z;
						}
						else{
							pcoordcontourbuffer->push_back(x);
							pcoordcontourbuffer->push_back(y);
							pcoordcontourbuffer->push_back(z);
							ccoordcontourbuffer->push_back(1);
							ccoordcontourbuffer->push_back(0);
							ccoordcontourbuffer->push_back(0);
						}

						if (flag == bodyRegion.at(i)->contour_points.size() - 1){
							pcoordcontourbuffer->push_back(xi);
							pcoordcontourbuffer->push_back(yi);
							pcoordcontourbuffer->push_back(zi);
							ccoordcontourbuffer->push_back(1);
							ccoordcontourbuffer->push_back(0);
							ccoordcontourbuffer->push_back(0);
						}

						switch (j){
							case 0:
								plane_pt1[0] = x;		plane_pt1[1] = y;		plane_pt1[2] = z;
								f0[0] = x;				f0[1] = y;				f0[2] = z;
								break;
							case 1:
								plane_pt2[0] = x;		plane_pt2[1] = y;		plane_pt2[2] = z;
								f1[0] = x;				f1[1] = y;				f1[2] = z;
								break;
							case 2:
								plane_pt3[0] = x;		plane_pt3[1] = y;		plane_pt3[2] = z;
								f2[0] = x;				f2[1] = y;				f2[2] = z;
								break;
						}
						j++;
						flag++;
					}
					renderContours();

					Vector3d First((f1[0] - f0[0]), (f1[1] - f0[1]), (f1[2] - f0[2]));
					Vector3d Second((f2[0] - f0[0]), (f2[1] - f0[1]), (f2[2] - f0[2]));

					//Get Third Direction
					Vector3d Third = First.cross(Second);

					// CLIPPING ===========================================

					f3[0] = Third.x();				f3[1] = Third.y();				f3[2] = Third.z();

					frame1 = First;		frame2 = Second;	frame3 = Third;
				}
				else{
                    pInfo() << "Empty" << endl;
				}
				//vpoints.clear();
			}
		}
   }
}

void ModelDisplayGLWidget::entityModelDisplay(string entity_name){
	using namespace piper::hbm;

	clear_buffers();

    if (!Context::instance().project().model().empty()) {
        Metadata::EntityCont const& entities = Context::instance().project().model().metadata().entities();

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

void ModelDisplayGLWidget::serializePoints(tinyxml2::XMLElement* ele, double x, double y, double z){
	stringstream values;
	values << x << " " << y << " " << z;
	ele->SetText(values.str().c_str());
}

string::size_type ModelDisplayGLWidget::FindNth(const string& str, char c, unsigned n){
	string::size_type pos = 0;
	for (unsigned i = 0; i < n; ++i)
		pos = str.find(c, pos + 1);
	return pos;
}

string ModelDisplayGLWidget::FindExtension(const string& uri) {
	auto path = FindNth(uri, '/', 3);
	if (path == string::npos)
		return "";
	auto query = uri.find('?', path);
	auto dot = uri.rfind('.', query);
	if (dot == string::npos || dot < path)
		return "";
	return uri.substr(dot, query - dot);
}

void ModelDisplayGLWidget::readContourFile(string const& contourFile){
	QUrl m_contourFile; ///< current contour file
    pInfo() << START << "Open contour: " << m_contourFile.path() ;
	m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));
    Metadata& m_meta = Context::instance().project().model().metadata();

	string fileType = FindExtension(contourFile);

//	m_meta.read_contour(contourFile, &vec_node_new, &contour_plane_new, &vec_spline_new, &contour_map, &m_meta.m_hbm_contours, &vec_circle_cont, &frames);
	
	m_meta.m_hbm_contours = main_repo.readContour(contourFile, &m_meta.cont_det.contour_map, &vec_spline_new);
	std::cout << "mapsize" << m_meta.cont_det.contour_map.size() << std::endl;
	/*
	if (fileType == ".xml"){
		m_meta.readXML(contourFile, &vec_node_new, &contour_map, &m_meta.m_hbm_contours, &vec_circle_cont);
	}
	else if (fileType == ".txt"){
		m_meta.read_contour(contourFile, &vec_node_new, &contour_plane_new, &vec_spline_new, &contour_map, &m_meta.m_hbm_contours, &vec_circle_cont, &frames);
	}
	else{
		pCritical() << QStringLiteral("Invalid Input File") << endl;
		return;
	}
	*/
    pInfo() << QStringLiteral("Checking contour...read from contours lib") << endl;
    if (!Context::instance().project().model().empty()) {
//		m_meta.cont_det.contour_map = contour_map;
		m_meta.m_hbm_contours.sort_all();
		pInfo() << DONE ;
		pInfo() << INFO << QStringLiteral("Contour reading complete !") << endl;
	}
}

void ModelDisplayGLWidget::writeXML(string const& contourFile){
	QUrl m_contourFile; ///< current contour file
	m_contourFile = QUrl::fromLocalFile(QString::fromStdString(contourFile));
    pInfo() << START << "Saving contour: " << m_contourFile.path() ;

	//DECLARATION --------------------------------

	// build tinyxml document
	tinyxml2::XMLDocument model;
	tinyxml2::XMLElement* element;

	model.InsertEndChild(model.NewDeclaration());
	tinyxml2::XMLElement* xmlPiper = model.NewElement("iitd_contour");
	ostringstream version;
	version << "0.1";
	xmlPiper->SetAttribute("version", version.str().c_str());
	model.InsertEndChild(xmlPiper);

    if (!Context::instance().project().model().empty()) {

        Metadata& m_meta = Context::instance().project().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		int i = 0, j = 0;
		float x, y, z, nodeId;

		for (int body_region = 1; body_region <= 34; body_region++){
			i = body_region;
			vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
			if (bodyRegion.size()){
				tinyxml2::XMLElement* bodyR = model.NewElement("bodyRegion");
				ostringstream name;
				name << i;
				bodyR->SetAttribute("name", name.str().c_str());
				model.InsertEndChild(bodyR);
				for (int contour_no = 0; contour_no < bodyRegion.size(); contour_no++){
					tinyxml2::XMLElement* contourR = model.NewElement("contour");
					ostringstream cntrNo, sqNo, cId, planeId, lcsId, NoDp, cntrType;
					cntrNo << contour_no;
					contourR->SetAttribute("no", cntrNo.str().c_str());
					sqNo << bodyRegion.at(contour_no)->get_sequence_no();
					contourR->SetAttribute("seq_no", sqNo.str().c_str());
					cId << bodyRegion.at(contour_no)->get_id();
					contourR->SetAttribute("id", cId.str().c_str());
					bodyR->InsertEndChild(contourR);
					planeId << bodyRegion.at(contour_no)->get_planeid();
					contourR->SetAttribute("planeid", planeId.str().c_str());
					bodyR->InsertEndChild(contourR);
					lcsId << bodyRegion.at(contour_no)->get_lcsid();
					contourR->SetAttribute("lcsid", lcsId.str().c_str());
					bodyR->InsertEndChild(contourR);
					NoDp << bodyRegion.at(contour_no)->get_no_of_desired_points();
					contourR->SetAttribute("no_of_desired_points", NoDp.str().c_str());
					bodyR->InsertEndChild(contourR);
					cntrType << bodyRegion.at(contour_no)->get_contour_type();
					contourR->SetAttribute("contour_type", cntrType.str().c_str());
					bodyR->InsertEndChild(contourR);

					//circle data
					if (&bodyRegion.at(contour_no)->radius1 != NULL && &bodyRegion.at(contour_no)->radius2 != NULL && &bodyRegion.at(contour_no)->centre){
						tinyxml2::XMLElement* circle = model.NewElement("circle");
						contourR->InsertEndChild(circle);
						tinyxml2::XMLElement* radius1 = model.NewElement("radius1");
						radius1->SetText(bodyRegion.at(contour_no)->radius1);
						circle->InsertEndChild(radius1);
						tinyxml2::XMLElement* radius2 = model.NewElement("radius2");
						radius2->SetText(bodyRegion.at(contour_no)->radius2);
						circle->InsertEndChild(radius2);
						if (&bodyRegion.at(contour_no)->centre->getId() != NULL){
							nodeId = bodyRegion.at(contour_no)->centre->getId();
							tinyxml2::XMLElement* centre = model.NewElement("centre");
							ostringstream node_id;
							node_id << nodeId;
							centre->SetAttribute("id", node_id.str().c_str());
							circle->InsertEndChild(centre);
							serializePoints(centre, bodyRegion.at(contour_no)->centre->getCoordX(), bodyRegion.at(contour_no)->centre->getCoordY(), bodyRegion.at(contour_no)->centre->getCoordZ());
						}
					}

					//contour_points
					if (bodyRegion.at(contour_no)->contour_points.size()){
						int j = 0;
						for (vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(contour_no)->contour_points.begin(); itt != bodyRegion.at(contour_no)->contour_points.end(); ++itt){
							nodeId = bodyRegion.at(contour_no)->contour_points.at(j)->getId();
							x = bodyRegion.at(contour_no)->contour_points.at(j)->getCoordX();
							y = bodyRegion.at(contour_no)->contour_points.at(j)->getCoordY();
							z = bodyRegion.at(contour_no)->contour_points.at(j)->getCoordZ();

							tinyxml2::XMLElement* nodeR = model.NewElement("node");
							ostringstream node_id;
							node_id << nodeId;
							nodeR->SetAttribute("id", node_id.str().c_str());
							contourR->InsertEndChild(nodeR);

							serializePoints(nodeR, bodyRegion.at(contour_no)->contour_points.at(j)->getCoordX(), bodyRegion.at(contour_no)->contour_points.at(j)->getCoordY(), bodyRegion.at(contour_no)->contour_points.at(j)->getCoordZ());

							j++;
						}
					}
					else{
                        pInfo() << "Body Region :: " << body_region << " :: Contours Empty" << endl;
					}

					//spline_points
					if (bodyRegion.at(contour_no)->spline_points.size()){
						int j = 0;
						for (vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(contour_no)->spline_points.begin(); itt != bodyRegion.at(contour_no)->spline_points.end(); ++itt){
							nodeId = bodyRegion.at(contour_no)->spline_points.at(j)->getId();
							tinyxml2::XMLElement* nodeR = model.NewElement("node");
							ostringstream node_id;
							node_id << nodeId;
							nodeR->SetAttribute("id", node_id.str().c_str());
							contourR->InsertEndChild(nodeR);

							serializePoints(nodeR, bodyRegion.at(contour_no)->spline_points.at(j)->getCoordX(), bodyRegion.at(contour_no)->spline_points.at(j)->getCoordY(), bodyRegion.at(contour_no)->spline_points.at(j)->getCoordZ());

							j++;
						}
					}
					else{
                        pInfo() << "Body Region :: " << body_region << " :: Splines Empty" << endl;
					}

					//spline_u
					if (bodyRegion.at(contour_no)->spline_u.size()){
						int j = 0;
						tinyxml2::XMLElement* ptU = model.NewElement("spline_u");
						for (vector<double>::iterator itt = bodyRegion.at(contour_no)->spline_u.begin(); itt != bodyRegion.at(contour_no)->spline_u.end(); ++itt){
							double uPt;
							uPt = bodyRegion.at(contour_no)->spline_u.at(j);
							const char* uu;
							switch (j){
							case 0:
								uu = "u1";
								break;
							case 1:
								uu = "u2";
								break;
							case 2:
								uu = "u3";
								break;
							case 3:
								uu = "u4";
								break;
							}
							tinyxml2::XMLElement* ptU = model.NewElement(uu);
							ptU->SetText(uPt);
							contourR->InsertEndChild(ptU);
							j++;
						}
					}
					else{
                        pInfo() << "Body Region :: " << body_region << " :: Splines U Empty" << endl;
					}
				}
			}
			else{
                pInfo() << "Body Region :: " << i << " :: is empty" << endl;
			}
		}
		// write tinyxml document

		std::string _modelFile(contourFile);
		if (QFileInfo(QString::fromStdString(_modelFile)).suffix() != "xml")
			_modelFile += ".xml";

		char *cstr = new char[_modelFile.length() + 1];
		strcpy(cstr, _modelFile.c_str());
		
		model.SaveFile(cstr);

		pInfo() << DONE ;
		pInfo() << INFO << QStringLiteral("Contour saving complete !") << endl;
	}
}

void ModelDisplayGLWidget::singleContourPointDisplay(int body_region, int contourNo, int pointNo){
	selectedBodyRegionNo = body_region;
	selectedContourNo = contourNo;
	selectedContourPtNo = pointNo;
	cout << "in" << "\n";
    if (!Context::instance().project().model().empty()) {
        Metadata& m_meta = Context::instance().project().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		double pt[3];
		vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
		if (bodyRegion.size()){
			if (&contourNo != NULL){
				if (bodyRegion.at(contourNo)->contour_points.size()){
					pt[0] = bodyRegion.at(contourNo)->contour_points.at(pointNo)->getCoordX();
					pt[1] = bodyRegion.at(contourNo)->contour_points.at(pointNo)->getCoordY();
					pt[2] = bodyRegion.at(contourNo)->contour_points.at(pointNo)->getCoordZ();

					ACTIVE_TOOL = 1;

					plotPoint(pt);
				}
			}
		}
	}
}

void ModelDisplayGLWidget::addContourPoint(){
    if (!Context::instance().project().model().empty()) {
        Metadata& m_meta = Context::instance().project().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, selectedBodyRegionNo);
		if (bodyRegion.size()){
			if (&selectedContourNo != NULL){
				if (bodyRegion.at(selectedContourNo)->contour_points.size()){
					int i = 0;
					for (auto it = bodyRegion.at(selectedContourNo)->contour_points.begin(); it != bodyRegion.at(selectedContourNo)->contour_points.end();it++){
						if (i == selectedContourPtNo){
                            piper::hbm::Node* newnode = new Node();
                            newnode->setCoord(plottedPoint[0], plottedPoint[1], plottedPoint[2]);
							bodyRegion.at(selectedContourNo)->contour_points.insert(it, newnode);
							contourDisplay(selectedBodyRegionNo, &selectedContourNo);
							break;
						}
						i++;
					}
					cpoint.clear();
					vpoint.clear();					
					update();
                    piper::Contour::ContourPointsDisplay();

					cout << "Added contour pt after : " << selectedContourPtNo << " in contour " << selectedContourNo << " in Body Region " << selectedBodyRegionNo << "\n";
				}
			}
		}
	}
}

void ModelDisplayGLWidget::removeContourPoint(){
    if (!Context::instance().project().model().empty()) {
        Metadata& m_meta = Context::instance().project().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, selectedBodyRegionNo);
		if (bodyRegion.size()){
			if (&selectedContourNo != NULL){
				if (bodyRegion.at(selectedContourNo)->contour_points.size()){
					int i = 0;
					for (auto it = bodyRegion.at(selectedContourNo)->contour_points.begin(); it != bodyRegion.at(selectedContourNo)->contour_points.end(); it++){
						if (i == selectedContourPtNo){
							bodyRegion.at(selectedContourNo)->contour_points.erase(it);
							vpoints.clear();
							cpoints.clear();
							contourDisplay(selectedBodyRegionNo, &selectedContourNo);
							break;
						}
						i++;
					}
					update();
                    piper::Contour::ContourPointsDisplay();

					cout << "Deleted contour pt : " << selectedContourPtNo << " in contour " << selectedContourNo << " in Body Region " << selectedBodyRegionNo << "\n";
				}
			}
		}
	}
}

void ModelDisplayGLWidget::modifyContourPoint(){
    if (!Context::instance().project().model().empty()) {
        Metadata& m_meta = Context::instance().project().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, selectedBodyRegionNo);
		if (bodyRegion.size()){
			if (&selectedContourNo != NULL){
				if (bodyRegion.at(selectedContourNo)->contour_points.size()){
					int i = 0;
					for (auto it = bodyRegion.at(selectedContourNo)->contour_points.begin(); it != bodyRegion.at(selectedContourNo)->contour_points.end(); it++){
						if (i == selectedContourPtNo){
							bodyRegion.at(selectedContourNo)->contour_points.at(i)->setCoord(plottedPoint[0], plottedPoint[1], plottedPoint[2]);
							contourDisplay(selectedBodyRegionNo, &selectedContourNo);
							break;
						}
						i++;
					}
					cpoint.clear();
					vpoint.clear();
					update();
                    piper::Contour::ContourPointsDisplay();
					cout << "Modified contour pt : " << selectedContourPtNo << " in contour " << selectedContourNo << " in Body Region " << selectedBodyRegionNo << "\n";
				}
			}
		}
	}
}

vector<double> ModelDisplayGLWidget::projection(Vector3d normal, double origin[3], double point[3]){
	normal.normalize();
	Vector3d v((point[0] - origin[0]), (point[1] - origin[1]), (point[2] - origin[2]));
	double d = (v[0] * normal[0]) + (v[1] * normal[1]) + (v[2] * normal[2]);

	vector<double> projt_pt;

	projt_pt.push_back(point[0] - (d*normal[0]));
	projt_pt.push_back(point[1] - (d*normal[1]));
	projt_pt.push_back(point[2] - (d*normal[2]));

	return projt_pt;
}

void ModelDisplayGLWidget::pointGenerator(int axis){
	ModelDisplayGLWidget::Point pt;
	vector<ModelDisplayGLWidget::Point> pts;
	int i = 0,j=0;
	switch (axis){
	case 1:
		while (i < vproj_pts.size()){
			pt.x = vproj_pts.at(i);
			i++;
			pt.y = vproj_pts.at(i);
			i++; i++;
			pts.push_back(pt);
		}
		pts = convex_hull(pts);
		while (j < pts.size()){
			contour_pts.push_back(pts.at(j).x);
			contour_pts.push_back(pts.at(j).y);
			contour_pts.push_back(vproj_pts.at(2));

			contour_cpts.push_back(colorR);
			contour_cpts.push_back(colorG);
			contour_cpts.push_back(colorB);
			j++;
		}
		break;
	case 2:
		while (i < vproj_pts.size()){
			i++;
			pt.x = vproj_pts.at(i);
			i++;
			pt.y = vproj_pts.at(i);
			i++;
			pts.push_back(pt);
		}
		pts = convex_hull(pts);
		while (j < pts.size()){
			contour_pts.push_back(vproj_pts.at(0));
			contour_pts.push_back(pts.at(j).x);
			contour_pts.push_back(pts.at(j).y);

			contour_cpts.push_back(colorR);
			contour_cpts.push_back(colorG);
			contour_cpts.push_back(colorB);
			j++;
		}
		break;
	case 3:
		while (i < vproj_pts.size()){
			pt.x = vproj_pts.at(i);
			i++; i++;
			pt.y = vproj_pts.at(i);
			i++;
			pts.push_back(pt);
		}
		pts = convex_hull(pts);
		while (j < pts.size()){
			contour_pts.push_back(pts.at(j).x);
			contour_pts.push_back(vproj_pts.at(1));
			contour_pts.push_back(pts.at(j).y);

			contour_cpts.push_back(colorR);
			contour_cpts.push_back(colorG);
			contour_cpts.push_back(colorB);
			j++;
		}
		break;
	}
}

// 2D cross product of OA and OB vectors, i.e. z-component of their 3D cross product.
// Returns a positive value, if OAB makes a counter-clockwise turn,
// negative for clockwise turn, and zero if the points are collinear.
ModelDisplayGLWidget::coord2_t ModelDisplayGLWidget::cross(const ModelDisplayGLWidget::Point &O, const ModelDisplayGLWidget::Point &A, const ModelDisplayGLWidget::Point &B)
{
	return (long)(A.x - O.x) * (B.y - O.y) - (long)(A.y - O.y) * (B.x - O.x);
}

// Returns a list of points on the convex hull in counter-clockwise order.
// Note: the last point in the returned list is the same as the first one.
vector<ModelDisplayGLWidget::Point> ModelDisplayGLWidget::convex_hull(vector<ModelDisplayGLWidget::Point> P)
{
	int n = P.size(), k = 0;
	vector<Point> H(2 * n);

	// Sort points lexicographically
	sort(P.begin(), P.end());

	// Build lower hull
	for (int i = 0; i < n; ++i) {
		while (k >= 2 && cross(H[k - 2], H[k - 1], P[i]) <= 0) k--;
		H[k++] = P[i];
	}

	// Build upper hull
	for (int i = n - 2, t = k + 1; i >= 0; i--) {
		while (k >= t && cross(H[k - 2], H[k - 1], P[i]) <= 0) k--;
		H[k++] = P[i];
	}
	H.resize(k);
	return H;
}

void ModelDisplayGLWidget::renderNewContour()
{
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);

	//Change point size
	glPointSize(3.0f);
	//Change line width
	glLineWidth(frameLineWidth);
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, contour_pts.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, contour_cpts.data(), 3);
	vector<float>::size_type numLineVertices2 = contour_pts.size() / 3;
	glDrawArrays(GL_LINE_LOOP, 0, numLineVertices2);

	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

void ModelDisplayGLWidget::renderLine(){
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);
	m_program->setUniformValue(m_nocolormixing, 0);

	//Change line width
	glLineWidth(frameLineWidth);
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, vline.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, cline.data(), 3);
	vector<float>::size_type numLineVertices = vline.size() / 3;
	glDrawArrays(GL_LINES, 0, numLineVertices);

	m_program->setUniformValue(m_nocolormixing, 0);
	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

void ModelDisplayGLWidget::renderPoint(){
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);

	//Change point size
	glPointSize(5);
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, vpoint.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, cpoint.data(), 3);
	vector<float>::size_type numLineVertices2 = vpoint.size() / 3;
	glDrawArrays(GL_POINTS, 0, numLineVertices2);

	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

void ModelDisplayGLWidget::renderPointSm(){
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);
	m_program->setUniformValue(m_nocolormixing, 1);

	//Change point size
	glPointSize(1);
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, vpointsm.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, cpointsm.data(), 3);
	vector<float>::size_type numLineVertices2 = vpointsm.size() / 3;
	glDrawArrays(GL_POINTS, 0, numLineVertices2);

	m_program->setUniformValue(m_nocolormixing, 0);
	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

void ModelDisplayGLWidget::renderActivePoint(){
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);
	m_program->setUniformValue(m_nocolormixing, 1);

	//Change point size
	glPointSize(10);
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, vactivepoint.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, cactivepoint.data(), 3);
	vector<float>::size_type numLineVertices2 = vactivepoint.size() / 3;
	glDrawArrays(GL_POINTS, 0, numLineVertices2);

	m_program->setUniformValue(m_nocolormixing, 0);
	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

void ModelDisplayGLWidget::plotPoint(double o1[3], bool active){
	if (active){
		vactivepoint.push_back(o1[0]);		vactivepoint.push_back(o1[1]);		vactivepoint.push_back(o1[2]);
		cactivepoint.push_back(0);		cactivepoint.push_back(0);		cactivepoint.push_back(1);
	}
	else{
		vpoint.push_back(o1[0]);		vpoint.push_back(o1[1]);		vpoint.push_back(o1[2]);
		cpoint.push_back(0);		cpoint.push_back(0);		cpoint.push_back(0);
	}

	plottedPoint[0] = o1[0];		plottedPoint[1] = o1[1];		plottedPoint[2] = o1[2];

	update();
}

void ModelDisplayGLWidget::plotPointSm(piper::hbm::Node pt){
	vpointsm.push_back(pt.getCoordX());		vpointsm.push_back(pt.getCoordY());		vpointsm.push_back(pt.getCoordZ());
	cpointsm.push_back(1);					cpointsm.push_back(1);					cpointsm.push_back(1);
	update();
}

void ModelDisplayGLWidget::plotLine(double o1[3], double o2[3]){
	if (ACTIVE_TOOL == 2){
		vline.clear();
		cline.clear();
	}

	if (ACTIVE_TOOL == 2 || ACTIVE_TOOL == 3){
		cout << "Plotting Line \n";

		vline.push_back(o1[0]);		vline.push_back(o1[1]);		vline.push_back(o1[2]);
		vline.push_back(o2[0]);		vline.push_back(o2[1]);		vline.push_back(o2[2]);

		cline.push_back(colorR);		cline.push_back(colorG);		cline.push_back(colorB);
		cline.push_back(colorR);		cline.push_back(colorG);		cline.push_back(colorB);

		update();
	}
}

void ModelDisplayGLWidget::plotPlane(double o1[3], double o1_far[3], double o2[3], double o2_far[3]){
	if (ACTIVE_TOOL == 3){
		cout << "Plotting Plane \n";
		vline.clear();
		cline.clear();

		plotLine(o1, o2);
		plotLine(o2, o2_far);
		plotLine(o2_far, o1_far);
		plotLine(o1_far, o1);

		update();

		Vector3d First((o1_far[0] - o1[0]), (o1_far[1] - o1[1]), (o1_far[2] - o1[2]));
		Vector3d Second((o2[0] - o1[0]), (o2[1] - o1[1]), (o2[2] - o1[2]));
		Vector3d normal = First.cross(Second);

		f0[0] = o1[0];	f0[1] = o1[1];	f0[2] = o1[2];

		frame1 = First;		frame2 = Second;	frame3 = normal;

	}
}

void ModelDisplayGLWidget::plotPlane(std::vector <piper::hbm::Node*> contour, piper::hbm::Node centroid){
	vpointsm.clear();
	cpointsm.clear();

	double x,y,z, s = 0.1;
	Node pt;
	for (int j = 0; j < 20; j++){
		for (int i = 0; i<contour.size(); i++)
		{
			x = (s+j) * (contour.at(i)->getCoordX() - centroid.getCoordX()) + centroid.getCoordX();
			y = (s+j) * (contour.at(i)->getCoordY() - centroid.getCoordY()) + centroid.getCoordY();
			z = (s+j) * (contour.at(i)->getCoordZ() - centroid.getCoordZ()) + centroid.getCoordZ();
			pt.setCoord(x, y, z);

			plotPointSm(pt);
		}
	}
}

void ModelDisplayGLWidget::mouseDoubleClickEvent(QMouseEvent* event)
{
	if (event->button() == Qt::LeftButton)
	{

		if (IsEntityDisplayEnabled)
		{
			IsPickingEnabled = true;

			makeCurrent();

			m_program->setUniformValue(m_matProjUniform, mat_proj);
			m_program->setUniformValue(m_matMvUniform, mat_modelview);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

			//update();
			render_entity_buffers();

			glm::vec3 screenPos;

			screenPos.x = event->x();
			screenPos.y = event->y();
			screenPos.z = 0;

			//Read only back buffer
			glReadBuffer(GL_BACK);

			glFlush();
			glFinish();

			glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

			unsigned char data[4];
			glReadPixels(screenPos.x, size().height() - screenPos.y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, data);

			// Convert the color back to an integer ID
			int pickedID = data[0] +
				data[1] * 256 +
				data[2] * 256 * 256;

			if (pickedID == 0x00ffffff){ // Full white, must be the background !
				cout << "Background" << "\r\n";
			}
			else{
				map<int, int>::iterator low;
				cout << "mesh " << pickedID << "\r\n";
				low = PickingIDCont.lower_bound(pickedID);
				cout << "Picked ID " << low->first << "||" << "Entity ID: " << low->second << "\r\n";

				//Update the display state of entity
				map<int, bool>::iterator it = EntityDisplayState.find(low->second);
				if (it != EntityDisplayState.end())
				{
					cout << "Toggle picked entity " << "\r\n";
					it->second = !it->second;
				}

				clear_entity_buffers();
				update_entity_buffers();

				//Higlight the selected entity row
				UpdateTable(low->second);
			}

			doneCurrent();
			update();
			glFlush();
			glFinish();

		}
		else{

			ModelDisplayGLWidget::Line line = screenToWorld(event->x(), event->y());

			if (&draw_plane_pt1[0] == NULL){
				draw_plane_pt1[0] = line.x1;			draw_plane_pt1[1] = line.y1;			draw_plane_pt1[2] = line.z1;
				draw_plane_pt2[0] = line.x1;			draw_plane_pt2[1] = line.y1;			draw_plane_pt2[2] = line.z1;

				draw_plane_pt1_far[0] = line.x2;		draw_plane_pt1_far[1] = line.y2;		draw_plane_pt1_far[2] = line.z2;
				draw_plane_pt2_far[0] = line.x2;		draw_plane_pt2_far[1] = line.y2;		draw_plane_pt2_far[2] = line.z2;
			}
			else{
				draw_plane_pt1[0] = draw_plane_pt2[0];			draw_plane_pt1[1] = draw_plane_pt2[1];			draw_plane_pt1[2] = draw_plane_pt2[2];
				draw_plane_pt2[0] = line.x1;			draw_plane_pt2[1] = line.y1;			draw_plane_pt2[2] = line.z1;

				draw_plane_pt1_far[0] = draw_plane_pt2_far[0];	draw_plane_pt2_far[1] = draw_plane_pt2_far[1];	draw_plane_pt1_far[2] = draw_plane_pt2_far[2];
				draw_plane_pt2_far[0] = line.x2;		draw_plane_pt2_far[1] = line.y2;		draw_plane_pt2_far[2] = line.z2;

				if (ACTIVE_TOOL == 2){
					plotLine(draw_plane_pt1, draw_plane_pt2);
				}
				else if (ACTIVE_TOOL == 3){
					plotPlane(draw_plane_pt1, draw_plane_pt1_far, draw_plane_pt2, draw_plane_pt2_far);
				}
			}

		if (plane_pt1 != NULL && plane_pt2 != NULL && plane_pt3 != NULL && ACTIVE_TOOL == 1){
			double near_point[3] = { line.x1, line.y1, line.z1 };
			double far_point[3] = { line.x2, line.y2, line.z2 };
			vector<double> pt = ray_intersection(near_point, far_point, plane_pt1, plane_pt2, plane_pt3);

				double point[3] = { pt.at(0), pt.at(1), pt.at(2) };
				if (event->modifiers() & Qt::ControlModifier){
					plotPoint(point);
					addContourPoint();
				}
				else if (event->modifiers() & Qt::AltModifier){
					plotPoint(point);
					modifyContourPoint();
				}
				else{
					nearestPt(point);
				}
			}
			

		}
	}
}

ModelDisplayGLWidget::Line ModelDisplayGLWidget::screenToWorld(GLfloat winX, GLfloat winY){

	glm::vec3 NearPlaneCoords, FarPlaneCoords;
	glm::mat4 modelviewMatrix;
	glm::mat4 projectionMatrix;
	glm::mat4 modelviewMatrix_temp;
	glm::mat4 projectionMatrix_temp;
	glm::vec4 viewport;
	float modelview[16];
	float projection[16];

	//QT to OpenGL convention
	winY = size().height() - winY - 1;

	//Viewport
	viewport = glm::vec4(0.0f, 0.0f, size().width(), size().height());

	//Model view matrix
	mat_modelview.copyDataTo(modelview);
	modelviewMatrix_temp = glm::make_mat4(modelview);
	modelviewMatrix = glm::transpose(modelviewMatrix_temp);

	//projection matrix
	mat_proj.copyDataTo(projection);
	projectionMatrix_temp = glm::make_mat4(projection);
	projectionMatrix = glm::transpose(projectionMatrix_temp);

	//For near plane
	glm::vec3 near_screen = glm::vec3(winX, winY, 0);
	//Unproject
	NearPlaneCoords = glm::unProject(near_screen, modelviewMatrix, projectionMatrix, viewport);
	cout << "NearPlaneCoords x: " << NearPlaneCoords.x << " NearPlaneCoords y: " << NearPlaneCoords.y << " NearPlaneCoords z:" << NearPlaneCoords.z << "\r\n";


	//For far plane
	glm::vec3 far_screen = glm::vec3(winX, winY, 1);
	//Unproject
	FarPlaneCoords = glm::unProject(far_screen, modelviewMatrix, projectionMatrix, viewport);
	cout << "FarPlaneCoords x : " << FarPlaneCoords.x << " FarPlaneCoords y : " << FarPlaneCoords.y << " FarPlaneCoords z: " << FarPlaneCoords.z << "\r\n";

	ModelDisplayGLWidget::Line line;

	line.x1 = NearPlaneCoords.x;	line.y1 = NearPlaneCoords.y;	line.z1 = NearPlaneCoords.z;
	line.x2 = FarPlaneCoords.x;		line.y2 = FarPlaneCoords.y;		line.z2 = FarPlaneCoords.z;

	return line;
}

void ModelDisplayGLWidget::nearestPt(double point[3]){
	double nearestPt[3], minDist;
	int i = 0;
	piper::hbm::Id nearestPtID;
	while (i < vpoints.size()){
		double xd, yd, zd, dist;
		xd = vpoints.at(i) - point[0];
		yd = vpoints.at(i + 1) - point[1];
		zd = vpoints.at(i + 2) - point[2];

		dist = (xd*xd) + (yd*yd) + (zd*zd);

		if (i == 0){

			minDist = dist;

			nearestPt[0] = vpoints.at(i);
			nearestPt[1] = vpoints.at(i+1);
			nearestPt[2] = vpoints.at(i+2);
		}

		if (minDist > dist){
			minDist = dist;

			nearestPt[0] = vpoints.at(i);
			nearestPt[1] = vpoints.at(i + 1);
			nearestPt[2] = vpoints.at(i + 2);

			selectedContourPtNo = i/3;
		}

		i+=3;
	}
	vactivepoint.clear();
	cactivepoint.clear();
	plotPoint(nearestPt, true);
}

void ModelDisplayGLWidget::keyPressEvent(QKeyEvent* event){
	if (Qt::Key_Delete == event->key()){
		if (ACTIVE_TOOL == 1){
			removeContourPoint();
		}
	}
}

//Compute ray intersection here.
vector<double> ModelDisplayGLWidget::ray_intersection(double La[3], double Lb[3], double p1[3], double p2[3], double p3[3])
{
	// consider parametric form of general point on line through 2 points La and Lb:		( La + (Lb - La)t )
	// consider parametric form of general point on plane through 3 points p1, p2, p3:		( p1 + (p2-p1)u + (p3-p1)v )

	// to determine point of intersection, solve following (vector form) simultaneous equation for t:-
	//			La + (Lb - La)t = p1 + (p2-p1)u + (p3-p1)v
	//		=>	La - p1 = (La-Lb)t + (p2-p1)u + (p3-p1)v

	double xa = La[0];	double ya = La[1];	double za = La[2];
	double xb = Lb[0];	double yb = Lb[1];	double zb = Lb[2];

	// 3 points on plane
	double x0 = p1[0];	double y0 = p1[1];	double z0 = p1[2];
	double x1 = p2[0];	double y1 = p2[1];	double z1 = p2[2];
	double x2 = p3[0];	double y2 = p3[1];	double z2 = p3[2];

	// coefficient matrix
	double mat[9] = { (xa - xb), (x1 - x0), (x2 - x0),
		(ya - yb), (y1 - y0), (y2 - y0),
		(za - zb), (z1 - z0), (z2 - z0) };	// row-major


	glm::dmat3 dmat3_mat = glm::make_mat3(mat);
	dmat3_mat = glm::transpose(dmat3_mat);

	// solve simultaneous equations
	glm::dmat3 dmat3_mat_inv = glm::inverse(dmat3_mat);

	glm::dvec3 dvec3_vec = glm::dvec3((xa - x0), (ya - y0), (za - z0));

	glm::dvec3 dvec3_sol = dmat3_mat_inv * dvec3_vec;

	double t = dvec3_sol.x;
	double u = dvec3_sol.y;
	double v = dvec3_sol.z;

	vector<double> point_t;

	point_t.push_back(xa + (xb - xa) * t);
	point_t.push_back(ya + (yb - ya) * t);
	point_t.push_back(za + (zb - za) * t);

	cout << " Point : " << point_t.at(0) << " :: " << point_t.at(1) << " :: " << point_t.at(2) << "\n";
	return point_t;
}

void ModelDisplayGLWidget::makeFrames(int n){
	n = n + 1;
	vector<float>* pcoordframebuffer = NULL;
	vector<float>* pcb = NULL;
	pcoordframebuffer = &vaxis;
	pcb = &caxis;
	double origin[3], point1[3], point2[3], point3[3], frac;
	for (int i = 1; i < n; i++){
		frac = (double)i / n;
		origin[0] = f0_old[0] + (f0[0] - f0_old[0]) * frac;		origin[1] = f0_old[1] + (f0[1] - f0_old[1]) * frac;		origin[2] = f0_old[2] + (f0[2] - f0_old[2]) * frac;
		point1[0] = f1_old[0] + (f1[0] - f1_old[0]) * frac;		point1[1] = f1_old[1] + (f1[1] - f1_old[1]) * frac;		point1[2] = f1_old[2] + (f1[2] - f1_old[2]) * frac;
		point2[0] = f2_old[0] + (f2[0] - f2_old[0]) * frac;		point2[1] = f2_old[1] + (f2[1] - f2_old[1]) * frac;		point1[2] = f2_old[2] + (f2[2] - f2_old[2]) * frac;
		point3[0] = f3_old[0] + (f3[0] - f3_old[0]) * frac;		point3[1] = f3_old[1] + (f3[1] - f3_old[1]) * frac;		point1[2] = f3_old[2] + (f3[2] - f3_old[2]) * frac;

		Vector3d First((point1[0] - origin[0]), (point1[1] - origin[1]), (point1[2] - origin[2]));
		Vector3d Second((point2[0] - origin[0]), (point2[1] - origin[1]), (point2[2] - origin[2]));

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
		pcoordframebuffer->push_back(origin[0]);
		pcoordframebuffer->push_back(origin[1]);
		pcoordframebuffer->push_back(origin[2]);

		// Push R
		pcb->push_back(1.0);
		pcb->push_back(0);
		pcb->push_back(0);

		//Push First Direction
		pcoordframebuffer->push_back(origin[0] + First.x());
		pcoordframebuffer->push_back(origin[1] + First.y());
		pcoordframebuffer->push_back(origin[2] + First.z());

		pcb->push_back(1.0);
		pcb->push_back(0);
		pcb->push_back(0);


		//Push Origin - 2
		pcoordframebuffer->push_back(origin[0]);
		pcoordframebuffer->push_back(origin[1]);
		pcoordframebuffer->push_back(origin[2]);

		//Push G
		pcb->push_back(0);
		pcb->push_back(1.0);
		pcb->push_back(0);

		//Push Second Direction
		pcoordframebuffer->push_back(origin[0] + Second.x());
		pcoordframebuffer->push_back(origin[1] + Second.y());
		pcoordframebuffer->push_back(origin[2] + Second.z());

		pcb->push_back(0);
		pcb->push_back(1.0);
		pcb->push_back(0);

		//Push Origin - 3
		pcoordframebuffer->push_back(origin[0]);
		pcoordframebuffer->push_back(origin[1]);
		pcoordframebuffer->push_back(origin[2]);

		//Push B
		pcb->push_back(0);
		pcb->push_back(0);
		pcb->push_back(1.0);

		//Push third Direction
		pcoordframebuffer->push_back(origin[0] + Third.x());
		pcoordframebuffer->push_back(origin[1] + Third.y());
		pcoordframebuffer->push_back(origin[2] + Third.z());

		pcb->push_back(0);
		pcb->push_back(0);
		pcb->push_back(1.0);
	}

	update();
}

void ModelDisplayGLWidget::makeFrameContour(int n, int fn){
	vaxis.clear();
	caxis.clear();

	double origin[3], point1[3], frac;

	frac = (double)fn / n;

	origin[0] = f0_old[0] + (f0[0] - f0_old[0]) * frac;		origin[1] = f0_old[1] + (f0[1] - f0_old[1]) * frac;		origin[2] = f0_old[2] + (f0[2] - f0_old[2]) * frac;
	point1[0] = f1_old[0] + (f1[0] - f1_old[0]) * frac;		point1[1] = f1_old[1] + (f1[1] - f1_old[1]) * frac;		point1[2] = f1_old[2] + (f1[2] - f1_old[2]) * frac;

	Vector3d First((point1[0] - origin[0]), (point1[1] - origin[1]), (point1[2] - origin[2]));

	prepare_buffers(First, 3.0, origin);
	update();
}

void ModelDisplayGLWidget::addContour(){
	cout << "Adding Contour";
}

QVariantMap ModelDisplayGLWidget::setGebodVals(){
	QQmlEngine engine;
	QQmlComponent component(&engine, "../../piper/src/application/module/iitd/PersonalizeTab.qml");
	QObject *object = component.create();
	QVariantMap map;

    cout << Context::instance().project().target().anthropometricLength.size() << "\n";
    if (Context::instance().project().target().anthropometricLength.size() > 0){
        for (auto it = Context::instance().project().target().anthropometricLength.begin(); it != Context::instance().project().target().anthropometricLength.end(); ++it){
			
			//replacing '-' with '_' in target names
			std::string name = (*it).name();
			std::replace(name.begin(), name.end(), '-', '_');

			map.insert(QString::fromUtf8(name.c_str()), QString::number((*it).value()));
			cout << (*it).name().c_str() << " :: " << (*it).value() << "\n";
		}
	}
	else
        pInfo() << INFO << "Target dimensions not generated";
    return map;
}

void ModelDisplayGLWidget::addLandmark(const QString& m_name){
	std::string file = m_name.toUtf8().constData();

	cout << "Adding Landmark :: " << file << "\n";

    Metadata& m_meta = Context::instance().project().model().metadata();

	m_meta.addLandmark(file,elt_adr);

	cout << "\n\n TESTING ============================================= \n\n";

	//TEST

    hbm::HumanBodyModel& m_humanBodyModel = Context::instance().project().model();
	piper::hbm::FEModel& m_fem = m_humanBodyModel.fem();

    Metadata::LandmarkCont const& landmarks = Context::instance().project().model().metadata().landmarks();
	for (Metadata::LandmarkCont::const_iterator it = landmarks.begin(); it != landmarks.end(); ++it) {
		std::string frameoriginstr = it->second.name();
		Eigen::Vector3d cordi = it->second.position(m_fem);
		Landmark::Type type;
		string val;
		type = it->second.type();
		VCoord allCoord;
		VId IDs = it->second.node;
		VId groupNode = it->second.get_groupNode();
		switch (type)
		{
		case Landmark::Type::POINT:
		{
			val = "POINT";
			break;
		}
		case Landmark::Type::BARYCENTER:
		{
			val = "BARYCENTER";
			break;
		}
		case Landmark::Type::SPHERE:
		{
			val = "SPHERE";
			break;
		}
		}
		cout << IDs.size() << " :: " << groupNode.size() << " :: " << val << " x :: " << cordi[0] << " y :: " << cordi[1] << " z :: " << cordi[2] << "\n";
		/*
		for (auto itt = IDs.begin(); itt != IDs.end(); ++itt)
		{
			cout << *itt << " :: ";
		}
		
		Node node;
		for (auto it1 = groupNode.begin(); it1 != groupNode.end(); ++it1) {
			SId currentGroupNode = m_fem.getGroupNode(*it1).get();
			for (SId::const_iterator it2 = currentGroupNode.begin(); it2 != currentGroupNode.end(); ++it2){
				node = m_fem.getNode(*it2);
				cout << node.getId() << " :: " << node.getCoordX() << " :: " << node.getCoordY() << " :: " << node.getCoordZ() << "\n";
			}
		}*/
	}

}

void ModelDisplayGLWidget::setTool(int tool_id){
	ACTIVE_TOOL = tool_id;

	vaxis.clear();
	caxis.clear();

	switch (tool_id){
	case 0:
		std::cout << "Activating NONE Tool \n";
		QApplication::setOverrideCursor(QCursor(Qt::ArrowCursor));
		break;
	case 1:
        pInfo() << START << QStringLiteral("Contour Editing Mode") ;
		pInfo() << INFO << QStringLiteral("Select a contour from Contours Table") ;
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
		std::cout << "Activating ROTATION AXIS\n";
		QApplication::setOverrideCursor(QCursor(Qt::ArrowCursor));
		plotContourRotationAxis();
		break;
	case 5:
		std::cout << "Activating CONTOUR ROTATION Tool\n";
		QApplication::setOverrideCursor(QCursor(Qt::ArrowCursor));
		break;
	}
}

void ModelDisplayGLWidget::plotContourRotationAxis(){
	if (!Context::instance().project().model().empty()){

		Metadata& m_meta = Context::instance().project().model().metadata();
		m_meta.m_hbm_contours.sort_all();

		vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, selectedBodyRegionNo);

		vector<piper::hbm::Node*> contour;

		if (bodyRegion.size()){
			contour = bodyRegion.at(selectedContourNo)->contour_points;

			//Centroid Calculation ==============

			double x = 0, y = 0, z = 0;
			
			Node centroid;
			centroid.setCoord(x, y, z);

			for (int i = 0; i<contour.size(); i++)
			{
				x = centroid.getCoordX() + contour.at(i)->getCoordX();
				y = centroid.getCoordY() + contour.at(i)->getCoordY();
				z = centroid.getCoordZ() + contour.at(i)->getCoordZ();
				centroid.setCoord(x, y, z);
			}
			x = centroid.getCoordX() / contour.size();
			y = centroid.getCoordY() / contour.size();
			z = centroid.getCoordZ() / contour.size();
			centroid.setCoord(x, y, z);

			plotPointSm(centroid);
			
			//Centroid Calculation ==============

			Node FirstDirection, SecondDirection;
			Line line;

			line.P1.setCoord(x, y, z);
			line.P2.setCoord(contour.at(1)->getCoordX(), contour.at(1)->getCoordY(), contour.at(1)->getCoordZ());

			x = contour.at(1)->getCoordX() - contour.at(3)->getCoordX();
			y = contour.at(1)->getCoordY() - contour.at(3)->getCoordY();
			z = contour.at(1)->getCoordZ() - contour.at(3)->getCoordZ();

			FirstDirection.setCoord(x,y,z);

			x = contour.at(2)->getCoordX() - contour.at(3)->getCoordX();
			y = contour.at(2)->getCoordY() - contour.at(3)->getCoordY();
			z = contour.at(2)->getCoordZ() - contour.at(3)->getCoordZ();

			SecondDirection.setCoord(x, y, z);

			Vector3d First((contour.at(1)->getCoordX() - centroid.getCoordX()), (contour.at(1)->getCoordY() - centroid.getCoordY()), (contour.at(1)->getCoordZ() - centroid.getCoordZ()));
			Vector3d Second((contour.at(2)->getCoordX() - centroid.getCoordX()), (contour.at(2)->getCoordY() - centroid.getCoordY()), (contour.at(2)->getCoordZ() - centroid.getCoordZ()));

			//Get Third Direction
			Vector3d Third = First.cross(Second);

			Third.normalize();

			plotFrame(centroid, FirstDirection, SecondDirection);
			plotPlane(contour, centroid);

			active_plane.Origin = centroid;
			active_plane.Dir1 = FirstDirection;
			active_plane.Dir2 = SecondDirection;

		}
		else{
            pInfo() << "Empty Body Region" << endl;
		}
	}
}

}
}
