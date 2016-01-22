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


#include <vtkMath.h>
#include <vtkActor.h>
#include <vtkProperty.h>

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


	QVTKFrameBufferObjectItem* myVtkDisplay = qmlRootObjectPtr->findChildren<QVTKFrameBufferObjectItem*>().first();

	// Get the fem model and intilize the VTK Unstructured grid
	HumanBodyModel* m_hbm = &Context::instance().model();
	Metadata::EntityCont const& entities = m_hbm->metadata().entities();
	vtkUnstructuredGridPIPER* vtkUnstructuredEntityMesh = new vtkUnstructuredGridPIPER();

	// Get the fem model
	FEModel& fem = Context::instance().model().fem();


	for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {

		if(it->first == "Left_humerus")
			vtkUnstructuredEntityMesh->setEntityMesh(it->second, fem);
		else
			continue;
	}
	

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


void VtkDisplay::displayEntitybasedHBM()
{
	Context::log() << START << QStringLiteral("VTK Entity based HBM display...") << lendl;


	QVTKFrameBufferObjectItem* myVtkDisplay = qmlRootObjectPtr->findChildren<QVTKFrameBufferObjectItem*>().first();

	// Get the fem model and intilize the VTK Unstructured grid
	HumanBodyModel* m_hbm = &Context::instance().model();
	Metadata::EntityCont const& entities = m_hbm->metadata().entities();


	// Get the fem model
	FEModel& fem = Context::instance().model().fem();


	// Create a renderer
	vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();

	std::vector<vtkSmartPointer<vtkActor> > actors;

	vtkUnstructuredGridPIPER* vtkUnstructuredEntityMesh = NULL;

	unsigned int i = 0;
	for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {
		++i;
		if (i == 10)
			break;

		std::cout << "Entity: " << it->first << std::endl;

		if (it->first.compare("Skin") == 0) continue; // skip skin so we can see inside

		vtkUnstructuredEntityMesh = new vtkUnstructuredGridPIPER();
		vtkUnstructuredEntityMesh->setEntityMesh(it->second, fem);

		//Create mapper for i-th entity
		vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
		mapper->SetInputData(vtkUnstructuredEntityMesh->getVTKEntityMesh());

		//Create actor for i-th entity
		vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
		actor->SetMapper(mapper);

		double r, g, b;
		r = vtkMath::Random(.4, 1.0);
		g = vtkMath::Random(.4, 1.0);
		b = vtkMath::Random(.4, 1.0);
		actor->GetProperty()->SetDiffuseColor(r, g, b);
		actor->GetProperty()->SetDiffuse(.8);
		actor->GetProperty()->SetSpecular(.5);
		actor->GetProperty()->SetSpecularColor(1.0,1.0,1.0);
		actor->GetProperty()->SetSpecularPower(30.0);

		actors.push_back(actor);

	}

	// Add the actors to the scene
	for(unsigned int i = 0; i < actors.size(); i++)
	{
		renderer->AddActor(actors[i]);
	}

	renderer->ResetCamera();

	// create a default interactor
	vtkSmartPointer<QVTKInteractor> iren = vtkSmartPointer<QVTKInteractor>::New();
	iren->Initialize();

	// now set the default style
	vtkSmartPointer<vtkInteractorStyleTrackballCamera> style =
		vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
	style->SetDefaultRenderer(renderer);

	iren->SetInteractorStyle(style);
	vtkGenericOpenGLRenderWindow *rw = myVtkDisplay->GetRenderWindow();
	rw->AddRenderer(renderer);
	rw->SetInteractor(iren);

	delete vtkUnstructuredEntityMesh;
}





}

