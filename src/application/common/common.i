%module common

%include "std_string.i"

%{
#include "Context.h"
#include <hbm/HumanBodyModel.h>
%}

namespace piper {

%nodefaultctor Context;
%nodefaultdtor Context;

class Context
{

public:
    static Context& instance();

    piper::hbm::HumanBodyModel& model();

    void newModel(std::string const& rulesFile, std::string const& sourceModelFile);
    void openModel(std::string const& modelFile);
    void saveModel(std::string const& modelFile);

};
}
