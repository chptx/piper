%module common

%{
#include "Context.h"
%}

namespace piper {

%nodefaultctor Context;
%nodefaultdtor Context;

class Context
{

public:
    static Context& instance();

};
}
