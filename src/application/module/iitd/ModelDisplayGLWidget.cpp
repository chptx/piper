#include <qopenglwidget.h>
#include <qopenglfunctions_4_3_compatibility.h>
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
#define PI 3.1415926535897932384626433832795

namespace piper {
namespace iit {
	using namespace hbm;
	using namespace Eigen;
	using namespace std;

	static const char *vertexShaderSource =
		"#version 330 core\n"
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
		"#version 330 core\n"
		"#extension GL_OES_standard_derivatives : enable\n"
		"uniform int IsEntityDisplayEnabled;\n"
		"uniform int IsPickingEnabled;\n"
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
		"		FragColor.rgb = mix(vec3(0.0), col, edgeFactor());\n"
		"		FragColor.a = 1.0;\n"
		"	} else if (IsPickingEnabled == 1) {\n"
		"		FragColor = vec4(col, 1.0);\n"
		"	}\n"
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

	initializeEntityattributes();

	result = m_program->bind();

	std::cout << "Result of binding m_program" << result << "\r\n";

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
		renderProjPoints();
		renderLine();
		renderPoint();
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

#ifdef FEATURE_MOUSE_PICKING



void ModelDisplayGLWidget::mouseDoubleClickEvent(QMouseEvent* event)
{

	GLfloat winX, winY, z;
	glm::vec3 ModelCoords;
	glm::mat4 modelviewMatrix;
	glm::mat4 projectionMatrix;
	glm::vec4 viewport;
	float modelview[16];
	float projection[16];
	
	if ( event->button() == Qt::LeftButton )
    {
		winX = event->x();
		
		//QT to OpenGL convention
		winY = size().height() - event->y();

		//Read the depth component from frame buffer.
		glReadPixels(winX, winY, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &z);
		glm::vec3 screen = glm::vec3(winX, winY, z);
		std::cout << "Screen x" << screen.x << " Screen y: " << screen.y << "Depth z: " << screen.z << "\r\n";

		//Viewport
		viewport = glm::vec4(0.0f, 0.0f, size().width(), size().height());
		
		//Model view matrix
		mat_modelview.copyDataTo(modelview);
		modelviewMatrix = glm::make_mat4(modelview);

		//projection matrix
		mat_proj.copyDataTo(projection);
		projectionMatrix =  glm::make_mat4(projection);

		//Unproject
		ModelCoords = glm::unProject(screen, modelviewMatrix, projectionMatrix, viewport);
		std::cout<< "x"<< ModelCoords.x <<"y: "<< ModelCoords.y << "z:" << ModelCoords.z << "\r\n";

	}        

}

#endif


#ifdef FEATURE_MOUSE_SELECTION

/*
void ModelDisplayGLWidget::mouseDoubleClickEvent(QMouseEvent* event)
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
		glReadPixels(screenPos.x, size().height() - screenPos.y,1,1, GL_RGBA, GL_UNSIGNED_BYTE, data);

		// Convert the color back to an integer ID
		int pickedID = data[0] + 
					data[1] * 256 +
					data[2] * 256*256;
	
		if (pickedID == 0x00ffffff){ // Full white, must be the background !
			std::cout<< "Background" << "\r\n";
		}else{
			std::map<int , int>:: iterator low;
			std::cout << "mesh " << pickedID << "\r\n";
			low = PickingIDCont.lower_bound(pickedID); 
			std::cout <<"Picked ID " << low->first << "||"<< "Entity ID: "<< low->second << "\r\n";
			
			//Update the display state of entity
			std::map<int, bool>::iterator it = EntityDisplayState.find(low->second);
			if (it != EntityDisplayState.end())
			{
				std::cout << "Toggle picked entity " << "\r\n";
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
		//Its full model display
		IsPickingEnabled = true;

		makeCurrent();

		m_program->setUniformValue(m_matProjUniform, mat_proj);
		m_program->setUniformValue(m_matMvUniform, mat_modelview);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		render_model_buffers();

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
		
		std::cout << "Picked Node ID " << pickedID << "\r\n";

		doneCurrent();
		update();
		glFlush();
		glFinish();

		IsPickingEnabled = false;

	}


}
*/


void ModelDisplayGLWidget::addColorForElement(Element1D const& elem)
{
	std::vector<float>* pcb = NULL;
	ElemDef const& elemDef = elem.get();

	if (elem.getType() == ElementType::ELT_BAR) {

		pcb = &entity_clines;

		for (auto it = elemDef.begin(); it != elemDef.end(); ++it) {
			pcb->push_back(pickingcolorR);
			pcb->push_back(pickingcolorG);
			pcb->push_back(pickingcolorB);
		}

	}
}



void ModelDisplayGLWidget::addColorForElement(Element2D const& elem)
{
	ElemDef const& elemDef = elem.get();

	if (elem.getType() == ElementType::ELT_TRI)
	{
		for (int i = 0; i < 3; ++i)
		{
			// push color rgb into ctriangles
			entity_ctriangles.push_back(pickingcolorR);
			entity_ctriangles.push_back(pickingcolorG);
			entity_ctriangles.push_back(pickingcolorB);
		}
	}
	else if (elem.getType() == ElementType::ELT_QUAD)
	{
		for (int tri = 0; tri < 2; ++tri)
		{
			for (int i = 0; i < 3; ++i)
			{
				// push color rgb into cquadtriangles
				entity_cquadtriangles.push_back(pickingcolorR);
				entity_cquadtriangles.push_back(pickingcolorG);
				entity_cquadtriangles.push_back(pickingcolorB);

			}
		}
	}

}

void ModelDisplayGLWidget::addColorForElement(Element3D const& elem)
{
	ElemDef const& elemDef = elem.get();

	if (elem.getType() == ElementType::ELT_TETRA)
	{
		for (int i = 0; i < 4; ++i)
		{
			for (int j = 0; j < 3; ++j)
			{
				// push color rgb of vertex j of triangle i into ctriangles
				entity_ctriangles.push_back(pickingcolorR);
				entity_ctriangles.push_back(pickingcolorG);
				entity_ctriangles.push_back(pickingcolorB);
			}

		}
	}
	else if (elem.getType() == ElementType::ELT_PENTA)
	{
		for (int i = 0; i < 2; ++i)
		{
			for (int j = 0; j < 3; ++j)
			{
				// push color rgb of vertex j of triangle i into ctriangles
				entity_ctriangles.push_back(pickingcolorR);
				entity_ctriangles.push_back(pickingcolorG);
				entity_ctriangles.push_back(pickingcolorB);
			}
		}

		for (int i = 0; i < 3; ++i)
		{
			for (int j = 0; j < 2; ++j)
			{
				for (int i = 0; i < 3; ++i)
				{	
					// push color rgb into cquadtriangles
					entity_cquadtriangles.push_back(pickingcolorR);
					entity_cquadtriangles.push_back(pickingcolorG);
					entity_cquadtriangles.push_back(pickingcolorB);
	
				}

			}
		}

	}
	else if (elem.getType() == ElementType::ELT_HEXA)
	{
		for (int i = 0; i < 6; ++i)
		{
			for (int j = 0; j < 2; ++j)
			{
				for (int i = 0; i < 3; ++i)
				{
					// push color rgb into cquadtriangles
					entity_cquadtriangles.push_back(pickingcolorR);
					entity_cquadtriangles.push_back(pickingcolorG);
					entity_cquadtriangles.push_back(pickingcolorB);
					
				}

			}
		}

	}

}


void ModelDisplayGLWidget::addElement(Element1D const& elem)
{	
	std::vector<float>* pvb = NULL;
	std::vector<float>* pcb = NULL;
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




//Prepare color buffers for selective entity display.
//The entity not be displayed is given background color.
void ModelDisplayGLWidget::prepare_entity_color_buffers(unsigned int entity_id, bool entity_selected_state)
{
	Metadata::EntityCont const& entities = m_humanBodyModel->metadata().entities();

	int element1dcount = 0;
	int element2dcount = 0;
	int element3dcount = 0;


	int entity_count = entities.size();
	std::cout << "entity_count " << entity_count << "\r\n";

	//m_program->setUniformValue(m_IsEntityDisplayEnabled, 0);

	//For each entitiy call this 
	unsigned int i = 0;
	unsigned int j = 0;
	for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
		++i;
		j = i*(0x00FFFFFF / entity_count);
		PickingIDCont.insert(std::pair<int, int>(j, i-1));
		SId const& groupElement1D = it->second.groupElement1D;
		SId const& groupElement2D = it->second.groupElement2D;
		SId const& groupElement3D = it->second.groupElement3D;

		glm::vec3 colorID = getColorID(j);

		//set background color if selected, selected implies not to show
		if (i == entity_id + 1 && entity_selected_state == true)
		{
			pickingcolorR = 0.25;
			pickingcolorG = 0.25;
			pickingcolorB = 0.25;

		}
		else {
			pickingcolorR = colorID.r;
			pickingcolorG = colorID.g;
			pickingcolorB = colorID.b;

		}

		//Push 2D elements for a particular entity
		for (auto it = groupElement2D.begin(); it != groupElement2D.end(); ++it) {
			SId sid = m_fem->getGroupElements2D().getEntity(*it)->get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				Element2D const& elem = m_fem->getElement2D(*it);
				element2dcount++;
				addColorForElement(elem);
			}
		}

		//Push 3D elements for a particular entity
		for (auto it = groupElement3D.begin(); it != groupElement3D.end(); ++it) {
			SId sid = m_fem->getGroupElements3D().getEntity(*it)->get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				Element3D const& elem = *(m_fem->get<Element3D>(*it));
				element3dcount++;
				addColorForElement(elem);
			}
		}

		//Push 1D elements for a particular entity
		for (auto it = groupElement1D.begin(); it != groupElement1D.end(); ++it) {
			SId sid = m_fem->getGroupElements1D().getEntity(*it)->get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				Element1D const& elem = *(m_fem->get<Element1D>(*it));
				element1dcount++;
				addColorForElement(elem);
			}
		}


	}

}


void ModelDisplayGLWidget::UpdateEntityDisplayBuffers(unsigned int entity_id,bool entity_state)
{
	std::cout << __LINE__ << "\r\n";
	//clear_entity_color_buffers();
	clear_entity_buffers();
	std::cout << __LINE__ << "\r\n";
	//prepare_entity_color_buffers(entity_id, entity_state);

	//Update the display state of entity
	std::map<int, bool>::iterator it = EntityDisplayState.find(entity_id);
	if (it != EntityDisplayState.end())
		it->second = entity_state;
	update_entity_buffers();
	std::cout << __LINE__ << "\r\n";
}


void ModelDisplayGLWidget::InvertEntityDisplayState()
{
	clear_entity_buffers();

	//Invert the display state of entity
	for (std::map<int, bool>::iterator it = EntityDisplayState.begin(); it != EntityDisplayState.end(); ++it) {
		it->second = !it->second;
	}

	update_entity_buffers();
	
}




void ModelDisplayGLWidget::ResetEntityDisplayState()
{
	clear_entity_buffers();

	//Invert the display state of entity
	for (std::map<int, bool>::iterator it = EntityDisplayState.begin(); it != EntityDisplayState.end(); ++it) {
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
	std::cout << "entity_count " << entity_count << "\r\n";

	//For each entitiy call this 
	unsigned int i = 0;
	unsigned int j = 0;
	for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {	
		++i;
		j = i*(0x00FFFFFF / entity_count);

		//do not push an entity if hide selected from UI
		std::map<int, bool>::iterator State_it = EntityDisplayState.find(i-1);
		//std::cout << "i-1 = " << i-1 << "\r\n";
		//std::cout << "State_it->second = " << State_it->second << "\r\n";
		if (State_it->second == true)
			continue;
		PickingIDCont.insert(std::pair<int, int>(j, i-1));
		SId const& groupElement1D = it->second.groupElement1D;
		SId const& groupElement2D = it->second.groupElement2D;
		SId const& groupElement3D = it->second.groupElement3D;


		glm::vec3 colorID = getColorID(j);

		pickingcolorR = colorID.r;
		pickingcolorG = colorID.g;
		pickingcolorB = colorID.b;


		//Push 2D elements for a particular entity
		for (auto it = groupElement2D.begin(); it != groupElement2D.end(); ++it) {
			SId sid = m_fem->getGroupElements2D().getEntity(*it)->get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				Element2D const& elem = m_fem->getElement2D(*it);
				element2dcount++;
				addElement(elem);
			}
		}

		//Push 3D elements for a particular entity
		for (auto it = groupElement3D.begin(); it != groupElement3D.end(); ++it) {
			SId sid = m_fem->getGroupElements3D().getEntity(*it)->get();
			for (auto it = sid.begin(); it != sid.end(); ++it) {
				Element3D const& elem = *(m_fem->get<Element3D>(*it));
				element3dcount++;
				addElement(elem);
			}
		}

		//Push 1D elements for a particular entity
		for (auto it = groupElement1D.begin(); it != groupElement1D.end(); ++it) {
			SId sid = m_fem->getGroupElements1D().getEntity(*it)->get();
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
	

	int entity_count = entities.size();
	std::cout << "entity_count "<< entity_count << "\r\n";
	
	m_program->setUniformValue(m_IsEntityDisplayEnabled, 0);

	//For each entitiy call this 
	 unsigned int i = 0;
	 unsigned int j = 0;
	 for(Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it ) {
		 //false implies it has to be displayed
		 EntityDisplayState.insert(std::pair<int, bool>(i, false));
		 ++i; 
		 j = i*( 0x00FFFFFF/entity_count );
		 PickingIDCont.insert(std::pair<int, int>(j,i-1));
		 SId const& groupElement1D =  it->second.groupElement1D;
		 SId const& groupElement2D =  it->second.groupElement2D;
		 SId const& groupElement3D =  it->second.groupElement3D;


		 glm::vec3 colorID = getColorID(j); 

		 pickingcolorR = colorID.r;
		 pickingcolorG = colorID.g;
		 pickingcolorB = colorID.b;
 

		 //Push 2D elements for a particular entity
		 for (auto it = groupElement2D.begin(); it != groupElement2D.end(); ++it) {
			SId sid = m_fem->getGroupElements2D().getEntity(*it)->get();
			for(auto it=sid.begin(); it!=sid.end(); ++it) {
				Element2D const& elem = m_fem->getElement2D(*it);
				element2dcount++;
				addElement(elem);
			}
		 }

		//Push 3D elements for a particular entity
		 for (auto it = groupElement3D.begin(); it != groupElement3D.end(); ++it) {
			 SId sid = m_fem->getGroupElements3D().getEntity(*it)->get();
			 for(auto it=sid.begin(); it!=sid.end(); ++it) {
				 Element3D const& elem = *(m_fem->get<Element3D>(*it));
				 element3dcount++;
				 addElement(elem);
			 }
		 }
		 
		 //Push 1D elements for a particular entity
		 for (auto it = groupElement1D.begin(); it != groupElement1D.end(); ++it) {
			 SId sid = m_fem->getGroupElements1D().getEntity(*it)->get();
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

	mod_vlines.clear();
	mod_vtriangles.clear();
	mod_vquadtriangles.clear();

	bctriangles.clear();
	bcquadtriangles.clear();

	clines.clear();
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
		std::cout << "Okay" << "\r\n";
	else
		std::cout << "Not Okay" << "\r\n";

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
	prepare_entity_buffers();

	//Enable picking in Entity display mode by default
	//TODO: this code can be optimised !!
	if (entityDisplayState == true)
	{
		IsEntityDisplayEnabled = true;
		m_program->setUniformValue(m_IsEntityDisplayEnabled, 1);
		std::cout << "Enabling entity display" << "\r\n";
	}
	else {
		IsEntityDisplayEnabled = false;
		m_program->setUniformValue(m_IsEntityDisplayEnabled, 0);
		std::cout << "Disabling Entity Dsiaplay " << "\r\n";
	}


}

//DEFAULT ==============================================================================================

void ModelDisplayGLWidget::prepare_buffers_elements1D()
{
		using namespace piper::hbm;

		const Nodes& nodes = m_fem->getNodes();

		const Elements1D& elements1D = m_fem->getElements1D();

		std::vector<float>* pvb = NULL;
		std::vector<float>* pcb = NULL;
		std::vector<float>* pnodeIDcb = NULL;


		for (Elements1D::const_iterator it = elements1D.begin(); it != elements1D.end(); ++it)
		{
			const Id& id = elements1D.curId(it);

			const Element1D* pElement1D = elements1D.curDef(it);
			
			const ElemDef& elemDef = pElement1D->get();

			if (pElement1D->getType() == ElementType::ELT_BAR)
			{
				if (MODIFIED_STATE == 0){
					pvb = &vlines;
					pcb = &clines;
				}
				else{
					pvb = &mod_vlines;
					pcb = &clines;
				}
				pnodeIDcb = &nodeID_clines;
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

					//Push Node IDs as colors
					glm::vec3 colorID = getColorID(pNode->getId());
					pnodeIDcb->push_back(colorID.r);
					pnodeIDcb->push_back(colorID.g);
					pnodeIDcb->push_back(colorID.b);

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
		float cbElem[4*3];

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
				for (int i = 0; i < 3; ++i)
				{
					if (MODIFIED_STATE == 0){
						// push vertex coords into vtriangles
						vtriangles.push_back(vbElem[3 * i + 0]);
						vtriangles.push_back(vbElem[3 * i + 1]);
						vtriangles.push_back(vbElem[3 * i + 2]);
					}
					else{
						mod_vtriangles.push_back(vbElem[3 * i + 0]);
						mod_vtriangles.push_back(vbElem[3 * i + 1]);
						mod_vtriangles.push_back(vbElem[3 * i + 2]);
					}
					// push color rgb into ctriangles
					ctriangles.push_back(colorR);
					ctriangles.push_back(colorG);
					ctriangles.push_back(colorB);

					//Push Node IDs as color
					nodeID_ctriangles.push_back(cbElem[3 * i + 0]);
					nodeID_ctriangles.push_back(cbElem[3 * i + 1]);
					nodeID_ctriangles.push_back(cbElem[3 * i + 2]);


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
						if (MODIFIED_STATE == 0){
							// push vertex coords into vquadtriangles
							vquadtriangles.push_back(vbElem[3 * ii[i] + 0]);
							vquadtriangles.push_back(vbElem[3 * ii[i] + 1]);
							vquadtriangles.push_back(vbElem[3 * ii[i] + 2]);
						}
						else{
							// push vertex coords into vquadtriangles
							mod_vquadtriangles.push_back(vbElem[3 * ii[i] + 0]);
							mod_vquadtriangles.push_back(vbElem[3 * ii[i] + 1]);
							mod_vquadtriangles.push_back(vbElem[3 * ii[i] + 2]);
						}
						// push color rgb into cquadtriangles
						cquadtriangles.push_back(colorR);
						cquadtriangles.push_back(colorG);
						cquadtriangles.push_back(colorB);


						//Push Node IDs as color
						nodeID_cquadtriangles.push_back(cbElem[3 * ii[i] + 0]);
						nodeID_cquadtriangles.push_back(cbElem[3 * ii[i] + 1]);
						nodeID_cquadtriangles.push_back(cbElem[3 * ii[i] + 2]);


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
		float colors[8*3];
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
					for (int j = 0; j < 3; ++j)
					{
						if (MODIFIED_STATE == 0){
							// push coords of vertex j of triangle i into vtriangles
							vtriangles.push_back(vertices[((i + j) % 4) * 3 + 0]);
							vtriangles.push_back(vertices[((i + j) % 4) * 3 + 1]);
							vtriangles.push_back(vertices[((i + j) % 4) * 3 + 2]);
						}
						else{
							// push coords of vertex j of triangle i into vtriangles
							mod_vtriangles.push_back(vertices[((i + j) % 4) * 3 + 0]);
							mod_vtriangles.push_back(vertices[((i + j) % 4) * 3 + 1]);
							mod_vtriangles.push_back(vertices[((i + j) % 4) * 3 + 2]);
						}

						// push color IDs of vertex j of triangle i into vtriangles
						nodeID_ctriangles.push_back(colors[((i + j) % 4) * 3 + 0]);
						nodeID_ctriangles.push_back(colors[((i + j) % 4) * 3 + 1]);
						nodeID_ctriangles.push_back(colors[((i + j) % 4) * 3 + 2]);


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
						if (MODIFIED_STATE == 0){
							// push coords of vertex j of triangle i into vtriangles
							vtriangles.push_back(vertices[3 * itri[j] + 0]);
							vtriangles.push_back(vertices[3 * itri[j] + 1]);
							vtriangles.push_back(vertices[3 * itri[j] + 2]);
						}
						else{
							// push coords of vertex j of triangle i into vtriangles
							mod_vtriangles.push_back(vertices[3 * itri[j] + 0]);
							mod_vtriangles.push_back(vertices[3 * itri[j] + 1]);
							mod_vtriangles.push_back(vertices[3 * itri[j] + 2]);
						}
						// push coords of vertex j of triangle i into vtriangles
						nodeID_ctriangles.push_back(colors[3 * itri[j] + 0]);
						nodeID_ctriangles.push_back(colors[3 * itri[j] + 1]);
						nodeID_ctriangles.push_back(colors[3 * itri[j] + 2]);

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
							if (MODIFIED_STATE == 0){
								// push vertex coords into vquadtriangles
								vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
								vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
								vquadtriangles.push_back(vertices[3 * itri[i] + 2]);
							}
							else{
								mod_vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
								mod_vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
								mod_vquadtriangles.push_back(vertices[3 * itri[i] + 2]);
							}
							// push node id as colors into vquadtriangles
							nodeID_cquadtriangles.push_back(colors[3 * itri[i] + 0]);
							nodeID_cquadtriangles.push_back(colors[3 * itri[i] + 1]);
							nodeID_cquadtriangles.push_back(colors[3 * itri[i] + 2]);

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
							if (MODIFIED_STATE == 0){
								// push vertex coords into vquadtriangles
								vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
								vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
								vquadtriangles.push_back(vertices[3 * itri[i] + 2]);
							}
							else{
								mod_vquadtriangles.push_back(vertices[3 * itri[i] + 0]);
								mod_vquadtriangles.push_back(vertices[3 * itri[i] + 1]);
								mod_vquadtriangles.push_back(vertices[3 * itri[i] + 2]);
							}

							nodeID_cquadtriangles.push_back(colors[3 * itri[i] + 0]);
							nodeID_cquadtriangles.push_back(colors[3 * itri[i] + 1]);
							nodeID_cquadtriangles.push_back(colors[3 * itri[i] + 2]);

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

					double point[3] = { pNode->getCoordX(), pNode->getCoordY(), pNode->getCoordZ() };
					std::vector<double> proj_pt = projection(normal, origin, point);
					vproj_pts.push_back(point[0]);
					vproj_pts.push_back(point[1]);
					vproj_pts.push_back(point[2]);
					vproj_cpts.push_back(colorR);
					vproj_cpts.push_back(colorG);
					vproj_cpts.push_back(colorB);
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

					double point[3] = { vbElem[3 * i + 0], vbElem[3 * i + 1], vbElem[3 * i + 2] };
					std::vector<double> proj_pt = projection(normal, origin, point);
					vproj_pts.push_back(point[0]);
					vproj_pts.push_back(point[1]);
					vproj_pts.push_back(point[2]);

					vproj_cpts.push_back(colorR);
					vproj_cpts.push_back(colorG);
					vproj_cpts.push_back(colorB);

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

						double point[3] = { vbElem[3 * ii[i] + 0], vbElem[3 * ii[i] + 1], vbElem[3 * ii[i] + 2] };
						std::vector<double> proj_pt = projection(normal, origin, point);
						vproj_pts.push_back(point[0]);
						vproj_pts.push_back(point[1]);
						vproj_pts.push_back(point[2]);

						vproj_cpts.push_back(colorR);
						vproj_cpts.push_back(colorG);
						vproj_cpts.push_back(colorB);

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

						double point[3] = { vertices[((i + j) % 4) * 3 + 0], vertices[((i + j) % 4) * 3 + 1], vertices[((i + j) % 4) * 3 + 2] };
						std::vector<double> proj_pt = projection(normal, origin, point);
						vproj_pts.push_back(point[0]);
						vproj_pts.push_back(point[1]);
						vproj_pts.push_back(point[2]);

						vproj_cpts.push_back(colorR);
						vproj_cpts.push_back(colorG);
						vproj_cpts.push_back(colorB);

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

						double point[3] = { vertices[3 * itri[j] + 0], vertices[3 * itri[j] + 1], vertices[3 * itri[j] + 2] };
						std::vector<double> proj_pt = projection(normal, origin, point);
						vproj_pts.push_back(point[0]);
						vproj_pts.push_back(point[1]);
						vproj_pts.push_back(point[2]);

						vproj_cpts.push_back(colorR);
						vproj_cpts.push_back(colorG);
						vproj_cpts.push_back(colorB);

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

							double point[3] = { vertices[3 * itri[i] + 0], vertices[3 * itri[i] + 1], vertices[3 * itri[i] + 2] };
							std::vector<double> proj_pt = projection(normal, origin, point);
							vproj_pts.push_back(point[0]);
							vproj_pts.push_back(point[1]);
							vproj_pts.push_back(point[2]);

							vproj_cpts.push_back(colorR);
							vproj_cpts.push_back(colorG);
							vproj_cpts.push_back(colorB);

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

							double point[3] = { vertices[3 * itri[i] + 0], vertices[3 * itri[i] + 1], vertices[3 * itri[i] + 2] };
							std::vector<double> proj_pt = projection(normal, origin, point);
							vproj_pts.push_back(point[0]);
							vproj_pts.push_back(point[1]);
							vproj_pts.push_back(point[2]);

							vproj_cpts.push_back(colorR);
							vproj_cpts.push_back(colorG);
							vproj_cpts.push_back(colorB);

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

		if (MODIFIED_STATE == 0){
			// render GL_LINES

			m_program->setAttributeArray(m_posAttr, GL_FLOAT, vlines.data(), 3);

			if (IsPickingEnabled) {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, nodeID_clines.data(), 3);
			}
			else {

				m_program->setAttributeArray(m_colAttr, GL_FLOAT, clines.data(), 3);
			}


			std::vector<float>::size_type numLineVertices = vlines.size() / 3;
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

			std::vector<float>::size_type numTriangleVertices = vtriangles.size() / 3;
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

			std::vector<float>::size_type numQuadTriangleVertices = vquadtriangles.size() / 3;
			glDrawArrays(GL_TRIANGLES, 0, numQuadTriangleVertices);

			m_program->disableAttributeArray(m_barycentric);
		}
		else{
			// render GL_LINES

			m_program->setAttributeArray(m_posAttr, GL_FLOAT, mod_vlines.data(), 3);

			if (IsPickingEnabled) {
				m_program->setAttributeArray(m_colAttr, GL_FLOAT, nodeID_clines.data(), 3);
			}
			else {

				m_program->setAttributeArray(m_colAttr, GL_FLOAT, clines.data(), 3);
			}


			std::vector<float>::size_type numLineVertices = mod_vlines.size() / 3;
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

			std::vector<float>::size_type numTriangleVertices = mod_vtriangles.size() / 3;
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

			std::vector<float>::size_type numQuadTriangleVertices = mod_vquadtriangles.size() / 3;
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

	std::vector<float>::size_type numLineVertices = entity_vlines.size() / 3;
	glDrawArrays(GL_LINES, 0, numLineVertices);
	std::cout << __FUNCTION__ << " numLineVertices " << numLineVertices << "\r\n";
	m_program->disableAttributeArray(m_Pickingbarycentric);

	// render GL_TRIANGLES
	m_program->enableAttributeArray(m_Pickingbarycentric);
	m_program->setAttributeArray(m_EntityposAttr, GL_FLOAT, entity_vtriangles.data(), 3);
	m_program->setAttributeArray(m_EntitycolAttr, GL_FLOAT, entity_ctriangles.data(), 3);
	m_program->setAttributeArray(m_Pickingbarycentric, GL_FLOAT, entity_bctriangles.data(), 3);

	std::vector<float>::size_type numTriangleVertices = entity_vtriangles.size() / 3;
	glDrawArrays(GL_TRIANGLES, 0, numTriangleVertices);
	
	// render GL_TRIANGLES for quads
	m_program->enableAttributeArray(m_Pickingbarycentric);
	m_program->setAttributeArray(m_EntityposAttr, GL_FLOAT, entity_vquadtriangles.data(), 3);
	m_program->setAttributeArray(m_EntitycolAttr, GL_FLOAT, entity_cquadtriangles.data(), 3);
	m_program->setAttributeArray(m_Pickingbarycentric, GL_FLOAT, entity_bcquadtriangles.data(), 3);
	m_program->setUniformValue(m_PickingquadTri, 1);
	
	std::vector<float>::size_type numQuadTriangleVertices = entity_vquadtriangles.size() / 3;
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
						if (f0[0] == NULL){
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
		
		m_program->disableAttributeArray(m_colAttr);
		m_program->disableAttributeArray(m_posAttr);
}



#endif

void ModelDisplayGLWidget::readContourFile2(){
	Metadata& m_meta = Context::instance().model().metadata(); //shortcut
	Context::log() << START << QStringLiteral("Contour reading started !") << endl;
	std::cout << "Contour reading started !" << "\n";
	m_meta.read_contour2("Contour_Input.txt", &vec_node_new, &contour_plane_new, &vec_spline_new, &contour_map, &m_meta.m_hbm_contours);
	if (!Context::instance().model().empty()) {
		Context::log() << INFO << QStringLiteral("Contour reading complete !") << endl;
		std::cout << "Contour reading complete !" << "\n";
	}
	m_meta.m_hbm_contours.sort_all();
}

void ModelDisplayGLWidget::readContourFile(){
	Metadata& m_meta = Context::instance().model().metadata(); //shortcut
	Context::log() << QStringLiteral("Checking model...") << endl;


//@R	m_meta.read_contour("Contour_Input.txt", &vec_node_new, &contour_plane_new, &vec_spline_new, &contour_map, &m_meta.m_hbm_contours, &vec_circle_cont);

	m_meta.read_contour("Personalization_Contours.txt", &vec_node_new, &contour_plane_new, &vec_spline_new, &contour_map, &m_meta.m_hbm_contours, &vec_circle_cont);

	m_meta.cont_det.contour_map = contour_map;

	/*
	std::ofstream contmap("contmap.k");
	std::ofstream cont_keyword("contkeyword.k");
	cont_keyword << "*NODE";
	for (std::map<int, piper::hbm::Contour*>::iterator it = m_meta.cont_det.contour_map.begin(); it != m_meta.cont_det.contour_map.end(); ++it){
		contmap << it->first << std::endl;
		Contour* sd = it->second;
		for (int j = 0; j < sd->contour_points.size(); j++){
			cont_keyword << std::endl << std::setw(8) << sd->contid << std::setw(16) << sd->contour_points.at(j)->getCoordX() << std::setw(16) << sd->contour_points.at(j)->getCoordY() << std::setw(16) << sd->contour_points.at(j)->getCoordZ();
		}
	}
	cont_keyword << std::endl << "*END";
	*/



	cout << "Nb of planes: " << contour_map.size() << std::endl
		<< " | No of contour nodes: " << vec_node_new.size() << std::endl
		<< " | Number of contours by using polyline: " << vec_poly_cont.size() << std::endl
		<< " | Number of contours by using spline:" << vec_spline_cont.size() << std::endl
		<< " | Number of contours by using circle: " << vec_circle_cont.size() << std::endl
		<< " | size of Right_Foot: " << m_meta.m_hbm_contours.Right_Foot.size() << std::endl
		<< " | size of Left_Foot: " << m_meta.m_hbm_contours.Left_Foot.size() << std::endl
		<< " | size of Right_Ankle_to_Calf: " << m_meta.m_hbm_contours.Right_Ankle_to_Calf.size() << std::endl
		<< " | size of Left_Ankle_to_Calf: " << m_meta.m_hbm_contours.Left_Ankle_to_Calf.size() << std::endl
		<< " | size of Right_Knee_lower: " << m_meta.m_hbm_contours.Right_Knee_lower.size() << std::endl
		<< " | size of Left_Knee_lower: " << m_meta.m_hbm_contours.Left_Knee_lower.size() << std::endl
		<< " | size of Right_Knee_upper: " << m_meta.m_hbm_contours.Right_Knee_upper.size() << std::endl
		<< " | size of Left_Knee_upper: " << m_meta.m_hbm_contours.Left_Knee_upper.size() << std::endl
		<< " | size of Right_Thigh: " << m_meta.m_hbm_contours.Right_Thigh.size() << std::endl
		<< " | size of Left_Thigh: " << m_meta.m_hbm_contours.Left_Thigh.size() << std::endl
		<< " | size of Hip: " << m_meta.m_hbm_contours.Hip.size() << std::endl
		<< " | size of Abdomen: " << m_meta.m_hbm_contours.Abdomen.size() << std::endl
		<< " | size of Thorax: " << m_meta.m_hbm_contours.Thorax.size() << std::endl
		<< " | size of Neck: " << m_meta.m_hbm_contours.Neck.size() << std::endl
		<< " | size of Head: " << m_meta.m_hbm_contours.Head.size() << std::endl
		<< " | size of Right_Palm: " << m_meta.m_hbm_contours.Right_Palm.size() << std::endl
		<< " | size of Left_Palm: " << m_meta.m_hbm_contours.Left_Palm.size() << std::endl
		<< " | size of Right_Forearm: " << m_meta.m_hbm_contours.Right_Forearm.size() << std::endl
		<< " | size of Left_Forearm: " << m_meta.m_hbm_contours.Left_Forearm.size() << std::endl
		<< " | size of Right_Elbow_lower: " << m_meta.m_hbm_contours.Right_Elbow_lower.size() << std::endl
		<< " | size of Left_Elbow_upper: " << m_meta.m_hbm_contours.Left_Elbow_upper.size() << std::endl
		<< " | size of Right_Biceps: " << m_meta.m_hbm_contours.Right_Biceps.size() << std::endl
		<< " | size of Left_Biceps: " << m_meta.m_hbm_contours.Left_Biceps.size() << std::endl
		<< " | size of Right_biceps_to_shoulder: " << m_meta.m_hbm_contours.Right_biceps_to_shoulder.size() << std::endl
		<< " | size of Left_biceps_to_shoulder: " << m_meta.m_hbm_contours.Left_biceps_to_shoulder.size() << std::endl
		<< " | size of Hip_right: " << m_meta.m_hbm_contours.Hip_right.size() << std::endl
		<< " | size of Hip_left: " << m_meta.m_hbm_contours.Hip_left.size() << std::endl
		<< " | size of Keypoints: " << m_meta.m_hbm_contours.Keypoints.size() << std::endl
		<< " | size of Right_Abdomen: " << m_meta.m_hbm_contours.Right_Abdomen.size() << std::endl
		<< " | size of Left_Abdomen: " << m_meta.m_hbm_contours.Left_Abdomen.size() << std::endl
		<< " | size of Right_Thorax: " << m_meta.m_hbm_contours.Right_Thorax.size() << std::endl
		<< " | size of Left_Thorax: " << m_meta.m_hbm_contours.Left_Thorax.size() << std::endl
		<< " |" << std::endl; 


	std::ofstream knee_contours1("knee_contours1.txt");
	std::ofstream knee_contours2("knee_contours2.txt");


	cout << "Knee sequencing before sorting" << std::endl;
	for(int i = 0; i < m_meta.m_hbm_contours.Left_Knee_lower.size(); i++){
		knee_contours1 << "sequence no" << i << std::endl;
		for(int j =0; j < m_meta.m_hbm_contours.Left_Knee_lower.at(i)->contour_points.size(); j++)
			knee_contours1 << m_meta.m_hbm_contours.Left_Knee_lower.at(i)->contour_points.at(j)->getId() << std::endl;
		
	}




	m_meta.m_hbm_contours.sort_all();
	
	cout << "Knee sequencing after sorting" << std::endl;
	for (int i = 0; i < m_meta.m_hbm_contours.Left_Knee_lower.size(); i++){
		knee_contours2 << "sequence no" << i << std::endl;
		for (int j = 0; j < m_meta.m_hbm_contours.Left_Knee_lower.at(i)->contour_points.size(); j++)
			knee_contours2 << m_meta.m_hbm_contours.Left_Knee_lower.at(i)->contour_points.at(j)->getId() << std::endl;

	}

	/*
	std::ofstream circle_contours("circle_contours.k");
	circle_contours << "*NODE";


		for(int l = 0; l < vec_circle_cont.size(); l++){

			double  A1,B1,C1,x1, y1, z1, magN, magU;
			Node* centroid;
			Node*  n1;
			Node*  n2;
			Node*  n3;
			centroid = vec_circle_cont.at(l)->centre;
			
			int pid = vec_circle_cont.at(l)->planeid;
			Plane* plane_t = contour_plane_new[pid];
			vector<Node*> plane_temp;
			plane_temp = plane_t->get_3points();

			n1 = plane_temp.at(0);
			n2 = plane_temp.at(1);
			n3 = plane_temp.at(2);

			std::vector<double> plane_coeff;
			plane_coeff = plane_t->generate_abcd(n1, n2, n3);
			A1 = plane_coeff.at(0);
			B1 = plane_coeff.at(1);
			C1 = plane_coeff.at(2);

			x1 = (n1->getCoordX() + n2->getCoordX()) / 2;
			y1 = (n1->getCoordY() + n2->getCoordY()) / 2;
			z1 = (n1->getCoordZ() + n2->getCoordZ()) / 2;

			x1 = x1 - centroid->getCoordX();
			y1 = y1 - centroid->getCoordY();
			z1 = z1 - centroid->getCoordZ();

			magN = sqrt(A1*A1 + B1*B1 + C1*C1);
			A1 = A1 / magN;
			B1 = B1 / magN;
			C1 = C1 / magN;
			magU = sqrt(x1*x1 + y1*y1 + z1*z1);
			x1 = x1 / magU;
			y1 = y1 / magU;
			z1 = z1 / magU;

			double R1 = vec_circle_cont.at(l)->raduis1, R2 = vec_circle_cont.at(l)->radius2, x, y, z;

			for (int i = 0; i < 360;)
			{
				x = B1*z1 - C1*y1;
				y = C1*x1 - A1*z1;
				z = A1*y1 - B1*x1;
				Node* n = new Node();
				double nx, ny, nz;

				nx = (R1*cos(i*PI / 180)*x1) + (R2*sin(i*PI / 180)*x) + centroid->getCoordX();
				ny = (R1*cos(i*PI / 180)*y1) + (R2*sin(i*PI / 180)*y) + centroid->getCoordY();
				nz = (R1*cos(i*PI / 180)*z1) + (R2*sin(i*PI / 180)*z) + centroid->getCoordZ();
				
				n->setCoord(nx, ny, nz);
				vec_circle_cont.at(l)->contour_points.push_back(n);

				i = i + 3;
			}

		}
		int	m = 0;
		for (int l = 0; l < vec_circle_cont.size(); l++){
			for (int j = 0; j < vec_circle_cont.at(l)->contour_points.size(); j++){
				m = m+1;
				circle_contours << std::endl << std::setw(8) << m << std::setw(16) << vec_circle_cont.at(l)->contour_points.at(j)->getCoordX() << std::setw(16) << vec_circle_cont.at(l)->contour_points.at(j)->getCoordY() << std::setw(16) << vec_circle_cont.at(l)->contour_points.at(j)->getCoordZ();
			}
		}


		circle_contours << std::endl << "*END";

		*/

}

void ModelDisplayGLWidget::repositioning(){


	std::cout << "Repos started \n";

	FEModel const& fem = Context::instance().model().fem(); //shortcut
	FEModel& fem1 = Context::instance().model().fem(); //shortcut

	Metadata& m_meta = Context::instance().model().metadata(); //shortcut
	double flexion_angle = 30;



	switch (reposFunc){
		//   Angle Variable : reposAngle
		case 1:{
			//Knee

			

//@			act.OnFlexionLeftLegKnee_2_parallel(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);

//@		act.OnFlexionLeftLegKnee(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);

//@	act.OnFlexionLeftLegKneeFoot(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);



			break;
		}
		case 2:{
			//Hip
	
/*			float angle = 58.44;

			Entity const& entity = Context::instance().model().metadata().entity("hip_set");
			std::set<Id> sidnodes; //stores node ids in a set
			sidnodes = repo.getnodesbypart(entity, sidnodes, fem);

			Entity const& entity2 = Context::instance().model().metadata().entity("lower_leg");
			std::set<Id> tempselector;
			tempselector = repo.getnodesbypart(entity2, tempselector, fem);

			act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1);
			*/
			
			break;
		}
		case 3:{
			//Upper
			break;
		}
		case 4:{
			//Elbow
			break;
		}
		case 5:{
			//Shoulder
			break;
		}
		case 6:{
			//Neck
			break;
		}
	}




//	act.OnrotationFoot(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);



//@per_cont.txt

//	act.Personalization2(&sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord, m_meta.cont_det);
//@per_cont.txt

//	act.Delaunay_Personalization(&sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord, m_meta.cont_det);

//	act.Personalization(&sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord, m_meta.cont_det);
//@	act.OnFlexionLeftLegKneeFoot(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);

//@	act.OnFlexionLeftLegKnee(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);
//	act.OnFlexionLeftTibia(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);

//	act.OnFlexionLeftTibia_1(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);

	


	
	std::set<Id> totnodes;
	Metadata::EntityCont const& entities = Context::instance().model().metadata().entities();
	for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
		Entity const& entity = Context::instance().model().metadata().entity(it->second.name());
		std::set<Id> sidnodes; //stores node ids in a set
		sidnodes = repo.getnodesbypart(entity, sidnodes, fem);
			totnodes.insert(sidnodes.begin(),sidnodes.end());
		}
	cout << totnodes.size() << std::endl;
	
	sidnode = totnodes;

	act.delaunaypersona(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);


	//act.delaunnay_test("Left_knee_contour.node");
	//	act.OnFlexionLeftKneeMy(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);
//	act.OnFlexionLeftKneeNew(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);
//	act.OnFlexionRightKneetibia(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);
//	act.delaunnay_test2();

//	act.OnFlexionLeftKneetibia(flexion_angle, &sidnode, fem, fem1, m_meta, &contour_poly, &m_meta.m_hbm_contours, contour_plane_new, &map_mod_coord);

	
	/* Repositioning */

/*	float angle = 58.44;

	Entity const& entity = Context::instance().model().metadata().entity("hip_set");
	std::set<Id> sidnodes; //stores node ids in a set
	sidnodes = repo.getnodesbypart(entity, sidnodes, fem);

	Entity const& entity2 = Context::instance().model().metadata().entity("lower_leg");
	std::set<Id> tempselector;
	tempselector = repo.getnodesbypart(entity2, tempselector, fem);

	act.OnFlexionLeftHip(angle, vec_spline_new, sidnodes, tempselector, fem, fem1);
	*/
	MODIFIED_STATE = 1;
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
	glDrawArrays(GL_LINES, 0, numLineVerticess);

	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

std::vector<piper::hbm::Contour*> ModelDisplayGLWidget::getBodyRegion(piper::hbm::Metadata& m_meta, int body_region){
	if (!Context::instance().model().empty()) {
		std::vector<piper::hbm::Contour*> bodyRegion;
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
		return bodyRegion;
	}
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

		std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
		if(bodyRegion.size()){
			float x , y , z, xi, yi, zi;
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
								break;
							case 1:
								plane_pt2[0] = x;		plane_pt2[1] = y;		plane_pt2[2] = z;
								break;
							case 2:
								plane_pt3[0] = x;		plane_pt3[1] = y;		plane_pt3[2] = z;
								break;
						}

						
						j++;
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

void ModelDisplayGLWidget::serializePoints(tinyxml2::XMLElement* ele, double x, double y, double z){
	std::stringstream values;
	values << x << " " << y << " " << z;
	ele->SetText(values.str().c_str());
}

void ModelDisplayGLWidget::writeXML(){
	
	//DECLARATION --------------------------------

	// build tinyxml document
	tinyxml2::XMLDocument model;
	tinyxml2::XMLElement* element;

	model.InsertEndChild(model.NewDeclaration());
	tinyxml2::XMLElement* xmlPiper = model.NewElement("iitd_contour");
	std::ostringstream version;
	version << "0.1";
	xmlPiper->SetAttribute("version", version.str().c_str());
	model.InsertEndChild(xmlPiper);

	// source
	element = model.NewElement("source");
	element->SetText("hello");
	xmlPiper->InsertEndChild(element);

	

	Metadata& m_meta = Context::instance().model().metadata(); //shortcut

	if (!Context::instance().model().empty()) {

		Metadata& m_meta = Context::instance().model().metadata();
		m_meta.m_hbm_contours.sort_all();
		int i = 0,j=0;
		float x, y, z, nodeId;

		std::vector<float>* pcoordcontourbuffer = NULL;
		std::vector<float>* ccoordcontourbuffer = NULL;
		pcoordcontourbuffer = &vpoints;
		ccoordcontourbuffer = &cpoints;

		for (int body_region = 1; body_region <= 34; body_region++){
			i = body_region;
			std::cout << body_region << "\n";
			std::vector<piper::hbm::Contour*> bodyRegion = getBodyRegion(m_meta, body_region);
			if (bodyRegion.size()){
				tinyxml2::XMLElement* bodyR = model.NewElement("bodyRegion");
				std::ostringstream name;
				name << i;
				bodyR->SetAttribute("name", name.str().c_str());
				model.InsertEndChild(bodyR);
				for (int contour_no = 0; contour_no < bodyRegion.size(); contour_no++){
					tinyxml2::XMLElement* contourR = model.NewElement("contour");
					std::ostringstream cntrNo,sqNo,cId,planeId,lcsId,NoDp,cntrType;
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
					if (bodyRegion.at(contour_no)->radius1 != NULL && bodyRegion.at(contour_no)->radius2 != NULL && bodyRegion.at(contour_no)->centre){
						tinyxml2::XMLElement* circle = model.NewElement("circle");
						contourR->InsertEndChild(circle);
						tinyxml2::XMLElement* radius1 = model.NewElement("radius1");
						radius1->SetText(bodyRegion.at(contour_no)->radius1);
						circle->InsertEndChild(radius1);
						tinyxml2::XMLElement* radius2 = model.NewElement("radius2");
						radius2->SetText(bodyRegion.at(contour_no)->radius2);
						circle->InsertEndChild(radius2);
						if (bodyRegion.at(contour_no)->centre->getId() != NULL){
							nodeId = bodyRegion.at(contour_no)->centre->getId();
							tinyxml2::XMLElement* centre = model.NewElement("centre");
							std::ostringstream node_id;
							node_id << nodeId;
							centre->SetAttribute("id", node_id.str().c_str());
							circle->InsertEndChild(centre);							
							serializePoints(centre, bodyRegion.at(contour_no)->centre->getCoordX(), bodyRegion.at(contour_no)->centre->getCoordY(), bodyRegion.at(contour_no)->centre->getCoordZ());
						}
					}

					//contour_points
					if (bodyRegion.at(contour_no)->contour_points.size()){
						int j = 0;
						for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(contour_no)->contour_points.begin(); itt != bodyRegion.at(contour_no)->contour_points.end(); ++itt){
							nodeId = bodyRegion.at(contour_no)->contour_points.at(j)->getId();
							x = bodyRegion.at(contour_no)->contour_points.at(j)->getCoordX();
							y = bodyRegion.at(contour_no)->contour_points.at(j)->getCoordY();
							z = bodyRegion.at(contour_no)->contour_points.at(j)->getCoordZ();

							tinyxml2::XMLElement* nodeR = model.NewElement("node");
							std::ostringstream node_id;
							node_id << nodeId;
							nodeR->SetAttribute("id", node_id.str().c_str());
							contourR->InsertEndChild(nodeR);

							serializePoints(nodeR, bodyRegion.at(contour_no)->contour_points.at(j)->getCoordX(), bodyRegion.at(contour_no)->contour_points.at(j)->getCoordY(), bodyRegion.at(contour_no)->contour_points.at(j)->getCoordZ());

							j++;
						}
					}
					else{
						Context::log() << "Body Region :: " << body_region << " :: Contours Empty" << endl;
					}

					//spline_points
					if (bodyRegion.at(contour_no)->spline_points.size()){
						int j = 0;
						for (std::vector<piper::hbm::Node*>::iterator itt = bodyRegion.at(contour_no)->spline_points.begin(); itt != bodyRegion.at(contour_no)->spline_points.end(); ++itt){
							nodeId = bodyRegion.at(contour_no)->spline_points.at(j)->getId();
							tinyxml2::XMLElement* nodeR = model.NewElement("node");
							std::ostringstream node_id;
							node_id << nodeId;
							nodeR->SetAttribute("id", node_id.str().c_str());
							contourR->InsertEndChild(nodeR);

							serializePoints(nodeR, bodyRegion.at(contour_no)->spline_points.at(j)->getCoordX(), bodyRegion.at(contour_no)->spline_points.at(j)->getCoordY(), bodyRegion.at(contour_no)->spline_points.at(j)->getCoordZ());

							j++;
						}
					}
					else{
						Context::log() << "Body Region :: " << body_region << " :: Splines Empty" << endl;
					}

					//spline_u
					if (bodyRegion.at(contour_no)->spline_u.size()){
						int j = 0;
						tinyxml2::XMLElement* ptU = model.NewElement("spline_u");
						for (std::vector<double>::iterator itt = bodyRegion.at(contour_no)->spline_u.begin(); itt != bodyRegion.at(contour_no)->spline_u.end(); ++itt){
							double uPt;
							uPt = bodyRegion.at(contour_no)->spline_u.at(j);
							const char* uu;
							switch (j){
								case 0 :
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
						Context::log() << "Body Region :: " << body_region << " :: Splines U Empty" << endl;
					}
				}
			}
			else{
				Context::log() << "Body Region :: " << i << " :: is empty" << endl;
			}
		}
		// write tinyxml document
		model.SaveFile("test.xml");
	}
}


std::vector<double> ModelDisplayGLWidget::projection(Vector3d normal, double origin[3], double point[3]){
	normal.normalize();
	Vector3d v((point[0] - origin[0]), (point[1] - origin[1]), (point[2] - origin[2]));
	double d = (v[0] * normal[0]) + (v[1] * normal[1]) + (v[2] * normal[2]);

	std::vector<double> projt_pt;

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

void ModelDisplayGLWidget::renderProjPoints()
{
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);

	//Change point size
	glPointSize(3.0f);
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, vproj_pts.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, vproj_cpts.data(), 3);
	std::vector<float>::size_type numLineVertices2 = vproj_pts.size() / 3;
	glDrawArrays(GL_POINTS, 0, numLineVertices2);

	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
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
	std::vector<float>::size_type numLineVertices2 = contour_pts.size() / 3;
	glDrawArrays(GL_LINE_LOOP, 0, numLineVertices2);

	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

void ModelDisplayGLWidget::addContour(){
	Metadata& m_meta = Context::instance().model().metadata();
}

void ModelDisplayGLWidget::renderLine(){
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);

	//Change line width
	glLineWidth(frameLineWidth);
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, vline.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, cline.data(), 3);
	std::vector<float>::size_type numLineVertices = vline.size() / 3;
	glDrawArrays(GL_LINES, 0, numLineVertices);
	Context::log() << INFO << "Line Size :: " << vline.size() << lendl;
	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

void ModelDisplayGLWidget::renderPoint(){
	m_program->enableAttributeArray(m_posAttr);
	m_program->enableAttributeArray(m_colAttr);

	//Change point size
	glPointSize(3.0f);
	m_program->setAttributeArray(m_posAttr, GL_FLOAT, vpoint.data(), 3);
	m_program->setAttributeArray(m_colAttr, GL_FLOAT, cpoint.data(), 3);
	std::vector<float>::size_type numLineVertices2 = vpoint.size() / 3;
	glDrawArrays(GL_POINTS, 0, numLineVertices2);

	m_program->disableAttributeArray(m_posAttr);
	m_program->disableAttributeArray(m_colAttr);
}

void ModelDisplayGLWidget::plotPoint(double o1[3]){
	if (ACTIVE_TOOL == 1){
		vpoint.push_back(o1[0]);		vpoint.push_back(o1[1]);		vpoint.push_back(o1[2]);
		cpoint.push_back(colorR);		cpoint.push_back(colorG);		cpoint.push_back(colorB);

		update();
	}
}

void ModelDisplayGLWidget::plotLine(double o1[3], double o2[3]){
	if (ACTIVE_TOOL == 2){
		vline.clear();
		cline.clear();
	}

	if (ACTIVE_TOOL == 2 || ACTIVE_TOOL == 3){
		std::cout << "Plotting Line \n";

		vline.push_back(o1[0]);		vline.push_back(o1[1]);		vline.push_back(o1[2]);
		vline.push_back(o2[0]);		vline.push_back(o2[1]);		vline.push_back(o2[2]);

		cline.push_back(colorR);		cline.push_back(colorG);		cline.push_back(colorB);
		cline.push_back(colorR);		cline.push_back(colorG);		cline.push_back(colorB);

		update();
	}
}

void ModelDisplayGLWidget::plotPlane(double o1[3], double o1_far[3], double o2[3], double o2_far[3]){
	if (ACTIVE_TOOL == 3){
		std::cout << "Plotting Plane \n";
		vline.clear();
		cline.clear();

		plotLine(o1, o2);
		plotLine(o2, o2_far);
		plotLine(o2_far, o1_far);
		plotLine(o1_far, o1);

		update();
	}
}

void ModelDisplayGLWidget::sectionBetween(double o1[3], double o1_far[3], double o2[3], double o2_far[3], int side){

	Vector3d First((o1_far[0] - o1[0]), (o1_far[1] - o1[1]), (o1_far[2] - o1[2]));
	Vector3d Second((o2[0] - o1[0]), (o2[1] - o1[1]), (o2[2] - o1[2]));
	Vector3d normal = First.cross(Second);
	normal.normalize();
	prepare_buffers(normal, o1, side);
}

void ModelDisplayGLWidget::sliceBetween(double o1[3], double o1_far[3], double o2[3], double o2_far[3], int thickness){

	Vector3d First((o1_far[0] - o1[0]), (o1_far[1] - o1[1]), (o1_far[2] - o1[2]));
	Vector3d Second((o2[0] - o1[0]), (o2[1] - o1[1]), (o2[2] - o1[2]));
	Vector3d normal = First.cross(Second);
	normal.normalize();
	prepare_buffers(normal, 3.0, o1);
}



void ModelDisplayGLWidget::mouseDoubleClickEvent(QMouseEvent* event)
{

	GLfloat winX, winY, z;
	glm::vec3 NearPlaneCoords, FarPlaneCoords;
	glm::mat4 modelviewMatrix;
	glm::mat4 projectionMatrix;
	glm::mat4 modelviewMatrix_temp;
	glm::mat4 projectionMatrix_temp;
	glm::vec4 viewport;
	float modelview[16];
	float projection[16];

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
				std::cout << "Background" << "\r\n";
			}
			else{
				std::map<int, int>::iterator low;
				std::cout << "mesh " << pickedID << "\r\n";
				low = PickingIDCont.lower_bound(pickedID);
				std::cout << "Picked ID " << low->first << "||" << "Entity ID: " << low->second << "\r\n";

				//Update the display state of entity
				std::map<int, bool>::iterator it = EntityDisplayState.find(low->second);
				if (it != EntityDisplayState.end())
				{
					std::cout << "Toggle picked entity " << "\r\n";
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

			//QT to OpenGL convention
			winY = size().height() - event->y() - 1;
			winX = event->x();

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
			std::cout << "NearPlaneCoords x: " << NearPlaneCoords.x << " NearPlaneCoords y: " << NearPlaneCoords.y << " NearPlaneCoords z:" << NearPlaneCoords.z << "\r\n";


			//For far plane
			glm::vec3 far_screen = glm::vec3(winX, winY, 1);
			//Unproject
			FarPlaneCoords = glm::unProject(far_screen, modelviewMatrix, projectionMatrix, viewport);
			std::cout << "FarPlaneCoords x : " << FarPlaneCoords.x << " FarPlaneCoords y : " << FarPlaneCoords.y << " FarPlaneCoords z: " << FarPlaneCoords.z << "\r\n";

			if (draw_plane_pt1[0] == NULL){
				draw_plane_pt1[0] = NearPlaneCoords.x;			draw_plane_pt1[1] = NearPlaneCoords.y;			draw_plane_pt1[2] = NearPlaneCoords.z;
				draw_plane_pt2[0] = NearPlaneCoords.x;			draw_plane_pt2[1] = NearPlaneCoords.y;			draw_plane_pt2[2] = NearPlaneCoords.z;

				draw_plane_pt1_far[0] = FarPlaneCoords.x;		draw_plane_pt1_far[1] = FarPlaneCoords.y;		draw_plane_pt1_far[2] = FarPlaneCoords.z;
				draw_plane_pt2_far[0] = FarPlaneCoords.x;		draw_plane_pt2_far[1] = FarPlaneCoords.y;		draw_plane_pt2_far[2] = FarPlaneCoords.z;
			}
			else{
				draw_plane_pt1[0] = draw_plane_pt2[0];			draw_plane_pt1[1] = draw_plane_pt2[1];			draw_plane_pt1[2] = draw_plane_pt2[2];
				draw_plane_pt2[0] = NearPlaneCoords.x;			draw_plane_pt2[1] = NearPlaneCoords.y;			draw_plane_pt2[2] = NearPlaneCoords.z;

				draw_plane_pt1_far[0] = draw_plane_pt2_far[0];	draw_plane_pt2_far[1] = draw_plane_pt2_far[1];	draw_plane_pt1_far[2] = draw_plane_pt2_far[2];
				draw_plane_pt2_far[0] = FarPlaneCoords.x;		draw_plane_pt2_far[1] = FarPlaneCoords.y;		draw_plane_pt2_far[2] = FarPlaneCoords.z;

				if (ACTIVE_TOOL == 2){
					plotLine(draw_plane_pt1, draw_plane_pt2);
				}
				else if (ACTIVE_TOOL == 3){
					plotPlane(draw_plane_pt1, draw_plane_pt1_far, draw_plane_pt2, draw_plane_pt2_far);
				}
			}

			if (plane_pt1 != NULL && plane_pt2 != NULL && plane_pt3 != NULL && ACTIVE_TOOL == 2){
				double near_point[3] = { NearPlaneCoords.x, NearPlaneCoords.y, NearPlaneCoords.z };
				double far_point[3] = { FarPlaneCoords.x, FarPlaneCoords.y, FarPlaneCoords.z };
				std::vector<double> pt = ray_intersection(near_point, far_point, plane_pt1, plane_pt2, plane_pt3);

				double point[3] = { pt.at(0), pt.at(1), pt.at(2) };

				plotPoint(point);
			}

		}
	}

}

//Compute ray intersection here.
std::vector<double> ModelDisplayGLWidget::ray_intersection(double La[3], double Lb[3], double p1[3], double p2[3], double p3[3])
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

	std::vector<double> point_t;

	point_t.push_back(xa + (xb - xa) * t);
	point_t.push_back(ya + (yb - ya) * t);
	point_t.push_back(za + (zb - za) * t);

	std::cout << " Point : " << point_t.at(0) << " :: " << point_t.at(1) << " :: " << point_t.at(2) << "\n";
	return point_t;
}

void ModelDisplayGLWidget::makeFrames(int n){
	n = n + 1;
	std::vector<float>* pcoordframebuffer = NULL;
	std::vector<float>* pcb = NULL;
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

}
}
