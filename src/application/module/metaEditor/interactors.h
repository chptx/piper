#ifndef INTERACTORS_H_
#define INTERACTORS_H_

#include "common/message.h"
#include "common/Context.h"
#include "draw.h"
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

using namespace piper::hbm;

namespace piper {
#pragma region Interactors

	class MousePicking : public vtkInteractorStyleTrackballCamera
	{
	public:
		static MousePicking* New();
		vtkTypeMacro(MousePicking, vtkInteractorStyleTrackballCamera)

		MousePicking();
		virtual ~MousePicking();

		virtual void OnLeftButtonDown();
		virtual void OnLeftButtonUp();
		virtual void OnRightButtonDown();
		virtual void OnRightButtonUp();
		virtual void OnMiddleButtonDown();
		virtual void OnMiddleButtonUp();


		//Functions for Picking
		void setPickingType(SELECTION_TARGET target);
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
		SELECTION_TARGET targetType;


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

		Draw draw;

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

	// Define interaction style
	class InteractStyle : public vtkInteractorStyleRubberBandPick
	{
	public:
		static InteractStyle* New();
		vtkTypeMacro(InteractStyle, vtkInteractorStyleRubberBandPick);
		InteractStyle();
		virtual void OnLeftButtonUp();
		void SetPoints(vtkSmartPointer<vtkPolyData> points);

	private:
		vtkSmartPointer<vtkPolyData> Points;
		vtkSmartPointer<vtkActor> SelectedActor;
		vtkSmartPointer<vtkDataSetMapper> SelectedMapper;

	};

#pragma endregion 

}

#endif