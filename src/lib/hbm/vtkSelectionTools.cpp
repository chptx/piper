#include "vtkSelectionTools.h"
#include "vtkObjectFactory.h"
#include "vtkSelectionNode.h"
#include "vtkCompositeDataSet.h"
#include "vtkCompositeDataIterator.h"
#include "vtkDataSet.h"
#include "vtkPointData.h"
#include "vtkCellData.h"
#include "vtkCellArray.h"
#include "vtkSignedCharArray.h"
#include "vtkMath.h"


namespace piper {
	namespace hbm {

		vtkStandardNewMacro(vtkSelectionTools);

		vtkSelectionTools::vtkSelectionTools()
		{
			output = vtkSmartPointer<vtkExtractSelection>::New();
		}

		vtkSelectionTools::~vtkSelectionTools()
		{
		}

		/// <summary>
		/// Clears all the selection results.
		/// </summary>
		/// <param name="alsoResetInData">If set to <c>true</c>, all the data connected to 
		/// all the previous selection querries will be have their "selected" flags reset,
		/// i.e. all nodes and elements will be marked as not selected. False by default.</param>
		void vtkSelectionTools::ResetResults(bool alsoResetData)
		{			
			// TODO - TEST IF IT ACTUALLY WORKS
			if (alsoResetData)
			{
				for (int curr_con = 0; output->GetNumberOfInputConnections(0); curr_con++) // port 0 is for data, port 1 for selectionNodes
				{
					vtkDataObject *input = output->GetInputDataObject(0, curr_con);
					if (input->IsA("vtkPointSet")) // if it is not a point set, do not do anything...but it should always be a pointset
					{
						vtkPointSet *data = vtkPointSet::SafeDownCast(input);
						if (data)
						{
							vtkSignedCharArray *scalarArray = vtkSignedCharArray::SafeDownCast(data->GetPointData()->GetArray(SELECTED_PRIMITIVES));
							for (int i = 0; i < scalarArray->GetNumberOfTuples(); i++)
								scalarArray->SetValue(i, -1);
							scalarArray = vtkSignedCharArray::SafeDownCast(data->GetCellData()->GetArray(SELECTED_PRIMITIVES));
							for (int i = 0; i < scalarArray->GetNumberOfTuples(); i++)
								scalarArray->SetValue(i, -1);
						}
					}
				}
			}
			output->Delete();
			output = vtkSmartPointer<vtkExtractSelection>::New();
		}


		/// <summary>
		/// Performs the selection.
		/// </summary>
		int vtkSelectionTools::RequestDataObject(vtkInformation* request, vtkInformationVector** inputVector, vtkInformationVector* outputVector)
		{
			// TODO
			return 1;
		}


		/// <summary>
		/// Selects everything of the input data that is inside of a given box . Writes the result to the output variable.
		/// </summary>
		/// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
		/// <param name="axes">Axis vectors, each effectively representing an endpoint (origin+axes[i]=endpoint) of one of the edges connected to origin.</param>
		void vtkSelectionTools::SelectByOrientedBox(double origin[3], double axes[3][3])
		{
			// create a representation of the box as six planes
			double planePoints[6][3];
			double planeNormals[6][3];
			for (int i = 0; i < 3; i++)
			{
				// first three planes can use the origin, the other three can use the endpoints of the axes, one for each remaining plane
				planePoints[i][0] = origin[0];
				planePoints[i][1] = origin[1];
				planePoints[i][2] = origin[2];
				planePoints[i + 3][0] = origin[0] + axes[i][0];
				planePoints[i + 3][1] = origin[1] + axes[i][1];
				planePoints[i + 3][2] = origin[2] + axes[i][2];

				vtkMath::Cross(axes[i], axes[(i + 1) % 3], planeNormals[i]);
				// check that the normal is pointing outside - the axesEndpoints can be in arbitrary order so there is no other way but to check
				// it should be pointing in the other direction that the third axesEndpoint is. If it is not, flip it.
				int oppNormalIndex = ((i + 2) % 3) + 3; // index of the endpoint that belongs to the plane opposite to this one
				if (vtkMath::Dot(axes[oppNormalIndex], planeNormals[i]) < 0)
					vtkMath::MultiplyScalar(planeNormals[i], -1);
				
				// the opposite plane will have the same normal, just flipped, so set it now. the opposite plane belongs to axesEndpoint i+2
				planeNormals[oppNormalIndex][0] = -planeNormals[i][0];
				planeNormals[oppNormalIndex][1] = -planeNormals[i][1];
				planeNormals[oppNormalIndex][2] = -planeNormals[i][2];
			}
			
			// now select for every input dataset
			for (int currConn = 0; currConn < GetNumberOfInputConnections(0); currConn++)
			{
				vtkDataObject *input = output->GetInputDataObject(0, currConn);
				if (input->IsTypeOf("vtkPointSet"))
				{
					vtkPointSet *data = vtkPointSet::SafeDownCast(input);
					switch (this->targetType)
					{
						case SELECTION_TARGET::NODES:
						{
							vtkPoints *dataPoints = data->GetPoints();
							vtkIntArray *ret = 0;
							// select all points by checking them against all planes of the box, using the clipMask to reduce the number of tested points in each iteration
							for (int i = 0; i < 6; i++)
								ret = selectPointsByClipPlane(planeNormals[i], planePoints[i], dataPoints, ret);
							markPointsAsSelected(data, ret);
							break;
						}
						case SELECTION_TARGET::ELEMENTS:
							//TODO - same as points, then just select all elements connected to the points inside the box?
							// not the most precise, but should be sufficient for the users and is easier to implement
							break;
					}
				}
				// else it is not a pointSet we dont process it, maybe print a warning? should never happen though
			}
		}
		
		/// <summary>
		/// Creates a visualizable representation of a bounding box.
		/// More or less copy-pasted from vtkOBBTree "GeneratePolygons".
		/// </summary>
		/// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
		/// <param name="axes">Axis vectors, each effectively representing an endpoint (origin+axes[i]=endpoint) of one of the edges connected to origin.</param>
		/// <param name="output">The polydata that will containt the box' geometry.</param>
		void vtkSelectionTools::GeneratePolygonOBBRepresentation(double origin[3], double axes[3][3], vtkSmartPointer<vtkPolyData> output)
		{
			double x[3];
			vtkIdType cubeIds[8];
			vtkIdType ptIds[4];
			std::cout << " in"<< std::endl;
			vtkPoints *pts = output->GetPoints();
			std::cout << "pts no: " << pts->GetNumberOfPoints();
			std::cout << " no of cells: " << output->GetNumberOfCells() << std::endl;

			x[0] = origin[0];
			x[1] = origin[1];
			x[2] = origin[2];
			cubeIds[0] = pts->InsertNextPoint(x);

			x[0] = origin[0] + axes[0][0];
			x[1] = origin[1] + axes[0][1];
			x[2] = origin[2] + axes[0][2];
			cubeIds[1] = pts->InsertNextPoint(x);

			x[0] = origin[0] + axes[1][0];
			x[1] = origin[1] + axes[1][1];
			x[2] = origin[2] + axes[1][2];
			cubeIds[2] = pts->InsertNextPoint(x);

			x[0] = origin[0] + axes[0][0] + axes[1][0];
			x[1] = origin[1] + axes[0][1] + axes[1][1];
			x[2] = origin[2] + axes[0][2] + axes[1][2];
			cubeIds[3] = pts->InsertNextPoint(x);

			x[0] = origin[0] + axes[2][0];
			x[1] = origin[1] + axes[2][1];
			x[2] = origin[2] + axes[2][2];
			cubeIds[4] = pts->InsertNextPoint(x);

			x[0] = origin[0] + axes[0][0] + axes[2][0];
			x[1] = origin[1] + axes[0][1] + axes[2][1];
			x[2] = origin[2] + axes[0][2] + axes[2][2];
			cubeIds[5] = pts->InsertNextPoint(x);

			x[0] = origin[0] + axes[1][0] + axes[2][0];
			x[1] = origin[1] + axes[1][1] + axes[2][1];
			x[2] = origin[2] + axes[1][2] + axes[2][2];
			cubeIds[6] = pts->InsertNextPoint(x);

			x[0] = origin[0] + axes[0][0] + axes[1][0]
				+ axes[2][0];
			x[1] = origin[1] + axes[0][1] + axes[1][1]
				+ axes[2][1];
			x[2] = origin[2] + axes[0][2] + axes[1][2]
				+ axes[2][2];
			cubeIds[7] = pts->InsertNextPoint(x);


			ptIds[0] = cubeIds[0]; ptIds[1] = cubeIds[2];
			ptIds[2] = cubeIds[3]; ptIds[3] = cubeIds[1];
			output->InsertNextCell(VTK_QUAD, 4, ptIds);

			ptIds[0] = cubeIds[0]; ptIds[1] = cubeIds[1];
			ptIds[2] = cubeIds[5]; ptIds[3] = cubeIds[4];
			output->InsertNextCell(VTK_QUAD, 4, ptIds);

			ptIds[0] = cubeIds[0]; ptIds[1] = cubeIds[4];
			ptIds[2] = cubeIds[6]; ptIds[3] = cubeIds[2];
			output->InsertNextCell(VTK_QUAD, 4, ptIds);

			ptIds[0] = cubeIds[1]; ptIds[1] = cubeIds[3];
			ptIds[2] = cubeIds[7]; ptIds[3] = cubeIds[5];
			output->InsertNextCell(VTK_QUAD, 4, ptIds);

			ptIds[0] = cubeIds[4]; ptIds[1] = cubeIds[5];
			ptIds[2] = cubeIds[7]; ptIds[3] = cubeIds[6];
			output->InsertNextCell(VTK_QUAD, 4, ptIds);

			ptIds[0] = cubeIds[2]; ptIds[1] = cubeIds[6];
			ptIds[2] = cubeIds[7]; ptIds[3] = cubeIds[3];
			output->InsertNextCell(VTK_QUAD, 4, ptIds);
		}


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
		vtkSmartPointer<vtkLookupTable> vtkSelectionTools::CreateBinaryColorLUT(float r1, float g1, float b1, float r2, float g2, float b2, int value1, int value2)
		{
			vtkSmartPointer<vtkLookupTable> lut = vtkLookupTable::New();
			lut->SetNumberOfTableValues(2);
			lut->Build();

			lut->SetTableValue(value1, r1, g1, b1, 1);
			lut->SetTableValue(value2, r2, g2, b2, 1);
			return lut;
		}

		/// <summary>
		/// Creates a color look-up table for color coding scalar data.
		/// Colors are floats in the 0 (dark) - 1 (light) range.
		/// </summary>
		/// <param name="colors">The colors, each item must be a quadruple of r,g,b,a for the particular color
		/// (use setNumberOfComponents(4) and then fill the array with 4-tuples.).</param>
		/// <param name="values">The "key" values to map the colors. It is assumed that its size is equal to colors->GetNumberOfTuples().</param>
		/// <returns>The created look-up table.</returns>
		vtkSmartPointer<vtkLookupTable> vtkSelectionTools::CreateColorLUT(vtkFloatArray *colors, vtkIntArray *values)
		{
			vtkSmartPointer<vtkLookupTable> lut = vtkSmartPointer<vtkLookupTable>::New();
			if (!colors || !values || colors->GetNumberOfComponents() != 4)
			{
				// wrong parameters
				std::cerr << "Wrong parameters in CreateColorLUT, returning empty LUT!" << std::endl;
				return lut;
			}
			int size = colors->GetNumberOfTuples();
			lut->SetNumberOfTableValues(size);
			lut->Build();

			for (int i = 0; i < size; i++)
				lut->SetTableValue(i, colors->GetTuple4(i));

			return lut;
		}

		/// <summary>
		/// Fills the SELECTED_PRIMITIVES point data array according to the indices array.
		/// All points with IDs listed in the indices array will be marked as selected.
		/// If the SELECTED_PRIMITIVES point data array is not created, this method creates it.
		/// </summary>
		/// <param name="data">The dataset which has the points to be selected.</param>
		/// <param name="indices">The indices of the selected points that should be marked.</param>
		void vtkSelectionTools::markPointsAsSelected(vtkPointSet *data, vtkIntArray *indices)
		{
			vtkSignedCharArray *selected_primitives = vtkSignedCharArray::SafeDownCast(data->GetPointData()->GetArray(SELECTED_PRIMITIVES));
			if (selected_primitives == NULL || selected_primitives->GetMaxId() != data->GetNumberOfPoints() - 1) // if it does not exist or is not correctly sized
			{
				selected_primitives = vtkSmartPointer<vtkSignedCharArray>::New(); // create it
				selected_primitives->SetNumberOfValues(data->GetNumberOfPoints()); // initialize it as nothing selected
				for (int i = 0; i < data->GetNumberOfPoints(); i++)
					selected_primitives->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
				selected_primitives->SetName(SELECTED_PRIMITIVES); // name it
				data->GetPointData()->AddArray(selected_primitives); // add it to the data
			}
			for (int i = 0; i <= indices->GetMaxId(); i++)
			{
				int index = indices->GetValue(i);
				if (index >= 0 && index < data->GetNumberOfPoints()) // only select it if it actually is actually an index of a point...maybe unnecessary to check for this?
					selected_primitives->SetValue(index, IS_PRIMITIVE_SELECTED);
			}
		}

		/// <summary>
		/// Fills the SELECTED_PRIMITIVES cell data array according to the indices array.
		/// All cells with IDs listed in the indices array will be marked as selected.
		/// If the SELECTED_PRIMITIVES cell data array is not created, this method creates it.
		/// </summary>
		/// <param name="data">The dataset which has the cells to be selected.</param>
		/// <param name="indices">The indices of the selected cells that should be marked.</param>
		void vtkSelectionTools::markCellsAsSelected(vtkPointSet *data, vtkIntArray *indices)
		{
			vtkSignedCharArray *selected_primitives = vtkSignedCharArray::SafeDownCast(data->GetCellData()->GetArray(SELECTED_PRIMITIVES));
			if (selected_primitives == NULL || selected_primitives->GetMaxId() != data->GetNumberOfCells() - 1) // if it does not exist or is not correctly sized
			{
				selected_primitives = vtkSmartPointer<vtkSignedCharArray>::New(); // create it
				selected_primitives->SetNumberOfValues(data->GetNumberOfCells()); // initialize it as nothing selected
				for (int i = 0; i < data->GetNumberOfCells(); i++)
					selected_primitives->SetValue(i, IS_NOT_PRIMITIVE_SELECTED);
				selected_primitives->SetName(SELECTED_PRIMITIVES); // name it
				data->GetCellData()->AddArray(selected_primitives); // add it to the data
			}
			for (int i = 0; i <= indices->GetMaxId(); i++)
			{
				int index = indices->GetValue(i);
				if (index >= 0 && index < data->GetNumberOfCells()) // only select it if it actually is actually an index of a cell...maybe unnecessary to check for this?
					selected_primitives->SetValue(index, IS_PRIMITIVE_SELECTED);
			}
		}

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
		vtkSmartPointer<vtkIntArray> vtkSelectionTools::selectPointsByClipPlane(double normal[3], double pointInPlane[3], vtkPoints *data, vtkIntArray *clipMask)
		{
			vtkSmartPointer<vtkIntArray> selected = vtkSmartPointer<vtkIntArray>::New();
			selected->Initialize();
			selected->SetNumberOfComponents(1);
			double currPoint[3];
			double currPointToPlanePoint[3];
			bool isMaskOff = clipMask == 0;
			int size = isMaskOff ? data->GetNumberOfPoints() : (clipMask->GetMaxId() + 1); // GetMaxId() == GetNumberOfTuples() - 1? there is no GetNumberOfValues, so the GetMaxId seems safer
			if (clipMask)
				std::cout << "clipMask GetMaxId: " << clipMask->GetMaxId() << "clipMask GetNoOfTuples: " << clipMask->GetNumberOfTuples() << std::endl;
			for (int i = 0; i < size; i++) // for each point
			{
				// check the direction it has in regard to the plane
				data->GetPoint((isMaskOff ? i : clipMask->GetTuple1(i)), currPoint); // I assume the compiler will optimize this to not check it in every iteration, otherwise two different loops might be better
				vtkMath::Subtract(currPoint, pointInPlane, currPointToPlanePoint); // currPointToPlanePoint = currPoint - pointInPlane
				// if the angle between the normal and point-to-plane vector is higher than 90 deg (cos < 0), select the point
				if (vtkMath::Dot(currPointToPlanePoint, normal) < 0)
					selected->InsertNextValue(i);
			}
			return selected;
		}
	}
}