#include "VtkDelaunay.h"

namespace piper {
    namespace contours {

    VtkDelaunay::VtkDelaunay()
    {

    }
	//Set VTK Unstructured Grid of points
	void VtkDelaunay::SetDataForDelaunay(const vector<Node>& node_list)
    {

        vtkSmartPointer<vtkPoints> points =
            vtkSmartPointer<vtkPoints>::New();

        // insert Points coordinates
			points->SetNumberOfPoints(node_list.size());

			for (auto i = 0; i < node_list.size() ; i++) {
				double coord[3];
				coord[0] = node_list[i].getCoordX();
				coord[1] = node_list[i].getCoordY();
				coord[2] = node_list[i].getCoordZ();
				points->SetPoint(i, coord);
			}

        //Set the unstructured mesh
        delaunay_input_mesh->SetPoints(points);


	}

//Compute the tets using VTK delaunay.
	void VtkDelaunay::ComputeDelaunay()
	{
        // Generate a tetrahedral mesh from the input points 
        vtkSmartPointer<vtkDelaunay3D> delaunay3D =
            vtkSmartPointer<vtkDelaunay3D>::New(); 
        delaunay3D->SetInputData(delaunay_input_mesh);
        delaunay3D->Update();

        //Copy data to the output mesh
        delaunay_output_mesh = delaunay3D->GetOutput();

	}


    void VtkDelaunay::GetTets()
    {

        //Output some stats
        std::cout << "No. of Tets " << delaunay_output_mesh->GetNumberOfCells() << std::endl;

        //Get the tet list 
        vtkSmartPointer<vtkCellArray> Tetlist =
            vtkSmartPointer<vtkCellArray>::New(); 
        Tetlist = delaunay_output_mesh->GetCells();

    }




}

}
 
