#ifndef PIPER_CONTOUR_CONTOURGEN_H
#define PIPER_CONTOUR_CONTOURGEN_H
/** @brief 	A class for visualization of HBM Skeleton.
	*
	* @author Sukhraj Singh @date 2016
	*/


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
#include <vtkLineSource.h>
#include <vtkProperty.h>
#include <vtkSphereSource.h>

//For Gebod Circums
#include <vtkPlane.h>
#include <vtkCutter.h>
#include <vtkMath.h>
#include <vtkStripper.h>
#include <vtkSplineFilter.h>
#include <vtkSpline.h>
#include <vtkKochanekSpline.h>
#include <vtkPolyLine.h>
#include <vtkCellArray.h>
#include <vtkCellData.h>
#include <vtkTransform.h>
#include <vtkTransformPolyDataFilter.h>
#include <vtkVertexGlyphFilter.h>
#include <vtkTubeFilter.h>
#include <vtkCenterOfMass.h>



// For vtkBoxWidget2:
#include <vtkBoxWidget2.h>
#include <vtkBoxRepresentation.h>
#include <vtkCommand.h>
#include <vtkTransform.h>


//for dump
#include <vtkXMLUnstructuredGridWriter.h>



#include "hbm/HumanBodyModel.h"
#include "hbm/Metadata.h"
#include "hbm/EntityJoint.h"
#include "common/Context.h"
#include "common/VtkDisplayHighlighters.h"

#include "contours/SpaceTransform.h"
#include "contours/ParserContourFile.h"
#include "contours/Joint.h"
#include "contours/ContoursHbmInterface.h"
#include "common/VtkDisplay.h"

#include "contours/ParseContourCL.h"
#include "contours/main_repositioning.h"

#include "common/message.h"
#include "common/logging.h"

using namespace piper::hbm;
using namespace piper::contours;
using Eigen::MatrixXd;
using Eigen::VectorXd;
using Eigen::RowVectorXd;
namespace piper {
    //namespace contourdeformation {
class ContourGen {
    public:
        ~ContourGen();
        static ContourGen* getInstance();
        void Init();
        bool ReadContourCL(string file);
        bool ComputeSkeleton();
        void RemoveSkeletonActors();
        void SetScalingValue(double scale_value, std::string circum_element);
        void ComputeContours();

        void GetContourforBR(std::string br_name);
        void GetContoursforJoint(std::string j_name);
        void GetContourforJoint(std::string j_name);

        void UpdateContoursListForBR();

        void ForceContourGen();

        void DisplayAxes(hbm::FEModel& m_fem, hbm::Metadata& m_meta, ContourCLj* p_joint);

        void HideContoursListForBR(float opacity = 0);
		piper::contours::ProcessingFunc process_func;
		//Init hierarchy
		FEModel& m_fem = Context::instance().project().model().fem();
		Metadata& m_meta = Context::instance().project().model().metadata();
		MainRepositioning main_repo;

		void drawSpline(Eigen::MatrixXd splineMatrix);

private:
        //Singleton class for contours
        static bool IsCreated;
        static ContourGen *m_ContourGen;
        ContourGen();



        VtkDisplayHighlighters draw;


	        MatrixXd bezier_ctrl_pts;
	        SpaceTransform transformObj;

            void ComputeJointSkeleton(std::string name);
	        void ComputeBezierCurve(MatrixXd spline_matrix);
            std::vector<double> ComputePointsFromBezier(MatrixXd bezier_ctrl_pts, double u);
            MatrixXd GetHermiteSpline(hbm::FEModel& m_fem, hbm::Metadata& m_meta,ContourCLbr* current_br,int iter);
			vtkSmartPointer<vtkRenderer> skeleton_renderer;
            void AddLinearSkeletonElement(double* p0,double* p1, std::string name);
			
			//@Aditya
			void AddCLbrElement(std::vector<hbm::NodePtr>, std::string name);

			void AddEndPointSphere(double* p,std::string lin_endname );
			
			//@Aditya
			void AddLctrlptSphere(hbm::NodePtr p, std::string lin_endname);
			
			void PopulateVTKConstructs(hbm::FEModel& m_fem, hbm::Metadata& m_meta);
            void CreateContoursFromSkeleton(hbm::FEModel& m_fem, hbm::Metadata& m_meta);
            void GebodCircumElements(hbm::FEModel& m_fem, hbm::Metadata& m_meta,ContourCLbr* current_br,int curr_el);
			void GebodCircumElementsjoints(hbm::FEModel& m_fem, hbm::Metadata& m_meta, ContourCLj* currentj, int curr_el);
			void GebodFrames(hbm::FEModel& m_fem, hbm::Metadata& m_meta, ContourCLbr *current_br, int iter);
            void CreateContoursListForBR(hbm::FEModel& m_fem, hbm::Metadata& m_meta, ContourCLbr *current_br);
            vtkSmartPointer<vtkPoints> ScaleCircumference(vtkSmartPointer<vtkPoints> cutter_points,
                                                          double scaling_factor,double Origin[3]);
            vtkSmartPointer<vtkPoints> ScaleLinearElement(vtkSmartPointer<vtkPoints> points);
            vtkSmartPointer<vtkPolyData> CreateContourForBr(vtkUnstructuredGrid* PolyDataBR,double Origin[],
                                                            double Normal[],int ContourCount ,double range[]);
            void ComputeContourForJoint(ContourCLbr *current_br, int index);

            void PushGeneratedJointContours(vtkSmartPointer<vtkPoints> cutter_points,ContourCLbr* current_br,int index,std::string name, double uval);
            void PushGeneratedContours(vtkSmartPointer<vtkPoints> cutter_points, ContourCLbr *temp1, double contcount, std::string name);

             vtkSmartPointer<vtkAxesActor> CreateLocalFrame(double axes_first[], double axes_second[], double axes_center[]);
            void ComputeLinearElement(hbm::FEModel& m_fem, hbm::Metadata& m_meta,ContourCLbr* current_br);
            void CreateSphereForBR(hbm::FEModel& m_fem, hbm::Metadata& m_meta,ContourCLbr* current_br);
            void CreateSplineForBR(hbm::FEModel& m_fem, hbm::Metadata& m_meta,ContourCLbr* current_br);
            void CreateContourForSplineBR(hbm::FEModel& m_fem, hbm::Metadata& m_meta,ContourCLbr* current_br);

            void ExtendContour(vtkSmartPointer<vtkPolyData> polyDataOut, int count, double *curr_p, ContourCLbr *current_br, double scaling_factor = 1.25);
			
			//@Aditya
			void ComputeBodyRegionElement(hbm::FEModel& m_fem, hbm::Metadata& m_meta, ContourCLbr* current_br);


            void CreateContourForChildElement(hbm::FEModel& m_fem, hbm::Metadata& m_meta,ContourCLbr* current_br);

            void GetSplineTangent(MatrixXd bezier_ctrl_pts, double u, double* normal);


            void RemoveContourActors();
            void ClearPushedContours();

            contours::ParserContourFile parser;
            ContoursHbmInterface m_conthbm;

            //Contour Parser
            contours::ParseContourCL parsecontcl;

            boost::container::map<std::string, vtkSmartPointer<VtkDisplayActor>> *m_actors;
            std::vector< std::string > ContourActors;
            std::vector< std::string > CircumActors;
            std::vector< std::string > CLActors;

            bool IsContourCreated ;
            double ScalingValue = 1.0;
            std::string scalingregion;
    };

}
 
//}
#endif//PIPER_CONTOUR_ContourGen_H
