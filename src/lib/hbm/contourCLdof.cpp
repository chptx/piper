#include "contourCLdof.h"

 
using namespace std;
namespace piper {
	namespace hbm {

		ContourCLdof::ContourCLdof() {
		}

		ContourCLdof::~ContourCLdof()
		{
		}

		vector<string> ContourCLdof::getMotionaxes(){
			return motion_axes;
		}

		vector<string> ContourCLdof::getReferenceaxes(){
			return reference_axes;
		}

		vector<string> ContourCLdof::getTargetaxes(){
			return target_axes;
		}

		string ContourCLdof::getdofname(){
			return dofname;
		}

		void ContourCLdof::setMotionaxes(std::string axes1, std::string axes2){
			motion_axes.clear();
			motion_axes.push_back(axes1);
			motion_axes.push_back(axes1);
		}

		void ContourCLdof::setReferenceaxes(string axes1, string axes2){
			reference_axes.clear();
			reference_axes.push_back(axes1);
			reference_axes.push_back(axes2);
		}

		void ContourCLdof::setTargetaxes(string axes1, string axes2){
			target_axes.clear();
			target_axes.push_back(axes1);
			target_axes.push_back(axes2);
		}

		void ContourCLdof::setName(string name){
			dofname = name;
		}

	}
}
