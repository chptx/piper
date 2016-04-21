#include "VtkSkeleton.h"

namespace piper {
    namespace contourdeformation {

    VtkSkeleton::VtkSkeleton( vtkSmartPointer<vtkRenderer> renderer)
    {
 // skeleton_renderer = vtkSmartPointer<vtkRenderer>::New();

        skeleton_renderer = renderer; 

    }

    VtkSkeleton::VtkSkeleton()
    {

    }

    VtkSkeleton::~VtkSkeleton()
    {

    }




///Compute the joint skeleton, which is a spline
	void VtkSkeleton::ComputeJointSkeleton()
    {

        vector<double> curve_point;

        curve_point = ComputePointsFromBezier(bezier_ctrl_pts,0.0);
		double p0[3] = { curve_point[0],curve_point[1],curve_point[2]};

        curve_point = ComputePointsFromBezier(bezier_ctrl_pts,0.35);
		double p1[3] = { curve_point[0],curve_point[1],curve_point[2]};

        curve_point = ComputePointsFromBezier(bezier_ctrl_pts,0.65);
		double p2[3] = { curve_point[0],curve_point[1],curve_point[2]};


        curve_point = ComputePointsFromBezier(bezier_ctrl_pts,1.0);
		double p3[3] = { curve_point[0],curve_point[1],curve_point[2]};


        // Create a vtkPoints object and store the points in it
        vtkSmartPointer<vtkPoints> points = vtkSmartPointer<vtkPoints>::New();
        points->InsertNextPoint(p0);
        points->InsertNextPoint(p1);
        points->InsertNextPoint(p2);
        points->InsertNextPoint(p3);

        vtkSmartPointer<vtkParametricSpline> spline =
            vtkSmartPointer<vtkParametricSpline>::New();
        spline->SetPoints(points);

        vtkSmartPointer<vtkParametricFunctionSource> functionSource =
            vtkSmartPointer<vtkParametricFunctionSource>::New();
        functionSource->SetParametricFunction(spline);
        functionSource->Update();

        // Setup actor and mapper
        vtkSmartPointer<vtkPolyDataMapper> mapper =
            vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper->SetInputConnection(functionSource->GetOutputPort());

        vtkSmartPointer<vtkActor> actor = 
            vtkSmartPointer<vtkActor>::New();
        actor->SetMapper(mapper);
        skeleton_renderer->AddActor(actor);

}

 
	void VtkSkeleton::ComputeSkeleton()
	{
        //Init the Bezier Curve
        ComputeBezierCurve();
        //Get the joint skeleton
        ComputeJointSkeleton();


	}



///Compute bezier control points from hermite curve
	void VtkSkeleton::ComputeBezierCurve()
	{
MatrixXd spline_matrix(4,3);
        //spline_matrix(4,3);
    	/*Init for knee joint*/
    	//TODO: There should be Get spline fcuntions in contour lib. Or some other nice way to get the splines.
    	spline_matrix << 434.65955 - 457.04715 / 4, -109.00997 + 30.77372 / 4, -57.960609 + 56.682649 / 4
    			, 451.62830 + 206.63 / 6, -136.33018 + 15.3426 / 6, -22.662910 + 235.45 / 6
				, 457.04715 / 1.5, -30.77372 / 1.5, -56.682649 / 1.5
				, +206.63 / 1.2, +15.3426 / 1.2, 235.45 / 1.2;

		bezier_ctrl_pts = transformObj.convertSplineToBezier(spline_matrix);std::cout<< __LINE__ << __FUNCTION__ << std::endl;
	}


///Compute the point for a bezier curve from a given u value
    std::vector<double> VtkSkeleton::ComputePointsFromBezier(MatrixXd bezier_ctrl_pts, double u)
    {
        double mum1,mum13,mu3;
        VectorXd temp_vector(3);
        vector<double> p,p1,p2,p3,p4;

        std::cout << bezier_ctrl_pts.row(0) << std::endl;
        temp_vector =  bezier_ctrl_pts.row(0);
        p1.resize(temp_vector.size());
        VectorXd::Map(&p1[0], temp_vector.size()) = temp_vector;

        temp_vector =  bezier_ctrl_pts.row(1);
        p2.resize(temp_vector.size());
        VectorXd::Map(&p2[0], temp_vector.size()) = temp_vector;

        temp_vector =  bezier_ctrl_pts.row(2);
        p3.resize(temp_vector.size());
        VectorXd::Map(&p3[0], temp_vector.size()) = temp_vector;

        temp_vector =  bezier_ctrl_pts.row(3);
        p4.resize(temp_vector.size());
        VectorXd::Map(&p4[0], temp_vector.size()) = temp_vector;


        mum1 = 1 - u;
        mum13 = mum1 * mum1 * mum1;
        mu3 = u*u*u;
        p.resize(3);
        p[0] = mum13*p1[0] + 3*u*mum1*mum1*p2[0] + 3*u*u*mum1*p3[0] + mu3*p4[0];
        p[1] = mum13*p1[1] + 3*u*mum1*mum1*p2[1] + 3*u*u*mum1*p3[1] + mu3*p4[1];
        p[2] = mum13*p1[2] + 3*u*mum1*mum1*p2[2] + 3*u*u*mum1*p3[2] + mu3*p4[2];

        return(p);

    }

}

}
 
