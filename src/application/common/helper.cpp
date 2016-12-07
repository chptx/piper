#include <Python.h>

#include "helper.h"

#include <boost/filesystem.hpp>

#include <QCoreApplication>
#include <QString>
#include <QDir>
#include <QFileInfo>

#include "logging.h"

namespace piper {

std::string tempDirectoryPath(std::string const& module, bool doCreateNotExisting)
{
    boost::filesystem::path tmp = boost::filesystem::temp_directory_path();
    tmp /= "piper-"+QString::number(QCoreApplication::applicationPid()).toStdString();
    if (!module.empty())
        tmp /= module;
    if (doCreateNotExisting && !boost::filesystem::exists(tmp))
        if (!boost::filesystem::create_directories(tmp))
            pCritical() << "Temporary path could not be created: " << tmp.string();
    return tmp.string();
}

QString octaveScriptDirectoryPath()
{
    return QCoreApplication::applicationDirPath()+"/../share/octave";
}

QString qtHelpFilePath()
{
    return QCoreApplication::applicationDirPath()+"/../share/doc/piper.qhc";
}

int runPythonScript(QString scriptPath)
{
    QString currentPath = QDir::currentPath();
    QString scriptWorkingDir = QFileInfo(scriptPath).absoluteDir().absolutePath();
    if (!QDir::setCurrent(scriptWorkingDir))
        pWarning() << "Working directory could not be changed to :" << scriptWorkingDir;

    PyObject* pyFileObject = PyFile_FromString(scriptPath.toUtf8().data(), "r");
    int errorCode = PyRun_SimpleFileExFlags(PyFile_AsFile(pyFileObject), scriptPath.toUtf8().constData(), true, nullptr);
    QDir::setCurrent(currentPath);
    return errorCode;
}

}
