#include "VtkDisplay.h"
#include "hbm/MeshLoaderVTK.h"

#include "common/message.h"
#include "common/Context.h"

#include <QObject>
#include <QQmlContext>

#include <vtkObjectFactory.h>
#include <vtkRenderer.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkXMLUnstructuredGridReader.h>
#include <vtkDataSetMapper.h>
#include <vtkPolyDataMapper.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkPropPicker.h>
#include <vtkRendererCollection.h>
#include <vtkLookupTable.h>

#include "QVTKFramebufferObjectItem.h"
#include <QVTKInteractor.h>


using namespace piper::hbm;

namespace piper {

class MouseInteractorStylePicking : public vtkInteractorStyleTrackballCamera
{
  public:
    static MouseInteractorStylePicking* New();
    vtkTypeMacro(MouseInteractorStylePicking, vtkInteractorStyleTrackballCamera)

    virtual void OnLeftButtonDown()
    {
        std::cerr << "OnLeftButtonDown()" << std::endl;
      int* clickPos = this->GetInteractor()->GetEventPosition();

      std::cerr << "Ok 1 " << clickPos[0] << " " << clickPos[1] << std::endl;
    std::cerr << this->GetDefaultRenderer() << std::endl;
      // Pick from this location.
      vtkSmartPointer<vtkPropPicker>  picker =
        vtkSmartPointer<vtkPropPicker>::New();

      if (1== picker->PickProp(clickPos[0], clickPos[1], this->GetDefaultRenderer())) {

          double* pos = picker->GetPickPosition();
          std::cout << "Pick position (world coordinates) is: "
                    << pos[0] << " " << pos[1]
                    << " " << pos[2] << std::endl;

          std::cout << "Picked actor: " << picker->GetActor() << std::endl;
      }

      std::cerr << "Ok 2" << std::endl;

      // Forward events
      vtkInteractorStyleTrackballCamera::OnLeftButtonDown();
    }

  private:

};

vtkStandardNewMacro(MouseInteractorStylePicking);

QObject* VtkDisplay::qmlRootObjectPtr = nullptr;

VtkDisplay::VtkDisplay() : rw(nullptr)
{
}

void VtkDisplay::display()
{
    Context::log() << START << QStringLiteral("VTK display...") << lendl;
    QVTKFrameBufferObjectItem* myVtkDisplay = qmlRootObjectPtr->findChildren<QVTKFrameBufferObjectItem*>().first();

    vtkGenericOpenGLRenderWindow *rw = myVtkDisplay->GetRenderWindow();
    // Create a renderer and add it to the render window
    vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
    rw->AddRenderer(renderer);

    //read all the data from the file
    vtkSmartPointer<vtkXMLUnstructuredGridReader> reader = vtkSmartPointer<vtkXMLUnstructuredGridReader>::New();
    reader->SetFileName(Context::instance().model().metadata().meshPath().c_str());
    std::cout << Context::instance().model().metadata().meshPath().c_str() << std::endl;
    reader->Update();

    //Create a mapper and actor
    vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
    mapper->SetInputConnection(reader->GetOutputPort());
    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    renderer->AddActor(actor);
    renderer->ResetCamera();

    // create a default interactor
    vtkSmartPointer<QVTKInteractor> iren = QVTKInteractor::New();
    rw->SetInteractor(iren);
    iren->Initialize();

    // now set the default style
    vtkSmartPointer<MouseInteractorStylePicking> style =
            vtkSmartPointer<MouseInteractorStylePicking>::New(); // picking demo
    style->SetDefaultRenderer(renderer);

    iren->SetInteractorStyle(style);


}

void VtkDisplay::Start()
{
	initializeNoQT();

	rw->GetRenderers()->GetFirstRenderer()->ResetCamera();

	render();
}

/// <summary>
/// Explicitly starts rendering loop. Assumes QT is not used to control the rendering loop
/// </summary>
void VtkDisplay::render()
{
	rw->SetSize(800, 800);
	rw->GetInteractor()->Start();
}

/// <summary>
/// Creates a new rw if it is not existent yet and creates a new renderer and QTVTKInteractor
/// </summary>
void VtkDisplay::initialize()
{
	if (rw == nullptr)
		rw = vtkSmartPointer<vtkRenderWindow>::New();
	if (!isInitialized)
	{
		vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
		rw->AddRenderer(renderer);


		// now set the default style
		vtkSmartPointer<MouseInteractorStylePicking> style =
			vtkSmartPointer<MouseInteractorStylePicking>::New(); // picking demo
		style->SetDefaultRenderer(renderer);

		// create a default interactor
		vtkSmartPointer<QVTKInteractor> iren = vtkSmartPointer<QVTKInteractor>::New();
		iren->Initialize();

		iren->SetInteractorStyle(style);
		rw->SetInteractor(iren);

		isInitialized = true;
	}
}

/// <summary>
/// Creates a new rw if it is not existent yet and creates a new renderer and default interactor
/// </summary>
void VtkDisplay::initializeNoQT()
{
	if (rw == nullptr)
		rw = vtkSmartPointer<vtkRenderWindow>::New();
	if (!isInitialized)
	{
		vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
		rw->AddRenderer(renderer);

		// now set the default style
		vtkSmartPointer<MouseInteractorStylePicking> style =
			vtkSmartPointer<MouseInteractorStylePicking>::New(); // picking demo
		style->SetDefaultRenderer(renderer);

		// create a default interactor
		vtkSmartPointer<vtkRenderWindowInteractor> iren = vtkSmartPointer<vtkRenderWindowInteractor>::New();
		iren->Initialize();
		iren->SetInteractorStyle(style);

		rw->SetInteractor(iren);
		isInitialized = true;
	}
}



void VtkDisplay::AddVtkPointSet(vtkPointSet *model, std::string name)
{
	//Create a mapper and actor
	vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
	if (model->GetDataObjectType() == VTK_UNSTRUCTURED_GRID)
	{		
		vtkSmartPointer<vtkDataSetMapper>mapper = vtkSmartPointer<vtkDataSetMapper>::New();
		mapper->SetInputData(model);
		actor->SetMapper(mapper);
	}
	else if (model->GetDataObjectType() == VTK_POLY_DATA)
	{
		vtkSmartPointer<vtkPolyDataMapper>mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
		mapper->SetInputData((vtkPolyData *)model);
		actor->SetMapper(mapper);
	}

	// initialize the window using default interactors (the method checks if the initialization was already handled or not)
	initializeNoQT();
	rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);
	actors[name] = actor;
}

void VtkDisplay::AddVtkPointSet(vtkPointSet *model, vtkLookupTable *lut, std::string name)
{
	AddVtkPointSet(model, name);
	actors[name]->GetMapper()->SetScalarRange(0, lut->GetNumberOfTableValues() - 1);
	actors[name]->GetMapper()->SetLookupTable(lut);
}

void VtkDisplay::displayfromHBM()
{
    Context::log() << START << QStringLiteral("VTK display...") << lendl;
    QVTKFrameBufferObjectItem* myVtkDisplay = qmlRootObjectPtr->findChildren<QVTKFrameBufferObjectItem*>().first();

    // Get the fem model and intilize the VTK Unstructured grid
    FEModel& fem = Context::instance().model().fem();
    vtkUnstructuredGridPIPER* vtkUnstructuredMesh = new vtkUnstructuredGridPIPER(fem);
    std::cout << "VTK mesh :" << vtkUnstructuredMesh->getVTKMesh()->GetNumberOfPoints() << " - " << vtkUnstructuredMesh->getVTKMesh()->GetNumberOfCells() << std::endl;

	rw = myVtkDisplay->GetRenderWindow();
	initialize();

	//Create a mapper and actor
	AddVtkPointSet(vtkUnstructuredMesh->getVTKMesh(), Context::instance().objectName().toStdString());

	rw->GetRenderers()->GetFirstRenderer()->ResetCamera();
	
	delete vtkUnstructuredMesh;
}


void VtkDisplay::displayEntity()
{
	Context::log() << START << QStringLiteral("VTK Entity display...") << lendl;


	QVTKFrameBufferObjectItem* myVtkDisplay = qmlRootObjectPtr->findChildren<QVTKFrameBufferObjectItem*>().first();

	// Get the fem model and intilize the VTK Unstructured grid
	HumanBodyModel* m_hbm = &Context::instance().model();
	Metadata::EntityCont const& entities = m_hbm->metadata().entities();
	vtkUnstructuredGridPIPER* vtkUnstructuredEntityMesh = new vtkUnstructuredGridPIPER();

	// Get the fem model
	FEModel& fem = Context::instance().model().fem();


	for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {

		if(it->first == "Skin")
			vtkUnstructuredEntityMesh->setEntityMesh(it->second, fem);
		else
			continue;
	}
	
	rw = myVtkDisplay->GetRenderWindow();
	initialize();

	//Create a mapper and actor
	AddVtkPointSet(vtkUnstructuredEntityMesh->getVTKEntityMesh(), Context::instance().objectName().toStdString());

	rw->GetRenderers()->GetFirstRenderer()->ResetCamera();

	delete vtkUnstructuredEntityMesh;
}


}

