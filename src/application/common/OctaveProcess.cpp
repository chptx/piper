#include "OctaveProcess.h"

#include <QCoreApplication>
#include <QProcessEnvironment>
#include <QFileInfo>
#include <QDebug>

#include <iostream>

#include "common/logging.h"
#include "common/helper.h"

namespace piper
{

    //Default constructor
    OctaveProcess::OctaveProcess(bool matlabCompatibleMode)
        : m_matlabCompatibleMode(matlabCompatibleMode)
    {
        setProcessChannelMode(QProcess::MergedChannels);

        //If piper have been regulary installed on a computer 
        if (QProcessEnvironment::systemEnvironment().contains("OCTAVE_ROOT")) {
            // If the user/dev specified an octave installation, use it
            setProgram(QProcessEnvironment::systemEnvironment().value("OCTAVE_ROOT") + "/bin/octave");
        }
        else {
            // Look for Octave in the application folder
            QString octavePath = QCoreApplication::applicationDirPath() + "/octave/bin/octave";
            if (QFileInfo(octavePath).exists())
                setProgram(octavePath);
            else
                // if not found try to use the system wide installed octave
                setProgram("octave");

//            else{
//                pInfo() << WARNING << "We cannot execute the octave script, because Octave.exe is not accessible from the environment variable or the Realese folder";
//            }
        }
    }

bool OctaveProcess::setInput(QString script, QStringList arguments)
{
    QFileInfo scriptFileInfo(piper::octaveScriptDirectoryPath() + "/" + script);
    if (!scriptFileInfo.exists())
        return false;

    setWorkingDirectory(scriptFileInfo.absolutePath());

    QStringList args;
    args << "--silent" << "--no-window-system";
    if (m_matlabCompatibleMode)
        args << "--braindead";
    args << scriptFileInfo.fileName();
    args << arguments;
    setArguments(args);
    return true;
}

void OctaveProcess::executeScript()
{
    if (QProcess::Running != state())
        start();
    if (waitForStarted()) {
        waitForFinished();
        if (exitStatus()!=QProcess::NormalExit || exitCode()!=0) {
            QString message = "Octave script execution error \n"
                    + readAllStandardOutput() + "\n"
                    + readAllStandardError();
            throw std::runtime_error(message.toStdString());
        }
    }
    else
        throw std::runtime_error("Octave process cannot be started");
}

//Start the octave QProcess
bool OctaveProcess::canBeStarted()
{
    if (QProcess::Running != state())
        start();
    return waitForStarted();
}

QString OctaveProcess::version()
{
    QStringList currentArgs = arguments();
    QString version;
    setArguments(QStringList() << "--version");
    start();
    if (waitForStarted()) {
        waitForFinished();
        if (exitStatus()!=QProcess::NormalExit || exitCode()!=0) {
            QString message = "Octave script execution error \n"
                    + readAllStandardOutput() + "\n"
                    + readAllStandardError();
            throw std::runtime_error(message.toStdString());
        }
        version = QString(readAllStandardOutput()).split("\n").at(0);
    }
    else {
        throw std::runtime_error("Octave process cannot be started");
    }
    setArguments(currentArgs);
    return version;
}

}
