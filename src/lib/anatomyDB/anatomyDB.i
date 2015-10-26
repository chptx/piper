%module anatomyDB

%begin %{
#ifdef _MSC_VER
#define SWIG_PYTHON_INTERPRETER_NO_DEBUG
#endif
%}

%include "std_string.i"
%include "std_vector.i"

%{
#include "query.h"
%}

namespace std {
%template(Vecstr) std::vector<std::string>;
}


namespace piper {
namespace anatomydb {

void init(std::string const& databaseFile="");
bool isBone(std::string const& name);
bool isLandmark(std::string const& name);
std::vector<std::string> getLandmarkBoneList(std::string const& name);


} // anatomydb
} // piper
