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

      if (1== picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer())) {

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
{}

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

    vtkGenericOpenGLRenderWindow *rw = myVtkDisplay->GetRenderWindow();
    // Create a renderer and add it to the render window
    vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
    rw->AddRenderer(renderer);

    // Get the fem model and intilize the VTK Unstructured grid
    FEModel& fem = Context::instance().model().fem();
    vtkUnstructuredGridPIPER* vtkUnstructuredMesh = new vtkUnstructuredGridPIPER(fem);
    std::cout << "VTK mesh :" << vtkUnstructuredMesh->getVTKMesh()->GetNumberOfPoints() << " - " << vtkUnstructuredMesh->getVTKMesh()->GetNumberOfCells() << std::endl;

    //Lets write it first as a VTU file.
    vtkUnstructuredMesh->write("testmodel.vtu");

    //Now read all the data from the file
    vtkSmartPointer<vtkXMLUnstructuredGridReader> reader = vtkSmartPointer<vtkXMLUnstructuredGridReader>::New();
    reader->SetFileName("testmodel.vtu");
    reader->Update();


    //Create a mapper and actor
    vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
    mapper->SetInputConnection(reader->GetOutputPort());

    //Create a mapper and actor -- setting input data directly is not working
    //So first writing the vtu file internally and reading that-- which is a workaround.
#if 0
    vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
    mapper->SetInputData (vtkUnstructuredMesh);
#endif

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












}

