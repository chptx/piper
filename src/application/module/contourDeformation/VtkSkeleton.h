#ifndef PIPER_CONTOUR_VTKSKELETON_H
#define PIPER_CONTOUR_VTKSKELETON_H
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

#include "hbm/HumanBodyModel.h"
#include "hbm/Metadata.h"
#include "hbm/EntityJoint.h"
#include "common/Context.h"
#include "module/metaEditor/draw.h"

#include "contours/SpaceTransform.h"
#include "contours/ParserContourFile.h"
#include "contours/Joint.h"
#include "contours/ContoursHbmInterface.h"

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
	    void ComputeSkeleton();
        void RemoveSkeletonActors();
        private:
	        Draw draw;
	       // MatrixXd spline_matrix(4,3);
	        MatrixXd bezier_ctrl_pts;
	        SpaceTransform transformObj;

	        void ComputeJointSkeleton();
	        void ComputeBezierCurve(MatrixXd spline_matrix);
            std::vector<double> ComputePointsFromBezier(MatrixXd bezier_ctrl_pts, double u);
            MatrixXd GetHermiteSpline(hbm::FEModel& m_fem, hbm::Metadata& m_meta,Joint* temp1);
			vtkSmartPointer<vtkRenderer> skeleton_renderer;
            void AddLinearSkeletonElement(double* p0,double* p1);
            void AddEndPointSpheres(double* p0,double* p1);
            void PopulateVTKConstructs(hbm::FEModel& m_fem, hbm::Metadata& m_meta);
            contours::ParserContourFile parser;
    };
}
 
}
#endif//PIPER_CONTOUR_VTKSKELETON_H
