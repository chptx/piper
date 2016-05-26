#include "QVTKFramebufferObjectItem.h"

#include <QQuickFramebufferObject>
#include <QQuickWindow>
#include <QOpenGLFramebufferObject>
#include <QVTKInteractorAdapter.h>

#include <vtkRenderWindowInteractor.h>
#include <vtkObjectFactory.h>

#include <vtkSmartPointer.h>
#include <vtkRendererCollection.h>
#include <vtkCamera.h>

#include <qglfunctions.h>

#include "common/logging.h"
#include "common/message.h"
#include "common/VtkMouseInteract.h"

#include <vtkDataObject.h>
#include <vtkSelection.h>


class QVTKFramebufferObjectRenderer : public QQuickFramebufferObject::Renderer
{
    friend class vtkInternalOpenGLRenderWindow;

public:
    QVTKFramebufferObjectRenderer(vtkSmartPointer<vtkInternalOpenGLRenderWindow> rw) :
        m_framebufferObject(0)
    {
        m_vtkRenderWindow = rw;

        m_vtkRenderWindow->QtParentRenderer = this;
    }

    ~QVTKFramebufferObjectRenderer()
    {
        m_vtkRenderWindow->QtParentRenderer = 0;
    }

    virtual void synchronize(QQuickFramebufferObject * item)
    {
        // the first synchronize call - right before the the framebufferObject
        // is created for the first time
        if (!m_framebufferObject)
        {
            QVTKFrameBufferObjectItem *vtkItem = static_cast<QVTKFrameBufferObjectItem*>(item);
            vtkItem->init();
        }
    }

    // Called from the render thread when the GUI thread is NOT blocked
    virtual void render()
    {

        //m_vtkRenderWindow->PushState();

        // The initialization and storing/restoring gl state is now being done using the start/end slots
        // m_vtkRenderWindow->OpenGLInitState();

        m_vtkRenderWindow->InternalRender(); // vtkXOpenGLRenderWindow renders the scene to the FBO

        //  m_vtkRenderWindow->PopState();
    }

    QOpenGLFramebufferObject *createFramebufferObject(const QSize &size)
    {
        qDebug("QVTKFramebufferObjectRenderer::createFramebufferObject");
        QOpenGLFramebufferObjectFormat format;
        format.setAttachment(QOpenGLFramebufferObject::Depth);
        m_framebufferObject = new QOpenGLFramebufferObject(size, format);

        m_vtkRenderWindow->SetFramebufferObject(m_framebufferObject);

        return m_framebufferObject;
    }

    vtkSmartPointer<vtkInternalOpenGLRenderWindow> m_vtkRenderWindow;
    QOpenGLFramebufferObject *m_framebufferObject;
};

#pragma region vtkInternalOpenGLRenderWindow
vtkStandardNewMacro(vtkInternalOpenGLRenderWindow);

void vtkInternalOpenGLRenderWindow::OpenGLInitState()
{
    vtkOpenGLRenderWindow::OpenGLInitState();
    // Before any of the gl* functions in QOpenGLFunctions are called for a
    // given OpenGL context, an initialization must be run within that context
    this->MakeCurrent();
    initializeOpenGLFunctions();
    // use depth peeling for rendering transluscent objects
    if (hasTransparentObjects)
    {
        // if the necessary prerequisities are available, enable depth-peeling
        // http://www.vtk.org/Wiki/VTK/Depth_Peeling#Required_OpenGL_extensions
        // vtk 7.0.0 does not seem to have simple way to ask directly for the needed extensions. less then 3.2 would be sufficient
        if (this->GetContextSupportsOpenGL32())
        {
            this->SetAlphaBitPlanes(1);
            this->SetMultiSamples(0);
            this->defaultRenderer->SetUseDepthPeeling(1);
            this->defaultRenderer->SetMaximumNumberOfPeels(10);
            this->defaultRenderer->SetOcclusionRatio(0.01);
            this->nonPickablesRenderer->SetUseDepthPeeling(1);
            this->nonPickablesRenderer->SetMaximumNumberOfPeels(10);
            this->nonPickablesRenderer->SetOcclusionRatio(0.01);
        }
        else
        {
            pInfo() << piper::WARNING <<
                "OpenGL 3.2-compatible hardware is required to correctly render transluscent objects, but was not detected. Transluscent objects might incorrectly appear to be \"behind\" or \"in front\" of other objects.";
        }
    }

    //glUseProgram(0); // Shouldn't Superclass::OpenGLInitState() handle this?
    //     glDisable(GL_DEPTH_TEST); // depth buffer fighting between the cone and the backround without this
    //     glDisable(GL_BLEND);      // doesn't seem crucial (?) but it is one of the differnces that showed up in apitrace analysis
}

void vtkInternalOpenGLRenderWindow::InternalRender()
{
    if (!blockScenePicker && !scenePickerUpToDate) // if we want scene picking and the picker is not up to date, do a scenePicker render pass
    {
        pickerRenderPass = true;
        // disable the non-pickables renderer
        nonPickablesRenderer->DrawOff();
        bool eraseOn = nonPickablesRenderer->GetErase();
        if (eraseOn)
            nonPickablesRenderer->EraseOff();
        scenePicker->SetArea(0, 0, this->GetSize()[0], this->GetSize()[1]);
        scenePicker->CaptureBuffers();
        scenePickerUpToDate = true;
        // back enable the non-pickables
        nonPickablesRenderer->DrawOn();
        if (eraseOn)
            nonPickablesRenderer->EraseOn();
        pickerRenderPass = false;
    }
    vtkOpenGLRenderWindow::Render();
}

void vtkInternalOpenGLRenderWindow::SetNonPickablesRenderer(vtkSmartPointer<vtkRenderer> renderer)
{
    nonPickablesRenderer = renderer;
    vtkRenderWindow::AddRenderer(renderer);

    // make both renderers share the same camera of the default renderer
    if (defaultRenderer)
        nonPickablesRenderer->SetActiveCamera(defaultRenderer->GetActiveCamera());

    // turn erasing off for all but the first renderer so that the next renderer never overwrites what the previous one rendered
    vtkCollectionSimpleIterator rsit;
    vtkRenderer *ren = GetRenderers()->GetFirstRenderer();
    GetRenderers()->InitTraversal(rsit);
    for ((ren = GetRenderers()->GetNextRenderer(rsit)); (ren = GetRenderers()->GetNextRenderer(rsit));)
        ren->EraseOff();
}

void vtkInternalOpenGLRenderWindow::SetDefaultRenderer(vtkSmartPointer<vtkRenderer> renderer)
{
    defaultRenderer = renderer;
    scenePicker->SetFieldAssociation(vtkDataObject::FIELD_ASSOCIATION_CELLS);
    scenePicker->SetRenderer(renderer);
    vtkRenderWindow::AddRenderer(renderer);
    // make both renderers share the same camera of the default renderer
    if (nonPickablesRenderer)
        nonPickablesRenderer->SetActiveCamera(defaultRenderer->GetActiveCamera());
    
    // turn erasing off for all but the first renderer so that the next renderer never overwrites what the previous one rendered
    vtkCollectionSimpleIterator rsit;
    vtkRenderer *ren = GetRenderers()->GetFirstRenderer();
    GetRenderers()->InitTraversal(rsit);
    for ((ren = GetRenderers()->GetNextRenderer(rsit)); (ren = GetRenderers()->GetNextRenderer(rsit));)
        ren->EraseOff();
}

void vtkInternalOpenGLRenderWindow::AddRenderer(vtkRenderer *renderer)
{
    SetNonPickablesRenderer(renderer);
    SetDefaultRenderer(renderer);

    // turn erasing off for all but the first renderer so that the next renderer never overwrites what the previous one rendered
    vtkCollectionSimpleIterator rsit;
    vtkRenderer *ren = GetRenderers()->GetFirstRenderer();
    GetRenderers()->InitTraversal(rsit);
    for ((ren = GetRenderers()->GetNextRenderer(rsit)); (ren = GetRenderers()->GetNextRenderer(rsit));)
        ren->EraseOff();
}

//
// vtkInternalOpenGLRenderWindow Definitions
//

void vtkInternalOpenGLRenderWindow::Render()
{
    // if render was called during scenePicker render pass, we are already in the middle of updating the Qt parent renderer
    // -> we want to just directly call the vtkRenderWindow Render function
    if (pickerRenderPass) 
        vtkOpenGLRenderWindow::Render();
    else if (this->QtParentRenderer)
    {
        this->QtParentRenderer->update();
    }
}

void vtkInternalOpenGLRenderWindow::SetFramebufferObject(QOpenGLFramebufferObject *fbo)
{
    // QOpenGLFramebufferObject documentation states that "The color render
    // buffer or texture will have the specified internal format, and will
    // be bound to the GL_COLOR_ATTACHMENT0 attachment in the framebuffer
    // object"
    this->BackLeftBuffer = this->FrontLeftBuffer = this->BackBuffer = this->FrontBuffer =
        static_cast<unsigned int>(GL_COLOR_ATTACHMENT0);

    // Save GL objects by static casting to standard C types. GL* types
    // are not allowed in VTK header files.
    QSize fboSize = fbo->size();
    this->Size[0] = fboSize.width();
    this->Size[1] = fboSize.height();
    this->NumberOfFrameBuffers = 1;
    this->FrameBufferObject = static_cast<unsigned int>(fbo->handle());
    this->DepthRenderBufferObject = 0; // static_cast<unsigned int>(depthRenderBufferObject);
    this->TextureObjects[0] = static_cast<unsigned int>(fbo->texture());
    this->OffScreenRendering = 1;
    this->OffScreenUseFrameBuffer = 1;
    this->Modified();
}

#pragma endregion // render window

#pragma region QVTKFrameBufferObjectItem

void QVTKFrameBufferObjectItem::Start()
{
    this->window()->openglContext()->makeCurrent(this->window());
    m_win->PushState();
    m_win->OpenGLInitState();
}

void QVTKFrameBufferObjectItem::End()
{
    m_win->PopState();
}


void QVTKFrameBufferObjectItem::MakeCurrent()
{
    this->window()->openglContext()->makeCurrent(this->window());
}

void QVTKFrameBufferObjectItem::IsCurrent(vtkObject*, unsigned long, void*, void* call_data)
{
    bool* ptr = reinterpret_cast<bool*>(call_data);
    *ptr = this->window()->openglContext();
}

void QVTKFrameBufferObjectItem::IsDirect(vtkObject*, unsigned long, void*, void* call_data)
{
    int* ptr = reinterpret_cast<int*>(call_data);
    *ptr = QGLFormat::fromSurfaceFormat(this->window()->openglContext()->format()).directRendering();
}

void QVTKFrameBufferObjectItem::SupportsOpenGL(vtkObject*, unsigned long, void*, void* call_data)
{
    int* ptr = reinterpret_cast<int*>(call_data);
    *ptr = QGLFormat::hasOpenGL();
}


QVTKFrameBufferObjectItem::QVTKFrameBufferObjectItem(QQuickItem *parent) : QQuickFramebufferObject(parent)
{
    setAcceptedMouseButtons(Qt::AllButtons);

    m_irenAdapter = new QVTKInteractorAdapter(this);
    m_win = vtkSmartPointer<vtkInternalOpenGLRenderWindow>::New();
    
    // make a connection between the vtk signals and qt slots so that an initialized and madeCurrent opengl context is given to the vtk
    // we probably need only the Start(), MakeCurrent() and End() one, but just to be sure...
    mConnect = vtkSmartPointer<vtkEventQtSlotConnect>::New();
    mConnect->Connect(m_win, vtkCommand::WindowMakeCurrentEvent, this, SLOT(MakeCurrent()));
    mConnect->Connect(m_win, vtkCommand::WindowIsCurrentEvent, this, SLOT(IsCurrent(vtkObject*, unsigned long, void*, void*)));
    mConnect->Connect(m_win, vtkCommand::StartEvent, this, SLOT(Start()));
    mConnect->Connect(m_win, vtkCommand::EndEvent, this, SLOT(End()));
    mConnect->Connect(m_win, vtkCommand::WindowIsDirectEvent, this, SLOT(IsDirect(vtkObject*, unsigned long, void*, void*)));
    mConnect->Connect(m_win, vtkCommand::WindowSupportsOpenGLEvent, this, SLOT(SupportsOpenGL(vtkObject*, unsigned long, void*, void*)));


    mConnect->Connect(m_win->scenePicker, vtkCommand::StartEvent, this, SLOT(Start()));
    mConnect->Connect(m_win->scenePicker, vtkCommand::EndEvent, this, SLOT(End()));
}

QVTKFrameBufferObjectItem::~QVTKFrameBufferObjectItem()
{
    mConnect->Disconnect(); // disconnect all slots
    if (m_irenAdapter)
        delete m_irenAdapter;
}

QQuickFramebufferObject::Renderer *QVTKFrameBufferObjectItem::createRenderer() const
{
   return new QVTKFramebufferObjectRenderer(m_win);
}

vtkSmartPointer<vtkInternalOpenGLRenderWindow> QVTKFrameBufferObjectItem::GetRenderWindow() const
{
   return m_win;
}

void QVTKFrameBufferObjectItem::init()
{
   qDebug("QVTKFrameBufferObjectItem::init");
}

// theoretically not needed now - the Y is being flipped in render and devicePixelRatio will almost always be = 1 on a PC anyway...but lets keep it to be sure
QMouseEvent QVTKFrameBufferObjectItem::openGLToNative(QMouseEvent const& event)
{
    QPointF localPos(event.localPos());
    localPos.setX(localPos.x() * window()->devicePixelRatio());
	localPos.setY((this->height() - localPos.y()) * window()->devicePixelRatio());  // OpenGL has its Y coordinate inverted compared to Qt 
    QMouseEvent nativeEvent(event.type(), localPos, event.button(), event.buttons(), event.modifiers());
    return nativeEvent;
}

void QVTKFrameBufferObjectItem::mouseMoveEvent(QMouseEvent * event)
{
    m_win->GetInteractor()->SetSize(this->width(), this->height());
    QMouseEvent nativeEvent = openGLToNative(*event);
    m_irenAdapter->ProcessEvent(&nativeEvent, this->m_win->GetInteractor());
}

void QVTKFrameBufferObjectItem::mousePressEvent(QMouseEvent * event)
{
    m_win->GetInteractor()->SetSize(this->width(), this->height());
    QMouseEvent nativeEvent = openGLToNative(*event);
    m_irenAdapter->ProcessEvent(&nativeEvent, this->m_win->GetInteractor());
}

void QVTKFrameBufferObjectItem::mouseReleaseEvent(QMouseEvent * event)
{
    m_win->GetInteractor()->SetSize(this->width(), this->height());
    QMouseEvent nativeEvent = openGLToNative(*event);
    m_irenAdapter->ProcessEvent(&nativeEvent, this->m_win->GetInteractor());
}

void QVTKFrameBufferObjectItem::mouseDoubleClickEvent(QMouseEvent * event)
{
    // try to convert the interactor style to the default PIPER mouse interactor
    piper::vtkMousePickStylePIPER *style = piper::vtkMousePickStylePIPER::SafeDownCast(this->m_win->GetInteractor()->GetInteractorStyle());
    // in case of success, notify the interactor that the following event is a double click. in case of other interactor...well, its up to the author of that interactor
    if (style != NULL)
        style->SetIsDoubleClick();
    m_irenAdapter->ProcessEvent(event, this->m_win->GetInteractor());
}

void QVTKFrameBufferObjectItem::wheelEvent(QWheelEvent *event)
{
    m_irenAdapter->ProcessEvent(event, this->m_win->GetInteractor());
}


void QVTKFrameBufferObjectItem::keyPressEvent(QKeyEvent* event)
{
    m_irenAdapter->ProcessEvent(event, this->m_win->GetInteractor());
}

void QVTKFrameBufferObjectItem::keyReleaseEvent(QKeyEvent* event)
{
    m_irenAdapter->ProcessEvent(event, this->m_win->GetInteractor());
}
void QVTKFrameBufferObjectItem::focusInEvent(QFocusEvent * event)
{
    m_irenAdapter->ProcessEvent(event, this->m_win->GetInteractor());
}

void QVTKFrameBufferObjectItem::focusOutEvent(QFocusEvent * event)
{
    m_irenAdapter->ProcessEvent(event, this->m_win->GetInteractor());
}

#pragma endregion //QVTKFrameBufferObjectItem