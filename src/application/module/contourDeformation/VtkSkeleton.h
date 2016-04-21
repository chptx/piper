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
#include <vtkSmartPointer.h>
#include <vtkDoubleArray.h>
#include <vtkActor.h>
#include <vtkRenderer.h>

#include "hbm/HumanBodyModel.h"
#include "hbm/Metadata.h"


#include "contours/SpaceTransform.h"


using namespace std;
using namespace piper::hbm;
using namespace piper::contours;
using Eigen::MatrixXd;
using Eigen::VectorXd;
using Eigen::RowVectorXd;
namespace piper {
    namespace contourdeformation {
class VtkSkeleton {
    public:
        VtkSkeleton();
        VtkSkeleton( vtkSmartPointer<vtkRenderer> renderer);
        ~VtkSkeleton();
	    //Set VTK Unstructured Grid of points
	    void ComputeSkeleton();

        private:
	       // MatrixXd spline_matrix(4,3);
	        MatrixXd bezier_ctrl_pts;
	        SpaceTransform transformObj;

	        void ComputeJointSkeleton();
	        void ComputeBezierCurve();
            std::vector<double> ComputePointsFromBezier(MatrixXd bezier_ctrl_pts, double u);

			vtkSmartPointer<vtkRenderer> skeleton_renderer;

    };
}
 
}
#endif//PIPER_CONTOUR_VTKSKELETON_H
