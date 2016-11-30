#include <Python.h>

#include "PythonScript.h"

#include <QDir>

namespace piper {

PythonScript::PythonScript()
    : m_errorCode(0)
{ }

void PythonScript::run(QString scriptPath)
{
    QDir::setCurrent(QFileInfo(scriptPath).absoluteDir().absolutePath());
    FILE *fp = fopen(scriptPath.toUtf8(), "r");
    m_errorCode = PyRun_SimpleFileExFlags(fp, scriptPath.toUtf8(), true, nullptr);
}

}
