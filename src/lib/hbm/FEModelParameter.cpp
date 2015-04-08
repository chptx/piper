#include "FEModelParameter.h"


using namespace std;
namespace piper { 
	namespace hbm {
		void FEModelParameter::setValue( const std::string& valuename, const std::vector<double>& value) {
			m_def[valuename] = value;
		}
	}
}