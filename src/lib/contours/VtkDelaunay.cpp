#include "VtkDelaunay.h"
using namespace std;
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

    	std::vector<int> vertices;
        //Output some stats
        std::cout << "No. of Tets " << delaunay_output_mesh->GetNumberOfCells() << std::endl;

        //Get the tet list 
        vtkSmartPointer<vtkCellArray> cellArray =
            vtkSmartPointer<vtkCellArray>::New(); 
        cellArray = delaunay_output_mesh->GetCells();


        //Traverse the cells
        vtkIdType numCells = cellArray->GetNumberOfCells();
        vtkIdType cellLocation = 0; // the index into the cell array
        for (vtkIdType i = 0; i < numCells; i++)
        {
        	vtkIdType numIds; // to hold the size of the cell
        	vtkIdType *pointIds; // to hold the ids in the cell
        	cellArray->GetCell(cellLocation, numIds, pointIds);
        	cellLocation += 1 + numIds;

        	//Populate the Contour lib Tet Container
        	for(vtkIdType j = 0; j < numIds; j++ ){
        		vertices.push_back(pointIds[j]);
        	}

        	tet_element new_tet(i, vertices);
        	vertices.clear();
        	vtk_tet_list.push_back(new_tet);
        }

#if 0 // Another way of cell traversal
        Tetlist->InitTraversal();
        for (int j = 0; j < Tetlist.GetNumberOfCells(); j++){
        	Cellarray.GetNextCell(idlist);
        	double a = idlist.GetId(0);
        	double b = idlist.GetId(1);
        	double c = idlist.GetId(2);
        }
#endif




    }




}

}
 
