#include "interactors.h"

using namespace piper::hbm;

namespace piper {
#pragma region Interactors

	MousePicking::MousePicking()
	{
		LastPickedActor = NULL;
		LastPickedProperty = vtkProperty::New();

		// bind actions to the default buttons - TODO - load from a configuration file?
		actionBinding["RMB"] = "rotate";
		actionBinding["MMB"] = "pan";
		actionBinding["LMB"] = "pick";
	}

	MousePicking::~MousePicking()
	{
		LastPickedProperty->Delete();
	}

	void MousePicking::OnLeftButtonDown()
	{
		this->NumberOfClicks++;
		int pickPosition[2];
		this->GetInteractor()->GetEventPosition(pickPosition);

		int xdist = pickPosition[0] - this->PreviousPosition[0];
		int ydist = pickPosition[1] - this->PreviousPosition[1];

		this->PreviousPosition[0] = pickPosition[0];
		this->PreviousPosition[1] = pickPosition[1];

		int moveDistance = (int)sqrt((double)(xdist*xdist + ydist*ydist));

		// Reset numClicks - If mouse moved further than resetPixelDistance
		if (moveDistance > this->ResetPixelDistance)
		{
			this->NumberOfClicks = 1;
		}

		//Double Click
		if (this->NumberOfClicks == 2)
		{
			if (this->Interactor->GetControlKey()){ //Double Click + Control Key
				int* clickPos = this->GetInteractor()->GetEventPosition();

				// Pick from this location.
				vtkSmartPointer<vtkCellPicker>  picker = vtkSmartPointer<vtkCellPicker>::New();

				if (1 == picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer())) {
					// Picking an Actor -- This is used for highlighting a particular Entity
					if (this->LastPickedActor) {
						this->LastPickedActor->GetProperty()->DeepCopy(this->LastPickedProperty);
					}
					this->LastPickedActor = picker->GetActor();

					if (this->LastPickedActor) {
						this->LastPickedProperty->DeepCopy(this->LastPickedActor->GetProperty());
						// Highlight the picked actor by changing its properties
						selectedActor = this->LastPickedActor;
						this->LastPickedActor->GetProperty()->SetColor(0.0, 0.0, 1.0);
						this->LastPickedActor->GetProperty()->SetDiffuse(1.0);
						this->LastPickedActor->GetProperty()->SetSpecular(0.0);
					}
				}
				else
				{
					// de-select on miss
					if (this->LastPickedActor)
						this->LastPickedActor->GetProperty()->DeepCopy(this->LastPickedProperty);
				}
			}
			else{
				performBoundAction("LMB", true);
			}

			this->NumberOfClicks = 0;
		}
	}

	void MousePicking::OnLeftButtonUp()
	{
		performBoundAction("LMB", false);
	}

	void MousePicking::OnRightButtonDown()
	{
		performBoundAction("RMB", true);
	}

	void MousePicking::OnRightButtonUp()
	{
		performBoundAction("RMB", false);
	}

	void MousePicking::OnMiddleButtonDown()
	{
		performBoundAction("MMB", true);
	}

	void MousePicking::OnMiddleButtonUp()
	{
		performBoundAction("MMB", false);
	}

	/// <summary>
	/// Performs the action bound to the button with the specified name.
	/// </summary>
	/// <param name="buttonName">Name of the button - "LMB" for left mouse button, "RMB" for right, "MMB" for middle.</param>
	/// <param name="buttonDown">If set to <c>true</c>, it will call the action bound for pressing down the button. If set to <c>false</c>,
	/// the action for button up (release) will be called.</param>
	void MousePicking::performBoundAction(std::string buttonName, bool buttonDown)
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
	void MousePicking::Picking()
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

	void MousePicking::InitPanning()
	{
		// panning is bound to the middle mouse button down in the parrent class - call it
		vtkInteractorStyleTrackballCamera::OnMiddleButtonDown();
	}

	void MousePicking::EndPanning()
	{
		// panning is bound to the middle mouse button down in the parrent class - call it
		vtkInteractorStyleTrackballCamera::OnMiddleButtonUp();
	}

	void MousePicking::InitRotation()
	{
		// rotation is bound to the left mouse button down in the parrent class - call it
		vtkInteractorStyleTrackballCamera::OnLeftButtonDown();
	}

	void MousePicking::EndRotation()
	{
		// rotation is bound to the left mouse button up in the parrent class - call it
		vtkInteractorStyleTrackballCamera::OnLeftButtonUp();
	}

	void MousePicking::PickEntity()
	{
		int* clickPos = this->GetInteractor()->GetEventPosition();

		// Pick from this location.
		vtkSmartPointer<vtkCellPicker>  picker = vtkSmartPointer<vtkCellPicker>::New();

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
				this->LastPickedActor->GetProperty()->DeepCopy(this->LastPickedProperty);
		}
	}


	void MousePicking::PickPointWC()
	{
		//Clear selections if Shift key is not held down
		if (!this->Interactor->GetShiftKey())
		{
			if (selectedPoints->GetNumberOfItems() >= 1){
				// Clear selections			
				for (vtkIdType i = selectedPoints->GetNumberOfItems() - 1; i >= 0; i--)
				{
					vtkSmartPointer<vtkActor> actor = selectedPoints->GetLastActor();
					this->GetDefaultRenderer()->RemoveActor(actor);
					selectedPoints->RemoveItem(i);
				}
				selectedElements.clear();
			}
		}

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
		vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
		actor = draw.point(this->GetDefaultRenderer()->GetRenderWindow(), worldPosition[0], worldPosition[1], worldPosition[2]);
		actor->GetProperty()->SetColor(0, 1.0, 1.0);

		//Add to selected Actors
		selectedElements.push_back(picker);
		selectedPoints->AddItem(actor);		
	}

	void MousePicking::PickElement()
	{
		// Get the location of the click (in window coordinates)
		int* clickPos = this->GetInteractor()->GetEventPosition();

		vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();

		// Pick from this location.
		picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer());
		//std::cout << "Cell ID: " << picker->GetCellId() << " | Point ID:" << picker->GetPointId() << " | Cell Type: " << picker->GetDataSet()->GetCell(picker->GetCellId())->GetCellType() << "\n";

		if (picker->GetCellId() != -1){
			vtkSmartPointer<vtkPoints> pts = picker->GetDataSet()->GetCell(picker->GetCellId())->GetPoints();

			vtkSmartPointer<vtkActor> polygonActor = vtkSmartPointer<vtkActor>::New();
			int nbPoints = pts->GetNumberOfPoints();
			for (int i = 0; i < nbPoints; i++){
				//Multi-select on holding down Shift key
				if (this->Interactor->GetShiftKey())
				{
					//Create a sphere
					double p[3];
					pts->GetPoint(i, p);
					vtkSmartPointer<vtkActor> actor = draw.point(this->GetDefaultRenderer()->GetRenderWindow(), p[0], p[1], p[2]);
					actor->GetProperty()->SetPointSize(2.0);
					actor->GetProperty()->SetColor(1.0,0,0);
					selectedPoints->AddItem(actor);
				}
				else{
					// Clear Multiple selections					
					for (vtkIdType i = selectedPoints->GetNumberOfItems() - 1; i >= 0; i--)
					{
						vtkSmartPointer<vtkActor> actor = selectedPoints->GetLastActor();
						this->GetDefaultRenderer()->RemoveActor(actor);
						selectedPoints->RemoveItem(i);
					}
				}
			}

			polygonActor = draw.polygon(this->GetDefaultRenderer()->GetRenderWindow(), pts);

			//Multi-select on holding down Shift key
			if (this->Interactor->GetShiftKey())
			{
				//Add to Multiple selected Actors
				selectedElements.push_back(picker);
			}
			else{
				// Clear Multiple selections					
				selectedElements.clear();
			}
		}		
	}


	void MousePicking::setPickingType(SELECTION_TARGET target)
	{
		targetType = target;
	}


	void MousePicking::setStyleData(vtkPolyData* vtkStyleData)
	{
		std::cout << "Inside " << __FUNCTION__ << std::endl;
		Data = vtkStyleData;
	}

	std::vector<vtkSmartPointer<vtkCellPicker>> MousePicking::getSelectedElements(){
		return selectedElements;
	}

	vtkStandardNewMacro(MousePicking);

	// Define interaction style

	InteractStyle::InteractStyle()
	{
		this->SelectedMapper = vtkSmartPointer<vtkDataSetMapper>::New();
		this->SelectedActor = vtkSmartPointer<vtkActor>::New();
		this->SelectedActor->SetMapper(SelectedMapper);
	}

	void InteractStyle::OnLeftButtonUp()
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

	void InteractStyle::SetPoints(vtkSmartPointer<vtkPolyData> points) {
		std::cout << "Inside " << __FUNCTION__ << std::endl;
		this->Points = points;
	}
	vtkStandardNewMacro(InteractStyle);

#pragma endregion 

}