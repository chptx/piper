#ifndef PIPER_CONTOUR_VTKSKELETON_H
#define PIPER_CONTOUR_VTKSKELETON_H


#include <vector>
#include <boost/container/map.hpp>

#include "vtkSmartPointer.h"
#include "vtkPolyData.h"
#include "vtkFloatArray.h"
#include "vtkIntArray.h"
#include "vtkPointData.h"

#include "vtkPoints.h"
#include <vtkParametricSpline.h>
#include <vtkPolyData.h>
#include <vtkPolyDataMapper.h>
#include <vtkParametricFunctionSource.h>


#include "hbm/HumanBodyModel.h"
#include "hbm/Metadata.h"


#include "SpaceTransform.h"


using namespace std;
using namespace piper::hbm;
using Eigen::MatrixXd;
using Eigen::VectorXd;

namespace piper {
    namespace contours {
class VtkSkeleton {
    public:
        VtkSkeleton();
	    //Set VTK Unstructured Grid of points
	    void ComputeJointSkeleton();
	    void ComputeSkeleton();
        std::vector<double> ComputePointsFromBezier(MatrixXd bezier_ctrl_pts, double u);

        private:
	        MatrixXd spline_matrix;
	        MatrixXd bezier_ctrl_pts;
	        SpaceTransform transformObj;

	        void ComputeBezierCurve();

    };
}
 
}
#endif//PIPER_CONTOUR_VTKSKELETON_H
