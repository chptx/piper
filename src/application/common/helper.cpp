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
        tmp /= "piper-" + QString::number(QCoreApplication::applicationPid()).toStdString();
        if (!module.empty())
            tmp /= module;
        if (doCreateNotExisting && !boost::filesystem::exists(tmp))
        if (!boost::filesystem::create_directories(tmp))
            pCritical() << "Temporary path could not be created: " << tmp.string();
        return tmp.string();
    }

    QString octaveScriptDirectoryPath()
    {
        return QCoreApplication::applicationDirPath() + "/../share/octave";
    }

    QString qtHelpFilePath()
    {
        return QCoreApplication::applicationDirPath() + "/../share/doc/piper.qhc";
    }


    QString shareFolderPath()
    {
        return QCoreApplication::applicationDirPath() + "/../../share";
    }

    int runPythonScript(QString scriptPath, QStringList args)
    {
        //QString intermediate_script_file = shareFolderPath() + "/python/traceback_to_piper.py";

        QString currentPath = QDir::currentPath();
        QString scriptWorkingDir = QFileInfo(scriptPath).absoluteDir().absolutePath();
        if (!QDir::setCurrent(scriptWorkingDir))
            pWarning() << "Working directory could not be changed to :" << scriptWorkingDir;

        char**argv = new char*[args.size() + 1];
        argv[0] = new char[scriptPath.size() + 1];
        strcpy(argv[0], scriptPath.toStdString().c_str());


        //char**argv = new char*[args.size()+2];

        //argv[0] = new char[intermediate_script_file.size()+1];
        //strcpy(argv[0], intermediate_script_file.toStdString().c_str());

        //argv[1] = new char[scriptPath.size() + 1];
        //strcpy(argv[1], scriptPath.toStdString().c_str());


        for (int i = 0; i<args.size(); ++i) {
            argv[i + 1] = new char[args[i].size() + 1];
            strcpy(argv[i + 1], args[i].toStdString().c_str());

        }
        //new: PySys_SetArgvEx(args.size() + 2, argv, 0);
        //new: for (size_t i = 0; i<args.size() + 2; ++i)
        PySys_SetArgvEx(args.size() + 1, argv, 0);
        for (size_t i = 0; i<args.size() + 1; ++i)
        {
            delete[] argv[i];
        }
        delete[] argv;

        PyObject* pyFileObject = PyFile_FromString(scriptPath.toUtf8().data(), const_cast<char*>("r"));
        int errorCode = PyRun_SimpleFileExFlags(PyFile_AsFile(pyFileObject), scriptPath.toUtf8().constData(), true, nullptr);
        //PyObject* pyFileObject = PyFile_FromString(intermediate_script_file.toUtf8().data(), const_cast<char*>("r"));
        //int errorCode = PyRun_SimpleFileExFlags(PyFile_AsFile(pyFileObject), intermediate_script_file.toUtf8().constData(), true, nullptr);
        QDir::setCurrent(currentPath);
        return errorCode;
    }

}
