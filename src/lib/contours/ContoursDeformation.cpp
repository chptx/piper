#include "ContoursDeformation.h"

using namespace std;
using namespace piper::hbm;
namespace piper {
	namespace contours {

		ContoursDeformation::ContoursDeformation() {
		}

		ContoursDeformation::~ContoursDeformation()
		{
		}

		void ContoursDeformation::prePopulateHingeJointContours(std::vector<Contour*> A, std::vector<Contour*> B, std::vector<Contour*> J1, std::vector<Contour*> J2, hbm::Metadata& c_meta){
			c_meta.m_hbm_contours.joint_contours_a = A; /// Contours at fixed side
			c_meta.m_hbm_contours.joint_contours_b = B; /// Contours at moving side
			c_meta.m_hbm_contours.joint_contours_j1 = J1; /// Contours of joint near fixed side
			c_meta.m_hbm_contours.joint_contours_j2 = J2; /// Contours of joint near moving side
		}

		void ContoursDeformation::RepositionHingeJointContours(double flexion_angle, hbm::FEModel& c_femodel, hbm::Metadata& c_meta, Eigen::MatrixXd axes, Eigen::MatrixXd spline_matrix){

		}

		double ContoursDeformation::PreprocessHingeJointAngle(double flexion_angle, double initial_angle){
			flexion_angle = initial_angle - flexion_angle;
			return flexion_angle;
		}

		std::vector<double> ContoursDeformation::ContourPlaneABCD(Contour cont){
			std::vector<double> abcd;
			vector<Node*> plane_temp;
			cont.get_points_for_plane();
			plane_temp = cont.plane_points;	/*!< member function of Contours class returns a vector of pointer to three nodes */
			abcd = generate_abcd(plane_temp.at(0), plane_temp.at(1), plane_temp.at(2));
			return abcd;
		}

	}
}