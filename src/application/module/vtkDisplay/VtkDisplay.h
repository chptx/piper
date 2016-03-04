#ifndef VTKDISPLAY_PIPER_H
#define VTKDISPLAY_PIPER_H

#include <QObject>
#include <QString>
#include <QQmlApplicationEngine>
#include <vtkPointSet.h>
#include <vtkSmartPointer.h>
#include <vtkRenderWindow.h>
#include <vtkActor.h>
#include <string>
#include <boost/container/map.hpp>
#include "lib/hbm/vtkSelectionTools.h"
namespace piper {

#define ELEM_COLOR_INDEX_ARRAY "elemColorIndex"

/** @brief 	A class for visualization of multiple named vtkDataSet models.
 * 
 * @author Thomas Lemaire @date 2014, Tomas Janak @date 2016, Sukhraj Singh @date 2016
 */
class VtkDisplay : public QObject
{
    Q_OBJECT

public:
    VtkDisplay();


    static QObject* qmlRootObjectPtr;

	/// <summary>
	/// Creates an actor for the model and add it to the current render window.
	/// If the window is not initialized, initializeNoQT() is called. If you want custom initialization, do it before calling this.
	/// </summary>
	/// <param name="model">The model.
	/// vtkPointSet includes vtkPolyData, vtkUnstructuredGrid and other common geometry representation classes.</param>
	/// <param name="name">Name of the model that you want to be visible in the GUI. Uniqueness is not checked here.</param>
	void AddVtkPointSet(vtkPointSet *model, std::string name); 
	
	/// <summary>
	/// Creates an actor for the model and add it to the current render window.
	/// If the window is not initialized, initializeNoQT() is called. If you want custom initialization, do it before calling this.
	/// </summary>
	/// <param name="model">The model.
	/// vtkPointSet includes vtkPolyData, vtkUnstructuredGrid and other common geometry representation classes.</param>
	/// <param name="lut">The look up table for colors. The colors must be already set as a scalar array named "elemColorIndex" (ELEM_COLOR_INDEX_ARRAY)
	/// in the mesh. The values of the scalar array are indices into the lut, which contains different colors to use for coloring the elements.</param>
	/// <param name="name">Name of the model that you want to be visible in the GUI. Uniqueness is not checked here.</param>
	void AddVtkPointSet(vtkPointSet *model, vtkLookupTable *lut, std::string name);
	
	/// <summary>
	/// Sets the diffuse color of the object and opacity.
	/// </summary>
	/// <param name="name">The name of the object.</param>
	/// <param name="r">The r channel of the color in the range of 0 to 1.</param>
	/// <param name="g">The g channel of the color in the range of 0 to 1.</param>
	/// <param name="b">The b channel of the color in the range of 0 to 1.</param>
	/// <param name="a">The opacity channel of the color in the range of 0 (fully transparent) to 1 (opaque). Default opaque.</param>
	void SetObjectColor(std::string name, float r, float g, float b, float a = 1);
	
	/// <summary>
	/// Sets the diffuse color of the object and opacity.
	/// </summary>
	/// <param name="name">The name of the object.</param>
	/// <param name="color">The color in the UINT 4x8-bit format.</param>
	void SetObjectColor(std::string name, unsigned int color)
	{
		float r, g, b, a;
		piper::hbm::colorFormatTransferUINTtoFLOAT(color, &a, &r, &g, &b);
		SetObjectColor(name, r, g, b, a);
	}
	
	/// <summary>
	/// Sets everything that is neccessary for a given model for its cells to be rendered according to the SELECTED_PRIMITIVES array.
	/// Note that if the SELECTED_PRIMITIVES array for cells is not present, nothing will happen.
	/// </summary>
	/// <param name="name">The name of the model. If a model with this name is not found in this VtkDisplay, nothing will happen.</param>
	/// <param name="lut">A binary LUT with the color mapping you want to use.
	/// If the model does not have any LUT assigned and you do not provide one, a default one will be created, using the colorOfSelection.
	/// </param>
	void ColorElementsBySelection(std::string name, vtkSmartPointer<vtkLookupTable> lut = 0);

	/// <summary>
	/// Creates a small sphere around each selected point, according to the SELECTED_PRIMITIVES array, and set it for rendering.
	/// Note that if the SELECTED_PRIMITIVES array for cells is not present, nothing will happen.
	/// </summary>
	/// <param name="name">The name of the model. If a model with this name is not found in this VtkDisplay, nothing will happen.</param>
	/// <param name="radius">The size of the sphere for each point.</param>
	void HighlightSelectedPoints(std::string name, double radius);

	/// <summary>
	/// Starts a blocking rendering loop (application will halt until the render window is closed) in a vtk context (no QT).
	/// </summary>
	void StartNoQT();
	
	/// <summary>
	/// Starts a rendering loop in the Qt context.
	/// </summary>
	void Start();

	/// <summary>
	/// Forces the display to render its content.
	/// </summary>
	void Refresh();

protected:

	bool isInitialized = false; // tracks whether the render and interactors were initialized
	boost::container::map<std::string, vtkSmartPointer<vtkActor>> actors; // map of all actors involved in the current scene, mapped by name specified during insertion

	// color by which to mark selected features in the ARGB 32-bit format, default green - 00DD00
	unsigned int colorOfSelection = 0xFF00DD00;
	vtkSmartPointer<hbm::vtkSelectionTools> st;

	/// <summary>
	/// Creates a new rw if it is not existent yet and creates a new renderer and QTVTKInteractor
	/// </summary>
	void initialize();

	/// <summary>
	/// Creates a new rw if it is not existent yet and creates a new renderer and default interactor
	/// </summary>
	void initializeNoQT();

	/// <summary>
	/// Explicitly starts rendering loop. Assumes QT is not used to control the rendering loop
	/// </summary>
	void render();
		
	/// <summary>
	/// Adds the actor to the scene - stores it in the actors map and interconnects it with the rendering pipeline (adds it to the default renderer).
	/// </summary>
	/// <param name="actor">The actor to be added.</param>
	/// <param name="name">The name of the actor as you want it to appear in the GUI. Should be unique, otherwise it will rewrite other actor.</param>
	void addActorToScene(vtkActor *actor, std::string name);

	vtkSmartPointer<vtkRenderWindow> rw; // the window used for current rendering

public slots:

	// deprecated
    void display();

	// displayes whole hbm
    void displayfromHBM();
	// displays one selected entity
	void displayEntity();
	// converts the hbm into a set of entities, displays each in a different color
	void displayEntitybasedHBM();

	void displayLandmarks();

};


} // namespace piper

#endif //VTKDISPLAY_PIPER_H
