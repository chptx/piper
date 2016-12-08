#include <Python.h>

#include "PythonScript.h"

#include <exception>

#include <QFileInfo>

#include "logging.h"
#include "helper.h"

namespace piper {

PythonScript::PythonScript()
    : m_success(false)
{ }

//void PythonScript::setArgs(QStringList args)
//{
//    std::vector<char*> argv;

//    for (std::size_t i = 0; i< args.size(); ++i)
//        argv[i]=args[i].toStdString().c_str();

//    PySys_SetArgvEx(args.size(), argv.data(), 0);

//    delete[] argv;
//}

void PythonScript::run(QString scriptPath, QStringList args)
{
    if (!QFileInfo::exists(scriptPath)) {
        m_success = false;
        throw std::runtime_error("PythonScript: file not found: "+scriptPath.toStdString());
    }
    
    pInfo() << START << "running script at " << scriptPath << " - arguments: " << args;
    m_success = (0 == piper::runPythonScript(scriptPath, args));

    if (!m_success)
        throw std::runtime_error("PythonScript: error in script: "+scriptPath.toStdString());
    pInfo() << DONE;
}

}
