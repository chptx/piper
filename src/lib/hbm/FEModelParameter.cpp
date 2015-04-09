#include "FEModelParameter.h"


using namespace std;
namespace piper { 
	namespace hbm {
		void FEModelParameter::setValue( const std::string& valuename, const std::vector<double>& value) {
			m_def[valuename] = value;
		}

		vector<double> FEModelParameter::get( const std::string& valuename) const {
			return m_def.at(valuename);
		}

	}
}