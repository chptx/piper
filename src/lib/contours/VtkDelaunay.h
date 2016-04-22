#ifndef PIPER_CONTOUR_VTKDELAUNAY_H
#define PIPER_CONTOUR_VTKDELAUNAY_H

/** @brief 	A class for using VTK Delaunay Implementation for Repositioning.
	*
	* @author Sukhraj Singh @date 2016
	*/


#include <vector>
//Include file for VTK Delaunay
#include <boost/container/map.hpp>
//#include "Metadata.h"
#include "vtkUnstructuredGrid.h"
#include "vtkSmartPointer.h"
#include "vtkPolyData.h"
#include "vtkFloatArray.h"
#include "vtkPoints.h"
#include "vtkCellType.h"
#include "vtkIdTypeArray.h"
#include "vtkCellArray.h"
#include "vtkXMLUnstructuredGridWriter.h"
#include "vtkXMLUnstructuredGridReader.h"
#include "vtkIntArray.h"
#include "vtkCellData.h"
#include "vtkPointData.h"
#include "vtkPoints.h"
#include "vtkCell.h"
#include "vtkDelaunay3D.h"

#include "hbm/HumanBodyModel.h"
#include "hbm/Metadata.h"

#include "delaunnay_data_struct.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
    namespace contours {
class VtkDelaunay {
    public:
        VtkDelaunay();
	    //Set VTK Unstructured Grid of points
	    void SetDataForDelaunay(const vector<Node>& node_list);
	    void ComputeDelaunay();
        void GetTets(vector<tet_element>& vtk_tet_list);

        private:
            vtkSmartPointer<vtkUnstructuredGrid> delaunay_input_mesh;
            vtkSmartPointer<vtkUnstructuredGrid> delaunay_output_mesh;

    };
}
 
}
#endif//PIPER_CONTOUR_VTKDELAUNAY_H
