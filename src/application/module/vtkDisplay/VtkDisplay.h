#include <QObject>
#include <QString>
#include <qqmlapplicationengine>
#include <vtkPointSet.h>
#include <vtkSmartPointer.h>
#include <vtkRenderWindow.h>

namespace piper {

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


protected:
	/// <summary>
	/// Creates an actor for the model and add it to the current render window.
	/// If the window is not initialized, initialize() is called. If you want custom initialization, do it before calling this.
	/// </summary>
	/// <param name="model">The model.
	/// vtkPointSet includes vtkPolyData, vtkUnstructuredGrid and other common geometry representation classes.</param>
	void addVtkPointSetActor(vtkPointSet *model);

	/// <summary>
	/// Creates a new rw if it is not existent yet and creates a new renderer and default interactor
	/// </summary>
	void initialize();

	vtkSmartPointer<vtkRenderWindow> rw; // the window used for current rendering

public slots:
    void display();
    void displayfromHBM();
	void displayEntity();
	
	/// <summary>
	/// Displays a vtk structure.
	/// </summary>
	/// <param name="model">The model. 
	/// vtkPointSet includes vtkPolyData, vtkUnstructuredGrid and other common geometry representation classes.</param>
	void displayVtk(vtkPointSet *model);
	
	/// <summary>
	/// Explicitly starts rendering loop
	/// </summary>
	void render();
	

};


} // namespace piper
