#include "contourCLj.h"

using namespace std;
namespace piper {
	namespace hbm {

		ContourCLj::ContourCLj() {
			
		}

		ContourCLj::~ContourCLj()
		{
		}

		void ContourCLj::setName(string jtname){
			name = jtname;
		}

		void ContourCLj::setChildBodyRegion(ContourCLbr* childbr){
			childbodyregion = childbr;
		}

		void ContourCLj::setParentBodyRegion(ContourCLbr* parentbr){
			parentbodyregion = parentbr;
		}

		vector<Contour*> ContourCLj::getJointContours(){
			return jointcont;
		}

		vector<string> ContourCLj::getFlexionAxisLanadmarks(){
			return flexionaxeslandmarks;
		}

		vector<string> ContourCLj::getJointSplineInfo(){
			return spline_vec_info;
		}

		vector<string> ContourCLj::getJointSplineVector(){
			return spline_vector;
		}

	}
}