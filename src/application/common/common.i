%module common

//%begin %{
//#ifdef _MSC_VER
//#define SWIG_PYTHON_INTERPRETER_NO_DEBUG
//#endif
//%}

%include "std_string.i"

%{
#include "ModuleParameter.h"
#include "Context.h"
#include "message.h"
#include <hbm/HumanBodyModel.h>
#include <hbm/EnvironmentModels.h>
#include <hbm/target.h>
%}

namespace piper {

%nodefaultctor Context;
%nodefaultdtor Context;

class ModuleParameter {
public:

    bool getBool(std::string const& moduleName, std::string const& parameterName);
    unsigned int getUInt(std::string const& moduleName, std::string const& settingName);
    float getFloat(std::string const& moduleName, std::string const& settingName);

};

class Context
{

public:
    static Context& instance();

    piper::hbm::HumanBodyModel& model();
    piper::hbm::EnvironmentModels& environment();
    piper::hbm::TargetList& target();
    piper::ModuleParameter& moduleParameter();

    std::string tempDirectoryPath() const;

    void newModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, std::string const& lengthUnit);
    void openModel(std::string const& modelFile);
    void saveModel(std::string const& modelFile);

};

}

%inline
%{
// specific wrapping for logging functions as c++ stream cannot be wrapped as-is

    void log(std::string const& message) {
        piper::Context::log() << QString::fromStdString(message) << piper::lendl;
    }
    void logSuccess(std::string const& message) {
        piper::Context::log() << piper::SUCCESS;
        log(message);
    }
    void logInfo(std::string const& message) {
        piper::Context::log() << piper::INFO;
        log(message);
    }
    void logStart(std::string const& message) {
        piper::Context::log() << piper::START;
        log(message);
    }
    void logDone(std::string const& message) {
        piper::Context::log() << piper::DONE;
        log(message);
    }
    void logWarning(std::string const& message) {
        piper::Context::log() << piper::WARNING;
        log(message);
    }
    void logError(std::string const& message) {
        piper::Context::log() << piper::ERRORMSG;
        log(message);
    }
    void logFailed(std::string const& message) {
        piper::Context::log() << piper::FAILEDMSG;
        log(message);
    }

%}
