%module common

//%begin %{
//#ifdef _MSC_VER
//#define SWIG_PYTHON_INTERPRETER_NO_DEBUG
//#define _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH
//#define _CRT_SECURE_INVALID_PARAMETER(expr)
//#endif
//%}

%include "std_string.i"

%{
#include <units/units.h>
#include <hbm/HumanBodyModel.h>
#include <hbm/EnvironmentModels.h>
#include <hbm/target.h>

#include "ModuleParameter.h"
#include "Project.h"
#include "Context.h"
#include "message.h"

#include "batch_sofaPositioning.h"
%}

namespace piper {

namespace units {
enum class Length {m, dm, cm, mm};
}

class ModuleParameter {
public:

    bool getBool(std::string const& moduleName, std::string const& parameterName);
    unsigned int getUInt(std::string const& moduleName, std::string const& settingName);
    float getFloat(std::string const& moduleName, std::string const& settingName);

    template<typename T>
    void set(std::string const& moduleName, std::string const& parameterName, T value);

    %template(setBool) set<bool>;
    %template(setInt) set<int>;
    %template(setFloat) set<float>;

};

%nodefaultctor Context;
%nodefaultdtor Context;
class Context // TODO: context should not be wrapped
{
public:
    static std::string tempDirectoryPath() const;
};

class Project {
public:

    Project();
    Project(std::string const& projectFile);

    void read(std::string const& projectFile);
    void write(std::string const& projectFile);

    void importModel(std::string const& formatrulesFile, std::string const& modelrulesFile, std::string const& sourceModelFile, piper::units::Length lengthUnit);
    void exportModel(std::string const& directory);

    piper::hbm::HumanBodyModel& model();
    piper::hbm::EnvironmentModels& environment();
    piper::hbm::TargetList& target();
    piper::ModuleParameter& moduleParameter();
};

void physPosiDeform(piper::Project & model, piper::hbm::TargetList const& target);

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
    void logDone(std::string const& message="") {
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


