#include <Python.h>

#include "PythonScript.h"

#include <QDir>

namespace piper {

void PythonScript::run(QString scriptPath)
{
    QDir::setCurrent(QFileInfo(scriptPath).absoluteDir().absolutePath());
    FILE *fp = fopen(scriptPath.toUtf8(), "r");
    int errorCode = PyRun_SimpleFileExFlags(fp, scriptPath.toUtf8(), true, nullptr);
}

}
