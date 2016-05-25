#include "VtkDisplay.h"
#include "hbm/FEModelVTK.h"

#include "message.h"
#include "logging.h"
#include "Context.h"

#include <QObject>
#include <QQmlContext>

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

	VtkDisplay::VtkDisplay() : frameBuffer(nullptr)
	{
		st = vtkSmartPointer<vtkSelectionTools>::New();
		SetDisplayMode(DISPLAY_MODE::ENTITIES);
        // read the array names directly from the vtkDataSetSurfaceClass in case somebody for some reason decides to change it in future releases
        vtkSmartPointer<vtkDataSetSurfaceFilter> temp = vtkSmartPointer<vtkDataSetSurfaceFilter>::New();
        this->OriginalCellIdsArrayName = temp->GetOriginalCellIdsName();
        this->OriginalPointIdsArrayName = temp->GetOriginalPointIdsName();
	}

	VtkDisplay::VtkDisplay(std::string displayNameInQML) : frameBuffer(nullptr)
	{
		st = vtkSmartPointer<vtkSelectionTools>::New();
		SetDisplayMode(DISPLAY_MODE::ENTITIES);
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
                ||
                ((actorModes[(*it).first] & 8) == DISPLAY_MODE::POINTS && (currentDisplayMode & 8) == DISPLAY_MODE::POINTS)
                ||
                ((actorModes[(*it).first] & 512) == DISPLAY_MODE::SELECTION_HIGHLIGHTERS && (currentDisplayMode & 512) == DISPLAY_MODE::SELECTION_HIGHLIGHTERS)
                )
            {
                    addActorToScene((*it).second, (*it).first);
                    if ((*it).second->GetProperty()->GetOpacity() < 1)
                        rw->hasTransparentObjects = true;
            }
		}
        
        if (resetCamera)
        {
            rw->GetRenderers()->GetFirstRenderer()->ResetCamera();
            resetCamera = false;
        }
	}

	void VtkDisplay::Refresh()
	{
        setupScene(); // make sure that the correct actors are loaded
        rw->scenePickerUpToDate = false; // invalidate scene picker to force rendering of new picking data
		rw->Render();
	}

    void VtkDisplay::RemoveActor(std::string name)
    {
        if (actors.find(name) != actors.end()) // if there is such object
        {
            auto it = selectedActors.find(actors[name]);
            if (it != selectedActors.end())
                selectedActors.erase(it);
            auto iter = originalActorColor.find(actors[name]);
            if (iter != originalActorColor.end())
                originalActorColor.erase(iter);
            rw->GetRenderers()->GetFirstRenderer()->RemoveActor(actors[name]);
            actors.erase(actors.find(name));
            actorModes.erase(actorModes.find(name));
        }
    }

    void VtkDisplay::RemoveAllActors()
    {
        actors.clear();
        actorModes.clear();
        selectedActors.clear();
        originalActorColor.clear();
        rw->GetRenderers()->GetFirstRenderer()->RemoveAllViewProps();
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

    void VtkDisplay::SelectionTargetChanged(SELECTION_TARGET currentSelectionTarget)
    {
        switch (currentSelectionTarget)
        {
        case SELECTION_TARGET::ELEMENTS:
        case SELECTION_TARGET::FACES:
            this->currentDisplayMode = this->currentDisplayMode & (0xFFFFFFFF ^ DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn of highlights - mask current mode by inverse of highlighters
            rw->scenePicker->SetFieldAssociation(vtkDataObject::FIELD_ASSOCIATION_CELLS);
            rw->scenePickerUpToDate = false;
            rw->blockScenePicker = false;
            // turn on coloring by cell data for each active actor and off coloring by entity selection
            selectedActorHighlighting(false);
            HighlightElementsBySelection();
            break;
        case SELECTION_TARGET::NODES:
            this->currentDisplayMode = this->currentDisplayMode | DISPLAY_MODE::SELECTION_HIGHLIGHTERS;
            rw->scenePicker->SetFieldAssociation(vtkDataObject::FIELD_ASSOCIATION_CELLS); // point picking is based on cell picking as well
            rw->scenePickerUpToDate = false;
            rw->blockScenePicker = false;
            selectedActorHighlighting(false);
            HighlightElementsByScalarsOff(); // but we dont want to color the elements
            break;
        case SELECTION_TARGET::ENTITIES:
        case SELECTION_TARGET::NONE:
        default:
            this->currentDisplayMode = this->currentDisplayMode & (0xFFFFFFFF ^ DISPLAY_MODE::SELECTION_HIGHLIGHTERS); // turn of highlights - mask current mode by inverse of highlighters
            rw->blockScenePicker = true; // to save resource, do not do the scenePicker rendering pass if there is no need for it
            selectedActorHighlighting(true);
            HighlightElementsByScalarsOff();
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
			rw->AddRenderer(renderer);

#ifdef AREA_PICKING
			style = vtkSmartPointer<InteractorStyle>::New();
			// now set the default style
#else
            style = vtkSmartPointer<vtkMousePickStylePIPER>::New(); // picking demo
			style->SetPickingType(SELECTION_TARGET::NONE); // turn off selection by default
            style->SetParentDisplay(this);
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
        if (actors.find(name) != actors.end()) // if there is such object
			rw->GetRenderers()->GetFirstRenderer()->RemoveActor(actors[name]);
		rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);
	}

    void VtkDisplay::AddVtkPointSet(vtkPointSet *model, std::string name, DISPLAY_MODE activeIn, bool resetCamera)
    {
        AddVtkPointSet(model, name, (unsigned int)activeIn, resetCamera);
    }

    void VtkDisplay::AddVtkPointSet(vtkPointSet *model, std::string name, unsigned int activeIn, bool resetCamera)
	{
		//Create a mapper and actor
		vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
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

        AddActor(actor, name, activeIn, resetCamera);
	}

    void VtkDisplay::AddActor(vtkActor *actor, std::string name, unsigned int activeIn, bool resetCamera)
    {
        // register the actor
        actors[name] = actor;
        // register the mode in which the actor is active
        actorModes[name] = activeIn;
        selectedActors[actor] = false; // set it as not selected
        actor->GetProperty()->GetDiffuseColor(originalActorColor[actor].GetData()); // store the original color
        this->resetCamera = resetCamera;
    }

	void VtkDisplay::AddVtkPointSet(vtkPointSet *model, vtkLookupTable *lut, std::string name, DISPLAY_MODE activeIn, bool resetCamera)
	{
		AddVtkPointSet(model, name, (unsigned int)activeIn, resetCamera);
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
            actors[name]->GetProperty()->GetDiffuseColor(originalActorColor[actors[name]].GetData()); // store the original color - for selection purposes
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

    void VtkDisplay::SelectActor(vtkSmartPointer<vtkActor> actor, PICK_APPENDING_STYLE append)
    {
        if (append == DESELECT_ALL) // if deselect all was selected, turn on the "process all" mode - actor == NULL
            actor = 0;
        auto actorsIterator = selectedActors.begin();
        bool singleActor = false;
        if (actor != 0)
        {
            actorsIterator = selectedActors.find(actor); // if the name is specified, start from it
            singleActor = true; // mark that the user wants to apply the changes to only one actor
        }
        for (; actorsIterator != selectedActors.end(); actorsIterator++) // for each actor...if one was specified and was wrong, list will point to the end of actors -> loop will immediately terminate
        {
            // if we are selecting and the actor is not selected - if it is, it will be deselected
            if ((append == APPEND_ACTOR || append == APPEND_ALL) && !actorsIterator->second)
            {
                if (append == APPEND_ACTOR) // if we want to append only this one actor, first deselect all other
                    DeselectActor();
                actorsIterator->second = true; // mark the selection
                selectedActorHighlighting(true, actorsIterator->first);
            }
            else // deselecting - restore the original color
            {
                actorsIterator->second = false; // mark the deselection
                selectedActorHighlighting(false, actorsIterator->first);
            }

            if (singleActor) // if some actor name was explicitly specified, process only it, i.e. return now
                break;
        }

        rw->Render();
    }

    void VtkDisplay::SelectCell(int pickPosition[2], PICK_APPENDING_STYLE append)
    {
        vtkIdType pickedCellID = rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).AttributeID;
        if (pickedCellID != -1) // is -1 in case of nothing being picked
        {
            // find the actor to which the cell belongs and turn on coloring by selection for it
            vtkSmartPointer<vtkActor> pickedActor = vtkActor::SafeDownCast(rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).Prop); // the parent prop
            vtkPointSet *data = vtkPointSet::SafeDownCast(pickedActor->GetMapper()->GetInput()); // get the dataset that was rendered

            std::string pickedActorName = "";
            for (auto it = actors.begin(); it != actors.end(); it++)
            {
                if (it->second == pickedActor)
                {
                    pickedActorName = it->first;
                    break;
                }
            }
            if (actorModes[pickedActorName] == DISPLAY_MODE::SELECTION_HIGHLIGHTERS) // do not pick on highlighters
                return;

            // if the dataset has "originalCellIds" array, it means it was mapped through a vtkDataSetSurfaceFilter (which is done for vtkUnstructuredGrids
            // in order to map 3D elements to 2D surfaces) and that means the IDs of the rendered mesh are not the same as the IDs in the orignial mesh -> need to be mapped
            vtkIdTypeArray *originalCellsMap = vtkIdTypeArray::SafeDownCast(data->GetCellData()->GetArray(OriginalCellIdsArrayName.data()));
            if (originalCellsMap != NULL)
            {
                pickedCellID = originalCellsMap->GetValue(pickedCellID);
                // take the input of the input algorithm (the vtkDataSetSurfaceFilter) - that is the actual original mesh
                data = vtkPointSet::SafeDownCast(pickedActor->GetMapper()->GetInputAlgorithm()->GetInputDataObject(0, 0));
            }
            vtkSmartPointer<vtkSignedCharArray> sel_primitives;
            if (!data->GetCellData()->HasArray(SELECTED_PRIMITIVES))  // if it does not have the selection array yet, we need to make sure we update the mapper after creating it
            {
                sel_primitives = st->ObtainSelectionArrayCells(data, false); // do the reset later if needed
                // update the mapper - without the update, it somehow happens that the first select does not get registered in the SELECTED_PRIM array of the rendered mesh
                // not sure why and how, it should not be happening...but this fixes it until I figure out what to do
                data->Modified();
                pickedActor->GetMapper()->Update();
            }
            else // no update needed
                sel_primitives = st->ObtainSelectionArrayCells(data, false);  // do the reset later if needed

            // if the cell is selected, deselect it, if it isn't, select it
            signed char value = sel_primitives->GetValue(pickedCellID) == IS_PRIMITIVE_SELECTED ? IS_NOT_PRIMITIVE_SELECTED : IS_PRIMITIVE_SELECTED;
            st->ObtainSelectionArrayCells(data, append == DESELECT_ACTOR || append == DESELECT_ALL);// reset the array if needed
            sel_primitives->SetValue(pickedCellID, value);

            // if we need to reset all other actors, do it
            if (append == APPEND_ACTOR || append == DESELECT_ALL)
            {
                auto activeActors = rw->GetRenderers()->GetFirstRenderer()->GetActors();
                activeActors->InitTraversal();
                vtkActor *currActor = activeActors->GetNextActor();
                while (currActor)
                {
                    if (currActor != pickedActor)
                        deselectCells(currActor);
                    currActor = activeActors->GetNextActor();
                }
            }

            if (originalCellsMap != NULL) // if the rendered dataset is mapped from some other orignial data, mark the selected cells also in the rendered dataset
            {
                data = vtkPointSet::SafeDownCast(pickedActor->GetMapper()->GetInput()); // get the rendered dataset again
                auto sel_primitivesRendered = st->ObtainSelectionArrayCells(data, append == DESELECT_ACTOR || append == DESELECT_ALL);
                // each cell in the original dataset might have broken into several cells in the rendered one (e.g. tetrahedra -> 4 triangles)
                // we need to go through the entire map array and find each such cell
                for (int i = 0; i < originalCellsMap->GetNumberOfTuples(); i++)
                {
                    if (originalCellsMap->GetValue(i) == pickedCellID) // pickedCellID here already contains the ID of the original parent cell
                        sel_primitivesRendered->SetValue(i, value);
                }
                sel_primitivesRendered->Modified();
            }
            
            HighlightElementsBySelection(pickedActorName);
            rw->Render();
        }
    }


    void VtkDisplay::deselectCells(vtkActor *actor)
    {
        vtkPointSet *data = vtkPointSet::SafeDownCast(actor->GetMapper()->GetInput());
        auto activeScalars = data->GetCellData()->GetScalars();

        vtkIdTypeArray *originalCellsMap = vtkIdTypeArray::SafeDownCast(data->GetCellData()->GetArray(OriginalCellIdsArrayName.data()));
        if (originalCellsMap != NULL) // if it is a mapped dataset, reset the original mesh as well
        {
            st->ObtainSelectionArrayCells(vtkPointSet::SafeDownCast(actor->GetMapper()->GetInputAlgorithm()->GetInputDataObject(0, 0)), true);
        }
        st->ObtainSelectionArrayCells(data, true)->Modified(); // call modified so that mapper knows he has to re-read the scalars during rendering
        // if visualization of selection was turned on before, turning back on again (it is turned off by using the other celldata array - originalCellIds).
        // TODO/NOTE - can we skip reseting of the selection arrays at all if SELECTED_PRIMITIVES is not an active scalar array? the logic being that
        // if it is not an active array, there is probably nothing selected in it...
        if (activeScalars && activeScalars->GetName() == SELECTED_PRIMITIVES)
            data->GetCellData()->SetActiveScalars(SELECTED_PRIMITIVES);
    }

    void VtkDisplay::SelectPoint(int pickPosition[2], PICK_APPENDING_STYLE append)
    {
        vtkIdType pickedCellID = rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).AttributeID;
        if (pickedCellID != -1) // is -1 in case of nothing being picked
        {
            // find the actor to which the cell belongs and turn on coloring by selection for it
            vtkSmartPointer<vtkActor> pickedActor = vtkActor::SafeDownCast(rw->scenePicker->GetPixelInformation((unsigned int *)pickPosition).Prop); // the parent prop
            vtkPointSet *data = vtkPointSet::SafeDownCast(pickedActor->GetMapper()->GetInput()); // get the dataset that was rendered
            std::string pickedActorName = "";
            for (auto it = actors.begin(); it != actors.end(); it++)
            {
                if (it->second == pickedActor)
                {
                    pickedActorName = it->first;
                    break;
                }
            }

            if (actorModes[pickedActorName] == DISPLAY_MODE::SELECTION_HIGHLIGHTERS) // do not pick on highlighters
                return;

            // find the ray intersection with the cell that was hit, then find which of those cells points is closest
            double ray1World[3];
            double ray2World[3];
            st->ComputePointInScreenRay(pickPosition[0], pickPosition[1], rw->GetRenderers()->GetFirstRenderer(), ray1World, ray2World);
            vtkIdType pickedPointID = st->FindClosestCellPointToRay(data, pickedCellID, ray1World, ray2World);
            if (pickedPointID == -1) return; // in case of some float precision error causes no hit, should not happen often
            // if the dataset has "originalPointsIds" array, it means it was mapped through a vtkDataSetSurfaceFilter (which is done for vtkUnstructuredGrids
            // in order to map 3D elements to 2D surfaces) and that means the IDs of the rendered mesh are not the same as the IDs in the orignial mesh -> need to be mapped
            vtkIdTypeArray *originalPointsMap = vtkIdTypeArray::SafeDownCast(data->GetCellData()->GetArray(OriginalPointIdsArrayName.data()));
            vtkIdType origPointID = pickedPointID;
            if (originalPointsMap != NULL)
            {
                origPointID = originalPointsMap->GetValue(pickedPointID);
                // take the input of the input algorithm (the vtkDataSetSurfaceFilter) - that is the actual original mesh
                data = vtkPointSet::SafeDownCast(pickedActor->GetMapper()->GetInputAlgorithm()->GetInputDataObject(0, 0));
            }

            bool reset = append == DESELECT_ACTOR || append == DESELECT_ALL;
            vtkSmartPointer<vtkSignedCharArray> sel_primitives = st->ObtainSelectionArrayPoints(data, reset);

            std::stringstream nameOfSpheres;
            nameOfSpheres << pickedActorName << "_point_"; // prefix of the name of point highlight actors of the picked actor
            std::string pointHighlightPrefix = nameOfSpheres.str();

            if (reset)
            {
                deselectPoints(pickedActor);
                // remove the highlight actors for points of the picked actor
                for (auto it = actorModes.begin(); it != actorModes.end(); it++)
                {
                    if (it->second == (unsigned int)DISPLAY_MODE::SELECTION_HIGHLIGHTERS)
                    {
                        auto res = std::mismatch(pointHighlightPrefix.begin(), pointHighlightPrefix.end(), it->first.begin()); // check if the nameOfSpheres is a prefix of name of the actor
                        // unless this actor is a highlighter of the actor that is being selected OR we have reseted the parent actor, remove it 
                        if (res.first == pointHighlightPrefix.end())
                        {
                            std::string nameToRemove = it->first;
                            it--; // we will remove an actor which will invalidate the iterator
                            RemoveActor(nameToRemove);
                        }
                    }
                }
            }

            // if the point is selected, deselect it, if it isn't, select it
            signed char value = sel_primitives->GetValue(origPointID) == IS_PRIMITIVE_SELECTED ? IS_NOT_PRIMITIVE_SELECTED : IS_PRIMITIVE_SELECTED;


            // if we need to reset all other actors, do it
            if (append == APPEND_ACTOR || append == DESELECT_ALL)
            {
                for (auto it = actorModes.begin(); it != actorModes.end(); it++)
                {
                    if (it->second == (unsigned int)DISPLAY_MODE::SELECTION_HIGHLIGHTERS)
                    {
                        auto res = std::mismatch(pointHighlightPrefix.begin(), pointHighlightPrefix.end(), it->first.begin()); // check if the nameOfSpheres is a prefix of name of the actor
                        // unless this actor is a highlighter of the actor that is being selected OR we have reseted the parent actor, remove it 
                        if (res.first != pointHighlightPrefix.end())
                        {
                            std::string nameToRemove = it->first;
                            it--; // we will remove an actor which will invalidate the iterator
                            RemoveActor(nameToRemove);
                        }
                    }
                    else if (it->first != pickedActorName) // if it is not a highlighter, deselect its point unless it is the picked actor
                        deselectPoints(actors[it->first]);            // TODO - optimize - very slow for GHBM - keep track of which parent actor has some points selected?
                }
            }

            sel_primitives->SetValue(origPointID, value); // mark the selected point in the selection array
            nameOfSpheres << pickedPointID;
            HighlightPoint(pickedActorName, pickedPointID); // TODO change color
            actorModes[nameOfSpheres.str()] = (unsigned int)DISPLAY_MODE::SELECTION_HIGHLIGHTERS; // HighlightPoint creates it in mode highlighters - change that
            if (value == IS_PRIMITIVE_SELECTED) // if the point is selected, color it by selection color, else remove it
            {
                selectedActors[actors[nameOfSpheres.str()]] = true;
                selectedActorHighlighting(true, actors[nameOfSpheres.str()]);
                SetObjectColor(nameOfSpheres.str(), _p_colorOfSelection); // set the selection color as the base color
            }
            else
                RemoveActor(nameOfSpheres.str());

            rw->Render();
        }
    }

    void VtkDisplay::deselectPoints(vtkActor *actor)
    {
        vtkPointSet *data = vtkPointSet::SafeDownCast(actor->GetMapper()->GetInput());
        auto activeScalars = data->GetPointData()->GetScalars();

        vtkIdTypeArray *originalPointsMap = vtkIdTypeArray::SafeDownCast(data->GetPointData()->GetArray(OriginalPointIdsArrayName.data()));
        if (originalPointsMap != NULL) // if it is a mapped dataset, reset the original mesh as well
        {
            st->ObtainSelectionArrayPoints(vtkPointSet::SafeDownCast(actor->GetMapper()->GetInputAlgorithm()->GetInputDataObject(0, 0)), true);
        }
        st->ObtainSelectionArrayPoints(data, true)->Modified(); // call modified so that mapper knows he has to re-read the scalars during rendering

    }

    void VtkDisplay::selectedActorHighlighting(bool on, vtkSmartPointer<vtkActor> actor)
    {
        auto actorsIterator = selectedActors.begin();
        bool singleActor = false;
        if (actor != 0)
        {
            actorsIterator = selectedActors.find(actor); // if the name is specified, start from it
            singleActor = true; // mark that the user wants to apply the changes to only one actor
        }
        float a, r, g, b; // prepare the selection color
        colorFormatTransferUINTtoFLOAT(_p_colorOfSelection, &a, &r, &g, &b);
        for (; actorsIterator != selectedActors.end(); actorsIterator++) // for each actor...if one was specified and was wrong, list will point to the end of actors -> loop will immediately terminate
        {
            actor = actorsIterator->first;
            if (on && actorsIterator->second)
            {
                actor->GetMapper()->SetScalarVisibility(0); // turn of scalar visualization
                // change the color. in case we want something more sophisticated, we will need a copy of the whole property and store it
                actor->GetProperty()->GetDiffuseColor(originalActorColor[actor].GetData()); // store the current color
                actor->GetProperty()->SetDiffuseColor(r, g, b); // write the selection color
            }
            else
            {
                actor->GetProperty()->SetDiffuseColor(originalActorColor[actor].GetData());
            }
            if (singleActor)
                break;
        }
    }

	void VtkDisplay::HighlightElementsBySelection(std::string name, vtkSmartPointer<vtkLookupTable> lut)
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
                    actorsMapper->SetLookupTable(highlights.CreateBinaryColorLUT( // ...set a lut with not-selected (0) color as the original color of the object and selected (1) as the color of selection
                        actorsIterator->second->GetProperty()->GetDiffuseColor()[0],
                        actorsIterator->second->GetProperty()->GetDiffuseColor()[1],
                        actorsIterator->second->GetProperty()->GetDiffuseColor()[2],
                        1, _p_colorOfSelection)); //create a new default one
			}
            else actorsMapper->SetLookupTable(lut); // use the specified one

            actorsMapper->SetScalarVisibility(1);
            actorsMapper->SetScalarModeToUseCellData();
            actorsMapper->GetInput()->GetCellData()->SetActiveScalars(SELECTED_PRIMITIVES);
            
            if (singleActor) // if some actor name was explicitly specified, process only it, i.e. return now
                return;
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
            vtkSmartPointer<vtkSignedCharArray> sel_primitives = st->ObtainSelectionArrayPoints(vtkPointSet::SafeDownCast(actors[name]->GetMapper()->GetInput()), false);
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
			nameOfSpheres << name << "_pointHighlights";
			AddVtkPointSet(appender->GetOutput(), nameOfSpheres.str(), DISPLAY_MODE::SELECTION_HIGHLIGHTERS, false);
			SetObjectColor(nameOfSpheres.str(), _p_colorOfSelection);

            resetCamera = false; // we don't want to reset the camera after adding the highlighters
            Refresh(); // we have added a new actor - need to re-setup the scene and re-render
		}
	}


    void VtkDisplay::HighlightPoint(std::string name, int pointID, double radius)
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
            for (int i = pointID; i < endCycle; i++)
            {
                std::stringstream nameOfSpheres;
                nameOfSpheres << name << "_point_" << i;
                if (actors.find(nameOfSpheres.str()) == actors.end()) // only create it if it does not exist yet
                {
                    double currPoint[3];
                    data->GetPoint(i, currPoint);
                    vtkSmartPointer<vtkActor> actor = highlights.point(currPoint[0], currPoint[1], currPoint[2]);
                    float r, g, b, a;
                    colorFormatTransferUINTtoFLOAT(_p_defaultHighlighterColor, &a, &r, &g, &b);
                    actor->GetProperty()->SetDiffuseColor(r, g, b); // set the default color
                    AddActor(actor, nameOfSpheres.str(), DISPLAY_MODE::SELECTION_HIGHLIGHTERS, false);

                    resetCamera = false; // we don't want to reset the camera after adding the highlighters
                    Refresh(); // we have added a new actor - need to re-setup the scene and re-render
                }
            }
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
			SetObjectColor(it->first, vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), vtkMath::Random(.4, 1.0), 1);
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


}

