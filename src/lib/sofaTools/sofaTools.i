%module sofa

%include "std_string.i"
%include "std_vector.i"

%{
//#include "generateRigid.h"
#include "hbm/HumanBodyModel.h"
%}

namespace std {
%template(Vecd) std::vector<double>;
}

namespace piper {
namespace sofaTools {

//std::vector<double> generateRigid(piper::hbm::HumanBodyModel const& model, std::string const& entityName, double density);

}
}
