#ifndef VTKDISPLAY_PIPER_H
#define VTKDISPLAY_PIPER_H

#include <QObject>
#include <QString>
#include <QtQml/qqmlapplicationengine.h>
#include <vtkPointSet.h>
#include <vtkSmartPointer.h>
#include <vtkRenderWindow.h>
#include <vtkActor.h>
#include <string>
#include <boost/container/map.hpp>

namespace piper {

#define ELEM_COLOR_INDEX_ARRAY "elemColorIndex"

/** @brief Info module.
 *
 * @author Thomas Lemaire @date 2014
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
	/// <param name="lut">The look up table for colors. The colors must be already set as a scalar array named ELEM_COLOR_INDEX_ARRAY
	/// in the mesh. The values of the scalar array are indices into the lut, which contains different colors to use for coloring the elements.</param>
	/// <param name="name">Name of the model that you want to be visible in the GUI. Uniqueness is not checked here.</param>
	void AddVtkPointSet(vtkPointSet *model, vtkLookupTable *lut, std::string name);

	/// <summary>
	/// Starts a blocking rendering loop (application will halt until the render window is closed).
	/// </summary>
	void Start();

protected:

	bool isInitialized = false; // tracks whether the render and interactors were initialized
	boost::container::map<std::string, vtkSmartPointer<vtkActor>> actors; // map of all actors involved in the current scene, mapped by name specified during insertion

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

	vtkSmartPointer<vtkRenderWindow> rw; // the window used for current rendering

public slots:
    void display();
    void displayfromHBM();
	void displayEntity();

};


} // namespace piper

#endif //VTKDISPLAY_PIPER_H
