#ifndef PIPER_INTERACTORS_H_
#define PIPER_INTERACTORS_H_

#ifdef WIN32
#	ifdef pipercommon_EXPORTS
#		define PIPERCOMMON_EXPORT __declspec( dllexport )
#	else
#		define PIPERCOMMON_EXPORT __declspec( dllimport )
#	endif
#else
#	define PIPERCOMMON_EXPORT
#endif


#include "message.h"
#include "Context.h"
#include "VtkDisplayHighlighters.h"
#include <vtkObjectFactory.h>
#include <vtkRenderer.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkDataSetMapper.h>
#include <vtkPolyDataMapper.h>
#include <vtkPropPicker.h>
#include <vtkCellPicker.h>

#include <vtkSphereSource.h>

#include <vtkMath.h>
#include <vtkActor.h>
#include <vtkProperty.h>

#include <vtkCellArray.h>
#include <vtkPoints.h>
#include <vtkPolyLine.h>
#include <vtkPolyData.h>
#include <vtkMultiBlockDataSet.h>
//Area picking
#include <vtkInteractorStyleRubberBandPick.h>
#include <vtkAreaPicker.h>
#include <vtkExtractGeometry.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkPlanes.h>

#include <QVTKInteractor.h>

// For vtkBoxWidget2:
#include <vtkBoxWidget2.h>
#include <vtkBoxRepresentation.h>
#include <vtkCommand.h>
#include <vtkTransform.h>

namespace piper {
    
    /// <summary>
    /// Interactor style for basic mouse picking of elements, points and whole meshes.
    /// </summary>
    /// <seealso cref="vtkInteractorStyleTrackballCamera" />
    class PIPERCOMMON_EXPORT vtkMousePickStylePIPER : public vtkInteractorStyleTrackballCamera
	{
	public:
        static vtkMousePickStylePIPER* New();
        vtkTypeMacro(vtkMousePickStylePIPER, vtkInteractorStyleTrackballCamera)

            vtkMousePickStylePIPER();
        virtual ~vtkMousePickStylePIPER();

		virtual void OnLeftButtonDown();
		virtual void OnLeftButtonUp();
		virtual void OnRightButtonDown();
		virtual void OnRightButtonUp();
		virtual void OnMiddleButtonDown();
		virtual void OnMiddleButtonUp();


		//Functions for Picking
		void setPickingType(hbm::SELECTION_TARGET target);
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

		//metaEditor
		std::vector<vtkSmartPointer<vtkCellPicker>> getSelectedElements();
		std::vector<vtkSmartPointer<vtkActor>> getSelectedActors();
		vtkSmartPointer<vtkActor> selectedActor;

	private:
		vtkActor    *LastPickedActor;
		vtkProperty *LastPickedProperty;
		hbm::SELECTION_TARGET targetType;


		vtkSmartPointer<vtkPolyData> Data;
		vtkSmartPointer<vtkDataSetMapper> selectedMapper;

		std::map<std::string, std::string> actionBinding; // a map that binds mouse/keyboard buttons to actions
		
		//MetaEditor
		unsigned int NumberOfClicks;
		int PreviousPosition[2];
		int ResetPixelDistance;

		std::vector<vtkSmartPointer<vtkCellPicker>> selectedElements;
		std::vector<vtkSmartPointer<vtkActor>> selectedPoints;
		vtkSmartPointer<vtkActorCollection> selectedActors = vtkSmartPointer<vtkActorCollection>::New();
		vtkSmartPointer<vtkPolyData> Points;
		vtkSmartPointer<vtkDataSetMapper> SelectedMapper;

        VtkDisplayHighlighters draw;

		struct point{
			double cords[3];
		};

		struct element {
			int Type;
			std::vector <point> Points;
		};

		std::vector<element> activeElements;
	};

	class vtkBoxCallback : public vtkCommand
	{
	public:
		static vtkBoxCallback *New()
		{
			return new vtkBoxCallback;
		}

		vtkSmartPointer<vtkActor> m_actor;

		void SetActor(vtkSmartPointer<vtkActor> actor)
		{
			m_actor = actor;
		}

		virtual void Execute(vtkObject *caller, unsigned long, void*)
		{
			vtkSmartPointer<vtkBoxWidget2> boxWidget =
				vtkBoxWidget2::SafeDownCast(caller);

			vtkSmartPointer<vtkTransform> t =
				vtkSmartPointer<vtkTransform>::New();

			vtkBoxRepresentation::SafeDownCast(boxWidget->GetRepresentation())->GetTransform(t);
			this->m_actor->SetUserTransform(t);
		}

		vtkBoxCallback(){}
	};
	
    /// <summary>
    /// Interactor style for rectangle (rubber band) picking.
    /// </summary>
    /// <seealso cref="vtkInteractorStyleRubberBandPick" />
    class vtkRubberBandPickStylePIPER : public vtkInteractorStyleRubberBandPick
	{
	public:
        static vtkRubberBandPickStylePIPER* New();
        vtkTypeMacro(vtkRubberBandPickStylePIPER, vtkInteractorStyleRubberBandPick);
        vtkRubberBandPickStylePIPER();
		virtual void OnLeftButtonUp();
		void SetPoints(vtkSmartPointer<vtkPolyData> points);

	private:
		vtkSmartPointer<vtkPolyData> Points;
		vtkSmartPointer<vtkActor> SelectedActor;
		vtkSmartPointer<vtkDataSetMapper> SelectedMapper;

	};

}

#endif //PIPER_INTERACTORS_H_