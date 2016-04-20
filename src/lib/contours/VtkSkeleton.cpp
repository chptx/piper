#include "VtkSkeleton.h"

namespace piper {
    namespace contours {


    VtkSkeleton::VtkSkeleton()
    {
    	/*Init for knee joint*/
    	//TODO: There should be Get spline fcuntions in contour lib. Or some other nice way to get the splines.
    	spline_matrix << 434.65955 - 457.04715 / 4, -109.00997 + 30.77372 / 4, -57.960609 + 56.682649 / 4
    			, 451.62830 + 206.63 / 6, -136.33018 + 15.3426 / 6, -22.662910 + 235.45 / 6
				, 457.04715 / 1.5, -30.77372 / 1.5, -56.682649 / 1.5
				, +206.63 / 1.2, +15.3426 / 1.2, 235.45 / 1.2;
    }



	void VtkSkeleton::ComputeJointSkeleton()
    {
/*
		double p0[3] = bezier_ctrl_pts.data();
		double p1[3] = bezier_ctrl_pts(1);
		double p2[3] = bezier_ctrl_pts(2);
		double p3[3] = bezier_ctrl_pts(3);

		// Create a vtkPoints object and store the points in it
		vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();

		//Allocate for 4 control points of the joint being represented by a bezier curve
		SkeletonJoint->Allocate(4);

		SkeletonJoint->InsertNextPoint(p0, vtkPath::MOVE_TO);
		SkeletonJoint->InsertNextPoint(p1, vtkPath::CUBIC_CURVE);
		SkeletonJoint->InsertNextPoint(p2, vtkPath::CUBIC_CURVE);
		SkeletonJoint->InsertNextPoint(p3, vtkPath::CUBIC_CURVE);
*/
	}



	void VtkSkeleton::ComputeSkeleton()
	{

	}


	void VtkSkeleton::ComputeBezierCurve()
	{
		Eigen::MatrixXd pointx(3, 1);
		Eigen::MatrixXd pointy(3, 1);
		Eigen::MatrixXd pointz(3, 1);
		bezier_ctrl_pts = transformObj.convertSplineToBezier(spline_matrix);
	}




}

}
 
