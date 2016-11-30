#include <Python.h>

#include "PythonScript.h"

#include <exception>

#include <QDir>
#include <QFileInfo>

#include "logging.h"

namespace piper {

PythonScript::PythonScript()
    : m_success(false)
{ }

void PythonScript::run(QString scriptPath)
{
    if (!QFileInfo::exists(scriptPath)) {
        m_success = false;
        throw std::runtime_error("PythonScript: file not found: "+scriptPath.toStdString());
    }
    pInfo() << START << "running script at " << scriptPath;
    QString currentPath = QDir::currentPath();
    QDir::setCurrent(QFileInfo(scriptPath).absoluteDir().absolutePath());
    FILE *fp = fopen(scriptPath.toUtf8(), "r");
    m_success = (0 == PyRun_SimpleFileExFlags(fp, scriptPath.toUtf8(), true, nullptr));
    QDir::setCurrent(currentPath);
    if (!m_success)
        throw std::runtime_error("PythonScript: error in script: "+scriptPath.toStdString());
    pInfo() << DONE;
}

}
