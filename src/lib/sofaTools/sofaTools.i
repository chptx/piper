%module sofa

//%begin %{
//#ifdef _MSC_VER
//#define SWIG_PYTHON_INTERPRETER_NO_DEBUG
//#endif
//%}

%include "std_string.i"
%include "std_vector.i"

%{
#include "hbm/types.h"
#include "hbm/HumanBodyModel.h"
#include "generateRigid.h"
#include "entity.h"
%}

namespace std {
%template(Vecd) std::vector<double>;
%template(Vecui) std::vector<unsigned int>;
}

namespace piper {

namespace hbm {
    typedef unsigned int Id;
}

namespace sofaTools {

std::vector<double> generateRigid(piper::hbm::HumanBodyModel const& model, std::string const& entityName, double density);

std::vector<unsigned int> getEntityNodesIndex(std::string const& entityName, piper::hbm::Id groupId);

}
}
