#include "VtkMouseInteract.h"
#include "VtkDisplay.h"
#include <boost/container/list.hpp>
#include <vtkPolyDataMapper2D.h>
#include <vtkProperty2D.h>

using namespace piper::hbm;

namespace piper {
#pragma region Interactors

	vtkMousePickStylePIPER::vtkMousePickStylePIPER()
	{
        parent = NULL;
		LastPickedActor = NULL;
		LastPickedProperty = vtkProperty::New();

		// bind actions to the default buttons - TODO - load from a configuration file?
		actionBinding["RMB"] = "rotate";
		actionBinding["MMB"] = "pan";
		actionBinding["LMB"] = "pick";
        actionBinding["MW"] = "zoom"; // mouse wheel
        actionBinding["LMBD"] = "none"; // left mouse double click
        actionBinding["MMBD"] = "none"; // middle mouse double click
        actionBinding["RMBD"] = "none"; // right mouse double click
	}

	vtkMousePickStylePIPER::~vtkMousePickStylePIPER()
	{
		LastPickedProperty->Delete();
	}

	void vtkMousePickStylePIPER::OnLeftButtonDown()
	{
        performBoundAction("LMB", true);
	}

	void vtkMousePickStylePIPER::OnLeftButtonUp()
	{
		performBoundAction("LMB", false);
	}

	void vtkMousePickStylePIPER::OnRightButtonDown()
	{
		performBoundAction("RMB", true);
	}

	void vtkMousePickStylePIPER::OnRightButtonUp()
	{
		performBoundAction("RMB", false);
	}

	void vtkMousePickStylePIPER::OnMiddleButtonDown()
	{
		performBoundAction("MMB", true);
	}

	void vtkMousePickStylePIPER::OnMiddleButtonUp()
	{
		performBoundAction("MMB", false);
	}

    void vtkMousePickStylePIPER::OnMouseWheelForward()
    {
        performBoundAction("MW", false); // buttonUp false == wheel forward
    }

    void vtkMousePickStylePIPER::OnMouseWheelBackward()
    {
        performBoundAction("MW", true);// buttonUp true == wheel backward
    }


    void vtkMousePickStylePIPER::OnMouseMove()
    {
        Superclass::OnMouseMove();
        // if the rubberbandpickign is active, update the picks
        if (RBP_active)
            updateRubberBandPick(GetInteractor()->GetEventPosition());
    }


    void vtkMousePickStylePIPER::SetIsDoubleClick()
    {
        doubleClick = true;
    }

	/// <summary>
	/// Performs the action bound to the button with the specified name.
	/// </summary>
	/// <param name="buttonName">Name of the button - "LMB" for left mouse button, "RMB" for right, "MMB" for middle.</param>
	/// <param name="buttonDown">If set to <c>true</c>, it will call the action bound for pressing down the button. If set to <c>false</c>,
	/// the action for button up (release) will be called.</param>
    void vtkMousePickStylePIPER::performBoundAction(std::string buttonName, bool buttonDown)
	{
        if (doubleClick) // if it is a doubleclick, append D -> different actions can be mapped to LMBD then to LMB etc.
            buttonName.append("D");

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
            if (buttonDown)
            {
                if (useRBP) InitRubberBandPicking(GetInteractor()->GetEventPosition());
                else Picking();
            }
            else if (useRBP) // on mouse button up and when using RBP, end RBP
                EndRubberBandPicking();
		}
        else if (actionBinding[buttonName] == "zoom")
        {
            if (buttonDown) ZoomOut();
            else ZoomIn();
        }

        // reset doubleClick
        doubleClick = false;
	}

    PICK_APPENDING_STYLE vtkMousePickStylePIPER::getPickAppendingStyle()
    {
        // choose the appropriate appending style based on what keys are held
        if (this->GetInteractor()->GetShiftKey())
            return PICK_APPENDING_STYLE::APPEND_ALL;
        else if (this->GetInteractor()->GetControlKey())
            return PICK_APPENDING_STYLE::DESELECT_ACTOR;
        else if (this->GetInteractor()->GetAltKey())
            return PICK_APPENDING_STYLE::DESELECT_ALL;
        return PICK_APPENDING_STYLE::APPEND_ACTOR;
    }

	/// <summary>
	/// Starts the picking routine.
	/// </summary>
	void vtkMousePickStylePIPER::Picking()
	{
        if (parent) // if no VtkDisplay is associated, there is no point in picking
        {
            switch (targetType)
            {
            case SELECTION_TARGET::NODES:
                PickPoint();
                break;

            case SELECTION_TARGET::FACES:
                pInfo() << WARNING << "Selection of individual faces not implemented yet. Selecting whole elements.";
                PickElement();
                break;

            case SELECTION_TARGET::ELEMENTS:
                PickElement();
                break;

            case SELECTION_TARGET::ENTITIES:
                PickEntity();
                break;

            case SELECTION_TARGET::FREE_POINTS:
                CreatePointWC();
                break;
            case SELECTION_TARGET::NONE:
            default:
                break;
            }
        }
	}

	void vtkMousePickStylePIPER::InitPanning()
    {
        this->parent->SetIsCameraInMotion(true);
		// panning is bound to the middle mouse button down in the parent class - call it
		vtkInteractorStyleTrackballCamera::OnMiddleButtonDown();
	}

	void vtkMousePickStylePIPER::EndPanning()
    {
        this->parent->SetIsCameraInMotion(false);
		// panning is bound to the middle mouse button down in the parent class - call it
		vtkInteractorStyleTrackballCamera::OnMiddleButtonUp();
	}

	void vtkMousePickStylePIPER::InitRotation()
	{
        this->parent->SetIsCameraInMotion(true);
		// rotation is bound to the left mouse button down in the parent class - call it
		vtkInteractorStyleTrackballCamera::OnLeftButtonDown();
	}

	void vtkMousePickStylePIPER::EndRotation()
    {
        this->parent->SetIsCameraInMotion(false);
		// rotation is bound to the left mouse button up in the parent class - call it
        vtkInteractorStyleTrackballCamera::OnLeftButtonUp(); 
	}

    void vtkMousePickStylePIPER::ZoomIn()
    {
        this->parent->SetIsCameraInMotion(false);
        // zooming is bound to the wheel of the mouse in the parent class - call it
        vtkInteractorStyleTrackballCamera::OnMouseWheelForward();
    }

    void vtkMousePickStylePIPER::ZoomOut()
    {
        this->parent->SetIsCameraInMotion(false);
        // zooming is bound to the wheel of the mouse in the parent class - call it
        vtkInteractorStyleTrackballCamera::OnMouseWheelBackward();
    }

    void vtkMousePickStylePIPER::InitRubberBandPicking(int startPosition[2])
    {
        RBP_startPosition[0] = startPosition[0];
        RBP_startPosition[1] = startPosition[1];
        RBP_currPosition[0] = RBP_startPosition[0];
        RBP_currPosition[1] = RBP_startPosition[1];
        if (!GetInteractor()->GetShiftKey()) // if shift is not held, deselect everything
            parent->DeselectAllCells();
        RBP_active = true;
        parent->GetRenderWindow()->Render();
    }

    void vtkMousePickStylePIPER::updateRubberBandPick(int pickPos[2])
    {
        boost::container::list<std::tuple<int, int>> newlySelectedPixels;
        boost::container::list<std::tuple<int, int>> newlyDeselectedPixels;
        for (int axis = 0, otherAxis = 1; axis < 1; axis++, otherAxis--)
        {
            int direction = RBP_currPosition[axis] - RBP_startPosition[axis]; // if the rectangle spans in the positive direction of the axis
            // if the new direction is different from the current one, all that is currently selected will surely get deselected, so reset the selection and start anew
            if ((((pickPos[axis] - RBP_startPosition[axis] < 0) && direction > 0) || ((pickPos[axis] - RBP_startPosition[axis] > 0) && direction < 0)))
            {
                parent->RemoveCellPixelHitArrays();
                InitRubberBandPicking(RBP_startPosition);
                updateRubberBandPick(pickPos);
                return;
            }

            // check which columns were added
            int change = pickPos[axis] - RBP_currPosition[axis];
            if (change != 0 && // if there is some change
                // this second condition is a bit of a hack...if they are equal, only one line of pixels would be selected - but that same line would be selected again when processing Y-axis 
                // and the same pixel would contribute twice during a single querry, but later when it is deselected, it is deselected only once, leaving the cell with
                // one extra hit count. Proper way would be to mark which pixels were selected by X axis so that they are not selected again by Y axis, but they select
                // the same line only in this border case - when start and current position are the same. so this way works and is the most efficient
                RBP_currPosition[otherAxis] != RBP_startPosition[otherAxis]) 
            {
                int currOtherAxisMax = RBP_currPosition[otherAxis] > RBP_startPosition[otherAxis] ? RBP_currPosition[otherAxis] : RBP_startPosition[otherAxis];
                int currOtherAxisMin = RBP_currPosition[otherAxis] < RBP_startPosition[otherAxis] ? RBP_currPosition[otherAxis] : RBP_startPosition[otherAxis];
                if (change > 0) // if the change is positive, it means additional columns are added in the positive direction
                {
                    // if we are adding to selection, we can ignore the current border and just add what is behind it
                    // but if we are deselecting, we have to also de-select the pixel line on the current border
                    int offsetCurrent = direction > 0 ? 1 : 0;
                    int offsetPicked = direction < 0 ? 0 : 1;
                    for (int i = RBP_currPosition[axis] + offsetCurrent; i < pickPos[axis] + offsetPicked; i++) // for each added column
                    {
                        for (int j = currOtherAxisMin; j <= currOtherAxisMax; j++) // for each row
                        {
                            if (direction > 0) // direction of the rectangle is positive, change is also positive -> we are adding
                                newlySelectedPixels.push_back(std::tuple<int, int>(i, j));
                            else // if the direction is negative, we are actually deselecting by appending columns in the positive direction
                                newlyDeselectedPixels.push_back(std::tuple<int, int>(i, j));
                        }
                    }
                }
                else if (change < 0) // if it is negative, it means columns are added in the negative direction
                {
                    // if we are adding to selection, we can ignore the current border and just add what is behind it
                    // but if we are deselecting, we have to also de-select the pixel line on the current border
                    int offsetCurrent = direction > 0 ? 0 : 1;
                    int offsetPicked = direction > 0 ? 0 : 1;
                    for (int i = RBP_currPosition[axis] - offsetCurrent; i > pickPos[axis] - offsetPicked; i--) // for each added column
                    {
                        for (int j = currOtherAxisMin; j <= currOtherAxisMax; j++) // for each row
                        {
                            if (direction > 0) // direction of the rectangle is positive, change is negative -> we are removing
                                newlyDeselectedPixels.push_back(std::tuple<int, int>(i, j));
                            else
                                newlySelectedPixels.push_back(std::tuple<int, int>(i, j));
                        }
                    }
                }
            }

            RBP_currPosition[axis] = pickPos[axis]; // update the current X position
            // now run SelectCells for each selected pixels, then for all deselected
            int pixel[2];
            for (auto it = newlySelectedPixels.begin(); it != newlySelectedPixels.end(); it++)
            {
                pixel[axis] = std::get<0>(*it); // the pixel coordinate order is switched for the two axes - switch it here
                pixel[otherAxis] = std::get<1>(*it);
                parent->SelectCellPixel(pixel, true);
            }

            for (auto it = newlyDeselectedPixels.begin(); it != newlyDeselectedPixels.end(); it++)
            {
                pixel[axis] = std::get<0>(*it);
                pixel[otherAxis] = std::get<1>(*it);
                parent->SelectCellPixel(pixel, false);
            }

            newlyDeselectedPixels.clear();
            newlySelectedPixels.clear();
        }
        
        int directionY = RBP_currPosition[1] - RBP_startPosition[1]; // if the rectangle spans in the positive direction of the Y-axis
        // if the new direction is different from the current one, all that is currently selected will surely get deselected, so reset the selection and start anew
        if ((((pickPos[1] - RBP_startPosition[1] < 0) && directionY > 0) || ((pickPos[1] - RBP_startPosition[1] > 0) && directionY < 0)))
        {
            parent->RemoveCellPixelHitArrays();
            InitRubberBandPicking(RBP_startPosition);
            updateRubberBandPick(pickPos);
            return;
        }
        int rowChange = pickPos[1] - RBP_currPosition[1];
        if (rowChange != 0) // if there is some change
        {
            int currXMax = RBP_currPosition[0] > RBP_startPosition[0] ? RBP_currPosition[0] : RBP_startPosition[0];
            int currXMin = RBP_currPosition[0] < RBP_startPosition[0] ? RBP_currPosition[0] : RBP_startPosition[0];
            if (rowChange > 0) // if the change is positive, it means additional row are added in the positive direction
            {
                // if we are adding to selection, we can ignore the current border and just add what is behind it
                // but if we are deselecting, we have to also de-select the pixel line on the current border
                int offsetCurrent = directionY > 0 ? 1 : 0;
                int offsetPicked = directionY < 0 ? 0 : 1;
                for (int i = RBP_currPosition[1] + offsetCurrent; i < pickPos[1] + offsetPicked; i++) // for each added row
                {
                    for (int j = currXMin; j <= currXMax; j++) // for each column
                    {
                        if (directionY >= 0) // direction of the rectangle is positive, change is also positive -> we are adding
                            newlySelectedPixels.push_back(std::tuple<int, int>(j, i));
                        else // if the direction is negative, we are actually deselecting by appending columns in the positive direction
                            newlyDeselectedPixels.push_back(std::tuple<int, int>(j, i));
                    }
                }
            }
            else if (rowChange < 0) // if it is negative, it means columns are added in the negative direction
            {
                // if we are adding to selection, we can ignore the current border and just add what is behind it
                // but if we are deselecting, we have to also de-select the pixel line on the current border
                int offsetCurrent = directionY > 0 ? 0 : 1;
                int offsetPicked = directionY > 0 ? 0 : 1;
                for (int i = RBP_currPosition[1] - offsetCurrent; i > pickPos[1] - offsetPicked; i--) // for each added column
                {
                    for (int j = currXMin; j <= currXMax; j++) // for each row
                    {
                        if (directionY > 0) // direction of the rectangle is positive, change is negative -> we are removing
                            newlyDeselectedPixels.push_back(std::tuple<int, int>(j, i));
                        else
                            newlySelectedPixels.push_back(std::tuple<int, int>(j, i));
                    }
                }
            }
        }int pixel[2];
        RBP_currPosition[1] = pickPos[1]; // update the current Y position
        // run the selection with the stuff updated by Y axis
        for (auto it = newlySelectedPixels.begin(); it != newlySelectedPixels.end(); it++)
        {
            pixel[0] = std::get<0>(*it);
            pixel[1] = std::get<1>(*it);
            parent->SelectCellPixel(pixel, true);
        }

        for (auto it = newlyDeselectedPixels.begin(); it != newlyDeselectedPixels.end(); it++)
        {
            pixel[0] = std::get<0>(*it);
            pixel[1] = std::get<1>(*it);
            parent->SelectCellPixel(pixel, false);
        }
        
    }

    void vtkMousePickStylePIPER::EndRubberBandPicking()
    {
        RBP_active = false;
        parent->RemoveCellPixelHitArrays();
    }

	void vtkMousePickStylePIPER::PickEntity()
	{
		int* clickPos = this->GetInteractor()->GetEventPosition();

		// Pick from this location.
		vtkSmartPointer<vtkCellPicker>  picker = vtkSmartPointer<vtkCellPicker>::New();

        if (1 == picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer()))
        {
            parent->SelectActor(VtkDisplayActor::SafeDownCast(picker->GetActor()), getPickAppendingStyle());
        }
        else // deselect all on clicking outside
            parent->DeselectActor();

    }

    void vtkMousePickStylePIPER::PickElement()
    {
            this->parent->SelectCell(this->GetInteractor()->GetEventPosition(), getPickAppendingStyle());
        /* OLD CODE using vtkCellPicker instead of vtkHardwareSelector + highlighting of primitives by drawing additional polygons instead of using scalar arrays
        vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();
        // Pick from this location.
        picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer());
        //std::cout << "Cell ID: " << picker->GetCellId() << " | Point ID:" << picker->GetPointId() << " | Cell Type: " << picker->GetDataSet()->GetCell(picker->GetCellId())->GetCellType() << "\n";

        if (picker->GetCellId() != -1){

        //Clear selections if Shift key is not held down
        if (!this->Interactor->GetShiftKey())
        {
        if (selectedActors->GetNumberOfItems() >= 1){
        // Clear selections
        for (vtkIdType i = selectedActors->GetNumberOfItems() - 1; i >= 0; i--)
        {
        vtkSmartPointer<vtkActor> actor = selectedActors->GetLastActor();
        this->GetDefaultRenderer()->RemoveActor(actor);
        selectedActors->RemoveItem(i);
        }
        selectedElements.clear();
        }
        vtkSmartPointer<vtkPoints> pts = picker->GetDataSet()->GetCell(picker->GetCellId())->GetPoints();
        draw.polygon(this->GetDefaultRenderer()->GetRenderWindow(), pts);
        }
        else{
        vtkSmartPointer<vtkPoints> pts = picker->GetDataSet()->GetCell(picker->GetCellId())->GetPoints();
        selectedElements.push_back(picker);
        vtkSmartPointer<vtkActor> actor;
        actor = draw.polygon(this->GetDefaultRenderer()->GetRenderWindow(), pts);
        selectedActors->AddItem(actor);
        element ele;
        for (int i = 0; i < pts->GetNumberOfPoints(); i++){
        double x[3];
        pts->GetPoint(i, x);
        point pt;
        pt.cords[0] = x[0];
        pt.cords[1] = x[1];
        pt.cords[2] = x[2];
        ele.Points.push_back(pt);
        }
        activeElements.push_back(ele);

        int i = 0;
        for (auto it = activeElements.begin(); it != activeElements.end(); ++it){
        std::vector <point> Points = activeElements.at(i).Points;
        int j = 0;
        vtkSmartPointer<vtkPoints> pts = vtkSmartPointer<vtkPoints>::New();;
        for (auto itt = Points.begin(); itt != Points.end(); ++itt){
        pts->InsertNextPoint(Points.at(j).cords);
        j++;
        }
        vtkSmartPointer<vtkActor> actor;
        actor = draw.polygon(this->GetDefaultRenderer()->GetRenderWindow(), pts);
        i++;
        }
        this->GetDefaultRenderer()->GetRenderWindow()->Render();
        }
        }*/
    }

    void vtkMousePickStylePIPER::PickPoint()
    {
        this->parent->SelectPoint(this->GetInteractor()->GetEventPosition(), getPickAppendingStyle());
    }


	void vtkMousePickStylePIPER::CreatePointWC()
	{
		//Clear selections if Shift key is not held down
		if (!this->Interactor->GetShiftKey())
		{
			if (selectedActors->GetNumberOfItems() >= 1){
				// Clear selections			
				for (vtkIdType i = selectedActors->GetNumberOfItems() - 1; i >= 0; i--)
				{
					vtkSmartPointer<vtkActor> actor = selectedActors->GetLastActor();
					this->GetDefaultRenderer()->RemoveActor(actor);
					selectedActors->RemoveItem(i);
				}
				selectedElements.clear();
				selectedPoints.clear();
			}
		}

		int* clickPos = this->GetInteractor()->GetEventPosition();

		vtkSmartPointer<vtkCellPicker> picker = vtkSmartPointer<vtkCellPicker>::New();

		// Pick from this location.
		picker->Pick(clickPos[0], clickPos[1], 0, this->GetDefaultRenderer());
		double* worldPosition = picker->GetPickPosition();

		//Create a sphere
        vtkSmartPointer<VtkDisplayActor> actor = vtkSmartPointer<VtkDisplayActor>::New();
		actor = draw.point(worldPosition[0], worldPosition[1], worldPosition[2]);
		actor->GetProperty()->SetColor(0, 1.0, 1.0);
        std::stringstream pointname;
        pointname << "point_" << worldPosition[0] << "_" << worldPosition[1] << "_" << worldPosition[2]; // if that is not a unique name, I dont know what is...
        this->parent->AddActor(actor, pointname.str(), DISPLAY_MODE::POINTS, false); // add the point actor properly to the display
        this->parent->Refresh();
		//Add to selected Actors
		selectedElements.push_back(picker);
		selectedActors->AddItem(actor);	
		selectedPoints.push_back(actor);
	}

    void vtkMousePickStylePIPER::SetParentDisplay(VtkDisplay *parent)
    {
        this->parent = parent;
    }


	void vtkMousePickStylePIPER::SetPickingType(SELECTION_TARGET target, bool activateRubberBand)
	{
		targetType = target;
        this->useRBP = activateRubberBand;
        if (this->parent)
            this->parent->SelectionTargetChanged(target);
	}


	void vtkMousePickStylePIPER::setStyleData(vtkPolyData* vtkStyleData)
	{
		Data = vtkStyleData;
	}

	std::vector<vtkSmartPointer<vtkCellPicker>> vtkMousePickStylePIPER::getSelectedElements(){
		return selectedElements;
	}

	std::vector<vtkSmartPointer<vtkActor>> vtkMousePickStylePIPER::getSelectedActors(){
		return selectedPoints;
	}

	vtkStandardNewMacro(vtkMousePickStylePIPER);

	// Define interaction style

	vtkRubberBandPickStylePIPER::vtkRubberBandPickStylePIPER()
	{
		this->SelectedMapper = vtkSmartPointer<vtkDataSetMapper>::New();
		this->SelectedActor = vtkSmartPointer<vtkActor>::New();
		this->SelectedActor->SetMapper(SelectedMapper);
	}

	void vtkRubberBandPickStylePIPER::OnLeftButtonUp()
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

	void vtkRubberBandPickStylePIPER::SetPoints(vtkSmartPointer<vtkPolyData> points) {
		this->Points = points;
	}
	vtkStandardNewMacro(vtkRubberBandPickStylePIPER);

#pragma endregion 

}