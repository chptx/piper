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
#include <vtkSignedCharArray.h>
#include <vtkFloatArray.h>

// macro for naming the scalar array (vtkSignedCharArray) with boolean flags denoting which nodes/elements are selected (1)
// and which are not (-1). The name is the same as the vtk selection filters use
#define SELECTED_PRIMITIVES "vtkInsidedness" 
#define IS_PRIMITIVE_SELECTED 1
#define IS_NOT_PRIMITIVE_SELECTED -1

class vtkOBBNode;

namespace piper {
	namespace hbm {
        
        /// <summary>
        /// Defines what tool to use for the selection
        /// </summary>
        enum class SELECTION_TOOL
        {
            OBB, // will select everything inside a specified OBB
            SECTION // will select everything on the positive side of a specified section plane
        };

		/// Defines what type of primitives to take into account for selection.
		/// Use bitwise "or" to combine selection modes or "and" to mask them.
		/// E.g. (SELECTION_TARGET::NODES | SELECTION_TARGET::FACES) will activate selection of both faces and vertices.
		enum class SELECTION_TARGET 
		{
			NODES=1, // nodes will be marked as selected
			FACES=2, // faces will be marked as selected - for 2D elements is equal to selecting ELEMENTS, for 3D elements, this can select only a part of the element
			ELEMENTS=4, // whole elements will be marked - for 2D this is equal to selecting FACES
			ENTITIES=8 // processes an ELEMENTS selection and then marks each whole entity that includes at least one of the selected elements
		};

		inline SELECTION_TARGET operator|(SELECTION_TARGET a, SELECTION_TARGET b)
		{
			return static_cast<SELECTION_TARGET>(static_cast<int>(a) | static_cast<int>(b));
		}

		inline SELECTION_TARGET operator&(SELECTION_TARGET a, SELECTION_TARGET b)
		{
			return static_cast<SELECTION_TARGET>(static_cast<int>(a) & static_cast<int>(b));
		}

		inline bool operator==(unsigned int a, SELECTION_TARGET b)
		{
			return static_cast<int>(a) == static_cast<int>(b);
		}
		
		/// <summary>
		/// Transforms a color in the 4x8-bit format AARRGGBB to four float values in the range 0 (= 0) - 1 (=255).
		/// </summary>
		/// <param name="color">The color in UINT format.</param>
		/// <param name="a">The alpha channel of color as float.</param>
		/// <param name="r">The r channel of color as float.</param>
		/// <param name="g">The g channel of color as float.</param>
		/// <param name="b">The b channel of color as float.</param>
		inline void colorFormatTransferUINTtoFLOAT(unsigned int color, float *a, float *r, float *g, float *b)
		{
			*a = (color & 0xFF000000) / 255.0;
			*r = (color & 0x00FF0000) / 255.0;
			*g = (color & 0x0000FF00) / 255.0;
			*b = (color & 0x000000FF) / 255.0;
		}

		/// <summary>
		/// Transforms a color from four float values in the range 0 (= 0) - 1 (=255) to the 4x8-bit format AARRGGBB.
		/// </summary>
		/// <param name="color">The resulting color in UINT format.</param>
		/// <param name="a">The alpha channel of color as float.</param>
		/// <param name="r">The r channel of color as float.</param>
		/// <param name="g">The g channel of color as float.</param>
		/// <param name="b">The b channel of color as float.</param>
		inline void colorFormatTransferFLOATtoUINT(unsigned int *color, float a, float r, float g, float b)
		{
			*color = ((unsigned int)(a * 255) << 24) | ((unsigned int)(r * 255) << 16) | ((unsigned int)(g * 255) << 8) | (unsigned int)(b * 255);
		}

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
			/// Sets what kind of primitives should be selected.
			/// </summary>
			/// <param name="type">The type. You can use bitwise operations to set more types at once.</param>
			void SetSelectionTargetType(SELECTION_TARGET type) { this->targetType = (unsigned int) type; }
			
			/// <summary>
			/// Clears all the selection results.
			/// </summary>
			/// <param name="alsoResetInData">If set to <c>true</c>, all the data connected to 
			/// all the previous selection querries will be have their "selected" flags reset,
			/// i.e. all nodes and elements will be marked as not selected. False by default.</param>
			void ResetResults(bool alsoResetData = false);
			
			/// <summary>
			/// Selects what is inside a given rectangle on a screen in the data and marks it in the SELECTED_PRIMITIVES scalar array.
            /// NOT IMPLEMENTED YET.
			/// </summary>
			/// <param name="data">The data which to search.</param>
			/// <param name="ren">The renderer that was used to render the data and the selection rectangle.</param>
			/// <param name="topLeftCorner">The top left corner of the search rectangle in screen coordinates of the renderer.</param>
			/// <param name="width">The width of the rectangle.</param>
			/// <param name="height">The height of the rectangle.</param>		
			static void SelectByRectangle(vtkPointSet *data, vtkRenderer *ren, double topLeftCorner[2], double width, double height) {} //TODO - implement
            

			/// <summary>
			/// Sets the selection mode of the selection tool to selects everything of the input data that is inside of a given box. 
            /// Results will be written to the SELECTED_PRIMITIVES scalar arrays. DOES NOT PUT ANYTHING TO THE OUTPUT PORT!
            /// Note that this method alone does not run the computation, you have to make sure that the filter is updated to get the results (e.g. by calling Update()).
			/// </summary>
			/// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
			/// <param name="axes">Axis vectors, each effectively representing an endpoint (origin+axes[i]=endpoint) of one of the edges connected to origin.</param>
			void UseSelectByOrientedBox(double origin[3], double axes[3][3]);


            /// <summary>
            /// Sets the selection mode of the selection tool to selects the portion of the mesh that is above a specified plane.
            /// The selected cells will be marked in the input's SELECTED_PRIMITIVES array.
            /// Also, a vtkUnstructuredGrid containing only the selected portion of the model will be set as the output of this filter.
            /// If the selection target is set to elements/faces, only elements that are FULLY above the plane will be selected.
            /// If the selection target is set to nodes, only elements that have all points above the plane will be in the output.
            /// Simply - this method will NOT cut any cells - if they are not fully above the plane, they will not be selected.
            /// If selection target is not elements, faces or nodes, nothing will be selected.
            /// Because there can be only one output mesh, only the first input mesh will be considered. If you need to do a section of 
            /// multiple meshes, do SelectBySection for each of them separately (changing the input / using a different instance of vtkSelectionTools).
            /// Note that this method alone does not run the computation, you have to make sure that the filter is updated to get the results (e.g. by calling Update()).
            /// </summary>
            /// <param name="pointInPlane">An arbitrary point in the section plane.</param>
            /// <param name="planeNormal">The plane normal.</param>
            void UseSelectBySection(double pointInPlane[3], double planeNormal[3]);
			
			/// <summary>
			/// Creates a visualizable representation of a bounding box.
			/// </summary>
			/// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
			/// <param name="axes">Axis vectors, each effectively representing an endpoint (origin+axes[i]=endpoint) of one of the edges connected to origin.</param>
			/// <param name="output">The polydata that will containt the box' geometry.</param>
			static void GeneratePolygonOBBRepresentation(double origin[3], double axes[3][3], vtkSmartPointer<vtkPolyData> output);
			
			/// <summary>
			/// For a given list of meshes, creates an OBB for each of them and optionally merges those OBBs.
			/// </summary>
			/// <param name="meshes">List of meshes for which to compute the OBBs.</param>
			/// <param name="mergeOverlapping">If true, overlapping OBBs will be (recursively) merged.</param>
			/// <returns>List of pointers to OBB nodes representing the OBBs. Note that these were created by dynamic allocation, which seems to be the only
			/// reasonable way for vtkOBBNode. You are responsible for deallocating this memory!
			/// </returns>
			static boost::container::vector<vtkOBBNode *> GenerateOBBs(boost::container::vector<vtkSmartPointer<vtkUnstructuredGrid>> meshes,
				bool mergeOverlapping);
			
			/// <summary>
			/// Merges all overlapping oriented bounding boxes in a given list.
			/// </summary>
			/// <param name="OBBNodes">The obb nodes to merge. Note that this list will be modified, if you want to keep the
			/// boxes before merging as well, make a copy before calling this method.</param>
			static void MergeOverlappingBoxes(boost::container::vector<vtkOBBNode *> &OBBNodes);
			
			/// <summary>
			/// Splits the specified OBB recursively until none of the newly created OBBs have more than the specified amount of points inside of it.
			/// </summary>
			/// <param name="OBB">The initial OBB to split.</param>
			/// <param name="data">The data containing the points this OBB is build upon.</param>
			/// <param name="pointIndicesAndLimits">Indices into the data's points array of points that are inside this OBB together
			/// with a number of maximum points from this set of points to allow inside a box. There can be multiple such sets, hence
			/// the usage of vector, but in general, most often there will be only one entry in the vector.</param>
			/// <param name="overlap">A percentage (0-1) by which the boxes should overlap after splitting. E.g. setting it to 0.25
			/// will make the split in the middle, but then add 25% of length beyond the splitplane to each of the two newly created boxes. Default 0 (i.e. exact split).</param>
			/// <returns>A list of new OBBs together with the list of indices of points that are inside that OBB for each of the sets defined in pointIndicesAndLimits.</returns>
			boost::container::vector<std::pair<vtkOBBNode *, boost::container::vector<vtkSmartPointer<vtkIntArray>>>> SplitOBBRecursivelyByPoints
				(vtkOBBNode *OBB, vtkSmartPointer<vtkPoints> data, boost::container::vector<std::pair<vtkSmartPointer<vtkIntArray>, int>> pointIndicesAndLimits, double overlap = 0);


			/// <summary>
			/// Creates a color look-up table for only two colors - useful for color-coding boolean scalar data.
			/// Colors are floats in the 0 (dark) - 1 (light) range.
			/// </summary>
			/// <param name="r1">Red channel for the first value.</param>
			/// <param name="g1">Green channel for the first value.</param>
			/// <param name="b1">Blue channel for the first value.</param>
			/// <param name="a1">Alpha channel for the first value (1=opaque, 0=transparent).</param>
			/// <param name="r2">Red channel for the second value.</param>
			/// <param name="g2">Green channel for the second value.</param>
			/// <param name="b2">Blue channel for the second value.</param>
			/// <param name="a2">Alpha channel for the second value (1=opaque, 0=transparent).</param>
			/// <param name="value1">The "key" value associated with the first color. Default 0 ("false").</param>
			/// <param name="value1">The "key" value associated with the second color. Default 1 ("true").</param>
			/// <returns>The created look-up table.</returns>
			vtkSmartPointer<vtkLookupTable> CreateBinaryColorLUT(float r1, float g1, float b1, float a1,
				float r2, float g2, float b2, float a2, int value1 = 0, int value2 = 1);

			/// <summary>
			/// Creates a color look-up table for only two colors - useful for color-coding boolean scalar data.
			/// Colors are floats in the 0 (dark) - 1 (light) range.
			/// </summary>
			/// <param name="r1">Red channel for the first value.</param>
			/// <param name="g1">Green channel for the first value.</param>
			/// <param name="b1">Blue channel for the first value.</param>
			/// <param name="a1">Alpha channel for the first value (1=opaque, 0=transparent).</param>
			/// <param name="color2">Color in the unsigned 4x8-bit format - AARRGGBB.</param>
			/// <param name="value1">The "key" value associated with the first color. Default 0 ("false").</param>
			/// <param name="value1">The "key" value associated with the second color. Default 1 ("true").</param>
			/// <returns>The created look-up table.</returns>
			vtkSmartPointer<vtkLookupTable> CreateBinaryColorLUT(float r1, float g1, float b1, float a1,
				unsigned int color2, int value1 = 0, int value2 = 1)
			{
				float r2, g2, b2, a2;
				colorFormatTransferUINTtoFLOAT(color2, &a2, &r2, &g2, &b2);
				return CreateBinaryColorLUT(r1, g1, b1, a1, r2, g2, b2, a2, value1, value2);
			}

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
			
			/// <summary>
			/// For a specified dataset, obtains the selection array (SELECTED_PRIMITIVES) of cells.
			/// If the dataset does not have such array, it will be created, initialized (all cells not selected),
			/// assigned to the data set and the pointer will be returned.
			/// </summary>
			/// <param name="data">The dataset for which to get the array.</param>
			/// <param name="reset">If true, the array will be reset for all primitives to be not selected.</param>
			/// Note that if the array does not exist, it will always be reset on initialization to not-selected for all primitives.</param>
			/// <returns>A pointer to the array. Unless the data is NULL, this array will always be
			/// initialized and have the proper size and name and will be linked to the dataset.</returns>
			static vtkSmartPointer<vtkSignedCharArray> ObtainSelectionArrayCells(vtkPointSet *data, bool reset);

			/// <summary>
			/// For a specified dataset, obtains the selection array (SELECTED_PRIMITIVES) of points.
			/// If the dataset does not have such array, it will be created, initialized (all points not selected),
			/// assigned to the data set and the pointer will be returned.
			/// </summary>
			/// <param name="data">The dataset for which to get the array.</param>
			/// <param name="reset">If true, the array will be reset for all primitives to be not selected.</param>
			/// Note that if the array does not exist, it will always be reset on initialization to not-selected for all primitives.</param>
			/// <returns>A pointer to the array. Unless the data is NULL, this array will always be
			/// initialized and have the proper size and name and will be linked to the dataset.</returns>
			static vtkSmartPointer<vtkSignedCharArray> ObtainSelectionArrayPoints(vtkPointSet *data, bool reset);


			/// <summary>
			/// Culls all points that are "above" a given plane (i.e. normal points "inside" the culled points).
			/// </summary>
			/// <param name="normal">The normal of the plane.</param>
			/// <param name="pointInPlane">Any point in the plane.</param>
			/// <param name="data">The points on which to perform the culling.</param>
			/// <param name="clipMask">An array of indices that should be checked for culling. Useful for reentrant culling by more cliplanes
			/// - you can set clipMask = to the result of the previous cullPointsByClipPlane call. If you are clipping by only one plane,
			/// leave clipMask at the default value = 0, this way all points in "data" will be checked for culling.</param>
			/// <returns>Vector of point IDs that are NOT culled.</returns>
			vtkSmartPointer<vtkIntArray> CullPointsByClipPlane(double normal[3], double pointInPlane[3], vtkPoints *data, vtkSmartPointer<vtkIntArray> clipMask = 0);

			/// <summary>
			/// NOT AN EXACT CLIPPING.
			/// Only culls all cells that have ALL vertices "above" a given plane (i.e. normal points in the direction of the points that create the cell).
			/// </summary>
			/// <param name="normal">The normal of the clipping plane.</param>
			/// <param name="pointInPlane">Any point in the plane.</param>
			/// <param name="data">The data.</param>
			/// <param name="clipMask">An array of indices that should be checked for culling. Useful for reentrant culling by more cliplanes
			/// - you can set clipMask = to the result of the previous cullCellsByClipPlane call. If you are clipping by only one plane,
			/// leave clipMask at the default value = 0, this way all points in "data" will be checked for culling.</param>
			/// <returns>Vector of cell IDs that are NOT culled.</returns>
			vtkSmartPointer<vtkIntArray> CullCellsByClipPlane(double normal[3], double pointInPlane[3], vtkPointSet *data, vtkSmartPointer<vtkIntArray> clipMask = 0);

		protected:
			
			vtkSelectionTools();
			~vtkSelectionTools();


			// Description:
			// This is called by the superclass.
			// This is the method you should override.
		/*	int RequestDataObject(vtkInformation* request,
				vtkInformationVector** inputVector,
				vtkInformationVector* outputVector);*/

			// Description:
			// This is called by the superclass.
			// This is the method you should override.
            int RequestData(vtkInformation*,
                vtkInformationVector**,
                vtkInformationVector*);

            /// <summary>
            /// Performs the selection inside of a given box. See UseSelectByOrientedBox for details.
            /// </summary>
            /// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
            /// <param name="axes">Axis vectors, each effectively representing an endpoint (origin+axes[i]=endpoint) of one of the edges connected to origin.</param>
            /// <seealso cref="UseSelectByOrientedBox" />
            void selectByOrientedBox();


            /// <summary>
            /// Performs the selection by section. See UseSelectBySection for details.
            /// </summary>
            /// <param name="pointInPlane">An arbitrary point in the section plane.</param>
            /// <param name="planeNormal">The plane normal.</param>
            /// <param name="output">The output containing the sectioned mesh.</param>
            /// <seealso cref="UseSelectBySection" />
            void selectBySection(vtkSmartPointer<vtkUnstructuredGrid> output);
			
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
			/// Check each edge of a given cell for intersection with a given OBB.
			/// </summary>
			/// <param name="data">The dataset containing the cell.</param>
			/// <param name="cellID">The cell identifier.</param>
			/// <param name="OBB">The oriented bounding box against which to check for intersection. The OBB MUST be 
			/// made of six VTK_QUAD cells, otherwise expect a crash.</param>
			/// <returns>True in case of intersection, false in case of no intersection</returns>
			bool intersectsCellEdgesWithOBB(vtkPointSet *data, int cellID, vtkPolyData *OBB);

			vtkSmartPointer<vtkExtractSelection> output; // a concatenation of results of all the result querries since the last ResetResults() call

            // input parameters
            SELECTION_TOOL currentTool;
            unsigned int targetType; // type of the primitives that the user wants to select; see SELECTION_TARGET enum for details
            double planeNormal[3];
            double pointInPlane[3];
            double OBBOrigin[3];
            double OBBAxes[3][3];
		};
	}
}

#endif // PIPER_VTK_SELECTIONTOOLS_H