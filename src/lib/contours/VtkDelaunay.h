#ifndef PIPER_CONTOUR_VTKDELAUNAY_H
#define PIPER_CONTOUR_VTKDELAUNAY_H

/** @brief 	A class for using VTK Delaunay Implementation for Repositioning.
	*
	* @author Sukhraj Singh @date 2016
	*/

#include <boost/container/map.hpp>

#include "hbm/HumanBodyModel.h"

#include "delaunnay_data_struct.h"

namespace piper {
    namespace contours {
    class VtkDelaunay {
        public:
            VtkDelaunay();
	        //Set VTK Unstructured Grid of points
	        void SetDataForDelaunay(const std::vector<hbm::Node>& node_list);
	        void ComputeDelaunay();
            void GetTets(std::vector<tet_element>& vtk_tet_list);

            private:
                vtkSmartPointer<vtkUnstructuredGrid> delaunay_input_mesh;
                vtkSmartPointer<vtkUnstructuredGrid> delaunay_output_mesh;

        };
    }
 
}
#endif//PIPER_CONTOUR_VTKDELAUNAY_H
