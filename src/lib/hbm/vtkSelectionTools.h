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
#include "vtkPointSetAlgorithm.h"
#include "Node.h"
#include "FEModelVTK.h"
#include "vtkRenderer.h"
#include <vtkLookupTable.h>
#include <vtkIntArray.h>
#include <vtkFloatArray.h>

// macro for naming the scalar array (vtkSignedCharArray) with boolean flags denoting which nodes/elements are selected (1)
// and which are not (-1). The name is the same as the vtk selection filters use
#define SELECTED_PRIMITIVES "vtkInsidedness" 
#define IS_PRIMITIVE_SELECTED 1
#define IS_NOT_PRIMITIVE_SELECTED -1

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
		class HBM_EXPORT vtkSelectionTools : public vtkPointSetAlgorithm
		{
		public:
			
			static vtkSelectionTools *New();
			vtkTypeMacro(vtkSelectionTools, vtkPointSetAlgorithm);
			
			/// <summary>
			/// Clears all the selection results.
			/// </summary>
			/// <param name="alsoResetInData">If set to <c>true</c>, all the data connected to 
			/// all the previous selection querries will be have their "selected" flags reset,
			/// i.e. all nodes and elements will be marked as not selected. False by default.</param>
			void ResetResults(bool alsoResetData = false);
			
			/// <summary>
			/// Selects what is inside a given rectangle on a screen in the data and marks it in the SELECTED_PRIMITIVES scalar array.
			/// </summary>
			/// <param name="data">The data which to search.</param>
			/// <param name="ren">The renderer that was used to render the data and the selection rectangle.</param>
			/// <param name="topLeftCorner">The top left corner of the search rectangle in screen coordinates of the renderer.</param>
			/// <param name="width">The width of the rectangle.</param>
			/// <param name="height">The height of the rectangle.</param>		
			static void SelectByRectangle(vtkPointSet *data, vtkRenderer *ren, double topLeftCorner[2], double width, double height) {} //TODO - implement



			/// <summary>
			/// Selects everything of the input data that is inside of a given box . Writes the result to the SELECTED_PRIMITIVES scalar arrays.
			/// </summary>
			/// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
			/// <param name="axes">Axis vectors, each effectively representing an endpoint (origin+axes[i]=endpoint) of one of the edges connected to origin.</param>
			void SelectByOrientedBox(double origin[3], double axes[3][3]);
			
			/// <summary>
			/// Creates a visualizable representation of a bounding box.
			/// </summary>
			/// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
			/// <param name="axes">Axis vectors, each effectively representing an endpoint (origin+axes[i]=endpoint) of one of the edges connected to origin.</param>
			/// <param name="output">The polydata that will containt the box' geometry.</param>
			static void GeneratePolygonOBBRepresentation(double origin[3], double axes[3][3], vtkSmartPointer<vtkPolyData> output);


			/// <summary>
			/// Creates a color look-up table for only two colors - useful for color-coding boolean scalar data.
			/// Colors are floats in the 0 (dark) - 1 (light) range.
			/// </summary>
			/// <param name="r1">Red channel for the first value.</param>
			/// <param name="g1">Green channel for the first value.</param>
			/// <param name="b1">Blue channel for the first value.</param>
			/// <param name="r2">Red channel for the second value.</param>
			/// <param name="g2">Green channel for the second value.</param>
			/// <param name="b2">Blue channel for the second value.</param>
			/// <param name="value1">The "key" value associated with the first color. Default 0 ("false").</param>
			/// <param name="value1">The "key" value associated with the second color. Default 1 ("true").</param>
			/// <returns>The created look-up table.</returns>
			vtkSmartPointer<vtkLookupTable> CreateBinaryColorLUT(float r1, float g1, float b1, float r2, float g2, float b2, int value1 = 0, int value2 = 1);

			/// <summary>
			/// Creates a color look-up table for color coding scalar data.
			/// Colors are floats in the 0 (dark) - 1 (light) range.
			/// The size of the lut is deduced from the size of the color parameter (colors->GetNumberOfTuples()).
			/// </summary>
			/// <param name="colors">The colors, each item must be a quadruple of r,g,b,a for the particular color
			/// (use setNumberOfComponents(4) and then fill the array with 4-tuples.).</param>
			/// <param name="values">The "key" values to map the colors.</param>
			/// <returns>The created look-up table.</returns>
			vtkSmartPointer<vtkLookupTable> CreateColorLUT(vtkFloatArray *colors, vtkIntArray *values);



		protected:
			
			vtkSelectionTools();
			~vtkSelectionTools();


			// Description:
			// This is called by the superclass.
			// This is the method you should override.
			int RequestDataObject(vtkInformation* request,
				vtkInformationVector** inputVector,
				vtkInformationVector* outputVector);

			// Description:
			// This is called by the superclass.
			// This is the method you should override.
			int RequestData(vtkInformation*,
				vtkInformationVector**,
				vtkInformationVector*) {
				return 1;
			};

			// Description:
			// This is called by the superclass.
			// This is the method you should override.
			int ExecuteInformation(vtkInformation*,
				vtkInformationVector**,
				vtkInformationVector*) {
				return 1;
			};

			// Description:
			// This is called by the superclass.
			// This is the method you should override.
			int ComputeInputUpdateExtent(vtkInformation*,
				vtkInformationVector**,
				vtkInformationVector*)
			{
				return 1;
			};
			
			/// <summary>
			/// Fills the SELECTED_PRIMITIVES point data array according to the indices array.
			/// All points with IDs listed in the indices array will be marked as selected.
			/// If the SELECTED_PRIMITIVES point data array is not created, this method creates it.
			/// </summary>
			/// <param name="data">The dataset which has the points to be selected.</param>
			/// <param name="indices">The indices of the selected points that should be marked.</param>
			void markPointsAsSelected(vtkPointSet *data, vtkIntArray *indices);

			/// <summary>
			/// Fills the SELECTED_PRIMITIVES cell data array according to the indices array.
			/// All cells with IDs listed in the indices array will be marked as selected.
			/// If the SELECTED_PRIMITIVES cell data array is not created, this method creates it.
			/// </summary>
			/// <param name="data">The dataset which has the cells to be selected.</param>
			/// <param name="indices">The indices of the selected cells that should be marked.</param>
			void markCellsAsSelected(vtkPointSet *data, vtkIntArray *indices);
			
			/// <summary>
			/// Selects all points that are "bellow" a given plane (i.e. normal points outside the selected points).
			/// </summary>
			/// <param name="normal">The normal of the plane.</param>
			/// <param name="pointInPlane">Any point in the plane.</param>
			/// <param name="data">The points on which to perform the selection.</param>
			/// <param name="clipMask">An array of indices that should not be checked for selection. Useful for reentrant selection by more cliplanes
			/// - you can set clipMask = to the result of the previous selectPointsByClipPlane call. If you are clipping by only one plane,
			/// leave clipMask at the default value = 0, this way all points in "data" will be checked for selection.</param>
			/// <returns>Vector of point IDs that are selected.</returns>
			vtkSmartPointer<vtkIntArray> selectPointsByClipPlane(double normal[3], double pointInPlane[3], vtkPoints *data, vtkIntArray *clipMask = 0);

			vtkSmartPointer<vtkExtractSelection> output; // a concatenation of results of all the result querries since the last ResetResults() call
			SELECTION_TARGET targetType; // type of the primitives that the user wants to select
		};
	}
}

#endif // PIPER_VTK_SELECTIONTOOLS_H