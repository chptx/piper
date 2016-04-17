#include "draw.h"

#include "common/message.h"
#include "common/Context.h"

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

#include <vtkCellArray.h>
#include <vtkPoints.h>
#include <vtkPolyLine.h>
#include <vtkPolyData.h>

//Area picking
#include <vtkInteractorStyleRubberBandPick.h>
#include <vtkAreaPicker.h>
#include <vtkExtractGeometry.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkPlanes.h>
#include <vtkGeometryFilter.h>
#include <vtkAppendFilter.h>
#include <vtkTransform.h>
#include <vtkPlaneSource.h>
#include <vtkPlane.h>
#include <vtkCutter.h>
#include <vtkCubeSource.h>
#include <vtkPolygon.h>
namespace piper {
	void Draw::plane(vtkSmartPointer<vtkRenderWindow> rw, piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir){

		// Create a plane
		vtkSmartPointer<vtkPlaneSource> planeSource = vtkSmartPointer<vtkPlaneSource>::New();
		planeSource->SetCenter(nodeorigin.getCoordX(), nodeorigin.getCoordY(), nodeorigin.getCoordZ());
		planeSource->SetPoint1(nodefirstdir.getCoordX(), nodefirstdir.getCoordY(), nodefirstdir.getCoordZ());
		planeSource->SetPoint2(nodeseconddir.getCoordX(), nodeseconddir.getCoordY(), nodeseconddir.getCoordZ());

		planeSource->SetXResolution(1000);
		planeSource->SetYResolution(1000);

		planeSource->Update();

		vtkPolyData* plane = planeSource->GetOutput();

		// Create a mapper and actor
		vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
#if VTK_MAJOR_VERSION <= 5
		mapper->SetInput(plane);
#else
		mapper->SetInputData(plane);
#endif

		vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
		actor->SetMapper(mapper);
		actor->GetProperty()->SetOpacity(0.5);
		// Add the actors to the scene
		rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);

		// Render and interact
		rw->Render();
	}

	void Draw::frame(vtkSmartPointer<vtkRenderWindow> rw, piper::hbm::Node nodeorigin, piper::hbm::Node nodefirstdir, piper::hbm::Node nodeseconddir){

		vtkSmartPointer<vtkTransform> transform = vtkSmartPointer<vtkTransform>::New();
		transform->Translate(nodeorigin.getCoordX(), nodeorigin.getCoordY(), nodeorigin.getCoordZ());

		vtkSmartPointer<vtkAxesActor> axes = vtkSmartPointer<vtkAxesActor>::New();

		// The axes are positioned with a user transform
		axes->SetUserTransform(transform);

		// axis label		
		axes->SetXAxisLabelText("");
		axes->SetYAxisLabelText("");
		axes->SetZAxisLabelText("");

		double v[3] = { 200.0, 200.0, 200.0 };
		axes->SetTotalLength(v);

		rw->GetRenderers()->GetFirstRenderer()->AddActor(axes);
		rw->Render();
	}

	void Draw::cube(vtkSmartPointer<vtkRenderWindow> rw, double center[3]){

		// Create a cube.
		vtkSmartPointer<vtkCubeSource> cubeSource =
			vtkSmartPointer<vtkCubeSource>::New();

		cubeSource->SetCenter(center);

		cubeSource->SetXLength(100);
		cubeSource->SetYLength(100);
		cubeSource->SetZLength(100);
		cubeSource->Update();
		cout << "Cells: " << cubeSource->GetOutput()->GetNumberOfCells() << "\n";
		cout << "Points: " << cubeSource->GetOutput()->GetNumberOfPoints() << "\n";
		for (int i = 0; i < 24; i++){
			cout << "Point " << i + 1 << " :: " << cubeSource->GetOutput()->GetPoint(i)[0] << ", " << cubeSource->GetOutput()->GetPoint(i)[1] << ", " << cubeSource->GetOutput()->GetPoint(i)[2] << "\n";
		}
		// Create a mapper and actor.
		vtkSmartPointer<vtkPolyDataMapper> mapper =
			vtkSmartPointer<vtkPolyDataMapper>::New();
		mapper->SetInputConnection(cubeSource->GetOutputPort());

		vtkSmartPointer<vtkActor> actor =
			vtkSmartPointer<vtkActor>::New();
		actor->SetMapper(mapper);
		actor->GetProperty()->SetOpacity(0.5);
		rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);
		rw->Render();
	}

	vtkSmartPointer<vtkActor> Draw::point(vtkSmartPointer<vtkRenderWindow> rw, double x, double y, double z, double radius){
		// Create a sphere
		vtkSmartPointer<vtkSphereSource> sphereSource = vtkSmartPointer<vtkSphereSource>::New();
		sphereSource->SetCenter(x, y, z);
		sphereSource->SetRadius(radius);

		vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
		mapper->SetInputConnection(sphereSource->GetOutputPort());

		vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
		actor->SetMapper(mapper);

		// Setup render window, renderer, and interactor
		rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);

		rw->Render();

		return actor;
	}

	vtkSmartPointer<vtkActor> Draw::polyLine(vtkSmartPointer<vtkRenderWindow> rw, vtkSmartPointer<vtkPoints> points){

		vtkSmartPointer<vtkPolyLine> polyLine = vtkSmartPointer<vtkPolyLine>::New();
		polyLine->GetPointIds()->SetNumberOfIds(points->GetNumberOfPoints());
		for (unsigned int k = 0; k < points->GetNumberOfPoints(); k++)
		{
			polyLine->GetPointIds()->SetId(k, k);
		}

		// Create a cell array to store the lines in and add the lines to it
		vtkSmartPointer<vtkCellArray> cells = vtkSmartPointer<vtkCellArray>::New();
		cells->InsertNextCell(polyLine);

		// Create a polydata to store everything in
		vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();

		// Add the points to the dataset
		polyData->SetPoints(points);

		// Add the lines to the dataset
		polyData->SetLines(cells);

		// Setup actor and mapper
		vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
#if VTK_MAJOR_VERSION <= 5
		mapper->SetInput(polyData);
#else
		mapper->SetInputData(polyData);
#endif
		vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
		actor->SetMapper(mapper);

		// Setup render window, renderer, and interactor
		rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);

		rw->Render();

		return actor;
	}

	vtkSmartPointer<vtkActor> Draw::polygon(vtkSmartPointer<vtkRenderWindow> rw, vtkSmartPointer<vtkPoints> pts){
		// Create a polygon
		vtkSmartPointer<vtkPolygon> polygon = vtkSmartPointer<vtkPolygon>::New();
		int nbPoints = pts->GetNumberOfPoints();
		polygon->GetPointIds()->SetNumberOfIds(nbPoints);
		for (int i = 0; i < nbPoints; i++){
			polygon->GetPointIds()->SetId(i, i);
		}

		// Add the polygon to a list of polygons
		vtkSmartPointer<vtkCellArray> polygons = vtkSmartPointer<vtkCellArray>::New();
		polygons->InsertNextCell(polygon);

		// Create a PolyData
		vtkSmartPointer<vtkPolyData> polyData = vtkSmartPointer<vtkPolyData>::New();
		polyData->SetPoints(pts);
		polyData->SetPolys(polygons);

		// Create a mapper and actor
		vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
#if VTK_MAJOR_VERSION <= 5
		mapper->SetInput(polyData);
#else
		mapper->SetInputData(polyData);
#endif

		vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
		actor->SetMapper(mapper);
		actor->GetProperty()->SetColor(1.0, 0, 0);
		rw->GetRenderers()->GetFirstRenderer()->AddActor(actor);

		return actor;
	}
}