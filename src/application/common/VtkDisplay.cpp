#include "VtkDisplay.h"
#include "hbm/FEModelVTK.h"

#include "message.h"
#include "logging.h"
#include "Context.h"

//#include <QTextStream>

#include <QObject>
#include <QQmlContext>
#include <QtConcurrent>

#include <vtkObjectFactory.h>
#include <vtkRenderer.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkXMLUnstructuredGridReader.h>
#include <vtkDataSetMapper.h>
#include <vtkPolyDataMapper.h>
#include <vtkIdTypeArray.h>
#include <vtkFloatArray.h>
#include <vtkPropPicker.h>
#include <vtkCellPicker.h>
#include <vtkSelectionNode.h>
#include <vtkSelection.h>
#include <vtkExtractSelection.h>
#include <vtkDataSet.h>
#include <vtkColorTransferFunction.h>

#include <vtkSphereSource.h>

#include <vtkMath.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkRendererCollection.h>
#include <vtkLookupTable.h>
#include <vtkCellData.h>
#include <vtkPointData.h>
#include <vtkAppendPolyData.h>

//Area picking
#include <vtkExtractGeometry.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkPlanes.h>
#include <vtkGeometryFilter.h>
#include <vtkAppendFilter.h>

#include <vtkCell.h>

#include <vtkDataSetSurfaceFilter.h>

/*
VtkDisplay requires calling an initialization method. They create a vtkRenderWindow if the rw variable is null, create a default renderer and interactor 
and interconnects them properly with the rw. The isInitialized variable is then set to true - it can be monitored so that the "user" does not need to explicitly 
call the initialize methods (which are therefore not public), instead call it when needed inside the vtkDisplay code.

string-map "actors" serves for storing all actors in the scene, they are identified by a name; it is users responsibility to keep those names unique.

*/

using namespace piper::hbm;


namespace piper {


    QQmlApplicationEngine* VtkDisplay::qmlEngine = nullptr;
    // the ordering is based on the implementation of vtkAxesActor in VTK 7.0.0, in theory this does not work universally
    const std::string VtkDisplay::axisPartsNameSuffix[] = { "_XShaft", "_YShaft", "_ZShaft", "_XTip", "_YTip", "_ZTip" };

	VtkDisplay::VtkDisplay() : frameBuffer(nullptr)
	{
		st = vtkSmartPointer<vtkSelectionTools>::New();
		SetDisplayMode(DISPLAY_MODE::ENTITIES);
        SetPickableDisplayMode(DISPLAY_MODE::ALL);
        // read the array names directly from the vtkDataSetSurfaceClass in case somebody for some reason decides to change it in future releases
        vtkSmartPointer<vtkDataSetSurfaceFilter> temp = vtkSmartPointer<vtkDataSetSurfaceFilter>::New();
        this->OriginalCellIdsArrayName = temp->GetOriginalCellIdsName();
        this->OriginalPointIdsArrayName = temp->GetOriginalPointIdsName();
	}

	VtkDisplay::VtkDisplay(std::string displayNameInQML) : frameBuffer(nullptr)
	{
		st = vtkSmartPointer<vtkSelectionTools>::New();
		SetDisplayMode(DISPLAY_MODE::ENTITIES);
        SetPickableDisplayMode(DISPLAY_MODE::ALL);
		this->RegisterToQmlContextAs(displayNameInQML);
        // read the array names directly from the vtkDataSetSurfaceClass in case somebody for some reason decides to change it in future releases
        vtkSmartPointer<vtkDataSetSurfaceFilter> temp = vtkSmartPointer<vtkDataSetSurfaceFilter>::New();
        this->OriginalCellIdsArrayName = temp->GetOriginalCellIdsName();
        this->OriginalPointIdsArrayName = temp->GetOriginalPointIdsName();
	}

	VtkDisplay::~VtkDisplay()
	{
	}

	void VtkDisplay::loadContextData()
	{
		this->createActorFromContextHBM();
		this->createActorsEntitybasedContextHBM();
        this->createActorsLandmarksContextHBM();
		this->createActorsGenericMetadatabasedContextHBM();
	}

    void VtkDisplay::setupScene()
	{
		initialize(); // just in case someone forgets to call initialize themselves
		rw->GetDefaultRenderer()->RemoveAllViewProps(); // remove all actors
        rw->GetPickingRenderer()->RemoveAllViewProps(); // remove all actors

        rw->hasTransparentObjects = false;
		// activate actors based on current display mode
		for (auto it = actors.begin(); it != actors.end(); it++)
		{
			// add it to the scene if it fits at least one of the display modes, otherwise remove it from the scene
            if (((it->second->GetDisplayMode() & currentDisplayMode) != 0))
            {
                rw->GetDefaultRenderer()->AddActor(it->second);
                if (it->second->GetPickable() && (it->second->GetDisplayMode() & pickableMode) != 0) // if it is pickable and at least one of it's modes is set as a pickable mode
                    rw->GetPickingRenderer()->AddActor(it->second);
                if (it->second->GetProperty()->GetOpacity() < 1)
                    rw->hasTransparentObjects = true;
            }
		}
        if (resetCamera)
        {
            rw->GetDefaultRenderer()->ResetCamera();
            resetCamera = false;
        }
	}

	void VtkDisplay::Refresh()
	{
        setupScene(); // make sure that the correct actors are loaded
        rw->scenePickerUpToDate = false;
		rw->Render();
	}

    void VtkDisplay::RemoveActor(std::string const& name)
    {
        if (actors.find(name) != actors.end()) // if there is such object
        {
            rw->GetDefaultRenderer()->RemoveActor(actors[name]);
            rw->GetPickingRenderer()->RemoveActor(actors[name]);
            actors.erase(actors.find(name));
        }
        else if (actors.find(name + axisPartsNameSuffix[0]) != actors.end()) // if there is an axes with this name
        {
            vtkSmartPointer<VtkDisplayActor> axesActor = actors[name + axisPartsNameSuffix[0]];
            // remove all other parts
            for (auto it = axesActor->GetOtherParts()->begin(); it != axesActor->GetOtherParts()->end(); it++)
                RemoveActor(it->Get()->GetName()); // call remove actor with the actual name
            RemoveActor(axesActor->GetName());
        }
    }

    void VtkDisplay::RemoveAllActors()
    {
        actors.clear();
        rw->GetDefaultRenderer()->RemoveAllViewProps();
        rw->GetPickingRenderer()->RemoveAllViewProps();
    }

    void VtkDisplay::SetIsCameraInMotion(bool isInMotion)
    {
        rw->scenePickerUpToDate = isInMotion; // fake-mark the scene picker as up to date in order to block updating it
    }

	/// <summary>
	/// Sets what type of data should be visualized.
	/// </summary>
	/// <param name="type">The type. You can use bitwise operations to set more modes at once.</param>
	void VtkDisplay::SetDisplayMode(DISPLAY_MODE type)
	{
		currentDisplayMode = (unsigned int)type;
	}

    void VtkDisplay::ActivateDisplayMode(unsigned int mode)
    {
        currentDisplayMode = currentDisplayMode | mode;
    }
    /// <summary>
    /// Deactivates the specified display mode. If it is not active, nothing will change.
    /// </summary>
    /// <param name="mode">The mode to deactivate.</param>
    void VtkDisplay::DeactivateDisplayMode(unsigned int mode)
    {
        currentDisplayMode = currentDisplayMode & (0xFFFFFFFF ^ mode); // mask current mode by inverse of the mode that is supposed to be deactivated 
    }


    void VtkDisplay::SetPickableDisplayMode(DISPLAY_MODE type)
    {
        pickableMode = (unsigned int)type;
    }

    void VtkDisplay::ActivatePickableDisplayMode(unsigned int mode)
    {
        pickableMode = pickableMode | mode;
    }

    void VtkDisplay::DeactivatePickableDisplayMode(unsigned int mode)
    {
        pickableMode = pickableMode & (0xFFFFFFFF ^ mode); // mask current mode by inverse of the mode that is supposed to be deactivated 
    }

    void VtkDisplay::SetActorVisible(std::string name, bool visible)
    {
        auto actorIt = actors.find(name);
        if (actorIt != actors.end())
        {
            actorIt->second->SetVisibility(visible);
            // change the visibility also for the highlighters
            if (actorIt->second->GetPointHighlights())
                actorIt->second->GetPointHighlights()->SetVisibility(visible);
            if (actorIt->second->GetSelectedPointHighlights())
                actorIt->second->GetSelectedPointHighlights()->SetVisibility(visible);
        }
    }

    void VtkDisplay::SetFrameVisible(std::string name, bool visible)
    {
        auto actorIt = actors.find(name + axisPartsNameSuffix[0]);
        if (actorIt != actors.end())
        {
            actorIt->second->SetVisibility(visible);
            // do the same for all the other parts of the axes
            for (auto it = actorIt->second->GetOtherParts()->begin(); it != actorIt->second->GetOtherParts()->end(); it++)
                it->Get()->SetVisibility(visible);
        }
    }

    bool VtkDisplay::HasFrame(std::string name)
    {
        return actors.find(name + axisPartsNameSuffix[0]) != actors.end();
    }

    bool VtkDisplay::IsFrameSelected(std::string name)
    {
        auto actorIter = actors.find(name + axisPartsNameSuffix[0]);
        if (actorIter != actors.end())
            return actorIter->second->GetIsSelected();
        return false;
    }

    void VtkDisplay::SelectionTargetChanged(SELECTION_TARGET currentSelectionTarget)
    {
        switch (currentSelectionTarget)
        {
        case SELECTION_TARGET::ELEMENTS:
        case SELECTION_TARGET::FACES:
            selectedActorHighlighting(false);// turn off coloring by entity selection
            rw->scenePicker->SetFieldAssociation(vtkDataObject::FIELD_ASSOCIATION_CELLS);
            rw->blockScenePicker = false;
            // turn on coloring by cell data for each active actor
            HighlightElementsByScalars(); // no parameters == all objects, color by selection, default lookuptable
            break;
        case SELECTION_TARGET::NODES:
            HighlightElementsByScalarsOff(); // we dont want to color the elements
            selectedActorHighlighting(false);
            rw->scenePicker->SetFieldAssociation(vtkDataObject::FIELD_ASSOCIATION_CELLS); // point picking is based on cell picking as well
            rw->blockScenePicker = false;
            break;
        case SELECTION_TARGET::ENTITIES:
            HighlightElementsByScalarsOff();
            rw->blockScenePicker = false;
            rw->scenePicker->SetFieldAssociation(vtkDataObject::FIELD_ASSOCIATION_CELLS);
            selectedActorHighlighting(true);
            break;
        case SELECTION_TARGET::FREE_POINTS:
        case SELECTION_TARGET::LANDMARKS:
            selectedActorHighlighting(false);
            HighlightElementsByScalarsOff();
            rw->scenePicker->SetFieldAssociation(vtkDataObject::FIELD_ASSOCIATION_POINTS); // assumes that all free_points are represented by vtkGlyph3DMapper!
            rw->blockScenePicker = false;
            break;
        case SELECTION_TARGET::CREATE_POINTS:
            selectedActorHighlighting(false);
            HighlightElementsByScalarsOff();
            rw->blockScenePicker = true;
            break;
        case SELECTION_TARGET::NONE:
        default:
            selectedActorHighlighting(false);
            HighlightElementsByScalarsOff();
            rw->blockScenePicker = true; // to save resource, do not do the scenePicker rendering pass if there is no need for it
            break;
        }
        Refresh();
    }

	void VtkDisplay::RegisterToQmlContextAs(std::string name)
	{
		qmlEngine->rootContext()->setContextProperty(name.c_str(), this);
	}

	//#define AREA_PICKING 1
#ifdef AREA_PICKING
			vtkSmartPointer<InteractorStyle> style;
#else
    vtkSmartPointer<vtkMousePickStylePIPER> style;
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
            vtkSmartPointer<vtkRenderer> pickingRenderer = vtkSmartPointer<vtkRenderer>::New();

            rw->SetDefaultRenderer(renderer);
            rw->SetPickingRenderer(pickingRenderer);

            style = vtkSmartPointer<vtkMousePickStylePIPER>::New(); // picking demo
			style->SetPickingType(SELECTION_TARGET::NONE, false); // turn off selection by default
            style->SetParentDisplay(this);
			style->SetDefaultRenderer(renderer);

			// create a default interactor
			vtkSmartPointer<QVTKInteractor> iren = vtkSmartPointer<QVTKInteractor>::New();
			iren->Initialize();

			iren->SetInteractorStyle(style);
			rw->SetInteractor(iren);

			isInitialized = true;
		}
	}
    

    void VtkDisplay::AddVtkPointSet(vtkPointSet *model, std::string name, DISPLAY_MODE activeIn, bool isPickable, bool resetCamera)
    {
        AddVtkPointSet(model, name, (unsigned int)activeIn, resetCamera, isPickable);
    }


    void VtkDisplay::AddVtkPointSet(vtkPointSet *model, std::string name, unsigned int activeIn, bool isPickable, bool resetCamera)
	{
		//Create a mapper and actor
        vtkSmartPointer<VtkDisplayActor> actor = vtkSmartPointer<VtkDisplayActor>::New();
		if (model->GetDataObjectType() == VTK_UNSTRUCTURED_GRID)
		{		
            // extract surface from the unstr grid - this is exactly the same that a vtkDataSetMapper would do anyway
            // except for the setPassThroughCell and PointIds, which we need for picking and there is no public API in vtkDataSetMapper to turn that on
            vtkSmartPointer<vtkDataSetSurfaceFilter> extractor = vtkSmartPointer<vtkDataSetSurfaceFilter>::New();
            extractor->SetPassThroughCellIds(true);
            extractor->SetPassThroughPointIds(true);
            extractor->UseStripsOff();
            extractor->SetInputData(model);
            vtkSmartPointer<vtkPolyDataMapper>mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
            mapper->SetInputConnection(extractor->GetOutputPort());
            actor->SetMapper(mapper);
		}
		else if (model->GetDataObjectType() == VTK_POLY_DATA)
		{
            vtkSmartPointer<vtkPolyDataMapper>mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
			mapper->SetInputData((vtkPolyData *)model);
			actor->SetMapper(mapper);
		}

        actor->SetOriginalDataSet(model);
        AddActor(actor, name, activeIn, resetCamera, isPickable);
	}

    void VtkDisplay::AddGroupOfPoints(vtkDataSet *model, std::string name, std::string maskArrayName, DISPLAY_MODE activeIn, double radius, bool isPickable, bool resetCamera)
    {
        if (rw->GetContextSupportsOpenGL32())
        {
            vtkSmartPointer<vtkGlyph3DMapper> mapper = highlights.AllPoints(model, radius);
            mapper->ScalarVisibilityOff();
            vtkSmartPointer<VtkDisplayActor> actor = vtkSmartPointer<VtkDisplayActor>::New();
            actor->SetMapper(mapper);
            if (maskArrayName != "")
            {
                mapper->MaskingOn();
                mapper->SetMaskArray(maskArrayName.data());
            }
            AddActor(actor, name, activeIn, isPickable, resetCamera);
        }
        else // legacy code - but picking on this will not work (user has been warned during the render window creation)!
        {
            vtkSmartPointer<vtkBitArray> mask = vtkBitArray::SafeDownCast(model->GetPointData()->GetArray(maskArrayName.data()));
            double currPoint[3];
            vtkSmartPointer<vtkPolyData> spheres = vtkSmartPointer<vtkPolyData>::New();
            spheres->Allocate();
            vtkSmartPointer<vtkSphereSource> sphere = vtkSmartPointer<vtkSphereSource>::New();
            sphere->SetRadius(radius);
            sphere->SetPhiResolution(6);
            sphere->SetThetaResolution(6);
            vtkSmartPointer<vtkAppendPolyData> appender = vtkSmartPointer<vtkAppendPolyData>::New();
            appender->AddInputData(spheres);
            for (int i = 0; i < model->GetNumberOfPoints(); i++)
            {
                if (!mask || mask->GetValue(i) == IS_PRIMITIVE_SELECTED) // if it does not have the mask, or does and the primitive is not masked, add it
                {
                    model->GetPoint(i, currPoint);
                    sphere->SetCenter(currPoint);
                    sphere->Update();
                    vtkSmartPointer<vtkPolyData> temp = vtkSmartPointer<vtkPolyData>::New();
                    temp->DeepCopy(sphere->GetOutput());
                    appender->AddInputData(temp);
                }
            }
            appender->Update();

            AddVtkPointSet(appender->GetOutput(), name, activeIn, isPickable, resetCamera);
        }
    }


    void VtkDisplay::AddActor(vtkSmartPointer<VtkDisplayActor> actor, std::string name, unsigned int activeIn, bool isPickable, bool resetCamera)
    {
        actor->SetName(name);
        // register the mode in which the actor is active
        actor->SetDisplayMode(activeIn);
        actor->SetIsSelected(false); // set it as not selected
        actor->GetProperty()->GetDiffuseColor(actor->GetBaseColor()->GetData()); // store the original color
        if (actor->GetOriginalDataSet() == NULL)
            actor->SetOriginalDataSet(vtkPointSet::SafeDownCast(actor->GetMapper()->GetInput()));
        actor->SetPickable(isPickable);
        // register the actor
        actors[name] = actor;

        this->resetCamera = resetCamera;
        if (isPickable) // new item in the scene, re-render scene-picker, but only if it is not a non-pickable item
            rw->scenePickerUpToDate = false;
    }

    void VtkDisplay::AddAxesActor(vtkSmartPointer<vtkAxesActor> actor, std::string name, bool resetCamera)
    {
        // extract the individual actors from the axes actor and transforom them into VtkDisplayActor
        vtkSmartPointer<vtkPropCollection> axesActors = vtkSmartPointer<vtkPropCollection>::New();
        actor->GetActors(axesActors);
        axesActors->InitTraversal();
        
        for (int i = 0; i < 6; i++)
        {
            vtkActor *part = vtkActor::SafeDownCast(axesActors->GetNextProp());
            AddVtkPointSet(vtkPointSet::SafeDownCast(part->GetMapper()->GetInput()), name + axisPartsNameSuffix[i], DISPLAY_MODE::AXES, true, resetCamera);
            // copy the pointer to the property and set the color explicitly to overwrite the default colors
            vtkSmartPointer<VtkDisplayActor> theNewActor = actors[name + axisPartsNameSuffix[i]];
            theNewActor->SetProperty(part->GetProperty());
            SetObjectColor(name + axisPartsNameSuffix[i], part->GetProperty()->GetDiffuseColor()[0],
                part->GetProperty()->GetDiffuseColor()[1], part->GetProperty()->GetDiffuseColor()[2], part->GetProperty()->GetOpacity());
            theNewActor->SetParentAxesActor(actor);
            theNewActor->SetScale(part->GetScale());
            theNewActor->SetPosition(part->GetPosition());
            theNewActor->SetOrientation(part->GetOrientation());
            theNewActor->SetUserTransform(part->GetUserTransform());
        }
        // give each part a reference to all other parts
        for (int i = 0; i < 6; i++)
        {
            for (int j = i + 1; j < 6; j++)
            {
                actors[name + axisPartsNameSuffix[i]]->AddPart(actors[name + axisPartsNameSuffix[j]]);
                actors[name + axisPartsNameSuffix[j]]->AddPart(actors[name + axisPartsNameSuffix[i]]);
            }
        }

        this->resetCamera = resetCamera;
    }


    void VtkDisplay::AddVtkPointSet(vtkPointSet *model, vtkLookupTable *lut, std::string name, DISPLAY_MODE activeIn, bool isPickable, bool resetCamera)
	{
		AddVtkPointSet(model, name, (unsigned int)activeIn, isPickable, resetCamera);
		actors[name]->GetMapper()->SetScalarRange(0, lut->GetNumberOfTableValues() - 1);
		actors[name]->GetMapper()->SetLookupTable(lut);
		actors[name]->GetMapper()->SetScalarModeToUseCellData();
	}

	void VtkDisplay::SetObjectColor(std::string name, float r, float g, float b, float alpha)
	{
		if (actors.find(name) != actors.end()) // if there is such object
		{
			actors[name]->GetProperty()->SetDiffuseColor(r, g, b);
            actors[name]->GetBaseColor()->Set(r, g, b, alpha); // store the original color - for selection purposes
            actors[name]->GetProperty()->SetOpacity(alpha);
            actors[name]->GetBaseColor()->SetAlpha(alpha); // store the opacity
		}
	}

    void VtkDisplay::SetObjectOpacity(std::string name, float alpha)
    {
        if (actors.find(name) != actors.end()) // if there is such object
        {
            actors[name]->GetProperty()->SetOpacity(alpha);
            actors[name]->GetBaseColor()->SetAlpha(alpha); // store the opacity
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

    void VtkDisplay::SelectActor(vtkSmartPointer<VtkDisplayActor> actor, PICK_APPENDING_STYLE append, bool forceSelect)
    {
        if (append == DESELECT_ALL)
        {
            DeselectAllActors();
            return;
        }
        if (actor != 0)
        {
            bool wasSelected = actor->GetIsSelected();
            if (append == APPEND_ACTOR) // if we want to append only one actor, first deselect all other
                DeselectAllActors();
            // if we are selecting and the actor is not selected - if it is, it will be deselected
            if (forceSelect || ((append == APPEND_ACTOR || append == APPEND_ALL) && !wasSelected))
            {
                actor->SetIsSelected(true); // mark the selection
                selectedActorHighlighting(true, actor);
            }
            else // deselecting - restore the original color
            {
                actor->SetIsSelected(false); // mark the deselection
                selectedActorHighlighting(false, actor);
            }
            rw->Render();
        }

    }

    void VtkDisplay::SelectActor(int pickPosition[2], PICK_APPENDING_STYLE append)
    {
        vtkSmartPointer<VtkDisplayActor> pickedActor = VtkDisplayActor::SafeDownCast(rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).Prop);
        if (pickedActor)
            SelectActor(pickedActor, append);
        else if (append != APPEND_ALL)
            DeselectAllActors(); // if the user clicked outside and the mode is not append_all, deselect all actors
    }

    void VtkDisplay::SelectAllActors()
    {
        for (auto it = actors.begin(); it != actors.end(); it++)
        {
            if ((it->second->GetDisplayMode() & currentDisplayMode) != 0)// only process active actors
                SelectActor(it->second, APPEND_ALL, true);
        }
    }

    void VtkDisplay::DeselectAllActors()
    {
        for (auto it = actors.begin(); it != actors.end(); it++)
        {
            if ((it->second->GetDisplayMode() & currentDisplayMode) != 0) // only process active actors
                SelectActor(it->second, DESELECT_ACTOR);
        }
    }

    void VtkDisplay::SelectCellPixel(int pickPosition[2], bool select)
    {
        vtkIdType pickedCellID = rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).AttributeID;
        if (pickedCellID != -1) // is -1 in case of nothing being picked
        {
            // find the actor to which the cell belongs and turn on coloring by selection for it
            vtkSmartPointer<VtkDisplayActor> pickedActor = VtkDisplayActor::SafeDownCast(rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).Prop); // the parent prop
            vtkPointSet *data = vtkPointSet::SafeDownCast(pickedActor->GetMapper()->GetInput()); // get the dataset that was rendered

            // if the dataset has "originalCellIds" array, it means it was mapped through a vtkDataSetSurfaceFilter (which is done for vtkUnstructuredGrids
            // in order to map 3D elements to 2D surfaces) and that means the IDs of the rendered mesh are not the same as the IDs in the orignial mesh -> need to be mapped
            vtkIdTypeArray *originalCellsMap = vtkIdTypeArray::SafeDownCast(data->GetCellData()->GetArray(OriginalCellIdsArrayName.data()));

            if (originalCellsMap != NULL)
            {
                pickedCellID = originalCellsMap->GetValue(pickedCellID);
                // if it is a mapped one, use the original dataset to track the number of selected pixels - this way it will work for selecting multiple cells that have
                // the same parent cell, whereas if it was tracked on the rendered cells, selecting a new cell would deselect other cells that have the same parent...
                data = pickedActor->GetOriginalDataSet();
            }
            
            auto cellPixelHits = st->ObtainCellPixelHitArray(data, false);
            int value = cellPixelHits->GetValue(pickedCellID);
            if (select)
            {
                cellPixelHits->SetValue(pickedCellID, value + 1);
                if (value == 0) // if the original value is zero, the cell is now selected - select it
                    SelectCell(pickPosition, APPEND_ALL); // with area picking, only append all kind of makes sense
            }
            else if (value > 0) // if it is zero, do not decrease it
            {
                cellPixelHits->SetValue(pickedCellID, value - 1);
                if (value == 1) // if it is one, now it will be zero - need to de-select
                    SelectCell(pickPosition, APPEND_ALL); //it must have been selected, calling SelectCell will deselect it
            }
            data->GetCellData()->SetActiveScalars(SELECTED_PRIMITIVES); // updating the cellPixelHits will cause switch of active scalars. then if SelectCell is not called, it will stay as active
        }
    }

    void VtkDisplay::RemoveCellPixelHitArrays()
    {
        auto activeActors = rw->GetDefaultRenderer()->GetActors();
        activeActors->InitTraversal();
        for (int i = 0; i < activeActors->GetNumberOfItems(); i++)
        {
            vtkActor *actor = activeActors->GetNextActor();
            VtkDisplayActor *dispActor = VtkDisplayActor::SafeDownCast(actor);
            if (dispActor)
                dispActor->GetOriginalDataSet()->GetCellData()->RemoveArray(HIT_PIXEL_COUNT); // if it is a "mapped" dataset, the pick array will be here instead of on the mappers input
            actor->GetMapper()->GetInput()->GetCellData()->RemoveArray(HIT_PIXEL_COUNT);
        }
    }

    void VtkDisplay::SelectCell(int pickPosition[2], PICK_APPENDING_STYLE append)
    {
        vtkIdType pickedCellID = rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).AttributeID;
        if (pickedCellID != -1) // is -1 in case of nothing being picked
        {
            // find the actor to which the cell belongs and turn on coloring by selection for it
            vtkSmartPointer<VtkDisplayActor> pickedActor = VtkDisplayActor::SafeDownCast(rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).Prop); // the parent prop
            vtkPointSet *renderedData = vtkPointSet::SafeDownCast(pickedActor->GetMapper()->GetInput()); // get the dataset that was rendered

            // if the dataset has "originalCellIds" array, it means it was mapped through a vtkDataSetSurfaceFilter (which is done for vtkUnstructuredGrids
            // in order to map 3D elements to 2D surfaces) and that means the IDs of the rendered mesh are not the same as the IDs in the orignial mesh -> need to be mapped
            vtkIdTypeArray *originalCellsMap = vtkIdTypeArray::SafeDownCast(renderedData->GetCellData()->GetArray(OriginalCellIdsArrayName.data()));
            
            if (originalCellsMap != NULL)
                pickedCellID = originalCellsMap->GetValue(pickedCellID);

            vtkSmartPointer<vtkBitArray> sel_primitives;
            // if it does not have the selection array yet, we need to make sure we update the mapper after creating it
            if (!pickedActor->GetOriginalDataSet()->GetCellData()->HasArray(SELECTED_PRIMITIVES))
            {
                sel_primitives = st->ObtainSelectionArrayCells(pickedActor->GetOriginalDataSet(), false); // do the reset later if needed so that we have the original value
                // update the mapper - without the update, it somehow happens that the first select does not get registered in the SELECTED_PRIM array of the rendered mesh
                // not sure why and how, it should not be happening...but this fixes it until I figure out what to do
                pickedActor->GetOriginalDataSet()->Modified();
                pickedActor->GetMapper()->Update();
                originalCellsMap = vtkIdTypeArray::SafeDownCast(renderedData->GetCellData()->GetArray(OriginalCellIdsArrayName.data())); // re-read the originalCellsMap
            }
            else // no update needed
                sel_primitives = st->ObtainSelectionArrayCells(pickedActor->GetOriginalDataSet(), false);  // do the reset later if needed

            // if the cell is selected, deselect it, if it isn't, select it
            int value = sel_primitives->GetValue(pickedCellID) == IS_PRIMITIVE_SELECTED ? IS_NOT_PRIMITIVE_SELECTED : IS_PRIMITIVE_SELECTED;
            // reset if needed
            bool reset = pickedActor->HasSelectedCells() && (append == DESELECT_ACTOR || append == DESELECT_ALL);
            if (reset)
                st->ObtainSelectionArrayCells(pickedActor->GetOriginalDataSet(), true);

            sel_primitives->SetValue(pickedCellID, value);

            if (value)
                pickedActor->CellsSelected(1);
            else if (!reset) pickedActor->CellsDeselected(1); // if it was not reset, decrease the counter of selected cells

            // if we need to reset all other actors, do it
            if (append == APPEND_ACTOR || append == DESELECT_ALL)
            {
                for (auto it = actors.begin(); it != actors.end(); it++)
                {
                    if (it->second != pickedActor && it->second->HasSelectedCells())
                        deselectCells(it->second);
                }
            }

            // if the rendered dataset is mapped from some other orignial data, mark the selected cells also in the rendered dataset
            // NOTE that we could simply mark the original data as modified and call update, but this SHOULD be faster, as only the scalar data is updated,
            // instead of re-creating the whole geometry and other things
            if (originalCellsMap != NULL)
            {
                auto sel_primitivesRendered = st->ObtainSelectionArrayCells(renderedData, append == DESELECT_ACTOR || append == DESELECT_ALL);
                // each cell in the original dataset might have broken into several cells in the rendered one (e.g. tetrahedra -> 4 triangles)
                // we need to go through the entire map array and find each such cell
                for (int i = 0; i < originalCellsMap->GetNumberOfTuples(); i++)
                {
                    if (originalCellsMap->GetValue(i) == pickedCellID) // pickedCellID here already contains the ID of the original parent cell
                        sel_primitivesRendered->SetValue(i, value);
                }
                sel_primitivesRendered->Modified();
            }
            
            highlightElementsByScalars(pickedActor, SELECTED_PRIMITIVES);
            rw->Render();
        }
    }

    void VtkDisplay::DeselectAllCells()
    {
        for (auto it = actors.begin(); it != actors.end(); it++)
            deselectCells(it->second);
    }


    void VtkDisplay::deselectCells(vtkSmartPointer<VtkDisplayActor> actor)
    {
        vtkPointSet *data = vtkPointSet::SafeDownCast(actor->GetMapper()->GetInput());

        vtkIdTypeArray *originalCellsMap = vtkIdTypeArray::SafeDownCast(data->GetCellData()->GetArray(OriginalCellIdsArrayName.data()));
        if (originalCellsMap != NULL) // if it is a mapped dataset, reset the original mesh as well
            st->ObtainSelectionArrayCells(actor->GetOriginalDataSet(), true);

        st->ObtainSelectionArrayCells(data, true)->Modified(); // call modified so that mapper knows he has to re-read the scalars during rendering

        actor->AllCellsDeselected();
    }

    void VtkDisplay::SelectMeshNode(int pickPosition[2], PICK_APPENDING_STYLE append)
    {
        vtkIdType pickedCellID = rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).AttributeID;
        if (pickedCellID != -1) // is -1 in case of nothing being picked
        {
            // find the actor to which the cell belongs and turn on coloring by selection for it
            vtkSmartPointer<VtkDisplayActor> pickedActor = VtkDisplayActor::SafeDownCast(rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).Prop); // the parent prop
            vtkPointSet *renderedData = vtkPointSet::SafeDownCast(pickedActor->GetMapper()->GetInput()); // get the dataset that was rendered

            // find the ray intersection with the cell that was hit, then find which of those cells points is closest
            double ray1World[3];
            double ray2World[3];
            st->ComputePointInScreenRay(pickPosition[0], pickPosition[1], rw->GetDefaultRenderer(), ray1World, ray2World);
            vtkIdType pickedPointID = st->FindClosestCellPointToRay(renderedData, pickedCellID, ray1World, ray2World);
            if (pickedPointID == -1) return; // in case of some float precision error causes no hit, should not happen often

            // if the dataset has "originalPointsIds" array, it means it was mapped through a vtkDataSetSurfaceFilter (which is done for vtkUnstructuredGrids
            // in order to map 3D elements to 2D surfaces) and that means the IDs of the rendered mesh are not the same as the IDs in the orignial mesh -> need to be mapped
            vtkIdTypeArray *originalPointsMap = vtkIdTypeArray::SafeDownCast(renderedData->GetPointData()->GetArray(OriginalPointIdsArrayName.data()));
            vtkIdType origPointID = pickedPointID;
            if (originalPointsMap != NULL)
                origPointID = originalPointsMap->GetValue(pickedPointID);
            
            int value = selectPointEvaluate(pickedActor, origPointID, append);
            // if the rendered dataset is mapped from some other orignial data, mark the selected cells also in the rendered dataset
            // NOTE that we could simply mark the original data as modified and call update, but this SHOULD be faster, as only the scalar data is updated,
            // instead of re-creating the whole geometry and other things
            auto sel_primitivesRendered = st->ObtainSelectionArrayPoints(renderedData, false); // if it was supposed to be reset, it already was in deselectPoints
            sel_primitivesRendered->SetValue(pickedPointID, value);
            sel_primitivesRendered->Modified();

            HighlightSelectedPoints(pickedActor->GetName());
            rw->Render();
        }
    }

    void VtkDisplay::SelectGlyphedPoint(int pickPosition[2], PICK_APPENDING_STYLE append)
    {
        vtkIdType pickedPointID = rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).AttributeID;
        if (pickedPointID != -1) // is -1 in case of nothing being picked
        {
            vtkSmartPointer<VtkDisplayActor> pickedActor = VtkDisplayActor::SafeDownCast(rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).Prop); // the parent prop
            vtkSmartPointer<vtkGlyph3DMapper> mapper = vtkGlyph3DMapper::SafeDownCast(pickedActor->GetMapper());
            // if this dataset is not glyphed, do not continue
            if (mapper)
            {
                vtkPointSet *renderedData = vtkPointSet::SafeDownCast(mapper->GetInput()); // get the dataset that was rendered
                selectPointEvaluate(pickedActor, pickedPointID, append);
                HighlightSelectedPoints(pickedActor->GetName(), POINTHIGHLIGHT_DEF_RADIUS + 0.1); // highlight the points by rendering slightly bigger spheres around them
                rw->Render();
            }
        }
    }

    // TODO - make this use the SelectGlyphedPoint and have all the context-based stuff be done outside 
    // VtkDisplay should not be in any way dependent on Context::instance().project().model() - that should be the job of the display's manager
    void VtkDisplay::SelectLandmarkPoint(int pickPosition[2], PICK_APPENDING_STYLE append)
    {
        vtkIdType pickedPointID = rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).AttributeID;
        if (pickedPointID != -1) // is -1 in case of nothing being picked
        {
            vtkSmartPointer<VtkDisplayActor> pickedActor = VtkDisplayActor::SafeDownCast(rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).Prop); // the parent prop
            if (pickedActor->GetName() == "full_mesh_landmark_points" || pickedActor->GetName() == "full_mesh_landmark_positions")
            {
                vtkSmartPointer<vtkGlyph3DMapper> mapper = vtkGlyph3DMapper::SafeDownCast(pickedActor->GetMapper());
                // if this dataset is not glyphed, do not continue
                vtkPointSet *renderedData = vtkPointSet::SafeDownCast(mapper->GetInput()); // get the dataset that was rendered
                int value = selectPointEvaluate(pickedActor, pickedPointID, append);

                // highlight all the other points of all landmarks that this point belongs to - relevant only to the landmark-by-points representation
                if (pickedActor->GetName() == "full_mesh_landmark_points")
                {
                    FEModelVTK *fullMesh = Context::instance().project().model().fem().getFEModelVTK();
                    auto allPointsLandmarksNames = fullMesh->getLandmarkAssociatedWithPoint(pickedPointID);
                    vtkSmartPointer<vtkBitArray> highlightedPoints;
                    if (!renderedData->GetPointData()->HasArray("landmark_points_belonging_to_the_same_landmarks_as_the_selected_point")) // create it if it was not created yet
                    {
                        highlightedPoints = vtkSmartPointer<vtkBitArray>::New();
                        highlightedPoints->Initialize();
                        highlightedPoints->SetNumberOfTuples(renderedData->GetNumberOfPoints());
                        highlightedPoints->SetName("landmark_points_belonging_to_the_same_landmarks_as_the_selected_point"); // give it a cool name
                        renderedData->GetPointData()->AddArray(highlightedPoints); // store it
                        highlightedPoints->FillComponent(0, 0); // reset the whole array with zeros - everything is masked out
                    }
                    else highlightedPoints = vtkBitArray::SafeDownCast(
                        renderedData->GetPointData()->GetArray("landmark_points_belonging_to_the_same_landmarks_as_the_selected_point"));
                    if (append == DESELECT_ACTOR || append == DESELECT_ALL) // resetting
                        highlightedPoints->FillComponent(0, 0);
                    for (auto it = allPointsLandmarksNames.begin(); it < allPointsLandmarksNames.end(); it++) // for all landmarks pickedPoint belongs to
                    {
                        VId *landmarkPoints = fullMesh->getLandmarkPoints(*it);
                        if (!value) // if we are supposed to deselect, first we have to find out if other points in the landmark are not selected. 
                            // if some are, there is no need to turn off highlighting of the whole landmark
                        {
                            auto sel_points = st->ObtainSelectionArrayPoints(renderedData, false);
                            for (int i = 0; i < landmarkPoints->size(); i++) // for each of the points
                            {
                                if ((landmarkPoints->at(i) != pickedPointID) && (sel_points->GetValue(landmarkPoints->at(i)) == IS_PRIMITIVE_SELECTED))
                                {
                                    value = IS_PRIMITIVE_SELECTED;
                                    break;
                                }
                            }
                        }
                        for (int i = 0; i < landmarkPoints->size(); i++) // for each of the points
                            highlightedPoints->SetValue(landmarkPoints->at(i), value); // turn highglights on or off based on whether the landmark is selected or not
                    }
                    HighlightPoints(pickedActor->GetName(), false, "landmark_points_belonging_to_the_same_landmarks_as_the_selected_point", POINTHIGHLIGHT_DEF_RADIUS, true);
                    pickedActor->GetPointHighlights()->SetPickable(false); // take the newly created actor for the highlight, set it as non-pickable
                    SetObjectColor(pickedActor->GetPointHighlights()->GetName(), _p_secondHighlighterColor); // ..and assign a new color to it
                }

                HighlightSelectedPoints(pickedActor->GetName(), POINTHIGHLIGHT_DEF_RADIUS + 0.1); // highlight the points by rendering slightly bigger spheres around them
                rw->Render();
            }
        }
    }

    int VtkDisplay::selectPointEvaluate(vtkSmartPointer<VtkDisplayActor> actor, int pointID, PICK_APPENDING_STYLE append, bool forceValue, int value)
    {
        vtkSmartPointer<vtkBitArray> sel_primitives;
        // if it does not have the selection array yet, we need to make sure we update the mapper after creating it
        if (!actor->GetOriginalDataSet()->GetPointData()->HasArray(SELECTED_PRIMITIVES))
        {
            sel_primitives = st->ObtainSelectionArrayPoints(actor->GetOriginalDataSet(), false); // do the reset later if needed so that we have the original value
            // update the mapper - without the update, it somehow happens that the first select does not get registered in the SELECTED_PRIM array of the rendered mesh
            // not sure why and how, it should not be happening...but this fixes it until I figure out what to do
            actor->GetOriginalDataSet()->Modified();
            actor->GetMapper()->Update();
        }
        else // no update needed
            sel_primitives = st->ObtainSelectionArrayPoints(actor->GetOriginalDataSet(), false);  // do the reset later if needed so that we have the original value

        int prevValue = sel_primitives->GetValue(pointID);
        if (!forceValue) // if value is not forced, determine it by toggling the previous value
            value = prevValue == IS_PRIMITIVE_SELECTED ? IS_NOT_PRIMITIVE_SELECTED : IS_PRIMITIVE_SELECTED;

        bool reset = actor->HasSelectedPoints() && (append == DESELECT_ACTOR || append == DESELECT_ALL);
        if (reset)
            deselectPoints(actor);

        if (prevValue == IS_NOT_PRIMITIVE_SELECTED && value == IS_PRIMITIVE_SELECTED)
            actor->PointsSelected(1);
        else if (!reset && (prevValue != value)) actor->PointsDeselected(1);

        // if we need to reset all other actors, do it
        if (append == APPEND_ACTOR || append == DESELECT_ALL)
        {
            for (auto it = actors.begin(); it != actors.end(); it++)
            {
                if (it->second != actor && it->second->HasSelectedPoints())
                    deselectPoints(it->second);
            }
        }
        sel_primitives->SetValue(pointID, value); // mark the selected point in the selection array
        return value;
    }

    void VtkDisplay::deselectPoints(vtkSmartPointer<VtkDisplayActor> actor)
    {
        vtkPointSet *data = vtkPointSet::SafeDownCast(actor->GetMapper()->GetInput());

        st->ObtainSelectionArrayPoints(actor->GetOriginalDataSet(), true);
        st->ObtainSelectionArrayPoints(data, true)->Modified(); // call modified so that mapper knows he has to re-read the scalars during rendering

        actor->AllPointsDeselected();
    }

    void VtkDisplay::selectedActorHighlighting(bool on, vtkSmartPointer<VtkDisplayActor> actor)
    {
        auto actorsIterator = actors.begin();
        bool singleActor = false;
        if (actor != 0)
        {
            actorsIterator = actors.find(actor->GetName()); // if the name is specified, start from it
            singleActor = true; // mark that the user wants to apply the changes to only one actor
        }
        float a, r, g, b; // prepare the selection color
        colorFormatTransferUINTtoFLOAT(_p_colorOfSelection, &a, &r, &g, &b);
        for (; actorsIterator != actors.end(); actorsIterator++) // for each actor...if one was specified and was wrong, list will point to the end of actors -> loop will immediately terminate
        {
            if ((actorsIterator->second->GetDisplayMode() & currentDisplayMode) != 0) // if the actor is active
            {
                actor = actorsIterator->second;
                if (on && actor->GetIsSelected())
                {
                    actor->GetMapper()->SetScalarVisibility(0); // turn of scalar visualization
                    // change the color. in case we want something more sophisticated, we will need a copy of the whole property and store it
                    actor->GetProperty()->GetDiffuseColor(actor->GetBaseColor()->GetData()); // store the current color
                    actor->GetProperty()->SetDiffuseColor(r, g, b); // write the selection color
                    // do the same for all parts of the actor if it is made of more parts
                    for (auto it = actor->GetOtherParts()->begin(); it != actor->GetOtherParts()->end(); it++)
                    {
                        it->Get()->GetMapper()->SetScalarVisibility(0); // turn of scalar visualization
                        // change the color. in case we want something more sophisticated, we will need a copy of the whole property and store it
                        it->Get()->GetProperty()->GetDiffuseColor(it->Get()->GetBaseColor()->GetData()); // store the current color
                        it->Get()->GetProperty()->SetDiffuseColor(r, g, b); // write the selection color
                    }
                }
                else
                {
                    actor->GetProperty()->SetDiffuseColor(actor->GetBaseColor()->GetData());
                    actor->GetProperty()->SetOpacity(actor->GetBaseColor()->GetAlpha());
                    // do the same for all parts of the actor if it is made of more parts
                    for (auto it = actor->GetOtherParts()->begin(); it != actor->GetOtherParts()->end(); it++)
                    {
                        it->Get()->GetProperty()->SetDiffuseColor(it->Get()->GetBaseColor()->GetData());
                        it->Get()->GetProperty()->SetOpacity(it->Get()->GetBaseColor()->GetAlpha());
                    }
                }
            }
            if (singleActor)
                break;
        }
    }
    
    void VtkDisplay::HighlightElementsByScalars(std::string name, std::string scalarArrayName, vtkSmartPointer<vtkScalarsToColors> lut)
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
            if ((actorsIterator->second->GetDisplayMode() & currentDisplayMode) != 0) // if the actor is active
                highlightElementsByScalars(actorsIterator->second, scalarArrayName);
            
            if (singleActor) // if some actor name was explicitly specified, process only it, i.e. return now
                return;
		}
	}


    void VtkDisplay::highlightElementsByScalars(vtkSmartPointer<VtkDisplayActor> actor, std::string scalarArrayName, vtkSmartPointer<vtkScalarsToColors> lut)
    {
        if (actor != NULL)
        {
            vtkMapper *actorsMapper = actor->GetMapper(); // list->second == current actor
            if (lut == NULL) // if lut has not been specified create a new default one
            {
                // ...set a lut with not-selected (0) color as the current color of the object and selected (1) as the color of selection
                lut = highlights.CreateBinaryColorLUT(
                    actor->GetProperty()->GetDiffuseColor()[0],
                    actor->GetProperty()->GetDiffuseColor()[1],
                    actor->GetProperty()->GetDiffuseColor()[2],
                    1, _p_colorOfSelection); // set alpha of the colors as one and use the current alpha as the opacity of the whole model
                lut->SetAlpha(actor->GetProperty()->GetOpacity());
            }
            actor->GetProperty()->SetOpacity(lut->GetAlpha());
            actorsMapper->SetLookupTable(lut); // use the specified one
            actorsMapper->SetScalarVisibility(1);
            actorsMapper->SetScalarModeToUseCellData();
            actorsMapper->GetInput()->GetCellData()->SetActiveScalars(scalarArrayName.data());
            if (lut->GetAlpha() < 1)
                rw->hasTransparentObjects = true;
        }
    }

    void VtkDisplay::HighlightElementsByScalarsOff(std::string name)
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
            if ((actorsIterator->second->GetDisplayMode() & currentDisplayMode) != 0) // if the actor is active
            {
                actorsIterator->second->GetMapper()->SetScalarVisibility(0);
                actorsIterator->second->GetMapper()->SetScalarModeToDefault();
                actorsIterator->second->GetProperty()->SetOpacity(actorsIterator->second->GetBaseColor()->GetAlpha()); // restore opacity
            }

            if (singleActor) // if some actor name was explicitly specified, process only it, i.e. return now
                return;
        }
        //Update the scene
        rw->Render();
    }




    void VtkDisplay::HighlightPoints(std::string name, bool refreshScreen, std::string maskArrayName, double radius, bool dummySourceData)
    {
        if (actors.find(name) != actors.end()) // if there is such object
        {
            vtkSmartPointer<VtkDisplayActor> actor = actors[name];
            std::stringstream nameOfSpheres;
            nameOfSpheres << name << "_pointHighlights_" << maskArrayName;
            if (rw->GetContextSupportsOpenGL32())
            {
                if (actor->GetPointHighlights() == NULL) // if it does not have an actor for point highlights yet, create it
                {
                    vtkSmartPointer<vtkPointSet> data = vtkPointSet::SafeDownCast(actor->GetMapper()->GetInput());
                    if (dummySourceData) // if dummyData are requested, create it, pointing to the same points array as the original data's points
                    {
                        vtkSmartPointer<vtkPolyData> dummyData = vtkSmartPointer<vtkPolyData>::New();
                        dummyData->SetPoints(data->GetPoints());
                        dummyData->GetPointData()->AddArray(data->GetPointData()->GetArray(maskArrayName.data()));
                        data = dummyData;
                    }
                    AddGroupOfPoints(data, nameOfSpheres.str(), maskArrayName,
                        DISPLAY_MODE::SELECTION_HIGHLIGHTERS, POINTHIGHLIGHT_DEF_RADIUS, true, false);
                    SetObjectColor(nameOfSpheres.str(), _p_defaultHighlighterColor);
                    actor->SetPointHighlights(actors[nameOfSpheres.str()]);
                }
                else if (maskArrayName != "") // if the actor was newly created, this was done in the AddGroupOfPoints already, so do it only if we are not creating it
                {
                    vtkGlyph3DMapper::SafeDownCast(actor->GetPointHighlights()->GetMapper())->MaskingOn();
                    vtkGlyph3DMapper::SafeDownCast(actor->GetPointHighlights()->GetMapper())->SetMaskArray(maskArrayName.data());
                }
                actor->GetPointHighlights()->GetMapper()->Modified();
                actor->GetPointHighlights()->GetMapper()->Update();
            }            
            else// if opengl 3.2 is not supported, use the old, slow code
            {
                actor->GetMapper()->Update();
                vtkDataSet * data = actor->GetMapper()->GetInput();

                AddGroupOfPoints(data, nameOfSpheres.str(), maskArrayName, DISPLAY_MODE::SELECTION_HIGHLIGHTERS, radius, true, false); // add as non-pickable
                SetObjectColor(nameOfSpheres.str(), _p_defaultHighlighterColor);
                actor->SetPointHighlights(actors[nameOfSpheres.str()]);
            }

            if (refreshScreen)
            {
                resetCamera = false; // we don't want to reset the camera after adding the highlighters
                Refresh(); // we have added a new actor - need to re-setup the scene and re-render
            }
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
        auto backup = actors[name]->GetPointHighlights(); // HighlightPoints will write to the PointHighlights property - back it up
        actors[name]->SetPointHighlights(NULL);
        HighlightPoints(name, false, SELECTED_PRIMITIVES, radius);
        SetObjectColor(actors[name]->GetPointHighlights()->GetName(), _p_colorOfSelection);
        actors[name]->SetSelectedPointHighlights(actors[name]->GetPointHighlights());
        actors[name]->GetPointHighlights()->SetPickable(false);
        actors[name]->SetPointHighlights(backup);

        resetCamera = false; // we don't want to reset the camera after adding the highlighters
        Refresh(); // we have added a new actor - need to re-setup the scene and re-render
	}


    void VtkDisplay::HighlightSinglePoint(std::string name, unsigned int baseColor, int pointID)
    {
        if (actors.find(name) != actors.end()) // if there is such object
        {
            vtkDataSet *data = actors[name]->GetMapper()->GetInput();
            int endCycle = pointID + 1;
            if (pointID == -1) // highlight all points
            {
                endCycle = data->GetNumberOfPoints();
                pointID = 0;
            }
            float r, g, b, a;
            colorFormatTransferUINTtoFLOAT(baseColor, &a, &r, &g, &b);
            for (int i = pointID; i < endCycle; i++)
            {
                std::stringstream nameOfSpheres;
                nameOfSpheres << name << "_point_" << i;
                double currPoint[3];
                data->GetPoint(i, currPoint);
                vtkSmartPointer<VtkDisplayActor> actor = highlights.point(currPoint[0], currPoint[1], currPoint[2]);
                actor->GetProperty()->SetDiffuseColor(r, g, b); // set the default color
                AddActor(actor, nameOfSpheres.str(), DISPLAY_MODE::SELECTION_HIGHLIGHTERS, false);
            }

            resetCamera = false; // we don't want to reset the camera after adding the highlighters
            Refresh(); // we have added a new actor - need to re-setup the scene and re-render
        }
    }

    void VtkDisplay::HighlightPointOff(std::string name, int pointID)
    {
        if (actors.find(name) != actors.end()) // if there is such object
        {
            if (pointID != -1)
            {
                std::stringstream nameOfSpheres;
                nameOfSpheres << name << "_point_" << pointID;
                if (actors.find(nameOfSpheres.str()) != actors.end())
                    RemoveActor(nameOfSpheres.str());
            }
            else // remove all
            {
                std::stringstream nameOfSpheres;
                nameOfSpheres << name << "_point_";
                for (auto iter = actors.begin(); iter != actors.end(); iter++) // find all the actors that match the prefix and remove them
                {
                    auto res = std::mismatch(nameOfSpheres.str().begin(), nameOfSpheres.str().end(), iter->first.begin()); // check if the nameOfSpheres is a prefix of name of the actor
                    if (res.first == nameOfSpheres.str().end())
                        RemoveActor(iter->first);
                }
            }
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
        pInfo() << START << QStringLiteral("VTK LAndmarks based HBM display...");
	
		HumanBodyModel* m_hbm = &Context::instance().project().model();
		FEModel& fem = m_hbm->fem();
		fem.updateVTKRepresentation();
        fem.getFEModelVTK()->setModelLandmarks(m_hbm->metadata().landmarks(), fem, true);
        // create an actor for the landmarks - all points of the full mesh
        AddGroupOfPoints(fem.getFEModelVTK()->getVTKMesh(), "full_mesh_landmark_points", ACTIVE_LANDMARK_POINTS, DISPLAY_MODE::LANDMARKS);
        SetObjectColor("full_mesh_landmark_points", _p_defaultHighlighterColor);
        AddGroupOfPoints(fem.getFEModelVTK()->getLandmarkMesh(), "full_mesh_landmark_positions", ACTIVE_LANDMARK_POINTS, DISPLAY_MODE::LANDMARKS);
        SetObjectColor("full_mesh_landmark_positions", _p_defaultHighlighterColor);
	}

    void VtkDisplay::visualizeLandmarkPoints(std::string name, bool activate)
    {
        auto actorIter = actors.find("full_mesh_landmark_points");
        if (actorIter != actors.end()) // do nothing if it was not created
        {
            vtkSmartPointer<VtkDisplayActor> landmarkActor = actorIter->second;
            // get the list of point indices the landmark is made of
            FEModelVTK *fullMesh = Context::instance().project().model().fem().getFEModelVTK();
            VId *landmark = fullMesh->getLandmarkPoints(name);
            // use the list as a mask 
            vtkSmartPointer<vtkBitArray> activeLandmarks = vtkBitArray::SafeDownCast(fullMesh->getVTKMesh()->GetPointData()->GetArray(ACTIVE_LANDMARK_POINTS));
            for (auto it = landmark->begin(); it != landmark->end(); it++)
                activeLandmarks->SetValue(*it, activate);
            landmarkActor->GetMapper()->Modified();
            landmarkActor->GetMapper()->Update();
        }
    }

    void VtkDisplay::showFullMeshLandmarkPoints(std::string name)
    {
        visualizeLandmarkPoints(name, true);
    }

    void VtkDisplay::hideFullMeshLandmarkPoints(std::string name)
    {
        visualizeLandmarkPoints(name, false);
    }

    void VtkDisplay::visualizeLandmarkPositions(std::string name, bool activate)
    {
        auto actorIter = actors.find("full_mesh_landmark_positions");
        if (actorIter != actors.end()) // do nothing if it was not created
        {
            vtkSmartPointer<VtkDisplayActor> landmarkActor = actorIter->second;
            // get the list of point indices the landmark is made of
            FEModelVTK *fullMesh = Context::instance().project().model().fem().getFEModelVTK();
            // use the list as a mask 
            vtkSmartPointer<vtkBitArray> activeLandmarks = vtkBitArray::SafeDownCast(fullMesh->getLandmarkMesh()->GetPointData()->GetArray(ACTIVE_LANDMARK_POINTS));
            activeLandmarks->SetValue(fullMesh->getLandmarkIndexByName(name), activate);
            landmarkActor->GetMapper()->Modified();
            landmarkActor->GetMapper()->Update();
        }
    }

    void VtkDisplay::showFullMeshLandmarkPositions(std::string name)
    {
        visualizeLandmarkPositions(name, true);
    }

    void VtkDisplay::hideFullMeshLandmarkPositions(std::string name)
    {
        visualizeLandmarkPositions(name, false);
    }

	void VtkDisplay::displayGenericMetadata(std::string name)
	{
		pInfo() << START << QStringLiteral("VTK GenericMetadata display...");
		// Get the fem model and intilize the VTK Unstructured grid
		HumanBodyModel* m_hbm = &Context::instance().project().model();
		Metadata::GenericMetadataCont const& genericMetadatas = m_hbm->metadata().genericmetadatas();
		FEModel& fem = Context::instance().project().model().fem();
		FEModelVTK* vtkUnstructuredGenericMetadataMesh = fem.getFEModelVTK();

		for (Metadata::GenericMetadataCont::const_iterator it = genericMetadatas.begin(); it != genericMetadatas.end(); ++it) {

			if (it->first == name)
				vtkUnstructuredGenericMetadataMesh->addGenericMetadataMesh(it->second, fem, true);
			else
				continue;
		}
		initialize();

		//Create a mapper and actor
		AddVtkPointSet(vtkUnstructuredGenericMetadataMesh->getGenericMetadata(name), name, DISPLAY_MODE::GENERICMETADATA);
	}

	void VtkDisplay::createActorsGenericMetadatabasedContextHBM()
	{
		pInfo() << START << QStringLiteral("VTK GenericMetadata based HBM display...");

		// Get the fem model and intilize the VTK Unstructured grid
		HumanBodyModel* m_hbm = &Context::instance().project().model();

		FEModel& fem = m_hbm->fem();
		fem.updateVTKRepresentation();
		FEModelVTK* vtkUnstructuredGenericMetadataMesh = fem.getFEModelVTK();
		vtkUnstructuredGenericMetadataMesh->setMeshAsGenericMetadatas(m_hbm->metadata().genericmetadatas(), fem, true);
		auto map = vtkUnstructuredGenericMetadataMesh->getVTKGenericMetadataMesh();
		// for each genericMetadata, create its actor
		for (auto it = map->begin(); it != map->end(); it++)
		{
			AddVtkPointSet(it->second, it->first, DISPLAY_MODE::GENERICMETADATA);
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

    vtkSmartPointer<vtkInternalOpenGLRenderWindow> VtkDisplay::GetRenderWindow(){
		return rw;
	}

	boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> *VtkDisplay::GetDisplayActors(){
		return &actors;
	}


    //This function is used to call doQualityComputeAndVisualisation and display the "busy task" spinner on screen
    void VtkDisplay::QualityComputeAndVisualisation(QVariantList  userInputArray, int indexMetricFunctionUsed, double alphaValue)
    {
        //Print in the log panel that mesh quality computation have started
        pInfo() << START << QStringLiteral("VTK mesh quality beeing computed");
        //Compute the mesh quality
        Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &VtkDisplay::doQualityComputeAndVisualisation, userInputArray, indexMetricFunctionUsed, alphaValue));
    }


    // compute mesh quality and displays it whith the color code choosed by the user
    void VtkDisplay::doQualityComputeAndVisualisation(QVariantList  userInputArray, int indexMetricFunctionUsed, double alphaValue)
    {
        //Check if a model has been loaded in the application
        if (Context::instance().project().model().empty() == false)
        {
            //Define ranges
            double rangeMin, rangeMax;
            //Define some colors
            QColor firstColorInterpol, lastColorInterpol;
            //This object will compute colors between the two given by the user
            vtkSmartPointer<vtkColorTransferFunction> ctf =
                vtkSmartPointer<vtkColorTransferFunction>::New();

            //set default color for every polygons not in the ranges of the ctf
            QColor defaultColor = QColor("lightGray");

            //double *defaultColor = actors["full_model"]->GetProperty()->GetDiffuseColor();
            ctf->SetAboveRangeColor((double)defaultColor.redF(), (double)defaultColor.greenF(), (double)defaultColor.blueF());
            ctf->SetBelowRangeColor((double)defaultColor.redF(), (double)defaultColor.greenF(), (double)defaultColor.blueF());
            ctf->UseAboveRangeColorOn();
            ctf->UseBelowRangeColorOn();

            //If the parameters array is not empty
            if (userInputArray.size())
            {
                //Get the number of ranges seted in GUI by the user
                int nbRanges = userInputArray.size();
                double rangesBias = 0.00000001;

                //Go trough the user input array given by QML
                for (int y = 0; y < nbRanges; y++)
                {
                    //Read the user input array line by line
                    QList <QVariant> currentLine = userInputArray[y].toList();

                    //Get the min and max of this range
                    rangeMin = currentLine[3].toDouble();
                    rangeMax = currentLine[4].toDouble();

                    //If just the first color of the line is defined
                    if (currentLine[1].toString() != " " && currentLine[2].toString() == " ")
                    {
                        //We only need one color, so set the same color as first and last interpollation color
                        firstColorInterpol = QColor(currentLine[1].toString());
                        lastColorInterpol = QColor(currentLine[1].toString());
                    }
                    //If color A and B are defined, then proceed to interpolation
                    else if (currentLine[1].toString() != " " && currentLine[2].toString() != " ")
                    {
                        //Get the two defined colors
                        firstColorInterpol = QColor(currentLine[1].toString());
                        lastColorInterpol = QColor(currentLine[2].toString());
                    }

                    //Set the first and last colors for color transfert function
                    //We use a Bias to respect the includes or excludes some values on the edge of the interval (as displayed in GUI)
                    //[[  range 1
                    if (y == 0)
                    {
                        ctf->AddRGBPoint(rangeMin, (double)firstColorInterpol.redF(), (double)firstColorInterpol.greenF(), (double)firstColorInterpol.blueF());
                        ctf->AddRGBPoint(rangeMax - rangesBias, (double)lastColorInterpol.redF(), (double)lastColorInterpol.greenF(), (double)lastColorInterpol.blueF());
                    }
                    //[]  range 2
                    else if (y == 1)
                    {
                        ctf->AddRGBPoint(rangeMin, (double)firstColorInterpol.redF(), (double)firstColorInterpol.greenF(), (double)firstColorInterpol.blueF());
                        ctf->AddRGBPoint(rangeMax, (double)lastColorInterpol.redF(), (double)lastColorInterpol.greenF(), (double)lastColorInterpol.blueF());
                    }
                    //]]  range 3
                    else if (y == 2)
                    {
                        ctf->AddRGBPoint(rangeMin + rangesBias, (double)firstColorInterpol.redF(), (double)firstColorInterpol.greenF(), (double)firstColorInterpol.blueF());
                        ctf->AddRGBPoint(rangeMax, (double)lastColorInterpol.redF(), (double)lastColorInterpol.greenF(), (double)lastColorInterpol.blueF());
                    }
                }

                ctf->SetAlpha(alphaValue);

                // for each object in the scene
                auto actorsIterator = actors.begin();
                for (; actorsIterator != actors.end(); actorsIterator++)
                {

                    //Compute quality for current mesh
                    FEModelVTK::computeMeshQuality(indexMetricFunctionUsed, actorsIterator->second->GetOriginalDataSet());
                
                    actors[actorsIterator->first]->GetMapper()->Update();

                    //Color the mesh according to quality values
                    highlightElementsByScalars(actors[actorsIterator->first], QUALITY_SCALAR_ARRAY, ctf);
                }
                //Update the scene
                rw->Render();
                pInfo() << START << QStringLiteral("Mesh coloration completed");
            }
        }
        else
        {
            pInfo() << START << QStringLiteral("No mesh loaded yet");
        }
    }


    void VtkDisplay::exportQualityFile(const QUrl& file, int indexMetricUsed) {
        //Check if a model has been loaded in the application
        if (Context::instance().project().model().empty() == false)
        {
            Context::instance().operationWatcher().setFuture(QtConcurrent::run(this, &VtkDisplay::doExportQualityFile, file.toLocalFile().toStdString(), indexMetricUsed));
        }
        else{
            pInfo() << START << QStringLiteral("No mesh loaded yet");
        }
    }

    //Allow you to lauch the saving in a file of mesh qualitiy
    void VtkDisplay::doExportQualityFile(std::string const& filePath, int indexMetricUsed) const
    {
        //Instanciate a FEModelVTK object
        FEModelVTK* vtkUnstructuredMesh = Context::instance().project().model().fem().getFEModelVTK();
        //If the quality array has been defined
        if (vtkUnstructuredMesh->getPolyDataRep(true)->GetCellData()->GetArray(QUALITY_SCALAR_ARRAY) != NULL)
        {
            //Use FEModelVTK to call writeQualityResults that will save the quality in a .csv file
            vtkUnstructuredMesh->writeQualityIntoFile(filePath, indexMetricUsed, actors.size());
            pInfo() << START << "Save Quality in file: " << filePath;
        }
        else
        {
            pInfo() << START << QStringLiteral("Be sure to compute mesh quality before saving it !");
        }
    }
}

