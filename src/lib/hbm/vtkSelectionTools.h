#ifndef PIPER_VTK_SELECTIONTOOLS_H
#define PIPER_VTK_SELECTIONTOOLS_H

#ifdef WIN32
#	ifdef hbm_EXPORTS
#		define HBM_EXPORT __declspec( dllexport )
#	else
#		define HBM_EXPORT __declspec( dllimport )
#	endif
#else
#	define HBM_EXPORT
#endif

#include "vtkExtractSelection.h"
#include "vtkSmartPointer.h"
#include "vtkDataSetAlgorithm.h"
#include "Node.h"
#include "VTK_FEModel.h"
#include "vtkRenderer.h"

namespace piper {
	namespace hbm {

		/// Defines what type of primitives to take into account for selection.
		/// Use bitwise "or" to combine selection modes or other bitwise operations to get what you need.
		/// E.g. (SELECTION_TARGET::NODES | SELECTION_TARGET::FACES) will activate selection of both faces and vertices.
		enum class SELECTION_TARGET {
			NODES=1, // nodes will be marked as selected
			FACES=2, // faces will be marked as selected - for 2D elements is equal to selecting ELEMENTS, for 3D elements, this can select only a part of the element
			ELEMENTS=4, // whole elements will be marked - for 2D this is equal to selecting FACES
			ENTITIES=8 // processes an ELEMENTS selection and then marks each whole entity that includes at least one of the selected elements
		};

		/*
		* A compilation of tools for selecting a subset of primitives from a FE mesh.
		* A primitive in this context can be a node, element, landmark, frame etc. etc. - any part of the mesh that can be visualized.
		*
		* @author Tomas Janak
		* @date 2016
		*/
		class HBM_EXPORT vtkSelectionTools : public vtkDataSetAlgorithm
		{
		public:
			
			static vtkSelectionTools *New();
			vtkTypeMacro(vtkSelectionTools, vtkAlgorithm);
			
			/// <summary>
			/// Clears all the selection results.
			/// </summary>
			/// <param name="alsoResetInData">If set to <c>true</c>, all the data connected to 
			/// all the previous selection querries will be have their "selected" flags reset,
			/// i.e. all nodes and elements will be marked as not selected. False by default.</param>
			void ResetResults(bool alsoResetData = false);

			
			/// <summary>
			/// Performs the selection.
			/// </summary>
			void Update();
			
			/// <summary>
			/// Selects what is inside a given rectangle on a screen in the data and marks it in the SELECTED_PRIMITIVES (macro defined in VTK_FEModel.h) scalar array.
			/// </summary>
			/// <param name="data">The data which to search.</param>
			/// <param name="ren">The renderer that was used to render the data and the selection rectangle.</param>
			/// <param name="topLeftCorner">The top left corner of the search rectangle in screen coordinates of the renderer.</param>
			/// <param name="width">The width of the rectangle.</param>
			/// <param name="height">The height of the rectangle.</param>		
			static void SelectByRectangle(vtkPointSet *data, vtkRenderer *ren, double topLeftCorner[2], double width, double height) {} //TODO - implement


		protected:
			
			vtkSelectionTools();
			~vtkSelectionTools();

			/// <summary>
			/// Selects everything inside a box. Writes the result to the output variable.
			/// </summary>
			/// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
			/// <param name="axesEnpoints">Another three points, each effectively being an endpoint of one of the edges connected to origin.</param>
			void selectByOrientedBox(double origin[3], double axesEnpoints[3][3]);

			vtkSmartPointer<vtkExtractSelection> output; // a concatenation of results of all the result querries since the last ResetResults() call
			SELECTION_TARGET targetType; // type of the primitives that the user wants to select
		};
	}
}

#endif // PIPER_VTK_SELECTIONTOOLS_H