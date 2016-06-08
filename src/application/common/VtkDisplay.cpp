#include "VtkDisplay.h"
#include "hbm/FEModelVTK.h"

#include "message.h"
#include "logging.h"
#include "Context.h"
#include "VtkMouseInteract.h"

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
#include <vtkSignedCharArray.h>
#include <vtkAppendPolyData.h>


//Area picking
#include <vtkExtractGeometry.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkPlanes.h>
#include <vtkGeometryFilter.h>
#include <vtkAppendFilter.h>

#include <vtkCell.h>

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

    void VtkDisplay::RemoveActor(std::string const& name) {
        if (actors[name]) {
            rw->GetRenderers()->GetFirstRenderer()->RemoveActor(actors[name]);
            actors.erase(name);
            actorModes.erase(name);
        }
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
        selectedActors[actor] = false; // set it as not selected
        actor->GetProperty()->GetDiffuseColor(originalActorColor[actor].GetData()); // store the original color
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

    void VtkDisplay::SelectActor(vtkSmartPointer<vtkActor> actor, bool select)
    {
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
            if (select && !actorsIterator->second)
            {
                actorsIterator->second = true; // mark the selection
                // change the color. in case we want something more sophisticated, we will need a copy of the whole property and store it
                actorsIterator->first->GetProperty()->GetDiffuseColor(originalActorColor[actorsIterator->first].GetData()); // store the current color
                float a, r, g, b;
                colorFormatTransferUINTtoFLOAT(_p_colorOfSelection, &a, &r, &g, &b);
                actorsIterator->first->GetProperty()->SetDiffuseColor(r, g, b); // write the selection color
            }
            else // deselecting - restore the original color
            {
                actorsIterator->second = false; // mark the deselection
                actorsIterator->first->GetProperty()->SetDiffuseColor(originalActorColor[actorsIterator->first].GetData());
            }

            if (singleActor) // if some actor name was explicitly specified, process only it, i.e. return now
                break;
        }

        rw->Render();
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
                    actorsMapper->SetLookupTable(highlights.CreateBinaryColorLUT(0.9, 0.9, 0.9, 1, _p_colorOfSelection)); //create a new default one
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
            double *defaultColor = actors["full_model"]->GetProperty()->GetDiffuseColor();
            ctf->SetAboveRangeColor(defaultColor[0], defaultColor[1], defaultColor[2]);
            ctf->SetBelowRangeColor(defaultColor[0], defaultColor[1], defaultColor[2]);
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
                

                // Get the fem models in the scene and browse through them 
                HumanBodyModel* m_hbm = &Context::instance().project().model();
                FEModel& fem = m_hbm->fem();

                auto map = fem.getFEModelVTK()->getVTKEntityMesh();

                for (auto it = map->begin(); it != map->end(); it++)
                {
                    //Compute quality for current mesh
                    fem.getFEModelVTK()->computeMeshQuality(indexMetricFunctionUsed, it->first);
                    //Color the mesh according to quality values
                    ColorElementsByQuality(it->first, ctf);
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


    /// <summary>
    /// This function is used to illustrate the quality cells of a mesh
    /// </summary>
    /// <param name="name">The name of the model. If a model with this name is not found in this VtkDisplay, nothing will happen.</param>
    /// <param name="lut">The name of the look up table. Determines the color value for the quality range. If null a bicolor look up table will be created</param>
    void VtkDisplay::ColorElementsByQuality(std::string name,  vtkSmartPointer<vtkScalarsToColors> ctf)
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
            if (ctf == NULL) // if lut has not been specified...
            {
                if (actorsMapper->GetLookupTable() == NULL) // ...and the model does not have any assigned
                    actorsMapper->SetLookupTable(highlights.CreateBinaryColorLUT(0.9, 0.9, 0.9, 1, _p_colorOfSelection)); //create a new default one
            }
            else actorsMapper->SetLookupTable(ctf); // use the specified one
            
            actorsMapper->SetScalarVisibility(1);
            actorsMapper->SetScalarModeToUseCellData();
            actorsMapper->GetInput()->GetCellData()->SetActiveScalars("Quality");

            vtkSmartPointer<vtkSignedCharArray> qual = vtkSelectionTools::ObtainSelectionArrayCells(vtkPointSet::SafeDownCast(actors[name]->GetMapper()->GetInput()), false);

            if (singleActor) // if some actor name was explicitly specified, process only it, i.e. return now
                return;
        }
    }
}

