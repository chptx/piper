%module common

%include "std_string.i"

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

    void newModel(std::string const& sourceModelFile);
    void openModel(std::string const& modelFile);
    void saveModel(std::string const& modelFile);
};
}
