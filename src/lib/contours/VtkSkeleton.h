#ifndef PIPER_CONTOUR_VTKSKELETON_H
#define PIPER_CONTOUR_VTKSKELETON_H


#include <vector>
#include <boost/container/map.hpp>

#include "vtkSmartPointer.h"
#include "vtkPolyData.h"
#include "vtkFloatArray.h"
#include "vtkPoints.h"
#include "vtkCellType.h"
#include "vtkIdTypeArray.h"
#include "vtkIntArray.h"
#include "vtkPointData.h"
#include "vtkPoints.h"


#include "hbm/HumanBodyModel.h"
#include "hbm/Metadata.h"


using namespace std;
using namespace piper::hbm;
namespace piper {
    namespace contours {
class VtkSkeleton {
    public:
        VtkSkeleton();
	    //Set VTK Unstructured Grid of points
	    void SetDataForSkeleton(const vector<Node>& node_list);
	    void ComputeSkeleton();


        private:


    };
}
 
}
#endif//PIPER_CONTOUR_VTKSKELETON_H
