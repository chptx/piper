%module anatomyDB

%include "std_string.i"

%{
#include "query.h"
%}

//%include "query.h"


namespace piper {
namespace anatomydb {

void init(std::string const& databaseFile="");
bool isBone(std::string const& name);


} // anatomydb
} // piper
