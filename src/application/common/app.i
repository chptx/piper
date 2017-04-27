%module app

//%begin %{
//#ifdef _MSC_VER
//#define SWIG_PYTHON_INTERPRETER_NO_DEBUG
//#define _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH
//#define _CRT_SECURE_INVALID_PARAMETER(expr)
//#endif
//%}

%include "exception.i"

%include "std_string.i"
%include "std_list.i"
%include "std_vector.i"

%{
#include <units/units.h>
#include <hbm/HumanBodyModel.h>
#include <hbm/EnvironmentModels.h>
#include <hbm/target.h>

#include "message.h"
#include "logging.h"
#include "helper.h"
#include "Context.h"
#include "ModuleParameter.h"
#include "Project.h"

#include "batch.h"
%}

%exception {
  try {
    $action
  } catch (const std::runtime_error& e) {
    pCritical() << e.what(); //TODO add information on exception source
    SWIG_exception(SWIG_RuntimeError,const_cast<char*>(e.what()));
  }
}

%template(Listui) std::list<unsigned int>;
%template(vecDouble) std::vector<double>;

namespace piper {

namespace units {
enum class Length {m, dm, cm, mm};
}

%nodefaultctor Context;
%nodefaultdtor Context;
class Context {
public:
    static piper::Context& instance();
    piper::Project& project();
    bool busyTaskCancelRequested() const;
    void addNewHistory(std::string const& historyName);

};

class ModuleParameter {
public:

    bool getBool(std::string const& moduleName, std::string const& parameterName);
    unsigned int getUInt(std::string const& moduleName, std::string const& settingName);
    std::list<unsigned int> getListUInt(std::string const& moduleName, std::string const& parameterName);
    double getDouble(std::string const& moduleName, std::string const& settingName);

    template<typename T>
    void set(std::string const& moduleName, std::string const& parameterName, T value);

    %template(setBool) set<bool>;
    %template(setInt) set<int>;
    %template(setFloat) set<float>;

};


class Project {
public:

    Project();
    Project(std::string const& projectFile);

    void read(std::string const& projectFile);
    void write(std::string const& projectFile);

    void importModel(std::string const& modelrulesFile);
    void exportModel(std::string const& directory);

    piper::hbm::HumanBodyModel& model();
    piper::hbm::EnvironmentModels& environment();
    piper::hbm::TargetList& target();
    piper::ModuleParameter& moduleParameter();
};

std::string tempDirectoryPath(std::string const& module="");

}

%include "batch.h"

%inline
%{
// specific wrapping for logging functions as QDebug stream cannot be wrapped as-is

    void logDebug(std::string const& message) {
        pDebug() << QString::fromStdString(message);
    }
    void logInfo(std::string const& message) {
        pInfo() << piper::INFO << QString::fromStdString(message);
    }
    void logWarning(std::string const& message) {
        pWarning() << QString::fromStdString(message);
    }
    void logError(std::string const& message) {
        pCritical() << QString::fromStdString(message);
    }

    void logSuccess(std::string const& message) {
        pInfo() << piper::SUCCESS << QString::fromStdString(message);
    }
    void logStart(std::string const& message) {
        pInfo() << piper::START << QString::fromStdString(message);
    }
    void logDone(std::string const& message="") {
        pInfo() << piper::DONE << QString::fromStdString(message);
    }

    void modelUpdated() {
        piper::Context::instance().modelUpdated();
    }

    void metadataChanged() {
        piper::Context::instance().metadataChanged();
    }

    void targetChanged() {
        piper::Context::instance().targetChanged();
    }

    void historyListChanged() {
        piper::Context::instance().historyListChanged();
    }

%}


