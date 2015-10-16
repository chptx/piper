#include "VtkDisplay.h"

#include "common/message.h"
#include "common/Context.h"

#include <QObject>
#include <QQmlContext>

#include <vtkSmartPointer.h>
#include <vtkRenderer.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkXMLUnstructuredGridReader.h>
#include <vtkDataSetMapper.h>

#include "QVTKFramebufferObjectItem.h"



namespace piper {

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
    reader->Update();

    //Create a mapper and actor
    vtkSmartPointer<vtkDataSetMapper> mapper = vtkSmartPointer<vtkDataSetMapper>::New();
    mapper->SetInputConnection(reader->GetOutputPort());
    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    renderer->AddActor(actor);
    renderer->ResetCamera();

}

}

