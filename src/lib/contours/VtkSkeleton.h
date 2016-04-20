#ifndef PIPER_CONTOUR_VTKSKELETON_H
#define PIPER_CONTOUR_VTKSKELETON_H


#include <vector>
#include <boost/container/map.hpp>

#include "vtkSmartPointer.h"
#include "vtkPolyData.h"
#include "vtkFloatArray.h"
#include "vtkIntArray.h"
#include "vtkPointData.h"

//For VTK path
#include "vtkNew.h"
#include "vtkPath.h"
#include "vtkPoints.h"

#include "hbm/HumanBodyModel.h"
#include "hbm/Metadata.h"


#include "SpaceTransform.h"


using namespace std;
using namespace piper::hbm;
using Eigen::MatrixXd;

namespace piper {
    namespace contours {
class VtkSkeleton {
    public:
        VtkSkeleton();
	    //Set VTK Unstructured Grid of points
	    void ComputeJointSkeleton();
	    void ComputeSkeleton();


        private:
	        MatrixXd spline_matrix;
	        MatrixXd bezier_ctrl_pts;
	        vtkNew<vtkPath> SkeletonJoint;
	        SpaceTransform transformObj;

	        void ComputeBezierCurve();

    };
}
 
}
#endif//PIPER_CONTOUR_VTKSKELETON_H
