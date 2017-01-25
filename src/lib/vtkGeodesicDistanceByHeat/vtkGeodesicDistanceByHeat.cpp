#include "vtkGeodesicDistanceByHeat.h"

#include <vtkObjectFactory.h>
#include <vtkCell.h>
#include <vtkMath.h>

vtkStandardNewMacro(vtkGeodesicDistanceByHeat);

vtkGeodesicDistanceByHeat::vtkGeodesicDistanceByHeat()
{
    this->SetNumberOfInputPorts(1);
    this->SetNumberOfOutputPorts(1);
    TimeStep = -1;
    dt = -1;
    BoundaryConditions = 0;
}

int vtkGeodesicDistanceByHeat::RequestData(vtkInformation *vtkNotUsed(request),
    vtkInformationVector **inputVector,
    vtkInformationVector *outputVector)
{
    // get the input and output
    vtkPolyData* input = vtkPolyData::GetData(inputVector[0], 0);
    vtkPolyData* output = vtkPolyData::GetData(outputVector, 0);
    
    if (input->GetNumberOfCells() < 1 || input->GetNumberOfPoints() < 3)
        return 0; // false means failure
    // check the input has only triangular cells
    for (int i = 0; i < input->GetNumberOfCells(); i++)
    {
        if (input->GetCell(i)->GetCellType() != VTKCellType::VTK_TRIANGLE)
        {
            vtkErrorMacro(<< "Geodesic distance computation aborted: vtkGeodesicDistanceByHeat can process only triangular meshes.");
            return 0;
        }
    }
    // compute geodesics
    // 1. estimate time step if not set
    if (TimeStep > 0) // if the setting is overriden by the user, use the hard-set value
        dt = TimeStep;
    else if (dt <= 0 || input->GetMTime() != inputLastMTime) // otherwise, if it has not been estimated yet, or the input changed, estimate it
        estimateTimeMeanEdgeLength(input);

    // 2. build matrices
    if (inputLastMTime != input->GetMTime() || true/*test if matrices are not built yet*/) // if the input changed since last time or the matrices have not been built yet
    {
    }

    // 3. solve 

    // 4. write output

    output->ShallowCopy(input);

    inputLastMTime = input->GetMTime(); // note the MTime of the input to know if time step and matrices need to be updated in case of future querries
    return 1;
}

vtkGeodesicDistanceByHeat::~vtkGeodesicDistanceByHeat()
{

}


void vtkGeodesicDistanceByHeat::estimateTimeMeanEdgeLength(vtkPolyData *input)
{
    double p0[3], p1[3], p2[3];
    double e01[3], e12[3], e20[3];
    double meanEdgeLength = 0.;
    vtkPoints *points = input->GetPoints();
    /* iterate over faces */
    for (vtkIdType i = 0; i < input->GetNumberOfCells(); i++)
    {
        /* get vertex coordinates p0, p1, p2 */
        vtkIdList *curCellPoints = input->GetCell(i)->GetPointIds();
        points->GetPoint(curCellPoints->GetId(0), p0);
        points->GetPoint(curCellPoints->GetId(1), p1);
        points->GetPoint(curCellPoints->GetId(2), p2);

        /* add edge lengths to mean */
        vtkMath::Subtract(p1, p0, e01);
        vtkMath::Subtract(p2, p1, e12);
        vtkMath::Subtract(p0, p2, e20);
        meanEdgeLength += vtkMath::Norm(e01);
        meanEdgeLength += vtkMath::Norm(e12);
        meanEdgeLength += vtkMath::Norm(e20);
    }
    meanEdgeLength /= (input->GetNumberOfCells() * 3);

    /* set t to square of mean edge length */
    dt = meanEdgeLength * meanEdgeLength;
}


void vtkGeodesicDistanceByHeat::buildMatrices(vtkPolyData *input)
{

}


void vtkGeodesicDistanceByHeat::PrintSelf(ostream& os, vtkIndent indent)
{
    this->Superclass::PrintSelf(os, indent);
}
