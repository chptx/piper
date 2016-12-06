#include <Python.h>

#include <iostream>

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
	QString scriptWorkingDir = QFileInfo(scriptPath).absoluteDir().absolutePath();
	if (!QDir::setCurrent(scriptWorkingDir))
		pWarning() << "Working directory could not be changed to :" << scriptWorkingDir;
	
	PyObject* pyFileObject = PyFile_FromString(scriptPath.toUtf8().data(), "r");
	m_success = (0 == PyRun_SimpleFileExFlags(PyFile_AsFile(pyFileObject), scriptPath.toUtf8().constData(), true, nullptr));
    QDir::setCurrent(currentPath);
    if (!m_success)
        throw std::runtime_error("PythonScript: error in script: "+scriptPath.toStdString());
    pInfo() << DONE;
}

}
