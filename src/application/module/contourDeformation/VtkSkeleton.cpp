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
        actor->GetProperty()->SetLineWidth(5);
        actor->GetProperty()->SetColor(1,1,0);
    }

 
	void VtkSkeleton::ComputeSkeleton()
	{

        //Init hierarchy
        FEModel& m_fem = Context::instance().project().model().fem();
		Metadata& m_meta = Context::instance().project().model().metadata();
		parser.parseHbmSkeleton(m_fem, m_meta);
        
        //Populate the VTK DS from the intitalized hierarchy
        PopulateVTKConstructs(m_fem,m_meta);
        
        //Render the skeleton
        skeleton_renderer->GetRenderWindow()->Render();
	}



///Compute bezier control points from hermite curve
	void VtkSkeleton::ComputeBezierCurve(MatrixXd spline_matrix)
	{

    	std::cout << "spline_matrix" << std::endl;
    	std::cout << spline_matrix << std::endl;

		bezier_ctrl_pts = transformObj.convertSplineToBezier(spline_matrix);

		std::cout << "bezier_ctrl_pts" << std::endl;
		std::cout << bezier_ctrl_pts << std::endl;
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

        std::cout << "Coords on curve " << std::endl;
        std::cout << p[0] <<" " << p[1] <<" " << p[2] << std::endl;

        return(p);

    }

    void VtkSkeleton::AddEndPointSpheres(double* p0,double* p1)
    {
        vtkSmartPointer<vtkSphereSource> sphereSource1 =
            vtkSmartPointer<vtkSphereSource>::New();

        sphereSource1->SetCenter(p0);
        sphereSource1->SetRadius(0.1);

        vtkSmartPointer<vtkSphereSource> sphereSource2 =
            vtkSmartPointer<vtkSphereSource>::New();

        sphereSource2->SetCenter(p1);
        sphereSource2->SetRadius(6.0);

        //Create a mapper and actor
        vtkSmartPointer<vtkPolyDataMapper> mapper =
            vtkSmartPointer<vtkPolyDataMapper>::New();

        vtkSmartPointer<vtkActor> actor =
            vtkSmartPointer<vtkActor>::New();

        mapper->SetInputConnection(sphereSource1->GetOutputPort());
        actor->SetMapper(mapper);
        skeleton_renderer->AddActor(actor);

        mapper->SetInputConnection(sphereSource2->GetOutputPort());
        actor->SetMapper(mapper);
        skeleton_renderer->AddActor(actor);

    }

    void VtkSkeleton::AddLinearSkeletonElement(double* p0,double* p1)
    {
        vtkSmartPointer<vtkLineSource> lineSource = 
            vtkSmartPointer<vtkLineSource>::New();

        lineSource->SetPoint1(p0);
        lineSource->SetPoint2(p1);
        lineSource->Update();

        vtkSmartPointer<vtkPolyDataMapper> mapper = 
            vtkSmartPointer<vtkPolyDataMapper>::New();
        mapper->SetInputConnection(lineSource->GetOutputPort());

        vtkSmartPointer<vtkActor> actor = 
            vtkSmartPointer<vtkActor>::New();
        actor->SetMapper(mapper);
        actor->GetProperty()->SetLineWidth(5);
        actor->GetProperty()->SetColor(1,1,0);

        skeleton_renderer->AddActor(actor);

    }


    MatrixXd VtkSkeleton::GetHermiteSpline(hbm::FEModel& m_fem, hbm::Metadata& m_meta,Joint* temp1)
    {
		Eigen::MatrixXd p0(3,1);
		Eigen::MatrixXd p1(3, 1);
		Eigen::MatrixXd z1(3, 1);
		Eigen::MatrixXd z2(3, 1);
		Eigen::MatrixXd tant1(3, 1);
		Eigen::MatrixXd tant2(3, 1);

		//Get First Extrimity
		hbm::SId gnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->joint_spline.point0);
		std::set<Id>::iterator it;
		for (it = gnode.begin(); it != gnode.end(); ++it)
		{
			int x = *it;
			Node* iter = m_fem.get<Node>(*it);
			p0 << iter->getCoordX()
				, iter->getCoordY()
				, iter->getCoordZ();
		}


		//Get Second Extrimity
		gnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->joint_spline.point1);
		cout << endl << "sizeee" << gnode.size() << endl;
		for (it = gnode.begin(); it != gnode.end(); ++it)
		{
			int x = *it;
			Node* iter = m_fem.get<Node>(*it);
			p1 << iter->getCoordX()
				, iter->getCoordY()
				, iter->getCoordZ();
		}
		
        //Get Tangent 1
		gnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->joint_spline.tangent1);
        for (it = gnode.begin(); it != gnode.end(); ++it)
        {
			int x = *it;
			Node* iter = m_fem.get<Node>(*it);
			z1 << iter->getCoordX()
				, iter->getCoordY()
				, iter->getCoordZ();

		}

		//Get Tangent 2
		gnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->joint_spline.tangent2);
		for (it = gnode.begin(); it != gnode.end(); ++it)
		{
			int x = *it;
		    Node* iter = m_fem.get<Node>(*it);
			z2 << iter->getCoordX()
				, iter->getCoordY()
				, iter->getCoordZ();
        }


		tant1 << (p0(0, 0) - z1(0, 0)) / 1.5
				, (p0(1, 0) - z1(1, 0)) / 1.5
				, (p0(2, 0) - z1(2, 0)) / 1.5;

		tant2 << (z2(0, 0) - p1(0, 0)) / 1.2
				, (z2(1, 0) - p1(1, 0)) / 1.2
				, (z2(2, 0) - p1(2, 0)) / 1.2;


        MatrixXd spline_matrix(4,3);
        
        spline_matrix << p0(0,0),p0(1,0),p0(2,0),
            p1(0,0),p1(1,0),p1(2,0),
            tant1(0,0),tant1(1,0),tant1(2,0),
            tant2(0,0),tant2(1,0),tant2(2,0);

        std::cout <<"AT "  << __LINE__<< std::endl;
        std::cout << spline_matrix << std::endl;

        return(spline_matrix);
    }

    void VtkSkeleton::PopulateVTKConstructs(hbm::FEModel& m_fem, hbm::Metadata& m_meta)
    {
            Joint* temp = parser.skele.head; //Not an elegatn way, skele was already made a global variable.
			cout << "list is " << endl;
			std::queue<Joint*> local;
			local.push(parser.skele.head);
			while (local.size() != 0){
				Joint* temp1 = local.front();
				hbm::SId newnode;
				cout << temp1->j_name << endl;
				cout << temp1->brname << endl;
				if (temp1->sp){

                    
                    MatrixXd spline_matrix = GetHermiteSpline(m_fem, m_meta, temp1);
                    
                    std::cout << spline_matrix << std::endl;

                    //Init the Bezier Curve
                    ComputeBezierCurve(spline_matrix);
                    
                    //Get the spline type joint skeleton
                    ComputeJointSkeleton();

//Joint Frame info is coming wrong
#if 0
                    //Get the joint info
                    EntityJoint ent_joint(temp1->entityjointname);
                    cout << "piperid 1" << ent_joint.getEntity1FrameId() << std::endl;
                    cout << "piperid 2" << ent_joint.getEntity2FrameId() << std::endl; //0


                    //Get Origin for the frame
                    const Id& originId = m_fem.getFrame(ent_joint.getEntity1FrameId()).getOriginId();
                    Node const& nodeorigin = m_fem.getNode(originId);

                    //Get First dir for the frame
                    const Id& firstdirid = m_fem.getFrame(ent_joint.getEntity1FrameId()).getFirstDirectionId();
                    Node const& nodefirstdir = m_fem.getNode(firstdirid);

                    //Get Second point in plane
                    const Id& seconddirid = m_fem.getFrame(ent_joint.getEntity1FrameId()).getPlaneId();
                    Node const& nodeseconddir = m_fem.getNode(seconddirid);
                    draw.frame(skeleton_renderer->GetRenderWindow(), nodeorigin, nodefirstdir, nodeseconddir);
                    draw.plane(skeleton_renderer->GetRenderWindow(), nodeorigin, nodefirstdir, nodeseconddir);
#endif
				}


                double proximal[3],distal[3];
                
                //Get Proximal Landmark
				newnode = parser.skele.conthbm.getLandmarkNodeids(m_fem,m_meta, temp1->proximal_landmark);
				std::set<Id>::iterator it;
				for (it = newnode.begin(); it != newnode.end(); ++it)
				{
					int x = *it; 
					Node* iter = m_fem.get<Node>(*it);
                    proximal[0] = iter->getCoordX();
                    proximal[1] = iter->getCoordY();
                    proximal[2] = iter->getCoordZ();
				}

                //Get Distal Landmark
				std::set<Id>::iterator it2;
				newnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->distal_landmark);
				for (it = newnode.begin(); it != newnode.end(); ++it)
				{
					int x = *it;
					Node* iter = m_fem.get<Node>(*it);
                    
                    distal[0] = iter->getCoordX();
                    distal[1] = iter->getCoordY();
                    distal[2] = iter->getCoordZ();

				}
                AddEndPointSpheres(proximal,distal);
                AddLinearSkeletonElement(proximal,distal);

				local.pop();
				if (temp1->left != NULL)
					local.push(temp1->left);
				if (temp1->middle != NULL)
					local.push(temp1->middle);
				if (temp1->right != NULL)
					local.push(temp1->right);
			}
    }

    void VtkSkeleton::RemoveSkeletonActors()
    {
        std::cout << "Remove Actors:" << std::endl;
        vtkActorCollection* actorCollection = skeleton_renderer->GetActors();
        actorCollection->InitTraversal();
 
        for(vtkIdType i = 0; i < actorCollection->GetNumberOfItems(); i++)
        {
            vtkActor* nextActor = actorCollection->GetNextActor();
            std::cout << "nextActor " << i << " : " << nextActor->GetClassName() << std::endl;
            if(nextActor->IsA("vtkLineSource") || nextActor->IsA("vtkParametricFunctionSource"))
            {
                std::cout << "nextActor " << i << " is a skeleton element" << std::endl;
            }
            else
            {
                std::cout << "nextActor " << i << " is NOT a skeleton element" << std::endl;
            }
        }

    }


}

}
 
