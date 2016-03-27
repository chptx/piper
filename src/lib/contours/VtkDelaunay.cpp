#include "VtkDelaunay.h"

namespace piper {
    namespace contours {

    VtkDelaunay::VtkDelaunay() : delaunay_input_mesh(vtkSmartPointer<vtkUnstructuredGrid>::New()),delaunay_output_mesh(vtkSmartPointer<vtkUnstructuredGrid>::New())
    {
    	delaunay_input_mesh->Allocate();
    	delaunay_output_mesh->Allocate();
    }
	//Set VTK Unstructured Grid of points
	void VtkDelaunay::SetDataForDelaunay(const vector<Node>& node_list)
    {

		std::cout<< __LINE__ << __FUNCTION__ << std::endl;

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

			std::cout<< __LINE__ << __FUNCTION__ << std::endl;
        //Set the unstructured mesh
        delaunay_input_mesh->SetPoints(points);


	}

//Compute the tets using VTK delaunay.
	void VtkDelaunay::ComputeDelaunay()
	{
		std::cout<< __LINE__ << __FUNCTION__ << std::endl;
        // Generate a tetrahedral mesh from the input points 
        vtkSmartPointer<vtkDelaunay3D> delaunay3D =
            vtkSmartPointer<vtkDelaunay3D>::New(); 
        delaunay3D->SetInputData(delaunay_input_mesh);
        delaunay3D->Update();
        std::cout<< __LINE__ << __FUNCTION__ << std::endl;
        //Copy data to the output mesh
        delaunay_output_mesh = delaunay3D->GetOutput();

	}


    void VtkDelaunay::GetTets(vector<tet_element>& vtk_tet_list )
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
 
