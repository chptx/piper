#include "vtkSelectionTools.h"
#include "vtkObjectFactory.h"
#include "vtkSelectionNode.h"
#include "vtkCompositeDataSet.h"
#include "vtkCompositeDataIterator.h"
#include "vtkDataSet.h"
#include "vtkPointData.h"
#include "vtkCellData.h"
#include "vtkSignedCharArray.h"


namespace piper {
	namespace hbm {

		vtkStandardNewMacro(vtkSelectionTools);

		vtkSelectionTools::vtkSelectionTools()
		{
			output = vtkSmartPointer<vtkExtractSelection>::New();
		}

		vtkSelectionTools::~vtkSelectionTools()
		{
			output->Delete();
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
					if (input->IsA("vtkCompositeDataSet")) // the input is a list of meshes
					{
						vtkCompositeDataSet* cdInput = vtkCompositeDataSet::SafeDownCast(input);

						vtkCompositeDataIterator* iter = cdInput->NewIterator();
						for (iter->InitTraversal(); !iter->IsDoneWithTraversal(); iter->GoToNextItem()) // for each mesh, attempt the reset
						{
							vtkDataSet *data = vtkDataSet::SafeDownCast(iter->GetCurrentDataObject());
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
					else // the input is directly a mesh
					{
						vtkDataSet *data = vtkDataSet::SafeDownCast(input);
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
		void vtkSelectionTools::Update()
		{
			// TODO
		}


		/// <summary>
		/// Selects everything inside a box. Writes the result to the output variable.
		/// </summary>
		/// <param name="origin">An arbitrary point of the box to use as the reference point.</param>
		/// <param name="axesEnpoints">Another three points, each effectively being an endpoint of one of the edges connected to origin.</param>
		void selectByOrientedBox(double origin[3], double axesEnpoints[3][3]) 
		{
			// TODO
		}
	}
}