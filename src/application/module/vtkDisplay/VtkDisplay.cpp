#include "VtkDisplay.h"
#include "hbm/MeshLoaderVTK.h"

#include "common/message.h"
#include "common/Context.h"

#include <QObject>
#include <QQmlContext>

#include <vtkSmartPointer.h>
#include <vtkObjectFactory.h>
#include <vtkRenderer.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkXMLUnstructuredGridReader.h>
#include <vtkDataSetMapper.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkPropPicker.h>

#include "QVTKFramebufferObjectItem.h"
#include <QVTKInteractor.h>



namespace piper {
using namespace hbm;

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

VtkDisplay::VtkDisplay() 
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


void VtkDisplay::displayfromHBM()
{
    Context::log() << START << QStringLiteral("VTK display...") << lendl;
    QVTKFrameBufferObjectItem* myVtkDisplay = qmlRootObjectPtr->findChildren<QVTKFrameBufferObjectItem*>().first();

    // Get the fem model and intilize the VTK Unstructured grid
    FEModel& fem = Context::instance().model().fem();
    vtkUnstructuredGridPIPER* vtkUnstructuredMesh = new vtkUnstructuredGridPIPER(fem);
    std::cout << "VTK mesh :" << vtkUnstructuredMesh->getVTKMesh()->GetNumberOfPoints() << " - " << vtkUnstructuredMesh->getVTKMesh()->GetNumberOfCells() << std::endl;

	//Create a mapper and actor
    vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
    mapper->SetInputData (vtkUnstructuredMesh->getVTKMesh());
	
    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();

    actor->SetMapper(mapper);

	// Create a renderer
	vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
	renderer->AddActor(actor);
	renderer->ResetCamera();

    // create a default interactor
	vtkSmartPointer<QVTKInteractor> iren = vtkSmartPointer<QVTKInteractor>::New();
	iren->Initialize();

    // now set the default style
    vtkSmartPointer<MouseInteractorStylePicking> style =
            vtkSmartPointer<MouseInteractorStylePicking>::New(); // picking demo
    style->SetDefaultRenderer(renderer);

	iren->SetInteractorStyle(style);

	vtkGenericOpenGLRenderWindow *rw = myVtkDisplay->GetRenderWindow();
	rw->AddRenderer(renderer);
	rw->SetInteractor(iren);

	delete vtkUnstructuredMesh;
}



void VtkDisplay::displayEntity()
{
	Context::log() << START << QStringLiteral("VTK Entity display...") << lendl;

	std::cout << "At line: " << __LINE__ << "Inside :" << __FUNCTION__ << std::endl;
	QVTKFrameBufferObjectItem* myVtkDisplay = qmlRootObjectPtr->findChildren<QVTKFrameBufferObjectItem*>().first();

	// Get the fem model and intilize the VTK Unstructured grid
	HumanBodyModel* m_hbm = &Context::instance().model();
	Metadata::EntityCont const& entities = m_hbm->metadata().entities();
	vtkUnstructuredGridPIPER* vtkUnstructuredEntityMesh = new vtkUnstructuredGridPIPER();

	// Get the fem model
	FEModel& fem = Context::instance().model().fem();

	std::cout << "At line: " << __LINE__ << "Inside :" << __FUNCTION__ << std::endl;
	for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {

		if(it->first == "Skin")
			vtkUnstructuredEntityMesh->setEntityMesh(it->second, fem);
		else
			continue;
	}
	
	std::cout << "At line: " << __LINE__ << "Inside :" << __FUNCTION__ << std::endl;
	//Create a mapper and actor
	vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
	mapper->SetInputData(vtkUnstructuredEntityMesh->getVTKEntityMesh());

	vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();

	actor->SetMapper(mapper);

	// Create a renderer
	vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
	renderer->AddActor(actor);
	renderer->ResetCamera();

	// create a default interactor
	vtkSmartPointer<QVTKInteractor> iren = vtkSmartPointer<QVTKInteractor>::New();
	iren->Initialize();

	// now set the default style
	vtkSmartPointer<MouseInteractorStylePicking> style =
		vtkSmartPointer<MouseInteractorStylePicking>::New(); // picking demo
	style->SetDefaultRenderer(renderer);

	iren->SetInteractorStyle(style);

	vtkGenericOpenGLRenderWindow *rw = myVtkDisplay->GetRenderWindow();
	rw->AddRenderer(renderer);
	rw->SetInteractor(iren);

	delete vtkUnstructuredEntityMesh;
}








}

