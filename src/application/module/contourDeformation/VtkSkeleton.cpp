#include "VtkSkeleton.h"
using namespace std;

namespace piper {
    namespace contourdeformation {

    VtkSkeleton::VtkSkeleton( VtkDisplay* display, vtkSmartPointer<vtkRenderer> renderer, boost::container::map<std::string, vtkSmartPointer<vtkActor>> actors)
    { 
        skeleton_renderer = renderer; 
        m_actors = actors;
        gebod_display = display;
        gebod_display->SetDisplayMode(DISPLAY_MODE::ENTITIES & DISPLAY_MODE::GEBOD);
    }


    VtkSkeleton::~VtkSkeleton()
    {

    }



///Compute the joint skeleton, which is a spline
    void VtkSkeleton::ComputeJointSkeleton(std::string name)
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

        //concatenate _splineelem to the bodyregion
        std::stringstream jname;
        jname << name << "_splineelem";
        gebod_display->AddVtkPointSet( functionSource->GetOutput(),jname.str(),DISPLAY_MODE::GEBOD);
        gebod_display->SetObjectColor(jname.str(), 1.0 , 1.0 ,0 ,0.8);
        gebod_display->SetObjectWidth(jname.str(),5);
        jname.clear();
    }

 
	void VtkSkeleton::ComputeSkeleton()
	{

        //Init hierarchy
        FEModel& m_fem = Context::instance().project().model().fem();
		Metadata& m_meta = Context::instance().project().model().metadata();
		parser.parseHbmSkeleton(m_fem, m_meta);
        
        //Populate the VTK DS from the intitalized hierarchy
        PopulateVTKConstructs(m_fem,m_meta);
        
        //Refresh the display
        gebod_display->Refresh();

	}



    void VtkSkeleton::ComputeContours()
    {
        //Init hierarchy
        FEModel& m_fem = Context::instance().project().model().fem();
        Metadata& m_meta = Context::instance().project().model().metadata();

        //Populate the VTK DS from the intitalized hierarchy
        CreateContoursFromSkeleton(m_fem,m_meta);

        //Refresh the display
        gebod_display->Refresh();
    }



///Compute bezier control points from hermite curve
    void VtkSkeleton::ComputeBezierCurve(MatrixXd spline_matrix)
	{
		bezier_ctrl_pts = transformObj.convertSplineToBezier(spline_matrix);
	}


///Compute the point for a bezier curve from a given u value
    std::vector<double> VtkSkeleton::ComputePointsFromBezier(MatrixXd bezier_ctrl_pts, double u)
    {
        double mum1,mum13,mu3;
        VectorXd temp_vector(3);
        vector<double> p,p1,p2,p3,p4;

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

    void VtkSkeleton::AddEndPointSphere(double* p,std::string lin_endname )
    {
        vtkSmartPointer<vtkSphereSource> sphereSource =
            vtkSmartPointer<vtkSphereSource>::New();

        sphereSource->SetCenter(p);
        sphereSource->SetRadius(3.0);

        gebod_display->AddVtkPointSet(sphereSource->GetOutput(),lin_endname,DISPLAY_MODE::GEBOD);
        gebod_display->SetObjectColor(lin_endname, 1.0 ,0.0,0.0,0.8);

 #if 0
        //Create a mapper and actor
        vtkSmartPointer<vtkPolyDataMapper> mapper =
            vtkSmartPointer<vtkPolyDataMapper>::New();

        vtkSmartPointer<vtkActor> actor =
            vtkSmartPointer<vtkActor>::New();

        mapper->SetInputConnection(sphereSource->GetOutputPort());
        actor->SetMapper(mapper);
        skeleton_renderer->AddActor(actor);
#endif
    }

    void VtkSkeleton::AddLinearSkeletonElement(double* p0,double* p1, std::string name)
    {
        vtkSmartPointer<vtkLineSource> lineSource = 
            vtkSmartPointer<vtkLineSource>::New();

        lineSource->SetPoint1(p0);
        lineSource->SetPoint2(p1);
        lineSource->Update();

        std::stringstream liname;
        //concatenate _linelem to the bodyregion
        liname << name << "_linelem";
        gebod_display->AddVtkPointSet(lineSource->GetOutput(),liname.str(),DISPLAY_MODE::GEBOD);
        gebod_display->SetObjectColor(liname.str(), 1.0 , 1.0 ,0 ,0.8);
        gebod_display->SetObjectWidth(liname.str(),5);
        liname.clear();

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


        //Get and Display the Gebod Frames - Had to call between two spline points, this is not good !!
        GebodFrames(m_fem, m_meta, temp1);


		//Get Second Extrimity
		gnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->joint_spline.point1);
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


        return(spline_matrix);
    }





    vtkSmartPointer<vtkPoints> VtkSkeleton::ScaleCircumference(vtkSmartPointer<vtkPoints> cutter_points,
                                                               double scaling_factor,double Origin[3])
    {

        vtkSmartPointer<vtkPoints> scaled_cutter_points = vtkSmartPointer<vtkPoints>::New();

        int NumPts = cutter_points->GetNumberOfPoints();

        double p[3];
        double translate_p[3],scale_p[3],scaled_p[3];
        for(int i = 0 ; i < NumPts; i++)
        {
            cutter_points->GetPoint(i,p);

            //Translate to the local coordinate space
            translate_p[0] = p[0] - Origin[0];
            translate_p[1] = p[1] - Origin[1];
            translate_p[2] = p[2] - Origin[2];

            //Scale the coords now
            scale_p[0] = translate_p[0]*scaling_factor;
            scale_p[1] = translate_p[1]*scaling_factor;
            scale_p[2] = translate_p[2]*scaling_factor;


            //Translate to WC
            scaled_p[0] = scale_p[0] + Origin[0];
            scaled_p[1] = scale_p[1] + Origin[1];
            scaled_p[2] = scale_p[2] + Origin[2];

            //Push to updated set of points
            scaled_cutter_points->InsertNextPoint(scaled_p);

        }

        return scaled_cutter_points;
    }

    //Set the scaling value for the circumelements.
    void VtkSkeleton::SetScalingValue(double scale_value, std::string circum_element)
    {
        ScalingValue = scale_value;
        scalingregion = circum_element;
        vtkPolyData *inputPolyData = NULL;

        std::string name;
        std::cout << ScalingValue << "   " << scalingregion <<std::endl;



        if(circum_element == "THIGH_CIRCUMFERENCE" )
            name = "thighr_circumelem";
        else if(circum_element == "CALF_CIRCUMFERENCE" )
            name = "ankletocalfr_circumelem";
        else if(circum_element == "FOREARM_CIRCUMFERENCE" )
            name = "forearmr_circumelem";

        std::cout << name  <<std::endl;
        m_actors = gebod_display->GetSceneActors();

         inputPolyData = (vtkPolyData*)(m_actors[name]->GetMapper()->GetInput());

         if(inputPolyData != NULL)
         {

            gebod_display->SelectActor(m_actors[name],true);
            //inputPolyData->DebugOn();

         //Compute the center of mass
           vtkSmartPointer<vtkCenterOfMass> centerOfMassFilter =
             vtkSmartPointer<vtkCenterOfMass>::New();

           centerOfMassFilter->SetInputData(inputPolyData);
           centerOfMassFilter->SetUseScalarsAsWeights(false);
           centerOfMassFilter->Update();
           double center[3];
           centerOfMassFilter->GetCenter(center);


         vtkSmartPointer<vtkPoints> scaled_cutter_points = vtkSmartPointer<vtkPoints>::New();
            scaled_cutter_points = ScaleCircumference(inputPolyData->GetPoints(),ScalingValue,center);
           inputPolyData->SetPoints(scaled_cutter_points);

           PlaceBoxWidgetAroundActor(name);

         }
         else
             std::cout << "Element not present" << std::endl;
    }


    //Computes the Gebod Frames and Displays them.
    void VtkSkeleton::GebodFrames(hbm::FEModel& m_fem, hbm::Metadata& m_meta,Joint* temp1)
    {

        Node* newnode1 = new Node();
        Node* newnode2 = new Node();
        Node* newnode3 = new Node();

        std::ofstream piku("piku2.txt");
        //ContoursHbmInterface conthbm;
        hbm::SId gnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->special_landmark1);
        std::cout << "special landmark1  " << temp1->special_landmark1 << "  "  << "size " << gnode.size() << std::endl;

        if(gnode.size() > 0)
        {
            std::set<Id>::iterator it;
            for (it = gnode.begin(); it != gnode.end(); ++it)
            {
                int x = *it;
                Node* iter = m_fem.get<Node>(*it);
                double ax, ay, az;
                ax = iter->getCoordX();
                ay = iter->getCoordY();
                az = iter->getCoordZ();
                std::cout << "  " << x << iter->getCoordX() << "  " << iter->getCoordY() << "  " << iter->getCoordZ() << std::endl;
                newnode1->setCoord(ax, ay, az);

            }

            gnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->special_landmark2);
            piku << std::endl << "special landmark2  " << temp1->special_landmark2 << "  " << "size " << gnode.size() << std::endl;
            for (it = gnode.begin(); it != gnode.end(); ++it)
            {
                int x = *it;
                Node* iter = m_fem.get<Node>(*it);
                double ax, ay, az;
                ax = iter->getCoordX();
                ay = iter->getCoordY();
                az = iter->getCoordZ();
                std::cout << "  " << x << iter->getCoordX() << "  " << iter->getCoordY() << "  " << iter->getCoordZ() << std::endl;
                newnode2->setCoord(ax, ay, az);

            }

            gnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->distal_landmark);
            piku << std::endl << "distal landmark  " << temp1->distal_landmark << "  " << "size " << gnode.size() << std::endl;
            for (it = gnode.begin(); it != gnode.end(); ++it)
            {
                int x = *it;
                Node* iter = m_fem.get<Node>(*it);
                double ax, ay, az;
                ax = iter->getCoordX();
                ay = iter->getCoordY();
                az = iter->getCoordZ();
                std::cout << "  " << x << iter->getCoordX() << "  " << iter->getCoordY() << "  " << iter->getCoordZ() << std::endl;
                newnode3->setCoord(ax, ay, az);

            }


        }


        //TODO: Call VTK Axes Actors from here.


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

 #endif


    }



    ///Creates Contour for a provided body region
    vtkSmartPointer<vtkPolyData> VtkSkeleton::CreateContourForBr(vtkPolyData* PolyDataBR, double Origin[],
                                                  double Normal[],int ContourCount ,double range[])
    {
        // Create a plane to cut
        vtkSmartPointer<vtkPlane> plane = vtkSmartPointer<vtkPlane>::New();
        plane->SetOrigin(Origin);
        plane->SetNormal(Normal);


        // Create cutter
        vtkSmartPointer<vtkCutter> cutter = vtkSmartPointer<vtkCutter>::New();

        //Set cutting function- Here a plane
        cutter->SetCutFunction(plane);

        //Set Cutter Input data
        cutter->SetInputData(PolyDataBR);

        //Set Cutter bounds
        //cutter->SetNumberOfContours(1);
        cutter->GenerateValues(ContourCount,range);
        cutter->Update();

        vtkSmartPointer<vtkPolyData> polyDataOut = vtkSmartPointer<vtkPolyData>::New();
        polyDataOut->DeepCopy(cutter->GetOutput());

        return polyDataOut;
    }

    ///Compute contours for a joint
        void VtkSkeleton::ComputeContourForJoint(Joint* temp1)
        {
            //TODO: Find necessary contours required for a joint
            double no_of_contours = 10;

            std::cout << std::endl;
            std::cout << __FUNCTION__ <<std::endl;
            std::cout << temp1->brname <<std::endl;
            std::cout << temp1->j_name <<std::endl;

            //Get the Model Actor
            std::string BodyRegion;
            if((temp1->brname == "thighl" && temp1->j_name != "hipl")|| temp1->brname =="ankletocalfl" || temp1->brname =="footl")
                BodyRegion = "Skin_left_leg";
            else if((temp1->brname == "thighr" && temp1->j_name != "hipr") || temp1->brname == "ankletocalfr"|| temp1->brname =="footr")
                BodyRegion = "Skin_right_leg";
            else
                BodyRegion = "NA";

            if(BodyRegion != "NA")
            {

                vtkPolyData *inputPolyData = (vtkPolyData*)(m_actors[BodyRegion]->GetMapper()->GetInput());


#ifdef DUMP_GRID
            if(temp1->brname == "thighr"){
                vtkSmartPointer<vtkXMLUnstructuredGridWriter> writer =
                    vtkSmartPointer<vtkXMLUnstructuredGridWriter>::New();
                  writer->SetFileName("temp1->brname.vtu");
                  writer->SetInputData(inputPolyData);

                  writer->Write();
            }
#endif


                double range[2],Normal[3];
                vector<double> curve_point;
                range[0] = - 1.0 ;
                range[1] = 1.0 ;

                curve_point = ComputePointsFromBezier(bezier_ctrl_pts,0.0);
                double old_p[3] = { curve_point[0],curve_point[1],curve_point[2]};


                for(double contour_count = 1 ; contour_count < no_of_contours; contour_count++)
                {

                    curve_point = ComputePointsFromBezier(bezier_ctrl_pts,contour_count/no_of_contours);
                    double curr_p[3] = { curve_point[0],curve_point[1],curve_point[2]};

                    Normal[0] = curr_p[0] - old_p[0];
                    Normal[1] = curr_p[1] - old_p[1];
                    Normal[2] = curr_p[2] - old_p[2];

                    // Create a plane to cut
                    vtkSmartPointer<vtkPlane> plane = vtkSmartPointer<vtkPlane>::New();
                    plane->SetOrigin(curr_p);
                    plane->SetNormal(Normal);


                    // Create cutter
                    vtkSmartPointer<vtkCutter> cutter = vtkSmartPointer<vtkCutter>::New();

                    //Set cutting function- Here a plane
                    cutter->SetCutFunction(plane);

                    //Set Cutter Input data
                    cutter->SetInputData(inputPolyData);

                    //Set Cutter bounds
                    cutter->GenerateValues(1,range);
                    cutter->Update();

                    vtkSmartPointer<vtkPolyData> polyDataOut = vtkSmartPointer<vtkPolyData>::New();
                    polyDataOut->DeepCopy(cutter->GetOutput());


                    // Lets get the cutter points
                    vtkSmartPointer<vtkPoints> cutter_points =
                            vtkSmartPointer<vtkPoints>::New();
                    cutter_points = polyDataOut->GetPoints();


                    //Scale circumference elements
                    double scaling_factor = 1.05;
                    vtkSmartPointer<vtkPoints> scaled_cutter_points = vtkSmartPointer<vtkPoints>::New();
                       scaled_cutter_points = ScaleCircumference(cutter_points,scaling_factor,curr_p);

                     //Update the cutter points
                     polyDataOut->SetPoints(scaled_cutter_points);

                     //Push the contour to skeleton Data structure
                     cutter_points = polyDataOut->GetPoints();
                     PushGeneratedContours(cutter_points,temp1);

                    //concatenate _contourelem and its no. to the jointname
                    std::stringstream jname;
                    jname << temp1->j_name << "_contourelem" << contour_count;
                    gebod_display->AddVtkPointSet( polyDataOut,jname.str(),DISPLAY_MODE::GEBOD);
                    gebod_display->SetObjectColor(jname.str(), 1.0 , 0.5 ,0 ,0.8);
                    gebod_display->SetObjectWidth(jname.str(),5);
                    jname.clear();


                    memcpy(old_p,curr_p,3*sizeof(double));
                }
            }
        }


    void VtkSkeleton::CreateContoursListForBR(hbm::FEModel& m_fem, hbm::Metadata& m_meta,Joint* temp1)
    {
        double Origin[3], Normal[3];
        double Proximal[3], Distal[3];
        double number_of_contours = 1;

            std::set<Id>::iterator it;
            //Get Proximal Landmark
            hbm::SId newnode = parser.skele.conthbm.getLandmarkNodeids(m_fem,m_meta, temp1->proximal_landmark);
            if(newnode.size() > 0)
                {
                    std::set<Id>::iterator it;
                    for (it = newnode.begin(); it != newnode.end(); ++it)
                    {
                        int x = *it;
                        Node* iter = m_fem.get<Node>(*it);
                        Proximal[0] = iter->getCoordX();
                        Proximal[1] = iter->getCoordY();
                        Proximal[2] = iter->getCoordZ();
                    }

                    //Get Distal Landmark
                    std::set<Id>::iterator it2;
                    newnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->distal_landmark);
                    for (it = newnode.begin(); it != newnode.end(); ++it)
                    {
                        int x = *it;
                        Node* iter = m_fem.get<Node>(*it);

                        Distal[0] = iter->getCoordX();
                        Distal[1] = iter->getCoordY();
                        Distal[2] = iter->getCoordZ();


                    }


                    Normal[0] = Proximal[0] - Distal[0];
                    Normal[1] = Proximal[1] - Distal[1];
                    Normal[2] = Proximal[2] - Distal[2];

                    //Get the Model Actor
                    std::string BodyRegion;
                    if(temp1->brname == "thighl" || temp1->brname =="ankletocalfl")
                        BodyRegion = "Skin_left_leg";
                    else if(temp1->brname == "thighr" || temp1->brname == "ankletocalfr" )
                        BodyRegion = "Skin_right_leg";
                    else //Not found, intersect with full model
                        BodyRegion = "NA";

                    std::cout << BodyRegion << std::endl;

                    if(temp1->brname == "thighl" || temp1->brname == "thighr")
                        number_of_contours = 40;
                    else if( temp1->brname == "ankletocalfr" || temp1->brname == "ankletocalfl")
                        number_of_contours = 60;

                    if(BodyRegion != "NA")
                    {

                        vtkPolyData *inputPolyData = (vtkPolyData*)(m_actors[BodyRegion]->GetMapper()->GetInput());


        #ifdef DUMP_GRID
                    if(temp1->brname == "thighr"){
                        vtkSmartPointer<vtkXMLUnstructuredGridWriter> writer =
                            vtkSmartPointer<vtkXMLUnstructuredGridWriter>::New();
                          writer->SetFileName("temp1->brname.vtu");
                          writer->SetInputData(inputPolyData);

                          writer->Write();
                    }
        #endif


                        double distance = sqrt(vtkMath::Distance2BetweenPoints(Proximal, Distal));


                        double range[2];
                        range[0] = - distance/2 ;
                        range[1] = distance/2 ;

                        double Location[3];

                        for(double contour_no = 0 ; contour_no < number_of_contours ; contour_no++)
                        {

                            //Linear interpolation of contour location between proximal and distal landmark
                            Location[0] = Proximal[0]*(contour_no / number_of_contours ) + Distal[0]*((number_of_contours - contour_no) / number_of_contours);
                            Location[1] = Proximal[1]*(contour_no / number_of_contours ) + Distal[1]*((number_of_contours - contour_no) / number_of_contours);
                            Location[2] = Proximal[2]*(contour_no / number_of_contours ) + Distal[2]*((number_of_contours - contour_no) / number_of_contours);

                            vtkSmartPointer<vtkPolyData> cutteroutput = CreateContourForBr(inputPolyData,Location,Normal,1 ,range);

                            // Lets get the cutter points
                            vtkSmartPointer<vtkPoints> cutter_points =
                                    vtkSmartPointer<vtkPoints>::New();
                            cutter_points = cutteroutput->GetPoints();


                            //Scale circumference elements
                            //double scaling_factor = ScalingValue;
                            double scaling_factor = 1.05;
                            double center[3];
                            center[0] = cutteroutput->GetCenter()[0];
                            center[1] = cutteroutput->GetCenter()[1];
                            center[2] = cutteroutput->GetCenter()[2];
                            vtkSmartPointer<vtkPoints> scaled_cutter_points = vtkSmartPointer<vtkPoints>::New();
                               scaled_cutter_points = ScaleCircumference(cutter_points,scaling_factor,center);

                             //Update the cutter points
                             cutteroutput->SetPoints(scaled_cutter_points);

                            //concatenate _circumelem to the bodyregion
                            std::stringstream name;
                            name << temp1->brname << "_contourelem" << contour_no ;


                            //Push the contour to skeleton Data structure
                            cutter_points = cutteroutput->GetPoints();
                            PushGeneratedContours(cutter_points,temp1);

                            gebod_display->AddVtkPointSet(cutteroutput,name.str(),DISPLAY_MODE::GEBOD);
                            gebod_display->SetObjectColor(name.str(), 1.0 , 0.2 ,0 ,0.8);
                            gebod_display->SetObjectWidth(name.str(),4);
                            name.clear();

                        }


                    }
            }
    }


    /// Push the points got from thr VTK cutter to the contour data structures.
    void VtkSkeleton::PushGeneratedContours(vtkSmartPointer<vtkPoints> cutter_points,Joint* temp1)
    {
        double p[3];
        Contour* contour = new Contour();
        Node* node = new Node;

        int NumPts = cutter_points->GetNumberOfPoints();


        for(int i = 0 ; i < NumPts; i++)
        {
            cutter_points->GetPoint(i,p);
            node->setCoord(p[0],p[1],p[2]);
            contour->contour_points.push_back(node);
        }
		hbm::Metadata* m_meta;
		if (temp1->j_name == "kneel"){
			
			m_meta->m_hbm_contours.knee_left1.push_back(contour);
		}
		else if (temp1->j_name == "anklel"){
			m_meta->m_hbm_contours.left_ankle.push_back(contour);
		}
        temp1->jcontour.push_back(contour);
    }


    void VtkSkeleton::GebodCircumElements(hbm::FEModel& m_fem, hbm::Metadata& m_meta,Joint* temp1)
    {
        double Origin[3], Normal[3];
        int number_of_contours = 1;


        hbm::SId gnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->circum);
        std::set<Id>::iterator it;
        cout << std::endl << "size " << gnode.size() << std::endl;
        if(gnode.size() > 0)
        {
            for (it = gnode.begin(); it != gnode.end(); ++it)
            {
                int x = *it;
                Node* iter = m_fem.get<Node>(*it);
                Origin[0] = iter->getCoordX();
                Origin[1] = iter->getCoordY();
                Origin[2] = iter->getCoordZ();
            }

            //Get Proximal Landmark
            hbm::SId newnode = parser.skele.conthbm.getLandmarkNodeids(m_fem,m_meta, temp1->proximal_landmark);
            std::set<Id>::iterator it;
            for (it = newnode.begin(); it != newnode.end(); ++it)
            {
                int x = *it;
                Node* iter = m_fem.get<Node>(*it);
                Normal[0] = iter->getCoordX();
                Normal[1] = iter->getCoordY();
                Normal[2] = iter->getCoordZ();
			}

            //Get Distal Landmark
            std::set<Id>::iterator it2;
            newnode = parser.skele.conthbm.getLandmarkNodeids(m_fem, m_meta, temp1->distal_landmark);
            for (it = newnode.begin(); it != newnode.end(); ++it)
            {
                int x = *it;
                Node* iter = m_fem.get<Node>(*it);

                Normal[0] = Normal[0] - iter->getCoordX();
                Normal[1] = Normal[1] - iter->getCoordY();
                Normal[2] = Normal[2] - iter->getCoordZ();
			}

            //Get the Model Actor
            std::string BodyRegion;
            if(temp1->brname == "thighl" || temp1->brname =="ankletocalfl" || temp1->brname =="footl")
                BodyRegion = "Skin_left_leg";
            else if(temp1->brname == "thighr" || temp1->brname == "ankletocalfr" || temp1->brname == "footr")
                BodyRegion = "Skin_right_leg";
            else if(temp1->brname == "forearml" || temp1->brname == "handl" || temp1->brname == "upperarml")
                BodyRegion = "Skin_left_arm";
            else if(temp1->brname == "forearmr" || temp1->brname == "handr" || temp1->brname == "upperarmr")
                BodyRegion = "Skin_right_arm";
            else if(temp1->brname == "neck")
                BodyRegion = "Skin_neck";
            else if(temp1->brname == "pelvis")
                BodyRegion = "Skin_pelvis";
            else if(temp1->brname == "upperarml" || temp1->brname == "upperarmr") //Does upperarm corresponds to shoulder ?
                BodyRegion = "Skin_shoulder";
            else if(temp1->brname == "torso")
                BodyRegion = "Skin_thorax";
            else //Not found, intersect with full model
                BodyRegion = "Skin";

            std::cout << BodyRegion << std::endl;

            vtkPolyData *inputPolyData = (vtkPolyData*)(m_actors[BodyRegion]->GetMapper()->GetInput());


#ifdef DUMP_GRID
            if(temp1->brname == "thighr"){

                vtkSmartPointer<vtkXMLUnstructuredGridWriter> writer =
                    vtkSmartPointer<vtkXMLUnstructuredGridWriter>::New();
                  writer->SetFileName("temp1->brname.vtu");
                  writer->SetInputData(inputPolyData);

                  writer->Write();
            }
#endif


            //Get Data Bounds Here
            double minBound[3];
            minBound[0] = inputPolyData->GetBounds()[0];
            minBound[1] = inputPolyData->GetBounds()[2];
            minBound[2] = inputPolyData->GetBounds()[4];

            double maxBound[3];
            maxBound[0] = inputPolyData->GetBounds()[1];
            maxBound[1] = inputPolyData->GetBounds()[3];
            maxBound[2] = inputPolyData->GetBounds()[5];

            double center[3];
            center[0] = inputPolyData->GetCenter()[0];
            center[1] = inputPolyData->GetCenter()[1];
            center[2] = inputPolyData->GetCenter()[2];

            double distanceMin = sqrt(vtkMath::Distance2BetweenPoints(minBound, center));
            double distanceMax = sqrt(vtkMath::Distance2BetweenPoints(maxBound, center));

            double range[2];
            range[0] = - distanceMin ;
            range[1] = distanceMax ;

            vtkSmartPointer<vtkPolyData> cutteroutput = CreateContourForBr(inputPolyData,Origin,Normal,number_of_contours ,range);


            // Lets get the cutter points
            vtkSmartPointer<vtkPoints> cutter_points =
                    vtkSmartPointer<vtkPoints>::New();
            cutter_points = cutteroutput->GetPoints();


            //Scale circumference elements
            double scaling_factor = ScalingValue;
            vtkSmartPointer<vtkPoints> scaled_cutter_points = vtkSmartPointer<vtkPoints>::New();
               scaled_cutter_points = ScaleCircumference(cutter_points,scaling_factor,Origin);

             //Update the cutter points
             cutteroutput->SetPoints(scaled_cutter_points);



            //concatenate _circumelem to the bodyregion
            std::stringstream name;
            name << temp1->brname << "_circumelem";
            gebod_display->AddVtkPointSet(cutteroutput,name.str(),DISPLAY_MODE::GEBOD);
            gebod_display->SetObjectColor(name.str(), 1.0 , 1.0 ,0 ,0.8);
            gebod_display->SetObjectWidth(name.str(),4);
            name.clear();

        }
    }


    void VtkSkeleton::PopulateVTKConstructs(hbm::FEModel& m_fem, hbm::Metadata& m_meta)
    {
            Joint* temp = parser.skele.head; //Not an elegatn way, skele was already made a global variable.
			std::queue<Joint*> local;
			local.push(parser.skele.head);
			while (local.size() != 0){
				Joint* temp1 = local.front();
				hbm::SId newnode;
				cout << temp1->j_name << std::endl;
				cout << temp1->brname << std::endl;
				if (temp1->sp){


                    MatrixXd spline_matrix = GetHermiteSpline(m_fem, m_meta, temp1);

                    //Init the Bezier Curve
                    ComputeBezierCurve(spline_matrix);
                    
                    //Get the spline type joint skeleton
                    std::string name(temp1->j_name);
                    ComputeJointSkeleton(name);

                    //Get and Display the Gebod Circumelements
                    GebodCircumElements(m_fem, m_meta, temp1);

                    //Get and Display get contour
                    //CreateContoursListForBR(m_fem, m_meta, temp1);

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

                std::stringstream endname;
                endname << temp1->brname << "_proximal";
                AddEndPointSphere(proximal,endname.str());
                endname.clear();
                endname << temp1->brname << "_distal";
                AddEndPointSphere(distal,endname.str());


                AddLinearSkeletonElement(proximal,distal,temp1->brname);

				local.pop();
				if (temp1->left != NULL)
					local.push(temp1->left);
				if (temp1->middle != NULL)
					local.push(temp1->middle);
				if (temp1->right != NULL)
					local.push(temp1->right);
			}

    }

    void VtkSkeleton::CreateContoursFromSkeleton(hbm::FEModel& m_fem, hbm::Metadata& m_meta)
    {
           std::queue<Joint*> local;
            local.push(parser.skele.head);
            while (local.size() != 0){
                Joint* temp1 = local.front();
                cout << temp1->j_name << std::endl;
                cout << temp1->brname << std::endl;
                if (temp1->sp){

                    MatrixXd spline_matrix = GetHermiteSpline(m_fem, m_meta, temp1);

                    //Init the Bezier Curve
                    ComputeBezierCurve(spline_matrix);

                    ComputeContourForJoint(temp1);

                    //Get and Display get contour
                    CreateContoursListForBR(m_fem, m_meta, temp1);

                }
                local.pop();
                if (temp1->left != NULL)
                    local.push(temp1->left);
                if (temp1->middle != NULL)
                    local.push(temp1->middle);
                if (temp1->right != NULL)
                    local.push(temp1->right);
            }

    }



    //TODO:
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


    //Not working

        class vtkBoxCallback : public vtkCommand
     {
     public:
         static vtkBoxCallback *New()
         {
             return new vtkBoxCallback;
         }

         vtkSmartPointer<vtkActor> m_actor;

         void SetActor(vtkSmartPointer<vtkActor> actor)
         {
             m_actor = actor;
         }

         virtual void Execute(vtkObject *caller, unsigned long, void*)
         {
             vtkSmartPointer<vtkBoxWidget2> boxWidget =
                 vtkBoxWidget2::SafeDownCast(caller);

             vtkSmartPointer<vtkTransform> t =
                 vtkSmartPointer<vtkTransform>::New();

             vtkBoxRepresentation::SafeDownCast(boxWidget->GetRepresentation())->GetTransform(t);
             this->m_actor->SetUserTransform(t);
         }

         vtkBoxCallback(){}
     };


     void VtkSkeleton::PlaceBoxWidgetAroundActor(std::string name)
     {
         vtkSmartPointer<vtkBoxWidget2> boxWidget = vtkSmartPointer<vtkBoxWidget2>::New();
             boxWidget->GetRepresentation()->SetPlaceFactor(1.25); // Default is 0.5
             boxWidget->GetRepresentation()->PlaceWidget(m_actors[name]->GetBounds());
             boxWidget->SetInteractor(skeleton_renderer->GetRenderWindow()->GetInteractor());
             // Set up a callback for the interactor to call so we can manipulate the actor
             vtkSmartPointer<vtkBoxCallback> boxCallback =
                 vtkSmartPointer<vtkBoxCallback>::New();
             boxCallback->SetActor(m_actors[name]);
             boxWidget->AddObserver(vtkCommand::InteractionEvent, boxCallback);
             boxWidget->On();
     }






}

}
 
