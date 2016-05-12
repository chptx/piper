#include "VtkDisplay.h"
#include "hbm/FEModelVTK.h"

#include "common/message.h"
#include "common/logging.h"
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
#include <vtkIdTypeArray.h>
#include <vtkFloatArray.h>
#include <vtkPropPicker.h>
#include <vtkCellPicker.h>
#include <vtkSelectionNode.h>
#include <vtkSelection.h>
#include <vtkExtractSelection.h>
#include <vtkDataSet.h>

#include <vtkSphereSource.h>

#include <vtkMath.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkRendererCollection.h>
#include <vtkLookupTable.h>
#include <vtkCellData.h>
#include <vtkPointData.h>
#include <vtkSignedCharArray.h>
#include <vtkAppendPolyData.h>


//Area picking
#include <vtkInteractorStyleRubberBandPick.h>
#include <vtkAreaPicker.h>
#include <vtkExtractGeometry.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkPlanes.h>
#include <vtkGeometryFilter.h>
#include <vtkAppendFilter.h>

#include <QVTKInteractor.h>

#include <vtkCell.h>

#include <vtkOpenGLExtensionManager.h>

/*
VtkDisplay requires calling an initialization method. They create a vtkRenderWindow if the rw variable is null, create a default renderer and interactor 
and interconnects them properly with the rw. The isInitialized variable is then set to true - it can be monitored so that the "user" does not need to explicitly 
call the initialize methods (which are therefore not public), instead call it when needed inside the vtkDisplay code.

string-map "actors" serves for storing all actors in the scene, they are identified by a name; it is users responsibility to keep those names unique.

*/

using namespace piper::hbm;

namespace piper {

#pragma region Interactors

	class MouseInteractorStylePicking : public vtkInteractorStyleTrackballCamera
	{
	  public:
		static MouseInteractorStylePicking* New();
		vtkTypeMacro(MouseInteractorStylePicking, vtkInteractorStyleTrackballCamera)

		MouseInteractorStylePicking()
		{
			LastPickedActor = NULL;
			LastPickedProperty = vtkProperty::New();
            
            // bind actions to the default buttons - TODO - load from a configuration file?
            actionBinding["RMB"] = "rotate";
            actionBinding["MMB"] = "pan";
            actionBinding["LMB"] = "pick";
		}

		virtual ~MouseInteractorStylePicking()
		{
			LastPickedProperty->Delete();
		}

		virtual void OnLeftButtonDown()
		{
            performBoundAction("LMB", true);
		}

        virtual void OnLeftButtonUp()
        {
            performBoundAction("LMB", false);
        }

        virtual void OnRightButtonDown()
        {
            performBoundAction("RMB", true);
        }

        virtual void OnRightButtonUp()
        {
            performBoundAction("RMB", false);
        }

        virtual void OnMiddleButtonDown()
        {
            performBoundAction("MMB", true);
        }

        virtual void OnMiddleButtonUp()
        {
            performBoundAction("MMB", false);
        }


	//Functions for Picking
		void setPickingType(SELECTION_TARGET target);
		void PickEntity();
		void PickPointWC();
		void PickElement();
		void setStyleData(vtkPolyData* pStyleData);
        
        void performBoundAction(std::string buttonName, bool buttonDown);
        // actions that can be bound to buttons        
        void Picking();
        void InitPanning();
        void EndPanning();
        void InitRotation();
        void EndRotation();

      private:
		vtkSmartPointer<vtkActor> LastPickedActor;
		vtkSmartPointer<vtkProperty> LastPickedProperty;
		SELECTION_TARGET targetType;


		vtkSmartPointer<vtkPolyData> Data;
		vtkSmartPointer<vtkDataSetMapper> selectedMapper;
		vtkSmartPointer<vtkActor> selectedActor;

        std::map<std::string, std::string> actionBinding; // a map that binds mouse/keyboard buttons to actions
    };

    /// <summary>
    /// Performs the action bound to the button with the specified name.
    /// </summary>
    /// <param name="buttonName">Name of the button - "LMB" for left mouse button, "RMB" for right, "MMB" for middle.</param>
    /// <param name="buttonDown">If set to <c>true</c>, it will call the action bound for pressing down the button. If set to <c>false</c>,
    /// the action for button up (release) will be called.</param>
    void MouseInteractorStylePicking::performBoundAction(std::string buttonName, bool buttonDown)
    {
        if (actionBinding[buttonName] == "rotate")
        {
            if (buttonDown) InitRotation();
            else EndRotation();
        }
        else if (actionBinding[buttonName] == "pan")
        {
            if (buttonDown) InitPanning();
            else EndPanning();
        }
        else if (actionBinding[buttonName] == "pick")
        {
            if (buttonDown) Picking();
            // else for button up will be useful for picking by rectangle (mouse dragging)
        }
    }

    /// <summary>
    /// Starts the picking routine.
    /// </summary>
    void MouseInteractorStylePicking::Picking()
    {
        switch (targetType)
        {
        case SELECTION_TARGET::NODES:
            PickPointWC();
            break;

        case SELECTION_TARGET::FACES:
            break;

        case SELECTION_TARGET::ELEMENTS:
            PickElement();
            break;

        case SELECTION_TARGET::ENTITIES:
            PickEntity();
            break;

        default:
            std::cout << "Incorrect Target" << std::endl;
            break;
        }

        // Re-render the scene
        this->Interactor->Render();
    }

    void MouseInteractorStylePicking::InitPanning()
    {
        // panning is bound to the middle mouse button down in the parrent class - call it
        vtkInteractorStyleTrackballCamera::OnMiddleButtonDown();
    }

    void MouseInteractorStylePicking::EndPanning()
    {
        // panning is bound to the middle mouse button down in the parrent class - call it
        vtkInteractorStyleTrackballCamera::OnMiddleButtonUp();
    }

    void MouseInteractorStylePicking::InitRotation()
    {
        // rotation is bound to the left mouse button down in the parrent class - call it
        vtkInteractorStyleTrackballCamera::OnLeftButtonDown();
    }

    void MouseInteractorStylePicking::EndRotation()
    {
        // rotation is bound to the left mouse button up in the parrent class - call it
        vtkInteractorStyleTrackballCamera::OnLeftButtonUp();
    }

	void MouseInteractorStylePicking::PickEntity()
	{
		int* clickPos = this->GetInteractor()->GetEventPosition();

		// Pick from this location.
		vtkSmartPointer<vtkCellPicker>  picker =
			vtkSmartPointer<vtkCellPicker>::New();

		if (1 == picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer())) {
			// Picking an Actor -- This is used for highlighting a particular Entity
            if (this->LastPickedActor) {
                this->LastPickedActor->GetProperty()->DeepCopy(this->LastPickedProperty);
			}
			this->LastPickedActor = picker->GetActor();

			if (this->LastPickedActor) {
				this->LastPickedProperty->DeepCopy(this->LastPickedActor->GetProperty());
				// Highlight the picked actor by changing its properties
				this->LastPickedActor->GetProperty()->SetColor(1.0, 0.0, 0.0);
				this->LastPickedActor->GetProperty()->SetDiffuse(1.0);
				this->LastPickedActor->GetProperty()->SetSpecular(0.0);
			}

		}
		else
		{
			// de-select on miss
            if (this->LastPickedActor)
            {
                this->LastPickedActor->GetProperty()->DeepCopy(this->LastPickedProperty);
                this->LastPickedActor = NULL;
            }
		}


	}


	void MouseInteractorStylePicking::PickPointWC()
	{

		int* clickPos = this->GetInteractor()->GetEventPosition();

		vtkSmartPointer<vtkCellPicker> picker =
					vtkSmartPointer<vtkCellPicker>::New();

		// Pick from this location.
		picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer());
		double* worldPosition = picker->GetPickPosition();


		std::cout << "Pick position is: " << worldPosition[0] << " " << worldPosition[1]
				  << " " << worldPosition[2] << std::endl;


		std::cout << "Picked actor: " << picker->GetActor() << std::endl;
			  //Create a sphere
		 vtkSmartPointer<vtkSphereSource> sphereSource =
				vtkSmartPointer<vtkSphereSource>::New();

		 sphereSource->SetCenter(worldPosition[0], worldPosition[1], worldPosition[2]);
		 sphereSource->SetRadius(0.1);


		 //Create a mapper and actor
		 vtkSmartPointer<vtkPolyDataMapper> mapper =
    			 vtkSmartPointer<vtkPolyDataMapper>::New();
		 mapper->SetInputConnection(sphereSource->GetOutputPort());

		 vtkSmartPointer<vtkActor> actor =
    			 vtkSmartPointer<vtkActor>::New();
		 actor->SetMapper(mapper);

		 this->GetDefaultRenderer()->AddActor(actor);

	}

	//TODO
	void MouseInteractorStylePicking::PickElement()
	{
		// Get the location of the click (in window coordinates)
			  int* clickPos = this->GetInteractor()->GetEventPosition();

			  vtkSmartPointer<vtkCellPicker> picker =
				vtkSmartPointer<vtkCellPicker>::New();

			  // Pick from this location.
			  picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer());
			  std::cout << "Cell id is: " << picker->GetCellId() << std::endl;

			  //TODO Implement highlighting a cell ? is it required ?
	#if 0
			  if(picker->GetCellId() != -1)
				{

				vtkSmartPointer<vtkIdTypeArray> ids =
				  vtkSmartPointer<vtkIdTypeArray>::New();
				ids->SetNumberOfComponents(1);
				ids->InsertNextValue(picker->GetCellId());

				vtkSmartPointer<vtkSelectionNode> selectionNode =
				  vtkSmartPointer<vtkSelectionNode>::New();
				selectionNode->SetFieldType(vtkSelectionNode::CELL);
				selectionNode->SetContentType(vtkSelectionNode::INDICES);
				selectionNode->SetSelectionList(ids);

				vtkSmartPointer<vtkSelection> selection =
				  vtkSmartPointer<vtkSelection>::New();
				selection->AddNode(selectionNode);

				vtkSmartPointer<vtkExtractSelection> extractSelection =
				  vtkSmartPointer<vtkExtractSelection>::New();
				extractSelection->SetInputData(0, this->Data);
				extractSelection->SetInputData(1, selection);
				extractSelection->Update();

				// In selection
				vtkSmartPointer<vtkUnstructuredGrid> selected =
				  vtkSmartPointer<vtkUnstructuredGrid>::New();
				selected->ShallowCopy(extractSelection->GetOutput());

				std::cout << "There are " << selected->GetNumberOfPoints()
						  << " points in the selection." << std::endl;
				std::cout << "There are " << selected->GetNumberOfCells()
						  << " cells in the selection." << std::endl;


				selectedMapper->SetInputData(selected);

				selectedActor->SetMapper(selectedMapper);
				selectedActor->GetProperty()->EdgeVisibilityOn();
				selectedActor->GetProperty()->SetEdgeColor(1,0,0);
				selectedActor->GetProperty()->SetLineWidth(3);

				this->Interactor->GetRenderWindow()->GetRenderers()->GetFirstRenderer()->AddActor(selectedActor);

				}
	#endif

	}


	void MouseInteractorStylePicking::setPickingType(SELECTION_TARGET target)
	{
		targetType = target;
	}

	
	void MouseInteractorStylePicking::setStyleData(vtkPolyData* vtkStyleData)
	{
		std::cout << "Inside " << __FUNCTION__  <<  std::endl;
		Data = vtkStyleData;
	}
    
	vtkStandardNewMacro(MouseInteractorStylePicking);

	QQmlApplicationEngine* VtkDisplay::qmlEngine = nullptr;
	
	// Define interaction style
	class InteractorStyle : public vtkInteractorStyleRubberBandPick
	{
	  public:
		static InteractorStyle* New();
		vtkTypeMacro(InteractorStyle,vtkInteractorStyleRubberBandPick);

		InteractorStyle()
		{
		  this->SelectedMapper = vtkSmartPointer<vtkDataSetMapper>::New();
		  this->SelectedActor = vtkSmartPointer<vtkActor>::New();
		  this->SelectedActor->SetMapper(SelectedMapper);
		}

		virtual void OnLeftButtonUp()
		{
		  // Forward events
		  vtkInteractorStyleRubberBandPick::OnLeftButtonUp();

		  vtkPlanes* frustum = static_cast<vtkAreaPicker*>(this->GetInteractor()->GetPicker())->GetFrustum();
		  vtkSmartPointer<vtkExtractGeometry> extractGeometry =
			vtkSmartPointer<vtkExtractGeometry>::New();
		  extractGeometry->SetImplicitFunction(frustum);
		  extractGeometry->SetInputData(this->Points);
		  extractGeometry->Update();

		  vtkSmartPointer<vtkVertexGlyphFilter> glyphFilter =
			vtkSmartPointer<vtkVertexGlyphFilter>::New();
		  glyphFilter->SetInputConnection(extractGeometry->GetOutputPort());
		  glyphFilter->Update();

		  vtkPolyData* selected = glyphFilter->GetOutput();
		  std::cout << "Selected " << selected->GetNumberOfPoints() << " points." << std::endl;
		  std::cout << "Selected " << selected->GetNumberOfCells() << " cells." << std::endl;

		  this->SelectedMapper->SetInputData(selected);
		  this->SelectedMapper->ScalarVisibilityOff();

		/*  vtkIdTypeArray* ids = vtkIdTypeArray::SafeDownCast(selected->GetPointData()->GetArray("OriginalIds"));
		  for(vtkIdType i = 0; i < ids->GetNumberOfTuples(); i++)
			{
			std::cout << "Id " << i << " : " << ids->GetValue(i) << std::endl;
			}*/

		  this->SelectedActor->GetProperty()->SetColor(1.0, 0.0, 0.0); //(R,G,B)
		  this->SelectedActor->GetProperty()->SetPointSize(3);

		  this->CurrentRenderer->AddActor(SelectedActor);
		  this->GetInteractor()->GetRenderWindow()->Render();
		  this->HighlightProp(NULL);
		}

		void SetPoints(vtkSmartPointer<vtkPolyData> points) {
    		std::cout << "Inside " << __FUNCTION__  <<  std::endl;
    		this->Points = points;
		}
	  private:
		vtkSmartPointer<vtkPolyData> Points;
		vtkSmartPointer<vtkActor> SelectedActor;
		vtkSmartPointer<vtkDataSetMapper> SelectedMapper;

	};
	vtkStandardNewMacro(InteractorStyle);

#pragma endregion 

#pragma region VtkDisplay

#define renderByQt 1
	VtkDisplay::VtkDisplay() : frameBuffer(nullptr)
	{
		st = vtkSmartPointer<vtkSelectionTools>::New();
		SetDisplayMode(DISPLAY_MODE::ENTITIES);
	}

	VtkDisplay::VtkDisplay(std::string displayNameInQML) : frameBuffer(nullptr)
	{
		st = vtkSmartPointer<vtkSelectionTools>::New();
		SetDisplayMode(DISPLAY_MODE::ENTITIES);
		this->RegisterToQmlContextAs(displayNameInQML);
	}

	VtkDisplay::~VtkDisplay()
	{
	}

	void VtkDisplay::loadContextData()
	{
		this->createActorFromContextHBM();
		this->createActorsEntitybasedContextHBM();
		//this->createActorsLandmarksContextHBM();
	}

    void VtkDisplay::setupScene()
	{
		initialize(); // just in case someone forgets to call initialize themselves
		rw->GetRenderers()->GetFirstRenderer()->RemoveAllViewProps(); // remove all actors

        rw->hasTransparentObjects = false;

		// activate actors based on current display mode
		for (auto it = actors.begin(); it != actors.end(); it++)
		{
			// add it to the scene if it fits at least one of the display modes, otherwise remove it from the scene
            if (
                ((actorModes[(*it).first] & 1) == DISPLAY_MODE::FULL_MESH && (currentDisplayMode & 1) == DISPLAY_MODE::FULL_MESH)
                ||
                ((actorModes[(*it).first] & 2) == DISPLAY_MODE::ENTITIES && (currentDisplayMode & 2) == DISPLAY_MODE::ENTITIES)
                ||
                ((actorModes[(*it).first] & 4) == DISPLAY_MODE::LANDMARKS && (currentDisplayMode & 4) == DISPLAY_MODE::LANDMARKS)
                )
            {
                    addActorToScene((*it).second, (*it).first);
                    if ((*it).second->GetProperty()->GetOpacity() < 1)
                        rw->hasTransparentObjects = true;
            }
		}
	}

	void VtkDisplay::Refresh()
	{
        setupScene(); // make sure that the correct actors are loaded
		rw->Render();
	}

    void VtkDisplay::RemoveAllActors()
    {
        actors.clear();
        actorModes.clear();
        rw->GetRenderers()->GetFirstRenderer()->RemoveAllViewProps();
    }

	/// <summary>
	/// Sets what type of data should be visualized.
	/// </summary>
	/// <param name="type">The type. You can use bitwise operations to set more modes at once.</param>
	void VtkDisplay::SetDisplayMode(DISPLAY_MODE type)
	{
		currentDisplayMode = (unsigned int)type;
	}

	void VtkDisplay::RegisterToQmlContextAs(std::string name)
	{
		qmlEngine->rootContext()->setContextProperty(name.c_str(), this);
	}

	//#define AREA_PICKING 1
#ifdef AREA_PICKING
			vtkSmartPointer<InteractorStyle> style;
#else
			vtkSmartPointer<MouseInteractorStylePicking> style;
#endif

	/// <summary>
	/// Creates a new rw if it is not existent yet and creates a new renderer and QTVTKInteractor
	/// </summary>
	void VtkDisplay::initialize()
	{
		if (rw == nullptr)
		{
			// if it is rendered by the qt, the source qml document should have a VtkRenderWindow
			// (which is actually a qt-registered name for QVTKFrameBufferObjectItem) component
			if (frameBuffer)
			{
				rw = frameBuffer->GetRenderWindow();
			}
			else
			{
                pCritical() << "Rendering target for VtkDisplay not found in the QML definition. Check that the QML files (GUI) are valid.";
			}
		}
		if (!isInitialized)
		{
			vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
			rw->AddRenderer(renderer);

#ifdef AREA_PICKING
			style = vtkSmartPointer<InteractorStyle>::New();
			// now set the default style
#else
			style = vtkSmartPointer<MouseInteractorStylePicking>::New(); // picking demo
			style->setPickingType(SELECTION_TARGET::ENTITIES);
#endif
			style->SetDefaultRenderer(renderer);

			// create a default interactor
			vtkSmartPointer<QVTKInteractor> iren = vtkSmartPointer<QVTKInteractor>::New();
			iren->Initialize();

#ifdef AREA_PICKING
			vtkSmartPointer<vtkAreaPicker> areaPicker =
						vtkSmartPointer<vtkAreaPicker>::New();
			iren->SetPicker(areaPicker);
#endif
			iren->SetInteractorStyle(style);
			rw->SetInteractor(iren);

			isInitialized = true;
		}
	}
    
	void VtkDisplay::addActorToScene(vtkActor *actor, std::string name)
	{
		if (actors[name])
			rw->GetRenderers()->GetFirstRenderer()->RemoveActor(actors[name]);
		rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);
		rw->GetRenderers()->GetFirstRenderer()->ResetCamera();
	}

    void VtkDisplay::AddVtkPointSet(vtkPointSet *model, std::string name, DISPLAY_MODE activeIn)
    {
        AddVtkPointSet(model, name, (unsigned int)activeIn);
    }

    void VtkDisplay::AddVtkPointSet(vtkPointSet *model, std::string name, unsigned int activeIn)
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

		// register the actor
		actors[name] = actor;
		// register the mode in which the actor is active
		actorModes[name] = activeIn;
	}

	void VtkDisplay::AddVtkPointSet(vtkPointSet *model, vtkLookupTable *lut, std::string name, DISPLAY_MODE activeIn)
	{
		AddVtkPointSet(model, name, (unsigned int)activeIn);
		actors[name]->GetMapper()->SetScalarRange(0, lut->GetNumberOfTableValues() - 1);
		actors[name]->GetMapper()->SetLookupTable(lut);
		actors[name]->GetMapper()->SetScalarModeToUseCellData();
	}

	void VtkDisplay::SetObjectColor(std::string name, float r, float g, float b, float alpha)
	{
		if (actors.find(name) != actors.end()) // if there is such object
		{
			actors[name]->GetProperty()->SetDiffuseColor(r, g, b);
			actors[name]->GetProperty()->SetOpacity(alpha);
		}
	}

	/// <summary>
	/// Set the width of a line,contour,frames 
	/// Note that the default VTK width is 1.0
	/// </summary>
	/// <param name="name">The name of the actor. If not found in this VtkDisplay, nothing will happen.</param>
	/// <param name="width"> Width in float,expressed in screen units. The default is 1.0
	/// </param>
	void VtkDisplay::SetObjectWidth(std::string name, float width)
	{
		if (actors.find(name) != actors.end()) // if there is such object
		{
			actors[name]->GetProperty()->SetLineWidth(width);
		}
	}


	/// <summary>
	/// Sets everything that is neccessary for a given model for its cells to be rendered according to the SELECTED_PRIMITIVES array.
	/// Note that if the SELECTED_PRIMITIVES array for cells is not present, nothing will happen.
	/// </summary>
	/// <param name="name">The name of the model. If a model with this name is not found in this VtkDisplay, nothing will happen.</param>
	/// <param name="lut">A binary LUT with the color mapping you want to use.
	/// If the model does not have any LUT assigned and you do not provide one, a default one will be created, using the colorOfSelection.
	/// </param>
	void VtkDisplay::ColorElementsBySelection(std::string name, vtkSmartPointer<vtkLookupTable> lut)
	{
        auto actorsIterator = actors.begin();
        bool singleActor = false;
        if (name != "")
        {
            actorsIterator = actors.find(name); // if the name is specified, start from it
            singleActor = true; // mark that the user wants to apply the changes to only one actor
        }
        for (; actorsIterator != actors.end(); actorsIterator++) // for each actor...if name was specified and was wrong, list will point to the end of actors -> loop will immediately terminate
		{
            vtkMapper *actorsMapper = actorsIterator->second->GetMapper(); // list->second == current actor
			if (lut == NULL) // if lut has not been specified...
			{
                if (actorsMapper->GetLookupTable() == NULL) // ...and the model does not have any assigned
                    actorsMapper->SetLookupTable(st->CreateBinaryColorLUT(0.9, 0.9, 0.9, 1, _p_colorOfSelection)); //create a new default one
			}
            else actorsMapper->SetLookupTable(lut); // use the specified one

            actorsMapper->SetScalarVisibility(1);
            actorsMapper->SetScalarModeToUseCellData();
            actorsMapper->GetInput()->GetCellData()->SetActiveScalars(SELECTED_PRIMITIVES);
            
            if (singleActor) // if some actor name was explicitly specified, process only it, i.e. return now
                return;
		}
	}

    void VtkDisplay::ColorElementsByScalarsOff(std::string name)
    {
        auto actorsIterator = actors.begin();
        bool singleActor = false;
        if (name != "")
        {
            actorsIterator = actors.find(name); // if the name is specified, start from it
            singleActor = true; // mark that the user wants to apply the changes to only one actor
        }
        for (; actorsIterator != actors.end(); actorsIterator++) // for each actor...if name was specified and was wrong, list will point to the end of actors -> loop will immediately terminate
        {
            actorsIterator->second->GetMapper()->SetScalarVisibility(0);

            if (singleActor) // if some actor name was explicitly specified, process only it, i.e. return now
                return;
        }
    }

	/// <summary>
	/// Creates a small sphere around each selected point, according to the SELECTED_PRIMITIVES array, and et it for rendering.
	/// Note that if the SELECTED_PRIMITIVES array for cells is not present, nothing will happen.
	/// </summary>
	/// <param name="name">The name of the model. If a model with this name is not found in this VtkDisplay, nothing will happen.</param>
	/// <param name="radius">The size of the sphere for each point.</param>
	void VtkDisplay::HighlightSelectedPoints(std::string name, double radius)
	{
		if (actors.find(name) != actors.end()) // if there is such object
		{
			vtkSignedCharArray *sel_primitives = vtkSignedCharArray::SafeDownCast(actors[name]->GetMapper()->GetInput()->GetPointData()->GetArray(SELECTED_PRIMITIVES));
			if (sel_primitives)
			{
				double currPoint[3];
				vtkSmartPointer<vtkPolyData> spheres = vtkSmartPointer<vtkPolyData>::New();
				spheres->Allocate();
				vtkSmartPointer<vtkSphereSource> sphere = vtkSmartPointer<vtkSphereSource>::New();
				sphere->SetRadius(radius);
				sphere->SetPhiResolution(6);
				sphere->SetThetaResolution(6);
				vtkSmartPointer<vtkAppendPolyData> appender = vtkSmartPointer<vtkAppendPolyData>::New();
				appender->AddInputData(spheres);
				for (int i = 0; i < sel_primitives->GetNumberOfTuples(); i++)
				{
					if (sel_primitives->GetValue(i) == IS_PRIMITIVE_SELECTED)
					{
						actors[name]->GetMapper()->GetInput()->GetPoint(i, currPoint);
						sphere->SetCenter(currPoint);
						sphere->Update();
						vtkSmartPointer<vtkPolyData> temp = vtkSmartPointer<vtkPolyData>::New();
						temp->DeepCopy(sphere->GetOutput());
						appender->AddInputData(temp);
					}
				}
				appender->Update();
				std::stringstream nameOfSpheres;
				nameOfSpheres << name << "_elementHighlights";
				AddVtkPointSet(appender->GetOutput(), nameOfSpheres.str(), actorModes[name]);
				SetObjectColor(nameOfSpheres.str(), _p_colorOfSelection);
			}
			// else it is not set - do nothing
		}
	}


	void VtkDisplay::createActorFromContextHBM()
	{
        pInfo() << START << QStringLiteral("VTK display...");
		// Get the fem model and intilize the VTK Unstructured grid
		FEModel& fem = Context::instance().project().model().fem();
		FEModelVTK* vtkUnstructuredMesh = fem.getFEModelVTK();

		//Create a mapper and actor
		std::string name = "full_model";
		if (Context::instance().objectName().toStdString() != ""){
			name = Context::instance().objectName().toStdString();
		}
		AddVtkPointSet(vtkUnstructuredMesh->getVTKMesh(), name, DISPLAY_MODE::FULL_MESH);
	}


	void VtkDisplay::displayEntity()
	{
        pInfo() << START << QStringLiteral("VTK Entity display...") ;
		// Get the fem model and intilize the VTK Unstructured grid
		HumanBodyModel* m_hbm = &Context::instance().project().model();
		Metadata::EntityCont const& entities = m_hbm->metadata().entities();
		FEModel& fem = Context::instance().project().model().fem();
		FEModelVTK* vtkUnstructuredEntityMesh = fem.getFEModelVTK();
		
		std::string name = "Left_humerus";
		for (Metadata::EntityCont::const_iterator it = entities.begin(); it != entities.end(); ++it) {

			if(it->first == name)
				vtkUnstructuredEntityMesh->addEntityMesh(it->second, fem, true);
			else
				continue;
		}
	
		initialize();

		//Create a mapper and actor
		AddVtkPointSet(vtkUnstructuredEntityMesh->getEntity(name), name, DISPLAY_MODE::ENTITIES);
	}

	void VtkDisplay::createActorsEntitybasedContextHBM()
	{
        pInfo() << START << QStringLiteral("VTK Entity based HBM display...") ;

#if renderByQt
#else
		// Initialize rendering
		initializeNoQT();
#endif

		// Get the fem model and intilize the VTK Unstructured grid
		HumanBodyModel* m_hbm = &Context::instance().project().model();

		FEModel& fem = m_hbm->fem();
		fem.updateVTKRepresentation();
		FEModelVTK* vtkUnstructuredEntityMesh = fem.getFEModelVTK();
		vtkUnstructuredEntityMesh->setMeshAsEntities(m_hbm->metadata().entities(), fem, true);
		auto map = vtkUnstructuredEntityMesh->getVTKEntityMesh();
		// for each entity, create its actor
		for (auto it = map->begin(); it != map->end(); it++)
		{
			AddVtkPointSet(it->second, it->first, DISPLAY_MODE::ENTITIES);
			SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 0.8);
		}

#ifdef AREA_PICKING
		vtkSmartPointer<vtkAppendFilter> appendFilter =
				vtkSmartPointer<vtkAppendFilter>::New();
		for (auto it = map.begin(); it != map.end(); it++)
			{
				appendFilter->AddInputData(it->second);
				break;
			}
		appendFilter->Update();


		vtkSmartPointer<vtkGeometryFilter> geometryFilter =
			vtkSmartPointer<vtkGeometryFilter>::New();

		geometryFilter->SetInputData(appendFilter->GetOutput());
		geometryFilter->Update();
		vtkPolyData* polydata = geometryFilter->GetOutput();
		style->SetPoints(polydata);
#endif
	}

	void VtkDisplay::createActorsLandmarksContextHBM()
	{
        pInfo() << START << QStringLiteral("VTK Entity based HBM display...");
	#if renderByQt
	#else

		// Initialize rendering
		initializeNoQT();
	#endif
	
		HumanBodyModel* m_hbm = &Context::instance().project().model();
		FEModel& fem = m_hbm->fem();
		fem.updateVTKRepresentation();
		FEModelVTK* vtkUnstructuredLandmarkMesh = fem.getFEModelVTK();
		vtkUnstructuredLandmarkMesh->setMeshAsLandmarks(m_hbm->metadata().landmarks(), fem, true);
		auto map = vtkUnstructuredLandmarkMesh->getVTKLandmarkMesh();
		// for each entity, create its actor
		for (auto it = map->begin(); it != map->end(); it++)
		{
			AddVtkPointSet(it->second, it->first, DISPLAY_MODE::LANDMARKS);
			SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0));
			actors[it->first]->GetProperty()->SetPointSize(_p_LandmarkPointSize);
		}
	}

	vtkSmartPointer<vtkRenderWindow> VtkDisplay::GetRenderWindow(){
		return rw;
	}

	boost::container::map<std::string, vtkSmartPointer<vtkActor>> VtkDisplay::GetSceneActors(){
		return actors;
	}

#pragma endregion

}

